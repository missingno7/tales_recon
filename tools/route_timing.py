"""Compare the time a route takes on the original and on the port, and fit the work costs.

    python tools/route_timing.py [--exe build/port/ducktales.exe] [--fit] [ROUTE ...]

The original's frame of every poll comes from build/trace/RUN/frame-log.jsonl (the route's
`# original run:` line; tools/route_check.py --record makes it), the port's from --timing, which
also counts the drawing each pass asked for. A pass is what lies between two polls. Passes that
read a file are listed apart: loading is not modelled.

--fit prints the cost of each kind of work, the numbers of port/work_time.c: least squares over
the passes that wait for nothing but one buffer swap, no cost below zero. Needs numpy.
"""
import argparse
import collections
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TRACE, ROUTES = ROOT / 'build' / 'trace', ROOT / 'evidence' / 'trace'
# the order of the WORK_ constants in port/os.h
KINDS = ('blits', 'blit words', 'sprites', 'sprite words', 'mask words', 'characters', 'clears', 'lines', 'bytes read')
BLIT_WORD = 8.0e-5                                 # held in the fit: it and the swap are nearly collinear


def original_frames(run):
    """({poll: frame}, {poll: buffer swaps after it}) of an original run."""
    frames, swaps = {}, collections.Counter()
    for line in (TRACE / run / 'frame-log.jsonl').read_text().splitlines():
        row = json.loads(line)
        if 'poll' in row:
            frames.setdefault(row['poll'], row['frame'])
        elif row.get('wait') == 'WaitBOVP':
            swaps[row['after_poll']] += 1
    return frames, swaps


def port_timing(lines):
    """({poll: tick}, {poll: work counts}, {poll: frames of Delay after it}) of a --timing log."""
    ticks, work, delays = {}, {}, collections.Counter()
    for line in lines:
        part = line.split()
        if part[2] == 'poll':
            ticks.setdefault(int(part[1]), int(part[0]))
            work.setdefault(int(part[1]), [int(v) for v in part[3:]])
        elif part[2] == 'wait':
            delays[int(part[1])] += int(part[3], 16)
    return ticks, work, delays


def passes(original, port):
    """(poll, original frames, port frames, work, swaps, delay) for every pass both logs have."""
    frames, swaps = original
    ticks, work, delays = port
    return [(p, frames[p + 1] - frames[p], ticks[p + 1] - ticks[p],
             [b - a for a, b in zip(work[p], work[p + 1])], swaps[p], delays[p])
            for p in sorted(frames) if p + 1 in frames and p in ticks and p + 1 in ticks]


def fit(rows):
    """Least-squares cost of each kind of work, none below zero, the blit word held."""
    import numpy as np
    rows = [r for r in rows if not r[3][-1] and r[4] == 1 and not r[5] and r[1] < 130]
    counts = np.array([r[3][:-1] + [r[4]] for r in rows], float)
    took = np.array([r[1] for r in rows], float) - BLIT_WORD * counts[:, 1]
    free = [i for i in range(counts.shape[1]) if i != 1 and counts[:, i].any()]
    scale, weight = counts[:, free].max(0), 1 / np.sqrt([r[1] for r in rows])
    a, b = counts[:, free] / scale * weight[:, None], took * weight
    square, right, cost = a.T @ a, a.T @ b, np.zeros(len(free))
    for _ in range(4000):
        for j in range(len(free)):
            cost[j] = max(0, cost[j] + (right[j] - square[j] @ cost) / square[j, j])
    cost = cost / scale
    rest = took - counts[:, free] @ cost
    names = KINDS[:-1] + ('buffer swap',)
    return dict({names[i]: float(c) for i, c in zip(free, cost)}, **{'blit words': BLIT_WORD}), float(rest.std()), len(rows)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('routes', nargs='*')
    ap.add_argument('--exe', type=Path, default=ROOT / 'build/port/ducktales.exe')
    ap.add_argument('--fit', action='store_true')
    args = ap.parse_args(argv)
    everything = []
    print('%-17s %28s %28s' % ('', 'passes without a file read', 'passes that load'))
    print('%-17s %6s %7s %7s %6s %6s %7s %7s' % ('route', 'passes', 'orig', 'port', 'ratio', 'passes', 'orig', 'port'))
    for route in [ROUTES / (name + '.poll') for name in args.routes] or sorted(ROUTES.glob('*.poll')):
        named = re.search(r'(?m)^# original run: (\S+)', route.read_text(encoding='utf-8'))
        if not named or not (TRACE / named[1] / 'frame-log.jsonl').is_file():
            print('%-17s no run of the original here' % route.stem)
            continue
        out = TRACE / ('timing-' + route.stem)
        out.mkdir(parents=True, exist_ok=True)
        subprocess.run([str(args.exe.resolve()), '--data', str(ROOT / 'assets'), '--headless', '--replay', str(route),
                        '--timing', str(out / 'timing.log')], cwd=out, capture_output=True, check=True)
        rows = passes(original_frames(named[1]), port_timing((out / 'timing.log').read_text().splitlines()))
        everything += rows
        played, loaded = [r for r in rows if not r[3][-1]], [r for r in rows if r[3][-1]]
        orig, port = (sum(r[i] for r in played) for i in (1, 2))
        print('%-17s %6d %7d %7d %6.3f %6d %7d %7d' % (route.stem, len(played), orig, port, port / max(1, orig),
              len(loaded), sum(r[1] for r in loaded), sum(r[2] for r in loaded)))
    if args.fit and everything:
        cost, spread, count = fit(everything)
        print('frames for each, %d passes, spread %.2f frames:' % (count, spread))
        for name, value in cost.items():
            print('  %-13s %.3g' % (name, value))
    return 0


if __name__ == '__main__':
    sys.exit(main())
