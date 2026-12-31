"""The nine entry gates of the FFP library in front of amiga_ffp: complete pinned m.lib members.

Each gate is ten bytes: it pushes the library vector of one operation and jumps to amiga_ffp, whose
own object is accepted by runtime_stdio_ffp_members. A gate has one operand outside itself, that jump.
The members are linked twice, with the library's DATA in both orders, and each time also from the SDK's
own assembly source.

    python tools/runtime_ffp_gates.py --write      # recipe and receipt from the retained job
"""
import argparse
import json
from pathlib import Path

from common import json_bytes, require, sha256
from hunk import parse
from overlay_experiment import symbols
from repo_paths import candidate_path, canonical_path
import runtime_natural_members as natural

ROOT = Path(__file__).resolve().parents[1]
RECIPE = 'evidence/contributions/runtime-ffp-gates.json'
OUTPUT = 'evidence/experiments/runtime-members-ffp-gates.json'
JOB = 'build/worker-jobs/ffp-gates-001'
LIBRARY = 'toolchain/installed/aztec-3.6a/SYS1/lib/m.lib'
SOURCES = 'toolchain/installed/aztec-3.6a/Library Source/ffp.arc'
GATES = ('fadd', 'fcmp', 'fneg', 'ftst', 'ffix', 'fsub', 'fdiv', 'fflt', 'fmul')      # as the game holds them
START, SIZE, OPERAND, TARGET = 0x8CD8, 10, 8, 0x8D32                      # the jump's displacement; amiga_ffp
CONTEXTS = ('one-lib', 'one-source', 'two-lib', 'two-source')


def read(root, path):
    return candidate_path(root, Path(root) / path).read_bytes()


def sdk_member(raw, name):
    """One text of an SDK source archive: form feed, name, text."""
    found = []
    for part in raw.split(b'\x0c'):
        lines = part.splitlines(keepends=True)
        if lines and lines[0].strip() == name.encode('ascii'):
            found.append(b''.join(lines[1:]).rstrip(b'\x1a'))
    require(len(found) == 1, 'FFP gate source absent or duplicate: ' + name)
    return found[0]


def pin(root, path):
    return dict(path=path, sha256=sha256(read(root, path)))


def recipe(root):
    request = json.loads(read(root, JOB + '/request.json'))
    from analysis_support import game
    from census import advisory_image
    with advisory_image():
        blob = game()[0]
    return dict(schema_version=1, game_sha256=sha256(blob), job=JOB, request=pin(root, JOB + '/request.json'),
                receipt=pin(root, JOB + '/result.json'), commands=[s['command'] for s in request['steps']],
                library=pin(root, LIBRARY), sources=pin(root, SOURCES))


def producer(root, document):
    """The four linked contexts, after every retained input and artifact has been checked."""
    for key in ('request', 'receipt', 'library', 'sources'):
        require(sha256(read(root, document[key]['path'])) == document[key]['sha256'], 'FFP gate input changed: ' + key)
    require(natural.pinned(root, LIBRARY) == read(root, LIBRARY) and natural.pinned(root, SOURCES) == read(root, SOURCES),
            'FFP gate library or source is not the pinned one')
    request, receipt = (json.loads(read(root, document[k]['path'])) for k in ('request', 'receipt'))
    require(receipt['request'] == request and receipt['all_steps_succeeded'] and
            [s['command'] for s in receipt['steps']] == document['commands'] == [s['command'] for s in request['steps']],
            'FFP gate producing commands differ')
    for path, key in (('sys/s/startup-sequence', 'guest_script_sha256'), ('worker.uae', 'config_sha256'), ('kick.rom', 'rom_sha256')):
        require(sha256(read(root, document['job'] + '/' + path)) == request[key], 'FFP gate environment differs')
    require(sha256(Path(request['emulator']).read_bytes()) == request['emulator_sha256'], 'FFP gate emulator differs')
    inventory = {a['path']: a for a in receipt['artifacts']}

    def artifact(name):
        raw, row = read(root, document['job'] + '/sys/work/' + name), inventory.get(name)
        require(row and row['size'] == len(raw) and row['sha256'] == sha256(raw), 'FFP gate artifact differs: ' + name)
        return raw

    library, sources = read(root, LIBRARY), read(root, SOURCES)
    for name in GATES + ('ffp',):
        require(artifact(name + '.asm') == sdk_member(sources, name + '.a68'), 'FFP gate SDK text differs: ' + name)
        require(library.count(artifact(name + '.o')) == 1, 'FFP gate object not unique in the pinned library: ' + name)
        if name in GATES:
            for kind in ('.o', '-source.o'):
                require(natural.object_sizes(artifact(name + kind)) == (SIZE, 0, 0), 'FFP gate is not a complete ten-byte object: ' + name)
    contexts = {}
    for name in CONTEXTS:
        raw = artifact(name)
        contexts[name] = raw, parse(raw), symbols(artifact(name + '.sym').decode('ascii'))
    return contexts


def operand(raw, at):
    """The absolute target of a gate's jump."""
    return at + OPERAND + int.from_bytes(raw[OPERAND:], 'big', signed=True)


def compare(context, original, index, target=TARGET):
    """One gate: every byte the same but the jump's displacement, and both jumps go to amiga_ffp."""
    image, model, names = context
    name = '.F' + GATES[index][1:]
    hunk, at = natural.symbol(names, name)
    require(hunk == 0, 'FFP gate outside the root: ' + name)
    start = START + SIZE * index
    for m, h, o in ((model, hunk, at), (original[1], 0, start)):
        require(not natural.relocations(m, h, o, SIZE), 'FFP gate has an unchecked relocation: ' + name)
    linked, expected = natural.extent(image, model, hunk, at, SIZE), natural.extent(*original, 0, start, SIZE)
    require(linked[:OPERAND] == expected[:OPERAND], 'FFP gate bytes differ: ' + name)
    require((hunk, operand(linked, at)) == natural.symbol(names, 'amiga_ffp'), 'linked FFP gate jumps elsewhere: ' + name)
    require(operand(expected, start) == target, 'original FFP gate jumps elsewhere: ' + name)
    return dict(member=GATES[index], entries=[dict(name=name, offset=0)], size=SIZE, owned_data_size=0, owned_bss_size=0,
                original=dict(hunk=0, offset=start, size=SIZE), code_sha256=sha256(expected), relocation_identity=[],
                operand_identity=[dict(site=OPERAND - 2, field=OPERAND, width=2, kind='PC', symbol='amiga_ffp', addend=0,
                                       candidate=[0, operand(linked, at)], original=[0, target])])


def accepted_target(root, original):
    """Where amiga_ffp lies, from its own complete-object proof."""
    from runtime_stdio_ffp_members import verify as ffp_verify
    row = next(r for r in ffp_verify(root, original=original)['contributions'] if r['member'] == 'ffp')
    require(row['original']['offset'] == TARGET, 'accepted amiga_ffp moved')
    return row['original']['offset']


def verify(root, original=None, document=None):
    document = document or json.loads(canonical_path(root, RECIPE).read_text())
    if original is None:
        from analysis_support import game
        from census import advisory_image
        with advisory_image():
            original = game()[:2]
    require(sha256(original[0]) == document['game_sha256'], 'FFP gate oracle differs')
    contexts, target = producer(root, document), accepted_target(root, original)
    rows = []
    for index, name in enumerate(GATES):
        proofs = [compare(contexts[c], original, index, target) for c in CONTEXTS]
        require(len({p['code_sha256'] for p in proofs}) == 1, 'FFP gate contexts differ: ' + name)
        rows.append(dict(proofs[0], provider='PINNED_LIBRARY_OBJECT', profile='aztec36', contexts=list(CONTEXTS),
                         object_sha256s={name: sha256(read(root, document['job'] + '/sys/work/' + name + '.o'))}))
    return dict(schema_version=1, status='COMPLETE_RUNTIME_CODE_MATCH', game_sha256=document['game_sha256'], recipe=RECIPE,
                contributions=rows, reconstructed_game_functions=0, exact_compiler_release_selected=False)


def payloads(root, report):
    """[(row, linked bytes)] of every gate from the library's own objects, the same in both orders."""
    contexts = producer(root, json.loads(canonical_path(root, RECIPE).read_text()))
    out = []
    for row in report['contributions']:
        linked = []
        for name in ('one-lib', 'two-lib'):
            image, model, names = contexts[name]
            linked.append(natural.extent(image, model, 0, natural.symbol(names, row['entries'][0]['name'])[1], SIZE))
        require(linked[0][:OPERAND] == linked[1][:OPERAND], 'FFP gate contexts differ: ' + row['member'])
        out.append((row, linked[0]))
    return out


def input_identity(root):
    path = canonical_path(root, RECIPE)
    if not path.exists():
        return {str(path): None}
    document = json.loads(path.read_text())
    paths = {RECIPE, OUTPUT, 'tools/runtime_ffp_gates.py', LIBRARY, SOURCES, document['request']['path'], document['receipt']['path']}
    receipt = json.loads(read(root, document['receipt']['path']))
    paths.update(document['job'] + '/sys/work/' + a['path'] for a in receipt['artifacts'])
    paths.update(document['job'] + '/' + p for p in ('sys/s/startup-sequence', 'worker.uae', 'kick.rom'))
    return {str(Path(root) / p): sha256(read(root, p)) if Path(root, p).exists() else None for p in paths}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--write', action='store_true')
    args = ap.parse_args()
    if args.write:
        (ROOT / RECIPE).write_bytes(json_bytes(recipe(ROOT)))
    report = verify(ROOT)
    if args.write:
        (ROOT / OUTPUT).write_bytes(json_bytes(report))
    print('%d complete gates, %d bytes' % (len(report['contributions']), SIZE * len(report['contributions'])))


if __name__ == '__main__':
    main()
