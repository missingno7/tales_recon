"""The initial DATA nobody has recovered: which bytes, who could reach them, and why nobody does.

    python tools/unrecovered_data.py            # the list, and whether the generated port still agrees
    python tools/unrecovered_data.py --scores   # the instruments the scores use, from the original's bytes

The generated port has zero in these bytes. recovery/unrecovered_data.json names every one of them with
the functions that work next to it and the reason they stay outside. The port's build fails when a byte
is missing from the list or a listed one is recovered (tools/port_gen.py), and port/guard.c
stops a run that reads one, in every route.
"""
import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LIST = ROOT / 'recovery' / 'unrecovered_data.json'
SCORES, SOUNDS = 0x6200, 176                 # play_sound's table of scores in the resident CODE hunk
LAST_TYPED_INSTRUMENT = 61                   # audio_sample_descriptor_table ends behind it


def listed(path=LIST):
    return json.loads(Path(path).read_text(encoding='utf-8'))['spans']


def disagreement(spans, rows):
    """What the list and the generated data do not agree on, as text, or None. `spans`: [start, end)."""
    here = {'%04X-%04X' % tuple(span) for span in spans}
    there = [at for row in rows for at in row['at']]
    if len(there) != len(set(there)):
        return 'recovery/unrecovered_data.json lists bytes twice'
    if here - set(there):
        return 'initial data without a value that recovery/unrecovered_data.json does not name: ' + ' '.join(sorted(here - set(there)))
    if set(there) - here:
        return 'recovery/unrecovered_data.json names recovered data: ' + ' '.join(sorted(set(there) - here))
    return None


STOPS = {0x88, 0x8E, 0x94, 0x9D, 0xA2, 0xA6, 0xA9}


def instruments(hunks, targets, table=SCORES, sounds=SOUNDS):
    """Every instrument any path through any score plays. A score is bytecode of the sound driver
    (resident_driver_5A50): below 0x80 a note and its length, above a command. `hunks`: CODE and DATA bytes;
    `targets`: {(hunk, offset): (hunk, offset)} of the addresses in them."""
    found, seen = set(), set()
    todo = [(*targets[0, table + 4 * n], None, 0, 0, ()) for n in range(sounds)]
    todo = [(hunk, at + 2, *rest) for hunk, at, *rest in todo]          # channel and priority first
    while todo:
        hunk, at, base, octaves, steps, calls = todo.pop()
        while (hunk, at, base, octaves, steps, calls) not in seen:
            seen.add((hunk, at, base, octaves, steps, calls))
            code, value = hunks[hunk][at], hunks[hunk][at + 1]
            even = (at + 2) & ~1                                        # where a word or an address begins
            if code < 0x80 or code == 0x8B:                             # a note, with or without a new envelope
                note = code if code < 0x80 else value
                step = (note & 15) + steps
                step = step - 256 if step > 127 else step
                high = (note + (16 if step > 11 else 0) + octaves) & 255
                high = 0 if high > 127 else high >> 4
                if base is None:
                    raise ValueError('a note before its instrument at %d:%04X' % (hunk, at))
                found.add((max(high - 2, 0) + base) & 255)
                at += 2 if code < 0x80 else 3
            elif code in STOPS:
                break
            elif code == 0x84:                                          # go on there
                hunk, at = targets[hunk, even]
            elif code == 0x81:                                          # repeat
                todo.append((*targets[hunk, even], base, octaves, steps, calls)); at = even + 4
            elif code == 0x85:                                          # call
                calls += ((hunk, even + 4),); hunk, at = targets[hunk, even]
            elif code == 0x86:                                          # return
                (hunk, at), calls = calls[-1], calls[:-1]
            elif code in (0x93, 0x9A, 0x9B):                            # an instrument by number, period, length
                found.add(value)
                at = (at + 3) & ~1
                at += 2 + (hunks[hunk][at + 2] != 0xA7)
            else:
                base = value if code == 0x90 else base
                octaves = value if code == 0x87 else octaves
                steps = value if code == 0x8C else steps
                at = {0x8A: even + 2, 0x98: even + 3, 0x91: at + 3, 0x95: at + 3, 0x92: at + 1, 0x96: at + 1,
                      0x9C: at + 1, 0xA7: at + 1, 0xAA: at + 1}.get(code, at + 2)
    return found


def original_instruments():
    sys.path.insert(0, str(ROOT / 'tools'))
    import game_image
    blob, model, _ = game_image.game()
    hunks = [blob[h['content_offset']:h['content_offset'] + h['initialized_size']] for h in model['hunks'][:2]]
    targets = {(r['source_hunk'], r['source_offset']): (r['target_hunk'], r['addend_raw']) for r in model['relocations']}
    return instruments(hunks, targets)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--scores', action='store_true')
    args = ap.parse_args(argv)
    if args.scores:
        used = original_instruments()
        print('%d sounds use instruments %s' % (SOUNDS, ' '.join(map(str, sorted(used)))))
        return 0 if max(used) <= LAST_TYPED_INSTRUMENT else 1
    rows = listed()
    size = lambda at: int(at[5:], 16) - int(at[:4], 16)
    for row in rows:
        print('%s  %d bytes: %s\n    reached by: %s\n    %s' % (
            ' '.join(row['at']), sum(map(size, row['at'])), row['what'], ', '.join(row['reached_by']) or 'nothing', row['why']))
    print('%d bytes in %d spans' % (sum(size(at) for row in rows for at in row['at']), sum(len(row['at']) for row in rows)))
    report = ROOT / 'build' / 'port-gen' / 'port-gen-report.json'
    if not report.is_file():
        print('no generated port to compare with')
        return 0
    wrong = disagreement([[int(v, 16) for v in at.split('-')] for at in json.loads(report.read_text())['unrecovered_data']], rows)
    print(wrong or 'the generated port agrees')
    return 1 if wrong else 0


if __name__ == '__main__':
    sys.exit(main())
