"""The port's writes to Paula against the original's, in every frame of every route.

    python tools/paula_check.py [--exe build/port/ducktales.exe] [--find] [ROUTE ...]

build/trace/paula-ROUTE/paula.log holds what the sound driver of the original wrote to DMACON, ADKCON
and the AUDx registers (tools/game_boot.py --paula). The port replays the route at the original's
pace: every poll and every sound command comes at the original's frame, so loading and the 68000's
computing take the original's time. Then every frame has to hold the same writes, in the same order,
and the whole state the same values, the driver's included (tools/game_compare.py --paced).

Some things in the original depend on where the beam stood, to a few raster lines, or on what the
interrupted program was doing. No rule decides them, so they are recorded inputs like the random seeds:
evidence/trace/ROUTE.hardware, one line each.

    late TICK CLOCKS     the VBlank server of that frame came later than usual: the 68000 was held up by a
                         blit, and an audio interrupt that waited too went first
    lost TICK CHANNEL    the driver starts a channel and then clears its old interrupt request. When
                         Paula had fetched the first word in between, the new request is gone too, and the
                         sample plays once more than its count
    kept TICK CHANNEL    the driver switches a channel off for one frame to start it again. When its last
                         interrupt was answered before the last word had ended, Paula had not come to
                         rest: the old sample goes on where it was and the new one does not begin
    start TICK CLOCKS    the channels switched on in that frame played their first word so many clocks after the
                         server. The port always takes 1200; measured are 600 to 2400
    sound NUMBER         play_sound was still running when the VBlank server came: the command (counted
                         from 0) is taken a frame later
    half NUMBER STEP     the same, but the channel already had its new score (0), or also its cleared volume
                         steps (1)
    count POLL CHANNEL BLOCKS   not an event: from that dump on the channel's block counter is so many blocks
                         apart, and no start within the measured range explains it. The routes with a dump at
                         every hundredth poll leave the place open. Nothing reads these counters but the driver,
                         and its writes agree. A counter that differs anywhere else is an error
    rest TICK VALUE      the driver starts a noise with what is left in the upper half of d1 as the fraction of
                         its period, so a slide steps one unit earlier or later

--find works them out and writes the file: for every place where the runs part it replays each event that
could be the cause and keeps the one that makes the place agree. A difference none of them removes is an
error, with and without it.
"""
import argparse
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import route_check

TRACE, ROUTES, FONT = ROOT / 'build' / 'trace', ROOT / 'evidence' / 'trace', ROOT / 'build' / 'trace' / 'topaz.bin'
FRAME_CLOCKS = 71051


def frames(path):
    """[(writes, sounds)] of every frame, index = game_frame_tick: writes (source, register, value) in order,
    a sample's address as one value, and how many sound commands had been given before the frame's end."""
    out, high, sounds = [([], 0)], {}, 0
    for line in Path(path).read_text().split('\n'):
        parts = line.split()
        if not parts or parts[0] == 'poll':
            continue
        if parts[0] == 'sound':
            sounds += 1
            out[-1] = (out[-1][0], sounds); continue
        if parts[0] == 'tick':
            tick = int(parts[1])
            if tick == len(out) & 0xFFFF:
                out.append(([], sounds))
            elif tick or len(out) > 1:
                raise ValueError('%s: tick %d after %d' % (path, tick, len(out) - 1))
            continue                                     # tick 0: the startup clears the cell
        register, value, source = int(parts[0], 16), int(parts[1], 16), 'block' if len(parts) > 2 else 'update'
        if register == 0x96 and not value & 15:
            continue                                     # the blitter's priority, not a sound
        if register >= 0xA0 and register & 15 == 0:
            high[register] = value; continue
        if register >= 0xA0 and register & 15 == 2:
            register -= 2; value |= high.pop(register) << 16
        out[-1][0].append((source, register, value))
    return out


def channel(register, value):
    return (register - 0xA0) >> 4 if register >= 0xA0 else {1: 0, 2: 1, 4: 2, 8: 3}.get(value & 15)


def is_address(register):
    return register >= 0xA0 and register & 15 == 0


class Addresses:
    """The two machines load a sample to different places. One address of the original has to be one
    address of the port as long as its scene lasts: the pairs may only change when both change."""
    def __init__(self):
        self.pairs = {}

    def same(self, a, b):
        return self.pairs.setdefault(a, b) == b


def split(rows):
    """The two sources of a frame's writes; Paula's interrupts by channel, for they have no common order."""
    blocks = [r[1:] for r in rows if r[0] == 'block']
    return [r[1:] for r in rows if r[0] == 'update'], [[r for r in blocks if channel(*r) == c] for c in range(4)]


def equal(a, b, addresses):
    return len(a) == len(b) and all(x[0] == y[0] and (addresses.same(x[1], y[1]) if is_address(x[0]) else x[1] == y[1])
                                    for x, y in zip(a, b))


def differences(original, port):
    """[(tick, 'update' or channel, original writes, port writes)] of the frames both have complete."""
    out, addresses = [], Addresses()
    for tick in range(min(len(original), len(port)) - 1):
        (a, blocks_a), (b, blocks_b) = split(original[tick][0]), split(port[tick][0])
        if not equal(a, b, addresses):
            out.append((tick, 'update', a, b))
        for c in range(4):
            if not equal(blocks_a[c], blocks_b[c], addresses):
                out.append((tick, c, blocks_a[c], blocks_b[c]))
    return out


def started(run, tick, c):
    """The frame in which channel c was switched on last, at or before `tick`."""
    while tick and not any(r == 0x96 and v & 0x8000 and v >> c & 1 for _, r, v in run[tick][0]):
        tick -= 1
    return tick


LATE = (1500, 3000, 6000, 12000)                         # clocks a VBlank server is held up; measured up to 13800
STARTS = (600, 900, 1500, 1800, 2100, 2400)              # and the range of the starts (docs/sdl3-port.md, Paula)
RESTS = (0x8000, 0x4000, 0xC000, 0x2000, 0x6000, 0xA000, 0xE000, 0xFFFF)
KINDS = ('late', 'lost', 'kept', 'start', 'sound', 'half', 'rest')
APART = 150                                              # frames between two places that have their own cause


def causes(row, original, port):
    """The chance events that could make the runs part at this difference, likely ones first."""
    tick, where, a, b = row
    if where != 'update':
        start = started(port, tick, where)
        later = tick + 1 < len(original) and split(original[tick + 1][0])[1][where]
        lost, slow = [('lost', start, where), ('kept', start, where)], [('start', start, c) for c in STARTS] + [('late', start, c) for c in LATE]
        if b and not a:
            return slow + lost if later else lost + slow
        return [('late', tick + 1, c) for c in LATE] + slow + lost
    out = []
    for c in range(4):                                   # a period one unit off: the noise's old fraction
        x, y = ([v for r, v in rows if r == 0xA6 + 16 * c] for rows in (a, b))
        if x != y and len(x) == len(y) and all(abs(p - q) <= 1 for p, q in zip(x, y)):
            start = tick
            while start and not any(r == 0x96 and v == 1 << c for r, v in split(port[start][0])[0]):
                start -= 1
            out += [('rest', start, rest) for rest in RESTS]
    commands, at = [], tick - 1                          # the last ones before the difference
    while at > max(tick - 400, 0) and len(commands) < 3:
        if port[at][1] > port[at - 1][1]:
            commands += range(port[at][1] - 1, port[at - 1][1] - 1, -1)
        at -= 1
    return out + [cause for n in commands[:3] for cause in (('sound', n, 0), ('half', n, 0), ('half', n, 1))]


def places(rows):
    """The differences of each place, in order: [(tick, where, ...), ...]."""
    out, last = [], -APART
    for row in rows:
        if row[0] - last >= APART:
            out.append([])
        out[-1].append(row)
        last = row[0]
    return out


LINE_CLOCKS, SERVER = 227, 7 * 227 + 190                 # the VBlank server starts in line 7


def write_pace(name, out):
    """The original's log with the beam at every poll, in clocks since the VBlank server."""
    beams = {}
    for line in (TRACE / ('paula-' + name) / 'frame-log.jsonl').read_text().splitlines():
        row = json.loads(line)
        if 'poll' in row:
            beams[row['poll']] = (row['beam'][0] * LINE_CLOCKS + row['beam'][1] - SERVER) % FRAME_CLOCKS
    with open(out, 'w', encoding='utf-8', newline='\n') as pace:
        for line in (TRACE / ('paula-' + name) / 'paula.log').read_text().splitlines():
            word = line.split()
            if word[0] in ('poll', 'sound', 'tick'):
                pace.write(line + (' %d' % beams[int(word[1])] if word[0] == 'poll' else '') + '\n')


def play(executable, name, chances):
    out = TRACE / ('paced-' + name)
    shutil.rmtree(out, ignore_errors=True); out.mkdir(parents=True)
    write_pace(name, out / 'pace')
    (out / 'hardware').write_text(''.join('%s\n' % ' '.join(str(v) for v in row) for row in chances))
    route = ROUTES / (name + '.poll')
    every, pictures = route_check.checkpoints(reference(name))
    command = [str(executable), '--data', str(ROOT / 'assets'), '--headless', '--replay', str(route), '--strict',
               '--pace', str(out / 'pace'), '--paula', str(out / 'paula.log'),
               '--hardware', str(out / 'hardware'), '--dump', '%s:%d:%d' % (out, every, every)]
    if pictures and FONT.is_file():
        command += ['--pictures', str(pictures), '--font', str(FONT)]
    return out, subprocess.run(command, cwd=out, capture_output=True).returncode


def reference(name):
    """The run with the state dumps. Its frames are those of the Paula run: both logs say so (same_run)."""
    return re.search(r'(?m)^# original run: (\S+)', (ROUTES / (name + '.poll')).read_text())[1]


def same_run(name):
    """The run with the Paula log is the recorded one: the same polls in the same frames."""
    def polls(run):
        rows = [json.loads(line) for line in (TRACE / run / 'frame-log.jsonl').read_text().splitlines()]
        return [(row['poll'], row['frame']) for row in rows if 'poll' in row]
    return polls('paula-' + name) == polls(reference(name))


def replay(executable, name, original, chances):
    out, code = play(executable, name, chances)
    port = frames(out / 'paula.log')
    return port, differences(original, port), code


def find_chances(executable, name, original):
    """The chance events of the original run. All places are tried at once: they do not touch each other."""
    chances = []
    while True:
        port, wrong, _ = replay(executable, name, original, chances)
        here = places(wrong)
        print('    %d differences at %d places with %d chance events' % (len(wrong), len(here), len(chances)), flush=True)
        if not here:
            return chances
        near = lambda rows, place: sum(place[0][0] - 2 <= row[0] < place[-1][0] + APART for row in rows)
        # Mostly the first difference shows the cause. A place may have two, and then the next ones count.
        options = [list(dict.fromkeys(cause for row in place[:4] for cause in causes(row, original, port))) for place in here]
        best = [(near(wrong, place), None) for place in here]
        for turn in range(max(map(len, options))):
            trial = [option[turn] if turn < len(option) and best[i][0] else best[i][1] for i, option in enumerate(options)]
            if not any(turn < len(option) and best[i][0] for i, option in enumerate(options)):
                break
            _, rows, _ = replay(executable, name, original, chances + [t for t in trial if t])
            for i, place in enumerate(here):
                left = near(rows, place)
                if left < best[i][0] and trial[i]:
                    best[i] = left, trial[i]
        found = [cause for _, cause in best if cause and cause not in chances]
        if not found:
            return chances
        chances = sorted(set(chances + found))


COUNTDOWNS = 0x2B4E, 0x2B56, 0x2B5E, 0x2B66               # audio_channel_N_block_countdown: one less for every block


def wrong_countdowns(name):
    """Where a dump of the port has counted a block more or less than at the dump before, as {(frame the
    sample was switched on, channel)} and as [(poll, channel, blocks)]. The counters run on, so a miscounted
    block stays in all the dumps behind it."""
    def dumps(run, order):
        rows = [json.loads(line) for line in (TRACE / run / 'state-index.jsonl').read_text().splitlines()]
        data = (TRACE / run / 'state.bin').read_bytes()
        return {row['poll']: [int.from_bytes(data[row['offset'] + cell:row['offset'] + cell + 2], order) for cell in COUNTDOWNS]
                for row in rows if 'poll' in row}
    ours, theirs, wrong, counts = dumps('paced-' + name, 'little'), dumps(reference(name), 'big'), set(), []
    switched, tick, apart = {}, 0, [0] * 4
    for line in (TRACE / ('paced-' + name) / 'paula.log').read_text().splitlines():
        word = line.split()
        if word[0] == 'tick':
            tick += (int(word[1]) - tick) & 0xFFFF
        elif word[0] == '096' and int(word[1], 16) & 0x8000:
            switched.update((c, tick) for c in range(4) if int(word[1], 16) >> c & 1)
        elif word[0] == 'poll' and int(word[1]) in ours and int(word[1]) in theirs:
            now = [a - b for a, b in zip(ours[int(word[1])], theirs[int(word[1])])]
            wrong |= {(switched[c], c) for c in range(4) if now[c] not in (0, apart[c]) and c in switched}
            counts += [(int(word[1]), c, now[c]) for c in range(4) if now[c] != apart[c]]
            apart = now
    return wrong, counts


def find_starts(executable, name, original, chances):
    """A block that ended within the spread of the starts before or after a dump: the start that agrees."""
    replay(executable, name, original, chances)
    wrong, found = wrong_countdowns(name)[0], {}
    for clocks in STARTS:
        left = sorted({tick for tick, _ in wrong} - set(found))
        if not left:
            break
        trial = chances + [('start', t, c) for t, c in found.items()] + [('start', t, clocks) for t in left]
        _, rows, _ = replay(executable, name, original, trial)
        still = {tick for tick, _ in wrong_countdowns(name)[0]} | {t for t in left if any(t <= row[0] < t + APART for row in rows)}
        found.update((tick, clocks) for tick in left if tick not in still)
    print('    %d block counters off at a dump, %d of them by the start of the sample' % (len(wrong), len(found)), flush=True)
    return sorted(chances + [('start', t, c) for t, c in found.items()])


def check(executable, name, find=False):
    original = frames(TRACE / ('paula-' + name) / 'paula.log')
    listed = ROUTES / (name + '.hardware')
    lines = [line.split() for line in (listed.read_text().splitlines() if listed.is_file() else []) if line and line[0] != '#']
    counts = [tuple(map(int, line[1:])) for line in lines if line[0] == 'count']
    chances = [(p[0], int(p[1]), int(p[2]) if len(p) > 2 else 0) for p in lines if p[0] != 'count']
    if find:
        chances = find_chances(executable, name, original)
        chances = find_starts(executable, name, original, chances)
    port, wrong, code = replay(executable, name, original, chances)
    writes = sum(len(rows) for rows, _ in original[:len(port) - 1])
    kinds = ', '.join('%d %s' % (sum(c[0] == k for c in chances), k) for k in KINDS if any(c[0] == k for c in chances))
    print('%-16s %6d frames, %6d writes: %s%s' % (
        name, min(len(original), len(port)) - 1, writes, 'every one the same' if not wrong else '%d frames DIFFER' % len(wrong),
        '; chance events: ' + kinds if kinds else ''), flush=True)
    show = lambda rows: ' '.join('%03X=%X' % r for r in rows) or '-'
    for tick, where, a, b in wrong[:6]:
        print('    frame %d, %s: original %s | port %s' % (tick, where, show(a), show(b)))
    found = wrong_countdowns(name)[1]
    if find and not wrong:
        text = '# Chance events of the original run (tools/paula_check.py). See there for the kinds.\n'
        listed.write_text(text + ''.join('%s %d%s\n' % (k, t, '' if k == 'sound' else ' %d' % v) for k, t, v in chances) +
                          ''.join('count %d %d %d\n' % row for row in found), encoding='utf-8', newline='\n')
        counts = found
    for row in found:
        print('  from poll %d on the block counter of channel %d is %d apart%s' % (*row, ', as listed' if row in counts else ''))
    others = route_check.same_states(reference(name), 'paced-' + name, '--paced', apart=COUNTDOWNS)
    return not wrong and code == 0 and counts == found and all(others.values())


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('routes', nargs='*')
    ap.add_argument('--exe', type=Path, default=ROOT / 'build/port/ducktales.exe')
    ap.add_argument('--find', action='store_true', help='work out the chance events and write evidence/trace/ROUTE.hardware')
    args = ap.parse_args(argv)
    names = args.routes or [p.stem for p in sorted(ROUTES.glob('*.poll'))]
    failed = []
    for name in names:
        if not (TRACE / ('paula-' + name) / 'paula.log').is_file():
            print('%-16s no recording of the original' % name); failed.append(name); continue
        if not same_run(name):
            print('%-16s the recording is not the run of the state dumps' % name); failed.append(name); continue
        if not check(args.exe.resolve(), name, args.find):
            failed.append(name)
    print('all %d routes agree' % len(names) if not failed else 'FAILED: ' + ', '.join(failed))
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
