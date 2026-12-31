"""A pass is timed between two polls; loading passes and passes with a delay stay out of the fit."""
import importlib.util
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def load():
    spec = importlib.util.spec_from_file_location('route_timing', ROOT / 'tools/route_timing.py')
    module = importlib.util.module_from_spec(spec); spec.loader.exec_module(module)
    return module


def test_passes_join_the_original_frames_with_the_ports_counts():
    timing = load()
    port = timing.port_timing(['10 1 poll 0 0 0 0 0 0 0 0 0', '10 1 wait 5', '11 1 pass 1', '16 2 poll 1 40 2 0 0 0 0 0 0',
                               '30 3 poll 1 40 2 0 0 0 0 0 512'])
    rows = timing.passes(({1: 100, 2: 107, 3: 150}, {1: 1, 2: 0}), port)
    assert rows == [(1, 7, 6, [1, 40, 2, 0, 0, 0, 0, 0, 0], 1, 5), (2, 43, 14, [0, 0, 0, 0, 0, 0, 0, 0, 512], 0, 0)]


def test_the_work_kinds_are_those_of_the_port():
    text = (ROOT / 'port/os.h').read_text()
    listed = text[text.index('enum { WORK_BLITS'):].split('}')[0].replace('enum {', '').split(',')
    names = [n.strip()[5:].lower().replace('_', ' ') for n in listed]
    assert names[-1] == 'kinds' and tuple(names[:-1]) == load().KINDS
