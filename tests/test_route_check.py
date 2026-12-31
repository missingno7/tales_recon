"""A route is compared with the run it names, and its sound commands with the lines of its own file."""
import importlib.util
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def load():
    spec = importlib.util.spec_from_file_location('route_check', ROOT / 'tools/route_check.py')
    module = importlib.util.module_from_spec(spec); spec.loader.exec_module(module)
    return module


def test_every_route_holds_inputs_sounds_and_the_run_it_came_from():
    check = load()
    for route in check.ROUTES.glob('*.poll'):
        text = route.read_text(encoding='utf-8')
        assert '# original run: ' in text and check.lines(route, 'sound') and len(check.lines(route, 'end')) == 1, route.name
        polls = [int(l.split()[0]) for l in text.splitlines() if not l.startswith('#')]
        assert max(polls) == polls[-1], route.name


def test_checkpoints_come_from_the_dumps_of_the_run(tmp_path):
    check = load()
    check.TRACE = tmp_path
    (tmp_path / 'run').mkdir()
    (tmp_path / 'run/state-index.jsonl').write_text(''.join(json.dumps(dict(poll=p)) + '\n' for p in (5, 10, 15)))
    assert check.checkpoints('run') == (5, 0) and check.checkpoints('gone') == (0, 0)
