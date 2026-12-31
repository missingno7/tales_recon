"""Replay every recorded route on the port and compare it with the original.

    python tools/route_check.py [--exe build/port/ducktales.exe] [--record] [ROUTE ...]

A route is evidence/trace/NAME.poll: the inputs, seeds and sound commands the original wrote
(tools/game_boot.py) with an `# original run: RUN` line naming the run its state dumps are in.
Without the dumps the sound commands and their poll frames are compared; with build/trace/RUN
also the state and, where taken, the pictures (tools/game_compare.py).

--record runs the ORIGINAL on the routes first, one WinUAE session after another, into
build/trace/original-NAME, and compares with that. The log it writes must be the route's own.
"""
import argparse
import contextlib
import io
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TRACE, ROUTES = ROOT / 'build' / 'trace', ROOT / 'evidence' / 'trace'
sys.path.insert(0, str(ROOT / 'tools'))
import game_compare as compare

FONT = TRACE / 'topaz.bin'


def lines(log, *kinds):
    return [line for line in Path(log).read_text(encoding='utf-8').splitlines()
            if len(line.split()) in (2, 3) and line.split()[1] in kinds]


def checkpoints(run):
    """The poll frames between two state dumps and between two pictures of a run."""
    def step(name):
        path = TRACE / run / name
        polls = [json.loads(l)['poll'] for l in path.read_text().splitlines()] if path.is_file() else []
        return min((b - a for a, b in zip(polls, polls[1:])), default=0)
    return step('state-index.jsonl'), step('pictures-index.jsonl')


def record(route, every=5, pictures=10):
    run = 'original-' + route.stem
    if (TRACE / run).exists():
        raise SystemExit('build/trace/%s exists; remove it to record the route again' % run)
    subprocess.run([sys.executable, str(ROOT / 'tools/game_boot.py'), 'run', '--original', '--turbo-floppy', '--warp',
                    '--replay', str(route), '--poll-dumps', str(every), '--pictures', str(pictures), '--dump-from', '300',
                    '--frames', '1000000', '--run-name', run], stdout=subprocess.DEVNULL, check=True)
    same = lines(route, 'joy', 'fire', 'key', 'busy', 'late', 'end') == lines(TRACE / run / 'port-replay.log', 'joy', 'fire', 'key', 'busy', 'late', 'end')
    print('  recorded again: %s' % ('the same inputs at the same poll frames' if same else 'THE INPUTS DIFFER from the route'))
    return run


def same_states(run, other, *options, apart=()):
    """{what: ok}: the states and pictures of a port run against those of an original run. `apart`: DATA offsets
    the caller compares by itself."""
    text, result = io.StringIO(), {}
    with contextlib.redirect_stdout(text):
        compare.main([run, other, '--port', '--top', '10', *options])
    report = json.loads((TRACE / ('compare-%s-%s.json' % (run, other))).read_text())
    named = [row for row in report['differences'] if int(row['name'][6:], 16) not in apart]
    wrong = len(named) + len(report['outside_typed_values']['differing'])
    result['state'] = not wrong
    print('  %d states of %s: %s' % (len(report['checkpoints']), run, 'no game state differs' if not wrong else '%d values differ' % wrong))
    if 'pictures' in report:
        bad = len(report['pictures']['differing']); total = report['pictures']['compared']
        result['pictures'] = not bad
        print('  %d pictures: %s' % (total, 'every plane and colour identical' if not bad else '%d differ' % bad))
    if not all(result.values()):
        print(text.getvalue())
    return result


def check(route, executable, run=None):
    """{what: ok} for one route."""
    named = re.search(r'(?m)^# original run: (\S+)', route.read_text(encoding='utf-8'))
    run = run or (named[1] if named else None)
    out = TRACE / ('check-' + route.stem)
    shutil.rmtree(out, ignore_errors=True); out.mkdir(parents=True)
    command = [str(executable), '--data', str(ROOT / 'assets'), '--headless', '--strict', '--replay', str(route),
               '--record', str(out / 'port-replay.log')]
    state = pictures = 0
    if run and (TRACE / run / 'state-index.jsonl').is_file():
        state, pictures = checkpoints(run)
        command += ['--dump', '%s:%d:%d' % (out, state, state)]
        if pictures and FONT.is_file():
            command += ['--pictures', str(pictures), '--font', str(FONT)]
    result = {'port exit': subprocess.run(command, cwd=out, capture_output=True).returncode == 0}
    want, got = lines(route, 'sound'), lines(out / 'port-replay.log', 'sound')
    if want:
        result['sound commands'] = want == got
    print('%-16s %5s poll frames, %d sound commands%s' % (route.stem, lines(route, 'end')[-1].split()[0], len(got),
          '' if not want else ' identical' if want == got else ', the original %d: DIFFERENT' % len(want)))
    if state:
        result.update(same_states(run, out.name))
    return result


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('routes', nargs='*')
    ap.add_argument('--exe', type=Path, default=ROOT / 'build/port/ducktales.exe')
    ap.add_argument('--record', action='store_true', help='run the original in WinUAE first (minutes to half an hour a route)')
    args = ap.parse_args(argv)
    routes = [ROUTES / (name + '.poll') for name in args.routes] or sorted(ROUTES.glob('*.poll'))
    failed = []
    for route in routes:
        run = record(route) if args.record else None
        failed += ['%s: %s' % (route.stem, what) for what, ok in check(route, args.exe.resolve(), run).items() if not ok]
    print('all %d routes agree' % len(routes) if not failed else 'FAILED: ' + '; '.join(failed))
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
