"""recovery/unrecovered_data.json names every initial byte the port has no value for (tools/unrecovered_data.py)."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import port_gen
import unrecovered_data as unknown


def test_the_spans_are_what_neither_a_provider_nor_a_table_gives():
    assert port_gen.unrecovered_data([(0x10, 8), (0x20, 4)], [(0x12, 2)]) == [[0x10, 0x12], [0x14, 0x18], [0x20, 0x24]]
    end = port_gen.INITIALIZED_DATA                      # behind it the hunk is zero in the original too
    assert port_gen.unrecovered_data([(end - 2, 10)], []) == [[end - 2, end]]


def test_a_byte_more_or_less_than_the_list_is_told():
    rows = [dict(at=['0010-0012', '0014-0018'])]
    assert unknown.disagreement([[0x10, 0x12], [0x14, 0x18]], rows) is None
    assert 'does not name: 0020-0022' in unknown.disagreement([[0x10, 0x12], [0x14, 0x18], [0x20, 0x22]], rows)
    assert 'names recovered data: 0014-0018' in unknown.disagreement([[0x10, 0x12]], rows)


def test_the_list_says_for_every_span_what_it_is_and_why_it_stays():
    rows = unknown.listed()
    spans = [tuple(int(n, 16) for n in at.split('-')) for row in rows for at in row['at']]
    assert all(row['what'] and row['why'] for row in rows)
    assert sum(b - a for a, b in spans) == 2887 and all(a < b for a, b in spans)


def test_a_score_is_walked_through_its_calls_and_jumps():
    score = bytearray(0x40)
    score[0:2] = bytes((0, 5))                           # channel and priority
    score[2:4] = bytes((0x90, 7))                        # instrument 7
    score[4:6] = bytes((0x22, 1)); score[6] = 0x88       # a note of the lowest octave, the end
    hunks, table = [bytes(score) + bytes(8), b''], 0x40
    assert unknown.instruments(hunks, {(0, table): (0, 0)}, table, 1) == {7}
