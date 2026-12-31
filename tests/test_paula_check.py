"""The comparison of two Paula logs (tools/paula_check.py)."""
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import paula_check as paula


def log(tmp_path, name, text):
    path = tmp_path / name
    path.write_text(text)
    return paula.frames(path)


BOTH = 'tick 1\nsound 0004\n096 0001\n0A0 0001\n0A2 2000\n0A4 0080\ntick 2\n096 8001\n0A4 0200 block\ntick 3\ntick 4\n'


def test_a_log_becomes_frames_with_whole_addresses(tmp_path):
    rows = log(tmp_path, 'a', BOTH)
    assert rows[1] == ([('update', 0x96, 1), ('update', 0xA0, 0x12000), ('update', 0xA4, 0x80)], 1)
    assert rows[2][0] == [('update', 0x96, 0x8001), ('block', 0xA4, 0x200)]
    with pytest.raises(ValueError):                      # a frame is missing
        log(tmp_path, 'b', 'tick 1\ntick 3\n')


def test_every_write_counts_and_an_address_only_has_to_stay_the_same_one(tmp_path):
    original = log(tmp_path, 'a', BOTH)
    assert paula.differences(original, log(tmp_path, 'b', BOTH.replace('0A2 2000', '0A2 7000'))) == []
    assert paula.differences(original, log(tmp_path, 'c', BOTH.replace('0A4 0080', '0A4 0081')))[0][0] == 1
    assert paula.differences(original, log(tmp_path, 'd', BOTH.replace('0A4 0200 block', '0A4 0200')))[0][0] == 2
    again = 'tick 5\n0A0 0001\n0A2 %s\ntick 6\ntick 7\n'
    moved = paula.differences(log(tmp_path, 'e', BOTH + again % '2000'), log(tmp_path, 'f', BOTH + again % '7000'))
    assert [row[0] for row in moved] == [5]              # one sample of the original, two of the port


def test_the_causes_of_a_difference_stay_within_what_was_measured(tmp_path):
    original = log(tmp_path, 'a', BOTH)
    port = log(tmp_path, 'b', BOTH.replace('0A4 0200 block\n', ''))
    row, = paula.differences(original, port)
    causes = paula.causes(row, original, port)
    assert ('lost', 2, 0) in causes and ('kept', 2, 0) in causes and {kind for kind, _, _ in causes} <= set(paula.KINDS)
    assert all(600 <= clocks <= 2400 for kind, _, clocks in causes if kind == 'start')
    assert all(clocks <= 13800 for kind, _, clocks in causes if kind == 'late')


def test_places_with_their_own_cause_are_kept_apart():
    rows = [(10, 'update'), (11, 1), (100, 1), (400, 'update')]
    assert paula.places(rows) == [rows[:3], rows[3:]]


def test_a_block_counter_that_is_apart_is_told_where_it_begins(tmp_path, monkeypatch):
    monkeypatch.setattr(paula, 'TRACE', tmp_path)
    monkeypatch.setattr(paula, 'reference', lambda name: 'orig')
    rows = '\n'.join('{"poll": %d, "offset": %d}' % (n, i * 0x3000) for i, n in enumerate((1, 2, 3, 4)))
    for run, order, counts in (('orig', 'big', (9, 8, 7, 5)), ('paced-NAME', 'little', (9, 7, 6, 5))):
        (tmp_path / run).mkdir()
        (tmp_path / run / 'state-index.jsonl').write_text(rows)
        data = bytearray(4 * 0x3000)
        for i, count in enumerate(counts):
            at = i * 0x3000 + paula.COUNTDOWNS[0]
            data[at:at + 2] = count.to_bytes(2, order)
        (tmp_path / run / 'state.bin').write_bytes(data)
    (tmp_path / 'paced-NAME' / 'paula.log').write_text(
        'tick 1\n096 8001\npoll 1\ntick 2\n096 8001\npoll 2\ntick 3\npoll 3\ntick 4\npoll 4\n')
    starts, counts = paula.wrong_countdowns('NAME')
    assert starts == {(2, 0)} and counts == [(2, 0, -1), (4, 0, 0)]
