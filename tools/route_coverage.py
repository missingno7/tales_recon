"""How much of the game the recorded routes run: functions and basic blocks per overlay.

    cmake -S port -B build/port-cov -G Ninja -DCMAKE_C_FLAGS=--coverage && cmake --build build/port-cov
    python tools/route_coverage.py [--build build/port-cov] [--missing] [ROUTE ...]

The port replays the routes of evidence/trace and gcov counts what ran. A block the port ran on a
route tools/route_check.py passes is a block whose effect was compared with the original; a block
no route runs is recovered code nobody has compared yet.
"""
import argparse
import collections
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ROUTES = ROOT / 'evidence' / 'trace'


def replay(build, route):
    subprocess.run([str(build / 'ducktales.exe'), '--data', str(ROOT / 'assets'), '--headless', '--replay', str(route)],
                   cwd=build, capture_output=True, check=True)


def measure(build, gcov):
    """{(unit, function): (blocks run, blocks, calls)} of the generated game units."""
    out, files = {}, sorted(build.rglob('obj_[nr]*.gcno'))
    for start in range(0, len(files), 40):
        done = subprocess.run([gcov, '-t', '-j', *map(str, files[start:start + 40])], cwd=build, capture_output=True)
        for line in done.stdout.decode(errors='replace').splitlines():
            if line.startswith('{'):
                for unit in json.loads(line)['files']:
                    if 'port-gen' in unit['file']:
                        for f in unit['functions']:
                            out[Path(unit['file']).stem, f['name']] = (f['blocks_executed'], f['blocks'], f['execution_count'])
    return out


def overlay(unit):
    return 'ov' + unit[5:7] if unit.startswith('obj_n') else 'resident'


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('routes', nargs='*')
    ap.add_argument('--build', type=Path, default=ROOT / 'build/port-cov')
    ap.add_argument('--gcov', default='C:/msys64/mingw32/bin/gcov.exe')
    ap.add_argument('--missing', action='store_true', help='also list the functions no route runs, and those run least')
    args = ap.parse_args(argv)
    build = args.build.resolve()
    for counted in build.rglob('*.gcda'):
        counted.unlink()                                      # counts of earlier runs of this build
    for route in [ROUTES / (name + '.poll') for name in args.routes] or sorted(ROUTES.glob('*.poll')):
        replay(build, route)
    rows, groups = measure(build, args.gcov), collections.defaultdict(lambda: [0] * 4)
    for (unit, _), (ran, blocks, calls) in rows.items():
        for key in (overlay(unit), 'total'):
            groups[key] = [a + b for a, b in zip(groups[key], (calls > 0, 1, ran, blocks))]
    for key in sorted(groups, key=lambda k: (k == 'total', k)):
        functions, all_functions, ran, blocks = groups[key]
        print('%-9s functions %3d of %3d   blocks %5d of %5d  %5.1f%%' % (key, functions, all_functions, ran, blocks, 100 * ran / blocks))
    if args.missing:
        print('never run: ' + ', '.join(name for (_, name), row in sorted(rows.items()) if not row[2]))
        for left, name, ran, blocks in sorted(((b - r, name, r, b) for (_, name), (r, b, c) in rows.items() if c), reverse=True)[:30]:
            print('  %4d blocks left  %s (%d of %d)' % (left, name, ran, blocks))
    return 0


if __name__ == '__main__':
    sys.exit(main())
