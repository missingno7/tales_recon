"""Translate the staged game sources for the SDL3 port (docs/sdl3-port.md).

Input: the compile plan and translation units `tools/game_build.py` stages for the Amiga build
(build/game/compile-plan.json, guest_source/) - the exact code the verified Amiga build compiles.
Output: build/port-gen/<unit>.c (never committed), compiled by port/CMakeLists.txt.

The C stays Aztec C 3.6; only its data model is made explicit for a 32-bit host:
  int, short -> int16_t; unsigned (int/short) -> uint16_t; long -> int32_t;
  unsigned long -> uint32_t; an implicit-int function definition returns int16_t;
  structures keep the 68000's 2-byte alignment (#pragma pack(2)).
Units that need a port version (inline #asm, hardware through raw pointers) are listed
in the report; port/override/<unit>.c replaces such a unit when present.

Usage: python tools/port_gen.py [--source DIR] [--output DIR] [--override-dir DIR]
"""
import argparse
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
HEADER = '#include "aztec.h"\n#pragma pack(push, 2)\n'
FOOTER = '\n#pragma pack(pop)\n'

TOKEN = re.compile(r'''
    (?P<comment>/\*.*?\*/|//[^\n]*)
  | (?P<string>"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')
  | (?P<word>[A-Za-z_]\w*)
  | (?P<space>\s+)
  | (?P<other>.)
''', re.S | re.X)

INTEGER_WORDS = {'int', 'short', 'long', 'unsigned', 'signed'}
HARDWARE = re.compile(r'0x(?:dff|bfe|bfd)[0-9a-f]{3}\b', re.I)


def tokens(text):
    return [(m.lastgroup, m.group()) for m in TOKEN.finditer(text)]


def integer_type(words):
    """The fixed-width type of an Aztec integer specifier sequence."""
    unsigned = 'unsigned' in words
    if 'long' in words:
        return 'uint32_t' if unsigned else 'int32_t'
    if 'char' in words:
        return 'unsigned char' if unsigned else ('signed char' if 'signed' in words else 'char')
    return 'uint16_t' if unsigned else 'int16_t'


def translate_types(text):
    """Replace each maximal run of integer specifier words (char included when it
    follows unsigned/signed) by its fixed-width type, outside comments and strings."""
    out, toks, i = [], tokens(text), 0
    while i < len(toks):
        kind, value = toks[i]
        if kind == 'word' and value in INTEGER_WORDS:
            words, j, last = [value], i + 1, i
            while j < len(toks):
                k, v = toks[j]
                if k == 'space':
                    j += 1; continue
                if k == 'word' and (v in INTEGER_WORDS or (v == 'char' and words[-1] in ('unsigned', 'signed'))):
                    words.append(v); last = j; j += 1; continue
                break
            out.append(integer_type(words)); i = last + 1; continue
        out.append(value); i += 1
    return ''.join(out)


IMPLICIT_DEFINITION = re.compile(r'^(?P<name>[A-Za-z_]\w*)\s*\((?P<params>[^;{}]*)\)\s*(?=$|\n)', re.M)


TYPE_TAIL = re.compile(r'(?:\b(?:char|void|int16_t|uint16_t|int32_t|uint32_t|float|double|struct\s+\w+|union\s+\w+)|\*)\s*$')
KEYWORDS = {'if', 'while', 'for', 'switch', 'return', 'sizeof'}


def explicit_returns(text):
    """`name(params)` at the start of a line, followed by K&R parameter declarations or a
    body, is an implicit-int definition in Aztec: 16 bits. A return type written on the
    line before stays as it is. Returns (text, names) - names get forward declarations,
    because a call before the definition would otherwise imply a 32-bit int."""
    names = []

    def fix(m):
        rest = text[m.end():m.end() + 400]
        before = text[:m.start()].rstrip()
        if (m.group('name') in KEYWORDS or TYPE_TAIL.search(before)
                or not re.match(r'\s*(\{|[A-Za-z_][\w\s\*,\[\]]*;)', rest)):
            return m.group(0)
        names.append(m.group('name'))
        return 'int16_t ' + m.group(0)
    return IMPLICIT_DEFINITION.sub(fix, text), names


# Aztec runtime names the host C library also defines, with other semantics (errno is a
# macro there; sscanf's %d stores 32 bits); the port's runtime provides them under these
# names. The game's main is called by the port's launcher.
RUNTIME_RENAMES = {'errno': 'aztec_errno', 'main': 'game_main', 'sscanf': 'aztec_sscanf'}


def materialization_aliases(guest):
    """(alias, DATA cell) of the Amiga build's link-materialization symbol aliases, as C names. The
    measured BSS reservations are laid out in the DATA hunk (generate_data_hunk); the JMP
    bridges that rebind C `exit` are not carried over: the port keeps the host's exit."""
    text = (guest / 'LINK_MATERIALIZATION/data_aliases.asm').read_text(encoding='latin-1')
    return [(alias[1:], cell[1:]) for alias, cell in re.findall(r'(?m)^(_\S+)\s+equ\s+(_\S+)', text)]


PROVIDER = re.compile(r'staged accepted DATA provider: (\S+?);')
DEFINITION = re.compile(r'^(?P<type>(?:struct\s+\w+|union\s+\w+|[A-Za-z_]\w*)(?:\s+[A-Za-z_]\w*)*[\s\*]*?)\s*'
                        r'(?P<name>(?:G_h01_[0-9A-F]{4}|LINK_ONLY_GAP_\w+))\s*(?P<dims>(?:\[[^\]]*\]\s*)*)=', re.M)
SYMBOL = re.compile(r'(&\s*)?\bG_h01_([0-9A-F]{4})\b')


def initializer_end(text, start):
    """Index of the `;` that ends an initializer starting at `start`."""
    depth, i = 0, start
    while i < len(text):
        c = text[i]
        if c in '"\'':
            i += 1
            while i < len(text) and text[i] != c:
                i += 2 if text[i] == '\\' else 1
        elif c in '{(':
            depth += 1
        elif c in '})':
            depth -= 1
        elif c == ';' and depth == 0:
            return i
        i += 1
    raise ValueError('unterminated initializer')


def provider_unit(text, suffix):
    """(declarations, definitions, externs) of a staged DATA provider unit. Struct tags
    and typedef names get `suffix`, so units with equal tag names can share one file."""
    text = translate_types(text)
    macros = dict(re.findall(r'^#define (\w+) (\w+)$', text, re.M))
    tags = (set(re.findall(r'\b(?:struct|union)\s+(\w+)\s*\{', text))
            | set(re.findall(r'\btypedef\b[^;]*?\(\s*\*\s*(\w+)\s*\)', text))          # typedef T (*Name)(...);
            | set(re.findall(r'\btypedef\b[^;(]*?\b(\w+)\s*(?:\[[^\]]*\]\s*)*;', text)))   # typedef T Name;
    # A cell the runtime knows by name (G_h01_2EB0 is c.lib's _numdev) is still a DATA cell:
    # its definition keeps the G_h01_XXXX name (a hunk member) and the runtime name becomes an
    # alias of it.
    defined = set(re.findall(r'\b(G_h01_[0-9A-F]{4})\s*(?:\[[^\]]*\]\s*)*=', text))
    runtime_names = {k: macros.pop(k) for k in list(macros) if k in defined}
    out = []
    for kind, value in tokens(text):
        if kind == 'word':
            value = macros.get(value, value)
            value = value + suffix if value in tags else value
        out.append(value)
    text = re.sub(r'^#define .*$', '', ''.join(out), flags=re.M)
    definitions, spans = [], []
    for m in DEFINITION.finditer(text):
        end = initializer_end(text, m.end())
        spans.append((m.start(), end + 1))
        name = m.group('name')
        if name.startswith('G_h01_'):
            definitions.append(dict(name=name, runtime_name=runtime_names.get(name),
                                    type=m.group('type').strip(), dims=m.group('dims').strip(),
                                    init=text[m.end():end].strip()))
    rest = text
    for start, end in reversed(spans):
        rest = rest[:start] + rest[end:]
    externs = re.findall(r'^\s*extern\s[^;]*;', rest, re.M)
    declarations = re.sub(r'^\s*extern\s[^;]*;', '', rest, flags=re.M)
    declarations = re.sub(r'/\*.*?\*/', '', declarations, flags=re.S).strip()
    return declarations, definitions, externs


def hunk_address(init):
    """References to DATA-hunk symbols in an initializer become addresses in the run's hunk."""
    return SYMBOL.sub(lambda m: 'HUNK(0x%s)' % m.group(2), init)


def generate_data_hunk(plan, guest, root=ROOT, moved=None):
    """The Amiga DATA hunk (initialized data and its BSS tail) as ONE packed structure:
    every typed DATA provider and every measured BSS reservation at its original offset,
    raw spans as zero bytes, every G_h01_XXXX name an alias into it. The game indexes
    across provider boundaries (G_h01_27E4[n] runs into G_h01_27E8 ...), so adjacency
    must be the Amiga's. `moved` (interior_aliases) places names that view part of a wider
    scalar at the host position of the same bits. The initial values are a function that fills the
    memory of one run (port/run.c), because pointers among them lead into that same memory.
    Returns (C text, {name: offset})."""
    moved = moved or {}
    ledger = json.loads((root / 'recovery/ledger.json').read_text())['data_providers']
    items, declarations, externs = [], [], {}
    for entry in plan:
        if entry['kind'] != 'c' or not Path(entry['object']).name.startswith('obj_data_'):
            continue
        text = (guest / entry['source']).read_text(encoding='latin-1')
        ids = PROVIDER.findall(text)
        decl, definitions, unit_externs = provider_unit(text, '_' + Path(entry['object']).stem[9:])
        declarations.append(decl)
        for line in unit_externs:
            if 'G_h01_' in line:
                continue
            name = re.findall(r'(\w+)\s*(?:\(\s*\)|\[\s*\])?\s*;', line)
            externs.setdefault(name[-1] if name else line, line.strip())
        bounds = {}
        for ident in ids:
            fact = json.loads((root / ledger[ident]['fact']).read_text())
            start, size = fact['original']['start'], fact['original']['size']
            offsets = sorted((start + d['offset'], d['symbol']) for d in fact['definitions'] if d.get('symbol'))
            for i, (offset, symbol) in enumerate(offsets):
                bounds['G_h01_' + symbol[-4:] if not symbol.startswith('G_h01_') else symbol] = \
                    (offset, (offsets[i + 1][0] if i + 1 < len(offsets) else start + size) - offset)
        for d in definitions:
            if d['type'].strip() == 'float':             # the FFP bits, as the hunk holds them
                import aztec_int
                d = dict(d, type='ffp_t', init=re.sub(r'(-?)(\d+\.\d+)', lambda m: '0x%08Xu' % (
                    aztec_int.ffp_literal(m[2]) | (0x80 if m[1] else 0)), d['init']))
            offset, size = bounds[d['name']]
            if offset != int(d['name'][6:], 16):
                raise ValueError('provider offset differs from its name: ' + d['name'])
            items.append(dict(d, offset=offset, size=size))
            PROVIDER_TYPES[d['name']] = d['type'].strip()
    for line in (guest / 'LINK_ONLY_STUBS/measured_reservations.asm').read_text(encoding='latin-1').splitlines():
        m = re.match(r'\s+bss\s+_(G_h01_([0-9A-F]{4}))\s*,\s*(\d+)', line)
        if m:
            items.append(dict(name=m.group(1), offset=int(m.group(2), 16), size=int(m.group(3)), type=None))
    items.sort(key=lambda d: (d['offset'], d['type'] is None))
    members, initializers, aliases, cursor = [], [], [], 0
    for d in items:
        aliases.append((d['name'], d['offset']))
        if d.get('runtime_name'):
            aliases.append((d['runtime_name'], d['offset']))
        if d['offset'] < cursor:
            continue                               # inside an earlier member: an alias only
        if d['offset'] > cursor:
            members.append('    uint8_t gap_%04X[%d];' % (cursor, d['offset'] - cursor))
        member = 'm_%04X' % d['offset']
        if d['type'] is None:
            members.append('    uint8_t %s[%d];' % (member, d['size']))
        else:
            dims = d['dims']
            if dims.startswith('[]'):                # unsized: the provider's extent fixes it
                rest = dims[2:].strip()
                dims = '[%d / sizeof(%s%s)]%s' % (d['size'], d['type'], rest, rest)
            members.append('    union { %s v%s; uint8_t raw[%d]; } %s;' % (d['type'], dims, d['size'], member))
            initializers.append('    .%s = { .v = %s },' % (member, hunk_address(d['init'])))
        members.append('    /* %s */' % d['name'])
        cursor = d['offset'] + d['size']
    asserts = ['_Static_assert(offsetof(struct amiga_data_hunk, m_%04X) == 0x%X, "%s");' % (o, o, n)
               for n, o in aliases if ('m_%04X' % o) in '\n'.join(members) and n == 'G_h01_%04X' % o]
    cells = {name: moved.get(name, offset) for name, offset in dict(aliases).items()}
    return '\n'.join([
        '/* generated by tools/port_gen.py: the Amiga DATA hunk at its original layout. */',
        '#include "aztec.h"', '#include "cells.h"', '#pragma pack(push, 2)',
        '\n'.join(sorted(set(externs.values()))),
        '\n'.join(d for d in declarations if d),
        'struct amiga_data_hunk {', '\n'.join(members), '};',
        '#define HUNK(o) ((void *)((char *)hunk + (o)))',
        'void data_hunk_init(void *hunk)', '{',
        '    *(struct amiga_data_hunk *)hunk = (struct amiga_data_hunk){', '\n'.join(initializers), '    };', '}',
        '\n'.join(asserts),
        '_Static_assert(sizeof(struct amiga_data_hunk) <= DATA_BYTES, "size of the DATA hunk");',
        '#pragma pack(pop)', '']), cells


DATA_BYTES, INITIALIZED_DATA = 46044, 11956        # the executable's DATA hunk and the part with values


def unrecovered_data(gaps, data_parts):
    """[start, end) of the initialized DATA bytes no provider and no translated table gives a value:
    zero in data_hunk.c, whatever the original holds there (port/guard.c)."""
    known = bytearray(INITIALIZED_DATA)
    for at, size in data_parts:
        known[at:at + size] = b'\1' * size
    spans = []
    for start, size in gaps:
        for at in range(start, min(start + size, INITIALIZED_DATA)):
            if known[at]:
                continue
            if spans and spans[-1][1] == at:
                spans[-1][1] = at + 1
            else:
                spans.append([at, at + 1])
    return spans


# Runtime globals of the Aztec startup that lie outside the DATA hunk: bytes behind it.
HOST_CELLS = {'argc': 2, 'argv': 4, 'arg_len': 2, 'arg_lin': 4, 'devtab': 96, 'aztec_errno': 2}
EXTERN = re.compile(r'\bextern\b([^;{}]*);')
SPECIFIERS = re.compile(r'\s*(?:(?:const|volatile)\s+)*(?:(?:struct|union)\s+\w+|(?:unsigned|signed)\s+char|\w+)')


def split_declarators(text):
    parts, depth, start = [], 0, 0
    for i, c in enumerate(text):
        depth += {'(': 1, '[': 1, ')': -1, ']': -1}.get(c, 0)
        if c == ',' and depth == 0:
            parts.append(text[start:i]); start = i + 1
    return parts + [text[start:]]


def own_cells(text, cells, tables):
    """The game's variables belong to a run: `extern T NAME;` of a DATA cell or of a table of the
    sound driver becomes a macro for that place in the run's memory (aztec.h game_data, game_tables)
    with the type of this declaration. Other declarations stay. Returns (text, count)."""
    code, out, at, count = code_only(text), [], 0, 0
    for m in EXTERN.finditer(code):
        kind = SPECIFIERS.match(m[1])
        if not kind:
            continue
        base, kept, defines = m[1][:kind.end()].strip(), [], []
        for declarator in split_declarators(m[1][kind.end():]):
            name = next((w for w in re.findall(r'[A-Za-z_]\w*', declarator) if w in cells or w in tables), None)
            if name is None:
                kept.append(declarator.strip()); continue
            abstract = re.sub(r'\b%s\b' % re.escape(name), '', declarator, count=1).strip()
            place = 'game_data + 0x%X' % cells[name] if name in cells else 'game_tables + %d' % tables[name]
            defines.append('#undef %s\n#define %s (*(__typeof__(%s %s) *)(%s))' % (name, name, base, abstract, place))
        if not defines:
            continue
        count += len(defines)
        out += [text[at:m.start()], '\n' + '\n'.join(defines) + '\n']
        if kept:
            out.append('extern %s %s;\n' % (base, ', '.join(kept)))
        at = m.end()
    return ''.join(out) + text[at:], count


def rename_runtime(text):
    out = []
    for kind, value in tokens(text):
        out.append(RUNTIME_RENAMES.get(value, value) if kind == 'word' else value)
    return ''.join(out)


ALIAS = re.compile(r'^(#define (G_h01_[0-9A-F]{4}) \(?\*?\((?P<type>[\w\s]+?)\s*\*\)\(\(char \*\)&(?P<base>G_h01_[0-9A-F]{4}) \+ )(?P<offset>\d+)(\)\)\)?)$', re.M)
SCALAR_WIDTH = {'char': 1, 'signed char': 1, 'unsigned char': 1, 'int16_t': 2, 'uint16_t': 2, 'int32_t': 4, 'uint32_t': 4}
_MODEL = {}


PROVIDER_TYPES = {}                               # filled by generate_data_hunk: name -> element type


def base_element_width(base, root=ROOT):
    """Element width of a scalar (or scalar-array) DATA global: from its provider
    definition, else from the data model."""
    if base in PROVIDER_TYPES:
        return SCALAR_WIDTH.get(PROVIDER_TYPES[base])
    if not _MODEL:
        _MODEL.update(json.loads((root / 'recovery/data_model.json').read_text())['globals'])
    kind = translate_types(re.sub(r'\[.*$', '', str(_MODEL.get(base, {}).get('type', '')))).strip()
    return SCALAR_WIDTH.get(kind)


def byte_order_aliases(text):
    """A narrower view inside a big-endian scalar names different bytes on a
    little-endian host: the low byte of the 16-bit G_h01_0970 is at +1 on the 68000 and at
    +0 here. Such interior aliases are moved to the host position of the same value bits."""
    def fix(m):
        width = SCALAR_WIDTH.get(m.group('type').strip())
        element = base_element_width(m.group('base'))
        offset = int(m.group('offset'))
        if not width or not element or width >= element:
            return m.group(0)
        inside = offset % element
        return '%s%d%s /* big-endian +%d */' % (m.group(1), offset - inside + element - inside - width, m.group(6), offset)
    return ALIAS.sub(fix, text)


SCALAR_VIEW = re.compile(r'\(\(\s*(?P<type>(?:unsigned |signed )?char|u?int(?:16|32)_t)\s*\*\s*\)\s*&')


def closing(text, i, pair='()'):
    """Index of the bracket that closes the one at text[i]."""
    depth = 0
    for j in range(i, len(text)):
        if text[j] == pair[0]:
            depth += 1
        elif text[j] == pair[1]:
            depth -= 1
            if depth == 0:
                return j
    raise ValueError('unbalanced ' + pair)


def scalar_views(text, notes=None):
    """`((T *)&x)[k]` -> BE_VIEW(T, x, k) (port/include/aztec.h): an index into a narrower
    view of a scalar counts from the other end on a little-endian host."""
    pos = 0
    while True:
        m = SCALAR_VIEW.search(text, pos)
        if not m:
            return text
        close = closing(text, m.start())
        after = re.match(r'\s*\[', text[close + 1:])
        if not after or re.search(r'[-+*/]', text[m.end():close].replace('->', '')):   # an offset view: not a scalar
            pos = m.end(); continue
        bracket = close + after.end()
        end = closing(text, bracket, '[]')
        view = 'BE_VIEW(%s, %s, %s)' % (m.group('type'), text[m.end():close].strip(), text[bracket + 1:end].strip())
        if notes is not None:
            notes.append(dict(view=text[m.start():end + 1], rewritten=view))
        text = text[:m.start()] + view + text[end + 1:]
        pos = m.start() + len(view)


# Structures that name one byte of a big-endian word, reviewed once (docs/sdl3-port.md,
# byte order). The two byte members are swapped, so the named byte holds the same value bits
# on a little-endian host; the word views of the same storage stay as they are.
WORD_BYTE_PAIRS = {
    ('Cell', 'unused', 'ways'): 'cave cell: an int word (cave_run parses and tests it as one)',
    ('CellWord', 'passages', 'ways'): 'cave cell word (union with its int view)',
}


# Reads past a local array whose value on the 68000 is known: function -> (pattern, port text). Reviewed.
FRAME_READS = {
    # The first photograph finds i == 32 from the loop before it: taken lies at -30(a5), so taken[32]
    # is the third byte of the saved a5, a stack address 00C0A6xx on the reference machine: not zero.
    'ov09_F_0000': (r'else if \(taken\[i\] != 0\)(\s*\w+\(107\);)', r'else if (i >= 12 || taken[i] != 0)\1'),
}


# Functions that receive an int word's address as `char *` and test its low byte by index,
# reviewed once: (parameter, 68000 index, bytes of the word). The host keeps the low byte first.
WORD_BYTE_INDEXES = {
    'ov10_F_2FA0': ('cell', 1, 2),              # cave cell word: the passage bits
}


def word_byte_indexes(text, parameter, index, size):
    """`parameter[index]` of a big-endian word -> the same value bits on a little-endian host."""
    out, count = re.subn(r'\b%s\[%d\]' % (parameter, index), '%s[%d]' % (parameter, size - 1 - index), text)
    if not count:
        raise ValueError('no %s[%d] left to translate' % (parameter, index))
    return out, count


AGGREGATE = re.compile(r'\b(?:struct|union)\s+(\w+)\s*\{')


def swap_word_bytes(text, notes=None):
    for m in reversed(list(AGGREGATE.finditer(text))):
        end = closing(text, m.end() - 1, '{}')
        body = text[m.end():end]
        for (tag, first, second), why in WORD_BYTE_PAIRS.items():
            if tag != m.group(1):
                continue
            pair = re.compile(r'((?:unsigned |signed )?char\s+%s\s*;)(\s*)((?:unsigned |signed )?char\s+%s\s*;)' % (first, second))
            body, count = pair.subn(lambda p: '%s%s%s /* big-endian word: %s */' % (p.group(3), p.group(2), p.group(1), why), body)
            if count and notes is not None:
                notes.append(dict(aggregate=tag, swapped=[first, second]))
        text = text[:m.end()] + body + text[end:]
    return text


EXTERN_VIEW = re.compile(r'\bextern\s+(?P<type>[\w ]+?)\s*(?P<ptr>\**)\s*\b(?P<name>G_h01_[0-9A-F]{4})\s*(?P<dims>(?:\[[^\]]*\])*)\s*;')


def access_widths(texts):
    """DATA/BSS name -> the access widths of every unit that uses its value (not only its
    address): 0 for a structure or any other non-integer view. Byte arrays are storage."""
    widths = {}
    for text in texts:
        text = re.sub(r'/\*.*?\*/', '', translate_types(text), flags=re.S)
        body = EXTERN_VIEW.sub('', text)
        for m in EXTERN_VIEW.finditer(text):
            width = 4 if m.group('ptr') else SCALAR_WIDTH.get(m.group('type').strip(), 0)
            if m.group('dims') and width == 1:
                continue
            if any(not amp for amp in re.findall(r'(&\s*)?\b%s\b' % m.group('name'), body)):
                widths.setdefault(m.group('name'), set()).add(width)
    return widths


def interior_aliases(widths):
    """Names that view part of a wider scalar (the low byte G_h01_A9C3 of the 16-bit
    G_h01_A9C2): name -> the hunk offset of the same value bits on a little-endian host.
    Only names with one integer access width everywhere are moved."""
    scalars = {int(n[6:], 16): next(iter(w)) for n, w in widths.items() if len(w) == 1 and min(w) > 1}
    moved = {}
    for name, w in widths.items():
        if len(w) != 1 or 0 in w:
            continue
        width, offset = next(iter(w)), int(name[6:], 16)
        for base, element in scalars.items():
            if base < offset < base + element and width < element:
                moved[name] = base + element - (offset - base) - width
    return moved


def code_only(text):
    """Mask strings and comments while retaining offsets in the staged unit."""
    return TOKEN.sub(lambda m: ' ' * len(m[0]) if m.lastgroup in ('string', 'comment') else m[0], text)


NOISE_BYTE = 'F_h00_559E'                          # audio_noise_byte, which the assembly provides


STATEMENT_MACRO = re.compile(r'^[ \t]*#[ \t]*define[ \t]+(\w+)\(([^()]*)\)[ \t]*((?:\\\n|[^\n])*)\n', re.M)


def statement_macros(text):
    """Write out the macros of a module that stand for statements.

    The rules below look at each wait and each input poll where it stands, and number the polls.
    A macro would hide its wait from them and give one number to every poll it makes.
    """
    macros = {m[1]: ([a.strip() for a in m[2].split(',') if a.strip()], re.sub(r'\\\n', '\n', m[3]))
              for m in STATEMENT_MACRO.finditer(text) if ';' in m[3] or re.match(r'\s*while\b', m[3])}
    if not macros:
        return text
    text = STATEMENT_MACRO.sub(lambda m: '' if m[1] in macros else m[0], text)
    use = re.compile(r'\b(%s)\s*\(' % '|'.join(macros))
    while True:
        m = use.search(code_only(text))
        if not m:
            return text
        end = closing(text, m.end() - 1); inner = text[m.end():end]; values, depth, at = [], 0, 0
        for i, char in enumerate(code_only(inner)):
            depth += (char in '([{') - (char in ')]}')
            if char == ',' and not depth:
                values.append(inner[at:i].strip()); at = i + 1
        values.append(inner[at:].strip())
        names, body = macros[m[1]]
        if len(names) != (len(values) if names else 0) and (names or values != ['']):
            raise ValueError('arguments of ' + m[1])
        for token, value in zip(names, values):
            body = re.sub(r'\b%s\b' % token, lambda _: value, body)
        text = text[:m.start()] + '\n' + body.strip() + text[end + 1:]


def staged_word_views(text, notes=None):
    """Preserve word positions where a 68000 caller and reader use different widths."""
    # 2430 pushes five words. 247C reads the second and fourth at 10(a5)
    # and 14(a5). Its K&R definition groups words two and three as a long.
    # A host call with five promoted arguments loses that grouping.
    rewrites = (
        ('ov11_F_2430', 'F_h11_247C(OF_BIRD, G_h01_9FC8, G_h01_9FCA, 40, 32);',
         'F_h11_247C(OF_BIRD, (int32_t)(((uint32_t)(uint16_t)G_h01_9FC8 << 16) | '
         '(uint16_t)G_h01_9FCA), 40);'),
        # Loading takes the original longer than a short sound lasts; here it takes no time. So a
        # sound that still plays gets its time before its samples are freed.
        ('resident_F_4EC6', 'for (i = 0;', 'platform_finish_sound(); for (i = 0;'),
        # The noise generator rotates through the 68000's X flag. Before its first call in a pass
        # the loop's addq has cleared it; the second call finds it as the first one left it.
        ('resident_F_4AF0', 'noise=%s();' % NOISE_BYTE, 'm68k_extend(0); noise=%s();' % NOISE_BYTE),
    )
    return rewrite_staged_views(text, rewrites, notes)


def rewrite_staged_views(text, rewrites, notes=None):
    """Scope reviewed edits to their own source, including multi-function objects."""
    code = code_only(text)
    end = len(text)
    for marker in reversed(list(STAGED_SOURCE.finditer(text))):
        body = code[marker.end():end]
        for source, original, replacement in rewrites:
            if source_key(marker[1]) != source:
                continue
            if body.count(original) != 1:
                raise ValueError('review word view in ' + source)
            start = marker.end() + body.index(original)
            text = text[:start] + replacement + text[start + len(original):]
            if notes is not None:
                notes.append(dict(view=original, rewritten=replacement))
            break
        end = marker.start()
    return text


def translate(text, notes=None):
    text = staged_word_views(statement_macros(text), notes)
    text = byte_order_aliases(translate_types(rename_runtime(text)))
    body, names = explicit_returns(swap_word_bytes(scalar_views(text, notes), notes))
    forward = ''.join('int16_t %s();\n' % name for name in dict.fromkeys(names))
    return HEADER + forward + body + FOOTER


def needs_override(text):
    reasons = []
    if re.search(r'^\s*#asm\b', text, re.M):
        reasons.append('inline #asm')
    # A hardware address the read rule did not turn into amiga_read16 (a write, a byte or long
    # access); a plain assignment to a local that is never dereferenced is harmless.
    code = ''.join(v for k, v in tokens(text) if k != 'comment')
    code = re.sub(r'\bamiga_read16\([^)]*\)', '', code)
    code = re.sub(r'\b[A-Za-z_]\w*\s*=\s*%s\s*;' % HARDWARE_ADDRESS, '', code, flags=re.I)
    if HARDWARE.search(code):
        reasons.append('custom chip / CIA address')
    return reasons


# Hardware registers the game's C code reads (the input poll's JOY1DAT and CIA-A fire bit,
# seed_random's VPOSR): a 16-bit dereference of a custom chip or CIA address - a constant, or a
# local the function assigns one - becomes amiga_read16 (port/m68k.c), so the recovered
# function runs unchanged instead of a hand-written port version of it.
HARDWARE_ADDRESS = r'0x(?:dff|bfe|bfd)[0-9a-f]{3}\b'


def hardware_reads(text):
    """Returns (text, count)."""
    names = set(re.findall(r'\b([A-Za-z_]\w*)\s*=\s*%s\s*;' % HARDWARE_ADDRESS, text, re.I))
    target = '|'.join([HARDWARE_ADDRESS] + [r'\b%s\b' % re.escape(n) for n in sorted(names)])
    read = re.compile(r'\*\s*\(\s*(?:uint16_t|int16_t|unsigned short|short)\s*\*\s*\)\s*(%s)' % target, re.I)
    return read.subn(lambda m: 'amiga_read16(%s)' % m[1], text)


# Every call of the input poll goes through POLL_PASS (port/include/aztec.h): a loop pass that
# polls without waiting for time busy-waits for input (confirm_quit_game, pause_game, ov07's
# fire-release wait, the investment menu and trade screen while idle); on the A500 frames pass
# while it spins, here platform_input_pass lets that pass wait one frame. Declarations and the
# poll's own definition are left alone.
POLL_CALL = re.compile(r'(?<![\w.])F_h00_4376\s*\(\s*\)')
TYPE_PREFIX = re.compile(r'^[ \t]*(?:extern[ \t]+)?(?:\w+[ \t]+)+\**[ \t]*$')


def input_polls(text, first=0):
    """Returns (text, count). Every call gets a number of its own, from `first` on."""
    out, at, count = [], 0, 0
    for m in POLL_CALL.finditer(text):
        prefix = text[text.rfind('\n', 0, m.start()) + 1:m.start()]
        after = text[m.end():].lstrip()
        if TYPE_PREFIX.match(prefix) or (not prefix.strip() and not after.startswith(';')):
            continue                                  # a declaration or the definition
        out += [text[at:m.start()], 'POLL_PASS(%d, %s)' % (first + count, m[0])]
        at, count = m.end(), count + 1
    out.append(text[at:])
    return ''.join(out), count


# Busy-waits on state only interrupts change (reviewed list): the audio driver's channel-0
# state word, which the title, the map and the travel scenes spin on until a sound ends, and
# the VBlank tick (wait_for_next_frame_tick). The port's clock advances only when the game
# waits (port/main.c), and every external change lands on a frame boundary there, so each
# pass of such a loop waits for one frame. Only loops that start a line: the tail of a
# do-while (`} while (...);`) is not a busy-wait.
INTERRUPT_STATE = ('G_h01_2A16', 'G_h01_B1EC')
_SPIN_ATOM = r'(?:[^;{}()]|\([^;{}()]*\))*'
SPIN = re.compile(r'(?m)^([ \t]*)while\s*\((%s\b(?:%s)\b%s)\)\s*(;|\{)'
                  % (_SPIN_ATOM, '|'.join(INTERRUPT_STATE), _SPIN_ATOM))


WAITS = re.compile(r'\b(?:Delay|WaitBOVP|F_h00_86A8|F_h00_8C04)\s*\(')   # also their staged names


def spin_waits(text):
    """Make each busy-wait on INTERRUPT_STATE wait one frame per pass; returns (text, count).
    A loop whose body already waits for time (Delay, WaitBOVP) is left alone: an extra frame
    per pass would stretch it (while a sound plays, `poll; Delay(5)` must poll every 5 frames)."""
    out, count, at = [], 0, 0
    for m in SPIN.finditer(text):
        if m[3] == '{':
            depth, end = 1, m.end()
            while depth and end < len(text):
                depth += {'{': 1, '}': -1}.get(text[end], 0)
                end += 1
            if WAITS.search(text, m.end(), end):
                continue
        out.append(text[at:m.start()])
        out.append('%swhile (%s) %s' % (m[1], m[2], 'platform_spin_frame();' if m[3] == ';' else '{ platform_spin_frame();'))
        at = m.end(); count += 1
    out.append(text[at:])
    return ''.join(out), count


# A link-only stub cell of the Amiga build (a DATA or BSS name no typed provider covers yet)
# is part of the DATA hunk: it becomes an alias at its original offset, as every other
# G_h01_XXXX name, so the game and the translated assembly share it (interrupt_data_base).
STUB_CELL = re.compile(r'^[ \t]*(?:[A-Za-z_]\w*[ \t*]+)+(G_h01_([0-9A-F]{4}))[ \t]*(?:\[[^\]]*\])*'
                       r'[ \t]*(?:=[ \t]*\{[^;]*\})?[ \t]*;[ \t]*\n', re.M)


def hunk_cells(text, runtime=None):
    """Remove the stub definitions of G_h01_XXXX cells and of the RUNTIME_CELLS names in
    `runtime` ({name: offset}); returns (text, [(name, offset)])."""
    cells = [(m[1], int(m[2], 16)) for m in STUB_CELL.finditer(text)]
    text = STUB_CELL.sub('', text)
    for name, offset in (runtime or {}).items():
        stub = re.compile(r'^[ \t]*(?:[A-Za-z_]\w*[ \t*]+)+%s[ \t]*(?:\[[^\]]*\])*[ \t]*;[ \t]*\n' % re.escape(name), re.M)
        if stub.search(text):
            text = stub.sub('', text)
    return text, cells


# DATA cells the Aztec runtime and the OS glue know by name (the staged units bind
# G_h01_5374 to GfxBase, G_h01_B3B8 to _argc ...): the DATA hunk owns them, each name an alias
# at its original offset, so the game, the port's OS layer (port/*.c declares them extern) and
# state dumps see one cell. errno stays the host C library's.
RUNTIME_CELLS = ('GfxBase', 'IntuitionBase', 'LayersBase', 'DOSBase', 'IconBase', 'MathBase',
                 '_argc', '_argv', '_arg_len', '_arg_lin', '_devtab', '_savsp', '_stkbase',
                 'Enable_Abort', 'WBenchMsg')


STAGED_SOURCE = re.compile(r'staged from accepted source: (\S+?);')


def source_key(source, root=None):
    """The function of a staged source: the stem of a plain file, the identity of a module's function."""
    import names
    path, selector = names.split_source_ref(source)
    if selector is None:
        return Path(path).stem
    match = re.fullmatch(r'F_h([0-9]{2})_([0-9A-F]{4})', names.identity(selector, root or ROOT))
    if not match:return None
    return ('resident' if match[1] == '00' else 'ov' + match[1]) + '_F_' + match[2]


def unit_key(text, root=None):
    """Keep port adaptations keyed by function identity when its source becomes a module."""
    sources = STAGED_SOURCE.findall(text)
    return source_key(sources[0], root) if len(sources) == 1 else None


def unit_override(text, override_dir, root=None):
    key = unit_key(text, root)
    if not override_dir or not key:
        return None
    candidate = override_dir / (key + '.c')
    return candidate if candidate.is_file() else None


def generate(source, output, override_dir=None, cpp=None):
    """Translate every C unit of the Amiga build's compile plan; list its assembly units
    (each needs a port version: a CODE-data table, a reconstructed-assembly module or a
    link-materialization file)."""
    output.mkdir(parents=True, exist_ok=True)
    for stale in output.glob('*.c'):
        stale.unlink()
    plan = json.loads((source / 'compile-plan.json').read_text())
    guest = source / 'guest_source'
    game_units = [guest / e['source'] for e in plan
                  if e['kind'] == 'c' and not Path(e['object']).name.startswith('obj_data_')]
    widths = access_widths(p.read_text(encoding='latin-1') for p in game_units)
    moved = interior_aliases(widths)
    # The data hunk first: its provider types drive the byte-order alias rewrite.
    data_hunk, cells = generate_data_hunk(plan, guest, moved=moved)
    # The reconstructed assembly and its tables (tools/asm_port.py): asm_code.c, asm_tables.c,
    # asm_symbols.s; the labels of table parts that live in the DATA hunk alias into it here.
    import sys
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import asm_port
    import aztec_int
    import names
    asm_report = asm_port.generate(source, output, data_hunk)
    cells.update(asm_report.pop('data_aliases'))
    tables = dict(asm_report.pop('table_labels'))
    unrecovered = unrecovered_data(asm_port.data_gaps(data_hunk),
                                   [(int(part['at'], 16), part['size']) for part in asm_report['data_parts']])
    if source == ROOT / 'build/game':
        import unrecovered_data as named
        wrong = named.disagreement(unrecovered, named.listed())
        if wrong:
            raise ValueError(wrong)
    data_hunk += 'const uint16_t unrecovered_data[][2] = {%s {0, 0}};\n' % ' '.join('{0x%X, 0x%X},' % tuple(s) for s in unrecovered)
    report = dict(units=0, overridden=[], needs_override={}, assembly=[],
                  byte_order=dict(interior_names={n: '0x%X' % o for n, o in sorted(moved.items())},
                                  mixed_widths={n: sorted(w) for n, w in sorted(widths.items())
                                                if len(w) > 1 and 0 not in w},
                                  views={}),
                  asm=asm_report, unrecovered_data=['%04X-%04X' % tuple(s) for s in unrecovered])
    stub_cells, runtime = [], {}
    for entry in plan:
        name = Path(entry['object']).stem + '.c'
        if entry['kind'] != 'c':
            report['assembly'].append(entry['source']); continue
        if name.startswith('obj_data_'):
            report['data_providers'] = report.get('data_providers', 0) + 1; continue   # in data_hunk.c
        text = (guest / entry['source']).read_text(encoding='latin-1')
        for cell, bound in re.findall(r'^#define (G_h01_[0-9A-F]{4}) (\w+)$', text, re.M):
            if bound in RUNTIME_CELLS:
                runtime.setdefault(bound, int(cell[6:], 16))
        override = unit_override(text, override_dir)
        if override:
            target_text = override.read_text(encoding='utf-8'); report['overridden'].append(override.name)
        else:
            notes = []
            target_text = translate(text, notes)
            if notes:
                report['byte_order']['views'][name] = notes
        if name.startswith(('link_stub_data_', 'link_stub_bss_')):
            target_text, found = hunk_cells(target_text, runtime)
            stub_cells += found
        target_text, reads = hardware_reads(target_text)
        if reads:
            report.setdefault('hardware_reads', {})[name] = reads
        target_text, polls = input_polls(target_text, report.get('input_polls', 0))
        if polls:
            report['input_polls'] = report.get('input_polls', 0) + polls
        if not override:
            reasons = needs_override(target_text)
            if reasons:
                report['needs_override'][name] = reasons
        key = unit_key(text)
        target_text, spins = spin_waits(target_text)
        if spins:
            report.setdefault('spin_waits', {})[name] = spins
        if not override and key in FRAME_READS:
            target_text, count = re.subn(*FRAME_READS[key], target_text)
            if count != 1:
                raise ValueError('reviewed frame read not found in ' + key)
            report.setdefault('frame_reads', []).append(key)
        if not override and key in WORD_BYTE_INDEXES:
            target_text, count = word_byte_indexes(target_text, *WORD_BYTE_INDEXES[key])
            report['byte_order'].setdefault('word_byte_indexes', {})[key] = count
        if cpp and not override and not name.startswith('link_stub_'):
            target_text, casts = aztec_int.sixteen_bit(target_text, cpp)
            report['sixteen_bit_casts'] = report.get('sixteen_bit_casts', 0) + casts
        (output / name).write_text(target_text, encoding='latin-1', newline='\n')
        report['units'] += 1
    stub_cells += sorted(runtime.items(), key=lambda kv: kv[1])
    report['stub_cells'] = ['%s@0x%X' % c for c in stub_cells]
    cells.update(stub_cells)
    cells.update((name, cells[target]) for name, target in materialization_aliases(guest))
    behind = DATA_BYTES
    for name, size in HOST_CELLS.items():
        cells[name], behind = behind, behind + size + size % 2
    (output / 'data_hunk.c').write_text(data_hunk, encoding='latin-1', newline='\n')
    report['owned_declarations'] = 0
    for path in sorted(output.glob('*.c')):
        text, count = own_cells(path.read_text(encoding='latin-1'), cells, tables)
        path.write_text(text, encoding='latin-1', newline='\n')
        report['owned_declarations'] += count
    (output / 'cells.h').write_text('\n'.join(
        ['/* generated by tools/port_gen.py: where the cells of the DATA hunk lie. */',
         '#define DATA_BYTES %d' % DATA_BYTES, '#define HOST_BYTES %d' % (behind - DATA_BYTES),
         '#define TABLE_BYTES %d' % asm_report['code_data_bytes']]
        + ['#define CELL_%s %d' % (names._maps()[0].get(n, n), o) for n, o in sorted(cells.items(), key=lambda c: (c[1], c[0]))]) + '\n',
        encoding='latin-1', newline='\n')
    report['readable_names'] = readable_names(output)
    (output / 'port-gen-report.json').write_text(json.dumps(report, indent=1) + '\n', encoding='utf-8')
    return report


def readable_names(output):
    """The port reads like src/: every generated file spells the game's functions and globals
    with their recovery/names.json names (tools/names.py). Word level, string literals
    included - the `.set` aliases of data_hunk.c and asm_tables.c live in asm strings, and no
    game text contains a mechanical name. Runs last: the generation above needs mechanical
    names. Returns the number of files changed."""
    import sys
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import names
    forward = names._maps()[0]
    changed = 0
    for path in sorted(output.glob('*.c')) + sorted(output.glob('*.s')):
        text = path.read_text(encoding='latin-1')
        new = names.WORDS.sub(lambda m: forward.get(m[0], m[0]), text)
        if new != text:
            path.write_text(new, encoding='latin-1', newline='\n')
            changed += 1
    return changed


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--source', type=Path, default=ROOT / 'build/game',
                    help='game_build.py output (compile-plan.json, guest_source/)')
    ap.add_argument('--output', type=Path, default=ROOT / 'build/port-gen')
    ap.add_argument('--override-dir', type=Path, default=ROOT / 'port/override')
    ap.add_argument('--cpp', type=Path, help='gcc for the preprocessor: write 16-bit int arithmetic out as casts (tools/aztec_int.py)')
    args = ap.parse_args(argv)
    report = generate(args.source.resolve(), args.output, args.override_dir, args.cpp)
    print('C units:', report['units'], 'overridden:', len(report['overridden']),
          'needing an override:', len(report['needs_override']), 'assembly units:', len(report['assembly']))
    for name, reasons in sorted(report['needs_override'].items()):
        print('  ', name, ', '.join(reasons))


if __name__ == '__main__':
    main()
