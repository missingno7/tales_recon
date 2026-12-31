"""Aztec C's arithmetic for the port's game code: 16-bit int, FFP float.

Aztec C computes `int` expressions in 16 bits; the host promotes int16_t and uint16_t to its
32-bit signed int, so `r - 10` of an unsigned 1 is 65527 on the 68000 and -9 here, and
`f > r - 10` picks the other branch (found on the original: ov05_F_467E laid the plane course
out differently, 2026-12-31). This pass parses a generated unit and writes every width- or
sign-sensitive result back into its Aztec type with an explicit cast. Nothing else changes.

The conversion rules are the compiler's own, measured with the pinned Aztec C 3.6a
(tests/test_aztec_int.py names each probe):

* char and short become int; unsigned char and unsigned short become unsigned;
* unsigned wins between two 16-bit operands, also for >> and ?:, long wins over both;
* sizeof is unsigned, a pointer difference is int;
* 0x8000..0xFFFF is unsigned, a decimal constant above 32767 is long;
* `a /= b`, `a %= b` convert b to a's type first.

float and double are one type there, the 32 bits of a Motorola fast floating point number. Float
operators become calls of port/ffp.c on those bits (ffp_t), so the state holds the original's
own values and rounds as it does.

Needs pycparser (pure Python) and a C preprocessor for the unit's macros.
"""
from __future__ import annotations
import os
import re
import subprocess
import tempfile
from pathlib import Path

INT, UNSIGNED, LONG, ULONG = ('int', 2, True), ('int', 2, False), ('int', 4, True), ('int', 4, False)
CHAR, UCHAR = ('int', 1, True), ('int', 1, False)
FLOAT = ('float', 4)
SPELLING = {INT: 'int16_t', UNSIGNED: 'uint16_t', LONG: 'int32_t', ULONG: 'uint32_t', CHAR: 'char', UCHAR: 'unsigned char'}
NAMED = {'int16_t': INT, 'uint16_t': UNSIGNED, 'int32_t': LONG, 'uint32_t': ULONG, 'int8_t': CHAR, 'uint8_t': UCHAR,
         'char': CHAR, 'signed char': CHAR, 'unsigned char': UCHAR, 'int': INT, 'void': ('void',),
         'float': FLOAT, 'double': FLOAT, 'ffp_t': FLOAT, 'intptr_t': LONG, 'uintptr_t': ULONG, 'size_t': UNSIGNED}
# The macros of port/include/aztec.h stay calls; BE_VIEW takes a type and is written out.
STUB = '\n'.join('typedef %s %s;' % (host, name) for name, host in (
    ('int8_t', 'signed char'), ('uint8_t', 'unsigned char'), ('int16_t', 'short'), ('uint16_t', 'unsigned short'),
    ('int32_t', 'int'), ('uint32_t', 'unsigned int'), ('ffp_t', 'unsigned int'), ('intptr_t', 'int'), ('uintptr_t', 'unsigned int'), ('size_t', 'unsigned int'))) + \
    '\n#define BE_VIEW(T, x, k) (*(T *)be_view(sizeof(T), x, k))\nint be_stub_end__;\n'


GUARD = 8                                          # bytes of room before and behind a local char array
FFP_OPERATORS = {'+': 'ffp_add', '-': 'ffp_sub', '*': 'ffp_mul', '/': 'ffp_div'}


def ffp_literal(text):
    """The bits of a decimal constant, rounded to the nearest 24-bit mantissa as the compiler does."""
    from fractions import Fraction
    value = Fraction(text.rstrip('fFlL'))
    if not value:
        return 0
    exponent = 64
    while value >= 1:
        value /= 2; exponent += 1
    while value < Fraction(1, 2):
        value *= 2; exponent -= 1
    mantissa = int(value * 2 ** 24 + Fraction(1, 2))
    if mantissa == 2 ** 24:
        mantissa //= 2; exponent += 1
    if not 0 < exponent < 128:
        raise ValueError('outside the FFP range: ' + text)
    return mantissa << 8 | exponent


def promoted(kind):
    if kind and kind[0] == 'int' and kind[1] < 4:
        return INT if kind[2] else UNSIGNED
    return kind


def common(a, b):
    """The type Aztec C computes `a op b` in; None when either side is not arithmetic."""
    a, b = promoted(a), promoted(b)
    if not a or not b or a[0] not in ('int', 'float') or b[0] not in ('int', 'float'):
        return None
    if FLOAT in (a, b):
        return FLOAT
    if a[1] == 4 or b[1] == 4:
        return ULONG if ULONG in (a, b) else LONG
    return UNSIGNED if UNSIGNED in (a, b) else INT


def constant(text):
    if re.fullmatch(r"L?'.*'", text, re.S):
        return INT
    digits = text.rstrip('uUlL')
    suffix = text[len(digits):].lower()
    if not re.fullmatch(r'0[xX][0-9a-fA-F]+|\d+', digits):
        return FLOAT
    value = int(digits, 16) if digits[:2] in ('0x', '0X') else int(digits, 8) if digits[0] == '0' and digits != '0' else int(digits)
    if 'l' in suffix or value > 0xFFFF:
        return LONG
    if value > 0x7FFF:
        return UNSIGNED if digits[0] == '0' else LONG
    return UNSIGNED if 'u' in suffix else INT


class Pass:
    def __init__(self, ast, c_ast):
        self.a, self.ast = c_ast, ast
        self.structs, self.scopes, self.typedefs = {}, [{}], {}
        self.guards = 0
        self.casts, self.floats, self.unknown, self.returns = 0, 0, [], [None]

    # ---- types of declarations
    def kind(self, node):
        a = self.a
        if isinstance(node, (a.TypeDecl, a.Typename, a.Decl)):
            return self.kind(node.type)
        if isinstance(node, a.IdentifierType):
            name = ' '.join(node.names)
            return NAMED.get(name) or self.typedefs.get(name)
        if isinstance(node, a.PtrDecl):
            return ('ptr', self.kind(node.type))
        if isinstance(node, a.ArrayDecl):
            return ('ptr', self.kind(node.type))
        if isinstance(node, a.FuncDecl):
            return ('func', self.kind(node.type))
        if isinstance(node, (a.Struct, a.Union)):
            tag = (node.name or id(node))
            if node.decls is not None:
                self.structs[tag] = {}
                for decl in node.decls:
                    if isinstance(decl, a.Decl):
                        if decl.name:
                            self.structs[tag][decl.name] = self.kind(decl.type)
                        else:                                       # an anonymous member
                            inner = self.kind(decl.type)
                            self.structs[tag].update(self.structs.get(inner[1], {}))
            return ('struct', tag)
        return None

    def declare(self, name, kind):
        self.scopes[-1][name] = kind

    def lookup(self, name):
        for scope in reversed(self.scopes):
            if name in scope:
                return scope[name]
        return None

    def cast(self, node, kind):
        a = self.a
        if isinstance(node, a.Constant) and constant(node.value) and promoted(kind) == UNSIGNED:
            return node                                             # not negative: the same value
        self.casts += 1
        named = a.Typename(None, [], None, a.TypeDecl(None, [], None, a.IdentifierType(SPELLING[kind].split())))
        return a.Cast(named, node)

    # ---- float: calls of port/ffp.c on the bits
    def call(self, name, *arguments):
        self.floats += 1
        return self.a.FuncCall(self.a.ID(name), self.a.ExprList(list(arguments)))

    def to_float(self, node, kind):
        a = self.a
        if kind == FLOAT:
            return node
        if not kind or kind[0] != 'int':
            raise ValueError('no float conversion for a value of type %s' % (kind,))
        if isinstance(node, a.Constant) and not node.value.startswith("'"):
            return self.bits(ffp_literal(str(int(node.value.rstrip('uUlL'), 0))))
        if isinstance(node, a.UnaryOp) and node.op == '-' and isinstance(node.expr, a.Constant):
            return self.bits(ffp_literal(str(int(node.expr.value.rstrip('uUlL'), 0))) | 0x80)
        return self.call('ffp_from_int', node)

    def bits(self, value):
        return self.a.Constant('int', '0x%08Xu' % value)

    def from_float(self, node, kind):
        if not kind or kind[0] != 'int':
            raise ValueError('no conversion of a float to %s' % (kind,))
        return self.cast(self.call('ffp_to_int', node), kind)

    def convert(self, node, kind, wanted):
        """`node` as an assignment to a `wanted` needs it; only float changes representation."""
        if wanted == FLOAT and kind != FLOAT:
            return self.to_float(node, kind)
        if kind == FLOAT and wanted != FLOAT:
            return self.from_float(node, wanted)
        return node

    # ---- expressions: returns (node, Aztec type)
    def expr(self, node):
        a = self.a
        if node is None:
            return None, None
        if isinstance(node, a.Constant):
            if node.type != 'string' and not node.value.startswith('"') and constant(node.value) == FLOAT:
                return self.bits(ffp_literal(node.value)), FLOAT
            return node, (('ptr', CHAR) if node.type == 'string' or node.value.startswith('"') else constant(node.value))
        if isinstance(node, a.ID):
            kind = self.lookup(node.name)
            return node, kind
        if isinstance(node, a.BinaryOp):
            return self.binary(node)
        if isinstance(node, a.UnaryOp):
            if node.op == 'sizeof':
                return node, UNSIGNED
            node.expr, kind = self.expr(node.expr)
            if node.op == '*':
                return node, kind[1] if kind and kind[0] == 'ptr' else None
            if node.op == '&':
                return node, ('ptr', kind)
            if node.op == '!':
                return node, INT
            if node.op in ('++', '--', 'p++', 'p--') and kind == FLOAT:
                raise ValueError('++ and -- of a float are not translated')
            if node.op in ('-', '~', '+'):
                kind = promoted(kind)
                if kind == FLOAT:
                    if isinstance(node.expr, a.Constant):
                        value = int(node.expr.value.rstrip('u'), 0)
                        return self.bits(value ^ 0x80 if value and node.op == '-' else value), FLOAT
                    return (self.call('ffp_neg', node.expr) if node.op == '-' else node.expr), FLOAT
                return (self.cast(node, kind), kind) if kind in (INT, UNSIGNED) and not isinstance(node.expr, a.Constant) else (node, kind)
            return node, kind                                       # ++ and -- keep the operand's type
        if isinstance(node, a.Assignment):
            node.lvalue, left = self.expr(node.lvalue)
            node.rvalue, right = self.expr(node.rvalue)
            if FLOAT in (left, right):
                if node.op != '=':
                    if not self.repeatable(node.lvalue):
                        raise ValueError('float %s on an operand with side effects' % node.op)
                    value = self.call(FFP_OPERATORS[node.op[0]], self.to_float(node.lvalue, left), self.to_float(node.rvalue, right))
                    node.op, node.rvalue, right = '=', value, FLOAT
                node.rvalue = self.convert(node.rvalue, right, left)
            if node.op in ('/=', '%=') and left and left[0] == 'int' and right and right[0] == 'int' and left != right:
                node.rvalue = self.cast(node.rvalue, left)
            return node, left
        if isinstance(node, a.TernaryOp):
            node.cond, _ = self.expr(node.cond)
            node.iftrue, one = self.expr(node.iftrue)
            node.iffalse, two = self.expr(node.iffalse)
            both = common(one, two)
            if both == FLOAT:
                node.iftrue, node.iffalse = self.to_float(node.iftrue, one), self.to_float(node.iffalse, two)
            if both == UNSIGNED and INT in (promoted(one), promoted(two)):
                return self.cast(node, UNSIGNED), UNSIGNED
            return node, both or one or two
        if isinstance(node, a.Cast):
            node.expr, kind = self.expr(node.expr)
            wanted = self.kind(node.to_type)
            if wanted == FLOAT:
                return self.to_float(node.expr, kind), FLOAT
            if kind == FLOAT and wanted != ('void',):
                return self.from_float(node.expr, wanted), wanted
            return node, wanted
        if isinstance(node, a.ArrayRef):
            node.name, base = self.expr(node.name)
            node.subscript, index = self.expr(node.subscript)
            if base and base[0] != 'ptr' and index and index[0] == 'ptr':
                base = index
            return node, base[1] if base and base[0] == 'ptr' else None
        if isinstance(node, a.StructRef):
            node.name, base = self.expr(node.name)
            if node.type == '->' and base and base[0] == 'ptr':
                base = base[1]
            return node, self.structs.get(base[1], {}).get(node.field.name) if base and base[0] == 'struct' else None
        if isinstance(node, a.FuncCall):
            node.name, function = self.expr(node.name)
            if node.args:
                rows = [self.expr(e) for e in node.args.exprs]
                node.args.exprs = [e for e, _ in rows]
                if isinstance(node.name, a.ID) and node.name.name == 'POLL_PASS':
                    return node, rows[0][1]                         # the macro's value is its call's
                if isinstance(node.name, a.ID) and node.name.name == 'be_view':
                    return node, ('ptr', CHAR)
            if function and function[0] == 'ptr':
                function = function[1]
            if function and function[0] == 'func':
                return node, function[1]
            # Undeclared: Aztec takes D0.W. The host would take the callee's whole register, whose
            # upper half a function returning int16_t leaves undefined.
            return self.cast(node, INT), INT
        if isinstance(node, a.ExprList):
            rows = [self.expr(e) for e in node.exprs]
            node.exprs = [e for e, _ in rows]
            return node, rows[-1][1] if rows else None
        if isinstance(node, a.InitList):
            node.exprs = [self.expr(e)[0] for e in node.exprs]
            return node, None
        if isinstance(node, a.NamedInitializer):
            node.expr, _ = self.expr(node.expr)
            return node, None
        return node, None

    def repeatable(self, node):
        a = self.a
        if isinstance(node, a.ID):
            return True
        if isinstance(node, a.ArrayRef):
            return self.repeatable(node.name) and (isinstance(node.subscript, a.Constant) or self.repeatable(node.subscript) or
                                                   isinstance(node.subscript, (a.BinaryOp, a.Cast)))
        return isinstance(node, a.StructRef) and self.repeatable(node.name)

    def binary(self, node):
        a = self.a
        node.left, left = self.expr(node.left)
        node.right, right = self.expr(node.right)
        op = node.op
        if op in ('&&', '||'):
            return node, INT
        both = common(left, right)
        compare = op in ('<', '>', '<=', '>=', '==', '!=')
        if both is None:
            pointers = [k for k in (left, right) if k and k[0] == 'ptr']
            if compare:
                return node, INT
            if len(pointers) == 2 and op == '-':
                return self.cast(node, INT), INT
            if pointers:
                return node, pointers[0]
            self.unknown.append(op)
            return node, None
        if both == FLOAT:
            one, two = self.to_float(node.left, left), self.to_float(node.right, right)
            if compare:
                return a.BinaryOp(op, self.call('ffp_cmp', one, two), a.Constant('int', '0')), INT
            return self.call(FFP_OPERATORS[op], one, two), FLOAT
        # Where the sign decides the result, both operands are read as the common type.
        if both == UNSIGNED and (compare or op in ('/', '%', '>>')):
            if promoted(left) == INT:
                node.left = self.cast(node.left, UNSIGNED)
            if promoted(right) == INT and op != '>>':
                node.right = self.cast(node.right, UNSIGNED)
        if compare:
            return node, INT
        if both in (INT, UNSIGNED) and op in ('+', '-', '*', '<<', '|', '^', '&', '/', '%', '>>'):
            if op == '&' and both == INT or op in ('/', '%', '>>') and both == UNSIGNED:
                return node, both                                   # the host's value is already the 16-bit one
            return self.cast(node, both), both
        return node, both

    def guarded(self, decl):
        """A local char array gets room on both sides. The game clears one byte past a line buffer
        (resident_F_04FE, i <= 61) and ends an empty line one byte before it (resident_F_0976); on
        the 68000 that hits the zero top byte of an address or a hole of the frame, on the host
        whatever gcc put there - it cut the guide's hint out of the picture (2026-12-31)."""
        a = self.a
        array = decl.type
        if not (isinstance(array, a.ArrayDecl) and self.kind(array.type) in (CHAR, UCHAR) and array.dim is not None and
                isinstance(array.type, a.TypeDecl) and decl.init is None and not decl.storage):
            return [decl]
        name = decl.name
        array.dim = a.BinaryOp('+', array.dim, a.Constant('int', str(2 * GUARD)))
        decl.name = array.type.declname = name + '_guarded'
        element = a.TypeDecl(name, [], None, a.IdentifierType(list(array.type.type.names)))
        inside = a.BinaryOp('+', a.ID(decl.name), a.Constant('int', str(GUARD)))
        self.guards += 1
        return [decl, a.Decl(name, [], [], [], [], a.PtrDecl([], element), inside, None)]

    # ---- statements
    def statement(self, node):
        a = self.a
        if node is None or isinstance(node, (a.EmptyStatement, a.Break, a.Continue, a.Goto, a.Pragma)):
            return node
        if isinstance(node, a.Compound):
            self.scopes.append({})
            items = []
            for item in node.block_items or []:
                item = self.statement(item)
                items += self.guarded(item) if isinstance(item, a.Decl) else [item]
            node.block_items = items
            self.scopes.pop()
        elif isinstance(node, a.Decl):
            self.declare(node.name, self.kind(node.type)) if node.name else self.kind(node.type)
            if node.init is not None:
                node.init, kind = self.expr(node.init)
                if kind == FLOAT or self.kind(node.type) == FLOAT:
                    node.init = self.convert(node.init, kind, self.kind(node.type))
        elif isinstance(node, a.DeclList):
            node.decls = [self.statement(d) for d in node.decls]
        elif isinstance(node, a.If):
            node.cond, _ = self.expr(node.cond)
            node.iftrue, node.iffalse = self.statement(node.iftrue), self.statement(node.iffalse)
        elif isinstance(node, (a.While, a.DoWhile, a.Switch)):
            node.cond, _ = self.expr(node.cond)
            node.stmt = self.statement(node.stmt)
        elif isinstance(node, a.For):
            node.init = self.statement(node.init) if isinstance(node.init, a.DeclList) else self.expr(node.init)[0]
            node.cond, _ = self.expr(node.cond)
            node.next, _ = self.expr(node.next)
            node.stmt = self.statement(node.stmt)
        elif isinstance(node, (a.Case, a.Default)):
            node.stmts = [self.statement(s) for s in node.stmts or []]
        elif isinstance(node, a.Label):
            node.stmt = self.statement(node.stmt)
        elif isinstance(node, a.Return):
            node.expr, kind = self.expr(node.expr)
            if node.expr is not None and FLOAT in (kind, self.returns[-1]):
                node.expr = self.convert(node.expr, kind, self.returns[-1])
        else:
            call = node if isinstance(node, a.FuncCall) else None
            node, _ = self.expr(node)
            if call is not None and isinstance(node, a.Cast):
                node = node.expr                                # a call statement: no value to convert
        return node

    def run(self):
        a = self.a
        for index, node in enumerate(self.ast.ext):
            if isinstance(node, a.Typedef):
                self.typedefs[node.name] = self.kind(node.type)
            elif isinstance(node, a.Decl):
                self.statement(node)
            elif isinstance(node, a.FuncDef):
                declared = node.decl.type
                self.declare(node.decl.name, self.kind(declared))
                self.scopes.append({})
                for parameter in (declared.args.params if declared.args else []):
                    if isinstance(parameter, a.Decl):
                        self.declare(parameter.name, self.kind(parameter.type))
                    elif isinstance(parameter, a.ID):
                        self.declare(parameter.name, INT)           # K&R: an undeclared parameter
                for parameter in node.param_decls or []:
                    self.declare(parameter.name, self.kind(parameter.type))
                self.returns.append(self.kind(declared.type))
                node.body = self.statement(node.body)
                self.returns.pop(); self.scopes.pop()


def FloatDeclarations(c_ast):
    class Visitor(c_ast.NodeVisitor):
        def visit_IdentifierType(self, node):
            if node.names in (['float'], ['double']):
                node.names = ['ffp_t']
    return Visitor()


def preprocess(text, cpp):
    with tempfile.TemporaryDirectory(prefix='aztec-int-') as folder:
        Path(folder, 'aztec.h').write_text(STUB, encoding='latin-1')
        Path(folder, 'unit.c').write_text(text, encoding='latin-1')
        done = subprocess.run([str(cpp), '-E', '-P', '-undef', '-nostdinc', '-I', folder, str(Path(folder, 'unit.c'))],
                              capture_output=True, env=dict(os.environ, PATH=str(Path(cpp).parent) + os.pathsep + os.environ.get('PATH', '')))
        if done.returncode:
            raise ValueError('preprocessing failed: ' + done.stderr.decode(errors='replace')[-600:])
        return done.stdout.decode('latin-1').replace('\r\n', '\n')


# A K&R definition without a return type: `name(a, b) int16_t a, b; {`. It stays the host's int, as its earlier
# implicit declarations are; what it returns was computed in 16 bits.
UNTYPED_FUNCTION = re.compile(r'(?m)^([A-Za-z_]\w*)\s*\(([\w\s,]*)\)(?!\s*;)(?=[\w\s*,;\[\]]*\{)')


def sixteen_bit(text, cpp):
    """(unit text with 16-bit int arithmetic made explicit, number of casts)."""
    from pycparser import c_ast, c_generator, c_parser
    code = preprocess(text, cpp)
    code = UNTYPED_FUNCTION.sub(lambda m: m[0] if re.search(r'[\w*]\s*$', re.sub(r'(?m)^#.*$', ';', code[:m.start()]))
                                else 'int ' + m[0], code)
    ast = c_parser.CParser().parse(code)
    names = [getattr(n, 'name', None) for n in ast.ext]
    stub = names.index('be_stub_end__') + 1
    work = Pass(ast, c_ast)
    work.run()
    ast.ext = ast.ext[stub:]
    FloatDeclarations(c_ast).visit(ast)
    if work.unknown:
        raise ValueError('operands without a type: %s' % work.unknown)
    return '#include "aztec.h"\n' + c_generator.CGenerator().visit(ast), work.casts
