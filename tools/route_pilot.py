"""Play the SDL3 port from a program: the way to find long routes for the original.

The port runs a game hour in seconds, WinUAE does not. A pilot sees the game's own state (the
DATA hunk by readable name, heap records through pointers) and which code asks for input, and
answers with joystick, fire and keys (port/main.c --control). The run is recorded as an ordinary
poll log. That log then drives the ORIGINAL (tools/game_boot.py --replay), and what the original
does with it is the reference: a pilot only chooses inputs, it proves nothing by itself.

    with Port(exe, run_dir) as port:
        port.until('ui_choose_difficulty')      # run until that function polls
        port.tap(fire=1)
"""
import json
import re
import subprocess
from bisect import bisect_right
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SIZES = {'char': (1, True), 'unsigned char': (1, False), 'short': (2, True), 'unsigned short': (2, False),
         'int': (2, True), 'unsigned int': (2, False), 'long': (4, True), 'unsigned long': (4, False)}


class RouteEnd(Exception):
    """The game ended or stopped polling."""


def joy_word(direction):
    """JOY1DAT for a mapped direction: 1 up, clockwise to 8 up-left, 0 none
    (joystick_action_translation_table's values, as the game's scenes test them)."""
    up, right, down, left = (direction in s for s in ((8, 1, 2), (2, 3, 4), (4, 5, 6), (6, 7, 8)))
    return ((2 if right else 0) | (0x200 if left else 0) | (1 if down != right else 0) |
            (0x100 if up != left else 0))


class Port:
    def __init__(self, executable, run_dir, replay=None, dump_every=0, data=ROOT / 'assets', nm='nm'):
        self.exe, self.dir = Path(executable).resolve(), Path(run_dir).resolve()
        self.dir.mkdir(parents=True, exist_ok=True)
        symbols = []
        for line in subprocess.run([nm, str(self.exe)], capture_output=True, text=True, check=True).stdout.splitlines():
            parts = line.split()
            if len(parts) == 3 and parts[1] in 'Tt' and parts[2].startswith('_'):
                symbols.append((int(parts[0], 16), parts[2][1:]))
        self.symbols = sorted(symbols)
        self.starts = [address for address, _ in self.symbols]
        names = json.loads((ROOT / 'recovery' / 'names.json').read_text(encoding='utf-8'))['globals']
        model = json.loads((ROOT / 'recovery' / 'data_model.json').read_text(encoding='utf-8'))
        self.structs, self.globals = model['structs'], {}
        for key in sorted(set(model['globals']) | set(names)):
            found = re.fullmatch(r'G_h01_([0-9A-F]{4})', key)
            if found:
                row = (int(found[1], 16), model['globals'].get(key, {}).get('type', 'UNKNOWN'))
                self.globals[key] = row
                if key in names:
                    self.globals[names[key]['name']] = row
        command = [str(self.exe), '--data', str(data), '--strict', '--control', '--record', str(self.dir / 'port-replay.log')]
        if replay:
            command += ['--replay', str(replay)]
        if dump_every:
            command += ['--dump', '%s:%d:%d' % (self.dir, dump_every, dump_every)]
        self.process = subprocess.Popen(command, cwd=self.dir, stdin=subprocess.PIPE, stdout=subprocess.PIPE)
        self.poll, self.tick, self.callers, self._data = 0, 0, [], None
        self.direction, self.fire = 0, 0
        self._turn()

    def __enter__(self):
        return self

    def __exit__(self, *error):
        self.close()

    def close(self):
        if self.process.poll() is None:
            try:
                self._send('quit')
                self.process.wait(timeout=20)
            except (OSError, subprocess.TimeoutExpired):
                self.process.kill()
        return self.process.returncode

    def _send(self, line):
        self.process.stdin.write((line + '\n').encode()); self.process.stdin.flush()

    def _turn(self):
        line = self.process.stdout.readline().decode()
        found = re.match(r'poll (\d+) tick (\d+)(.*)', line)
        if not found:
            raise RouteEnd('%r after poll frame %d' % (line, self.poll))
        self.poll, self.tick, self._data = int(found[1]), int(found[2]), None
        self.callers = [self.symbols[bisect_right(self.starts, int(a, 16)) - 1][1] for a in found[3].split()]

    # ---- what the game holds
    @property
    def data(self):
        if self._data is None:
            self._send('data')
            self._data = self.process.stdout.read(int(self.process.stdout.readline().split()[1]))
        return self._data

    def peek(self, address, size):
        self._send('peek %x %d' % (address, size))
        return self.process.stdout.read(size)

    def value(self, name, index=0, kind=None):
        """A scalar global (or element `index` of a scalar array) by readable or mechanical name."""
        offset, declared = self.globals[name]
        declared = kind or re.sub(r'\s*\[\d+\]', '', declared)
        size, signed = (4, False) if '*' in declared else SIZES[declared]
        return int.from_bytes(self.data[offset + index * size:offset + (index + 1) * size], 'little', signed=signed)

    def at(self, name, offset, kind='int'):
        """A scalar at a byte offset from the start of a global."""
        found = re.fullmatch(r'G_h01_([0-9A-F]{4})', name)      # any address, also inside a global
        base = (int(found[1], 16) if found else self.globals[name][0]) + offset
        size, signed = SIZES[kind]
        return int.from_bytes(self.data[base:base + size], 'little', signed=signed)

    def word(self, address, kind='int'):
        size, signed = SIZES[kind]
        return int.from_bytes(self.peek(address, size), 'little', signed=signed)

    # ---- what the player does
    def step(self, direction=0, fire=0, keys=()):
        """Hold this input for one poll frame and run to the next."""
        if direction != self.direction:
            self._send('joy %04x' % joy_word(direction))
        if fire != self.fire:
            self._send('fire %d' % fire)
        for key in keys:
            self._send('key %02x' % key)
        self.direction, self.fire = direction, fire
        self._send('go')
        self._turn()

    def hold(self, direction=0, fire=0, polls=1):
        for _ in range(polls):
            self.step(direction, fire)

    def tap(self, direction=0, fire=0):
        """Press for one poll frame, then release for one."""
        self.step(direction, fire); self.step()

    def key(self, code):
        """Press and release a key (Amiga raw code) in two poll frames."""
        self.step(keys=(code,)); self.step(keys=(code | 0x80,))

    def polling(self, *functions):
        return any(name in functions for name in self.callers)

    def until(self, *functions, limit=20000, fire=False):
        """Run without input until one of these functions asks for input. fire=True taps fire on
        the way, every eighth poll frame (messages, scenes that wait for a press)."""
        first = self.poll
        while not self.polling(*functions):
            if self.poll - first > limit:
                raise RouteEnd('%s not reached; polling: %s' % (functions, self.callers))
            self.step(fire=1 if fire and (self.poll - first) % 8 == 4 else 0)
        if self.fire:
            self.step()
        return self.callers[0]

    def shot(self, path):
        self._send('shot %s' % Path(path).resolve())
