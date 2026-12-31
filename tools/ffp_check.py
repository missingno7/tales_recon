"""Run the ROM's mathffp.library code beside port/ffp.c on the same operands.

    python tools/ffp_check.py --rom KICK13.ROM [--count N] [--write tests/fixtures/ffp_vectors.json]

The ROM is the reference machine's (docs/toolchain.json game_trace; every trace run has a private
copy). Its code runs in Unicorn and is never copied anywhere. --write keeps operands and results
only: numbers measured from the original, for tests/test_ffp.py.
"""
import argparse
import ctypes
import json
import random
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ROM_BASE, TABLE = 0xFC0000, 0xFE3EB0
# Offsets of the entries in the library's function table (its own relative jump table at TABLE).
ENTRIES = {'to_int': 0x24, 'from_int': 0x78, 'cmp': 0xB0, 'neg': 0x11A, 'sub': 0x124, 'add': 0x13E, 'mul': 0x234, 'div': 0x2FC}
TWO = ('cmp', 'sub', 'add', 'mul', 'div')


class Rom:
    def __init__(self, path):
        for folder in (r'C:\tools\gp-recon-python',):
            sys.path.append(folder)
        import unicorn
        from unicorn import m68k_const as reg
        self.reg = reg
        self.uc = unicorn.Uc(unicorn.UC_ARCH_M68K, unicorn.UC_MODE_BIG_ENDIAN)
        self.uc.ctl_set_cpu_model(reg.UC_CPU_M68K_M68000)
        self.uc.mem_map(0, 0x10000)
        self.uc.mem_map(ROM_BASE, 0x40000)
        self.uc.mem_write(ROM_BASE, Path(path).read_bytes())
        # SPCmp asks exec for the condition codes: LVO -$210 is GetCC, `move sr,d0; rts` on a 68000.
        self.uc.mem_write(4, struct.pack('>I', 0x4000))
        self.uc.mem_write(0x4000 - 0x210, bytes.fromhex('40c04e75'))

    def call(self, name, a, b=0):
        uc, reg = self.uc, self.reg
        uc.reg_write(reg.UC_M68K_REG_A7, 0x8000 - 4)
        uc.mem_write(0x8000 - 4, struct.pack('>I', 0x9000))
        uc.reg_write(reg.UC_M68K_REG_D0, a); uc.reg_write(reg.UC_M68K_REG_D1, b)
        uc.emu_start(TABLE + ENTRIES[name], 0x9000, count=4000)
        value = uc.reg_read(reg.UC_M68K_REG_D0) & 0xFFFFFFFF
        return struct.unpack('>i', struct.pack('>I', value))[0] if name == 'cmp' else value


def host(gcc, folder):
    library = Path(folder) / 'ffp.dll'
    subprocess.run([gcc, '-shared', '-O1', '-fwrapv', '-I', str(ROOT / 'port/include'), '-I', str(ROOT / 'port'),
                    '-o', str(library), str(ROOT / 'port/ffp.c')], check=True)
    dll = ctypes.CDLL(str(library))
    calls = {}
    for name in ENTRIES:
        call = getattr(dll, 'ffp_' + name)
        call.argtypes = [ctypes.c_uint32] * (2 if name in TWO else 1)
        call.restype = ctypes.c_int32 if name == 'cmp' else ctypes.c_uint32
        calls[name] = call
    return calls


def operands(count, seed=1):
    rng = random.Random(seed)

    def number(low, high):
        if rng.random() < 0.04:
            return 0
        mantissa = 0x800000 | rng.getrandbits(23) if rng.random() < 0.7 else (0x800000 | rng.getrandbits(7) << 16)
        return mantissa << 8 | rng.randrange(low, high) | (0x80 if rng.random() < 0.5 else 0)
    for _ in range(count):
        near = rng.random() < 0.8                            # the game's numbers: 1/256 .. 65536
        a = number(56, 82) if near else number(1, 128)
        b = number(56, 82) if near else number(1, 128)
        if rng.random() < 0.15:
            b = (a & 0xFFFFFF7F ^ rng.getrandbits(9) << 8) | b & 0x80 if a else 0   # close magnitudes
        i = rng.randrange(-40000, 70000) if near else rng.getrandbits(32) - (1 << 31)
        yield a, b, i & 0xFFFFFFFF


def compare(rom, calls, count, seed=1, limit=8):
    wrong, vectors = {}, []
    for a, b, i in operands(count, seed):
        for name in ENTRIES:
            if name == 'div' and not b & 0xFF:
                continue                                      # the library takes the CPU's divide trap
            args = (a, b) if name in TWO else (i,) if name == 'from_int' else (a,)
            expected = rom.call(name, *args)
            if len(vectors) < 1200:
                vectors.append([name, *args, expected])
            got = calls[name](*args)
            if name == 'cmp':
                same = (got < 0) - (got > 0) == expected      # the library orders D1 against D0
            else:
                same = got == expected
            if not same:
                wrong.setdefault(name, []).append((['%08x' % x for x in args], '%x' % (expected & 0xFFFFFFFF), '%x' % (got & 0xFFFFFFFF)))
    for name, rows in wrong.items():
        print(name, len(rows), 'differ:', rows[:limit])
    print('%d operand sets, %d operations each: %s' % (count, len(ENTRIES), 'every result identical' if not wrong else 'DIFFERENT'))
    return wrong, vectors


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--rom', required=True)
    ap.add_argument('--count', type=int, default=50000)
    ap.add_argument('--gcc', default='C:/msys64/mingw64/bin/gcc.exe', help='a gcc for the Python that runs this (64-bit)')
    ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--write')
    args = ap.parse_args(argv)
    with tempfile.TemporaryDirectory(prefix='ffp-', ignore_cleanup_errors=True) as folder:
        wrong, vectors = compare(Rom(args.rom), host(args.gcc, folder), args.count, args.seed)
    if args.write and not wrong:
        Path(args.write).write_text(json.dumps(dict(source='mathffp.library 34.1 of the reference Kickstart 1.3, run in Unicorn '
                                                           '(tools/ffp_check.py)', vectors=vectors)) + '\n', encoding='utf-8')
    return 1 if wrong else 0


if __name__ == '__main__':
    sys.exit(main())
