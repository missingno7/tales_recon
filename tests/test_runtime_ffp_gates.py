"""The nine FFP entry gates: whole pinned objects, with their one operand bound to the accepted amiga_ffp."""
import json
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import runtime_ffp_gates as gates
from analysis_support import game
from census import advisory_image
from common import FormatError
from runtime_accounting import resolve_fields


@pytest.fixture(scope='module')
def original():
    with advisory_image():
        return game()[:2]


@pytest.fixture(scope='module')
def contexts():
    return gates.producer(ROOT, json.loads((ROOT / gates.RECIPE).read_text()))


def test_nine_complete_objects_fill_the_span_in_front_of_amiga_ffp(original):
    report = gates.verify(ROOT, original=original)
    assert report == json.loads((ROOT / gates.OUTPUT).read_text())
    assert [r['original']['offset'] for r in report['contributions']] == list(range(gates.START, gates.TARGET, gates.SIZE))
    for row, linked in gates.payloads(ROOT, report):
        # the credited bytes come from the library's object, not from the game
        resolved = resolve_fields(linked, row['original']['offset'], row['operand_identity'])
        assert resolved == gates.natural.extent(*original, 0, row['original']['offset'], gates.SIZE)


def test_a_gate_of_another_operation_or_another_target_is_rejected(original, contexts):
    for context in contexts.values():
        for index in range(len(gates.GATES)):
            with pytest.raises(FormatError):
                gates.compare(context, original, index, target=gates.TARGET + 2)
    image, model, names = contexts['one-lib']
    changed = bytearray(image)
    changed[model['hunks'][0]['content_offset'] + gates.natural.symbol(names, '.Fadd')[1] + 5] ^= 4    # another vector
    with pytest.raises(FormatError):
        gates.compare((bytes(changed), model, names), original, 0)


def test_changed_inputs_are_rejected():
    document = json.loads((ROOT / gates.RECIPE).read_text())
    document['library'] = dict(document['library'], sha256='0' * 64)
    with pytest.raises(FormatError):
        gates.producer(ROOT, document)
