"""The pilot only chooses inputs; its joystick words must be the ones the game's translation expects."""
import importlib.util
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def load(name):
    spec = importlib.util.spec_from_file_location(name, ROOT / 'tools' / (name + '.py'))
    module = importlib.util.module_from_spec(spec); spec.loader.exec_module(module)
    return module


def test_directions_are_the_joy1dat_words_the_recorder_writes():
    pilot, boot = load('route_pilot'), load('game_boot')
    held = [set(), {'up'}, {'up', 'right'}, {'right'}, {'down', 'right'}, {'down'}, {'down', 'left'}, {'left'}, {'up', 'left'}]
    assert [pilot.joy_word(d) for d in range(9)] == [boot.joy1dat(h) for h in held]
