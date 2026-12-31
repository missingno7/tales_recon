"""The 8 by 8 glyphs the original drew its text with, from one of its own runs, for ducktales --font.

    python tools/topaz_font.py RUN build/trace/topaz.bin

RUN is a tools/game_boot.py --original run: topaz_font_handle in its state leads to the TextFont in
its memory dump, and that to the glyphs in the machine's private ROM copy. The result belongs to
Commodore's ROM: it stays under build/ and serves only to compare pictures. The port itself draws
SDL's own font.
"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FONT_HANDLE = 0x46F8


def main(run, output):
    folder = ROOT / 'build' / 'trace' / run
    state = (folder / 'state.bin').read_bytes()[-46044:]
    chip, slow, rom = ((folder / name).read_bytes() for name in ('chip.bin', 'slow.bin', 'kick13.rom'))

    def read(at, size):
        for base, data in ((0, chip), (0xC00000, slow), (0xFC0000, rom)):
            if base <= at and at + size <= base + len(data):
                return data[at - base:at - base + size]
        raise ValueError('address outside the dumps: %X' % at)

    def number(at, size):
        return int.from_bytes(read(at, size), 'big')
    font = int.from_bytes(state[FONT_HANDLE:FONT_HANDLE + 4], 'big')
    height, width, low, high = number(font + 20, 2), number(font + 24, 2), number(font + 32, 1), number(font + 33, 1)
    data, modulo, locations = number(font + 34, 4), number(font + 38, 2), number(font + 40, 4)
    if (height, width) != (8, 8):
        raise ValueError('not an 8 by 8 font: %d by %d' % (width, height))
    glyphs = bytearray(256 * 8)
    for code in range(low, high + 1):
        start, bits = number(locations + 4 * (code - low), 2), number(locations + 4 * (code - low) + 2, 2)
        for row in range(8):
            line = 0
            for x in range(bits):
                at = start + x
                line = line << 1 | (read(data + row * modulo + (at >> 3), 1)[0] >> (7 - (at & 7)) & 1)
            glyphs[code * 8 + row] = line << (8 - bits) if bits <= 8 else 0
    target = Path(output)
    if not target.resolve().is_relative_to(ROOT / 'build'):
        raise ValueError('glyphs of the ROM stay under build/')
    target.write_bytes(glyphs)
    print('glyphs %d..%d, baseline %d' % (low, high, number(font + 26, 2)))


if __name__ == '__main__':
    main(*sys.argv[1:3])
