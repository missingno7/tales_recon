"""The port's 16-bit int and FFP float. Each conversion rule is what the pinned Aztec C 3.6a
compiles (probed 2026-12-31 with tools/vamos_backend.py, option -a); the comment gives its code."""
import ctypes
import importlib.util
import json
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import aztec_int
import difftest

GCC = difftest.gcc_path()
HEADER = '#include "aztec.h"\n#pragma pack(push, 2)\n'


@pytest.fixture(scope='module')
def host(tmp_path_factory):
    """Compile a translated unit and return its functions."""
    folder = tmp_path_factory.mktemp('aztec-int')

    def build(code, name):
        text, _ = aztec_int.sixteen_bit(HEADER + code + '\n#pragma pack(pop)\n', GCC)
        (folder / (name + '.c')).write_text(text)
        done = subprocess.run([str(GCC), '-shared', '-O0', '-w', '-fwrapv', '-fno-strict-aliasing', '-I', str(ROOT / 'port/include'),
                               '-o', str(folder / (name + '.dll')), str(folder / (name + '.c')), str(ROOT / 'port/ffp.c')],
                              capture_output=True, text=True)
        assert done.returncode == 0, done.stderr
        return ctypes.CDLL(str(folder / (name + '.dll')))
    return build


RULES = [
    # expression, i, u, uc, c -> the 16-bit result
    ('u - 10 > c', 0, 1, 0, 0, 1),             # sub.w #10; cmp.w; bls: 65527 > 0
    ('uc - 5 < 0', 0, 0, 1, 0, 0),             # unsigned char is unsigned: bcc
    ('uc < i', -1, 0, 3, 0, 1),                # cmp.w; bcc: 3 < 65535
    ('i / u', -4, 2, 0, 0, 32766),             # divu.w: 65532 / 2
    ('i == 0xffff', -1, 0, 0, 0, 1),           # cmp.w #-1
    ('i < 40000', -1, 0, 0, 0, 1),             # a decimal above 32767 is long: ext.l; cmp.l
    ('(i >> u) < 0', -2, 1, 0, 0, 0),          # lsr.w: unsigned wins for >> too
    ('(i < 3 ? u : i) < -1', 5, 0, 0, 0, 1),   # one type for both arms: bcc
    ('i * 300 / 100', 300, 0, 0, 0, 244),      # muls keeps 16 bits: 90000 - 65536 = 24464
    ('i + 1 < 0', 32767, 0, 0, 0, 1),          # add.w wraps
    ('-uc < 0', 0, 0, 1, 0, 0),                # neg.w; bcc
    ('sizeof(int32_t) - i < 0', 5, 0, 0, 0, 0),  # sizeof is unsigned
    ('(c + uc) / 3', 0, 0, 1, -3, 21844),      # divu.w: 65534 / 3
]


@pytest.mark.parametrize('expression,i,u,uc,c,expected', RULES)
def test_int_expressions_keep_the_68000s_width_and_sign(host, expression, i, u, uc, c, expected):
    code = 'int16_t f(i, u, uc, c)\nint16_t i; uint16_t u; unsigned char uc; char c;\n{ return %s; }' % expression
    unit = host(code, 'r%d' % RULES.index((expression, i, u, uc, c, expected)))
    unit.f.restype = ctypes.c_int16
    assert unit.f(i, u, uc, c) == expected


def test_compound_division_uses_the_left_operands_type(host):
    unit = host('int16_t f(i, u)\nint16_t i; uint16_t u;\n{ i /= u; return i; }', 'compound')   # ext.l; divs.w
    unit.f.restype = ctypes.c_int16
    assert unit.f(-8, 0xFFFE) == 4


def test_a_call_without_a_declaration_yields_sixteen_bits():
    out, _ = aztec_int.sixteen_bit(HEADER + 'int16_t f(a) int16_t a; { if (find(a) < 0) return 1; find(a); return 0; }\n', GCC)
    assert '((int16_t) find(a)) < 0' in out and '\n  find(a);' in out


def test_float_becomes_ffp_bits_and_calls(host):
    unit = host('float speed = 0.0;\nint16_t f(n) int16_t n;\n'
                '{ speed = n; speed += 0.5; speed = speed * -0.6; if (speed < -2) return speed; return 99; }', 'float')
    unit.f.restype = ctypes.c_int16
    assert unit.f(4) == -2 and unit.f(1) == 99
    assert ctypes.c_uint32.in_dll(unit, 'speed').value == 0xE66667C0             # 1.5 * -0.6, rounded up
    assert [hex(aztec_int.ffp_literal(t)) for t in ('0.15', '14', '134.0')] == ['0x99999a3e', '0xe0000044', '0x86000048']


def test_ffp_operations_give_the_library_results(host):
    """Operands and results measured from the reference machine's mathffp.library (tools/ffp_check.py)."""
    unit = host('int16_t nothing() { return 0; }', 'ffp')
    vectors = json.loads((ROOT / 'evidence/trace/ffp-vectors.json').read_text())['vectors']
    assert {v[0] for v in vectors} == {'to_int', 'from_int', 'cmp', 'neg', 'sub', 'add', 'mul', 'div'}
    for name, *arguments, expected in vectors:
        call = getattr(unit, 'ffp_' + name)
        call.restype = ctypes.c_int32 if name == 'cmp' else ctypes.c_uint32
        got = call(*(ctypes.c_uint32(a) for a in arguments))
        assert ((got < 0) - (got > 0) if name == 'cmp' else got) == expected, (name, arguments)


def test_a_local_line_buffer_has_room_on_both_sides(host):
    unit = host('int16_t f(n) int16_t n; { char mark; char buf[5]; int16_t i; mark = 7; for (i = 0; i <= 5; i++) buf[i] = 1; '
                'buf[-1] = 2; return mark + buf[n]; }', 'guard')
    unit.f.restype = ctypes.c_int16
    assert unit.f(4) == 8 and unit.f(-1) == 9
