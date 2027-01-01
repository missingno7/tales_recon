"""Prove and publish readable modules: several functions of one subject in one C file.

    python tools/publish_module.py src/office/office.c [more modules] [--check] [--only ID ...]

Every function of a module is compiled as its own unit, by the recipe its accepted receipt names
(profile, libraries, object groups, the members proved together), and compared with the
executable. ``--check`` stops there and shows the first difference of each unequal function.
Without it one gate runs, all functions are published in one transaction, and one strict replay
of the whole canonical state closes it. Any failure restores everything.

A function that leaves its own file leaves the file in ``to_delete/``; nothing is erased.
"""
import argparse
import json
from pathlib import Path
import re
from subprocess import run
import sys
import time

import names
from analysis_support import ROOT
from common import FormatError, require, sha256
from evidence_snapshot import snapshot

def function_id(symbol):
    match = re.fullmatch(r'F_h([0-9]{2})_([0-9A-F]{4})', symbol)
    require(match is not None, 'the module defines a function without an identity: ' + symbol)
    return ('resident' if match[1] == '00' else 'ov' + match[1]) + '_F_' + match[2]


def module_functions(module, root=ROOT):
    """{function id: source reference}, in the order of the file, which is the order of the addresses."""
    path = Path(module).resolve().relative_to(Path(root).resolve()).as_posix()
    _, parts = names.module_parts((Path(root) / path).read_bytes().decode('latin-1'))
    result = {function_id(names.identity(name, root)): path + '#' + name for name in parts}
    require(list(result) == sorted(result), 'functions are not in the order of their addresses: ' + path)
    return result


def libraries(proof):
    return [row['library'] for row in proof['compiler'].get('additional_libraries') or ()]


def recipe(fid, ledger, root=ROOT):
    """How the accepted receipt of ``fid`` was made: (proof, unit receipt or None)."""
    item = ledger['functions'].get(fid)
    require(item is not None, 'no accepted source to replace: ' + fid)
    proof = json.loads((root / item['proof']).read_bytes())
    name = proof['comparison'].get('complete_unit_receipt')
    return item, proof, json.loads((root / name).read_bytes()) if name else None


def profile(fid, proof):
    """The compiler profile of one function; a unit of several profiles lists them by member."""
    return proof['compiler'].get('member_profiles', {}).get(fid, proof['compiler']['profile'])


def one_unit(fids, references, ledger, root=ROOT):
    """The functions of one overlay module as one unit: every function new, linked in the order of its address.

    One compile and one link prove them all. The functions that must share an object with a
    neighbour and the profile of each come from the accepted receipts.
    """
    from check_unit import proven_unit_groups
    from recovery_state import evidence
    proofs = {fid: recipe(fid, ledger, root)[1] for fid in fids}
    extents = {fid: ledger['functions'][fid]['evidence_extent'] for fid in fids}
    start, end = min(e['start'] for e in extents.values()), max(e['end'] for e in extents.values())
    hunk = extents[fids[0]]['hunk']
    members = sorted((f for f in evidence()['functions'] if f['hunk'] == hunk and start <= f['start'] and f['end'] <= end),
                     key=lambda f: f['start'])
    groups, _ = proven_unit_groups(members, set(), ledger)
    profiles = {fid: profile(fid, proof) for fid, proof in proofs.items()}
    # Only the standard profile links with the float library, so such a unit starts with one of its functions.
    entry = next((fid for fid in fids if profiles[fid] == 'aztec36'), fids[0])
    others = {fid: profile for fid, profile in profiles.items() if fid != entry and profile != profiles[entry]}
    return dict(fid=entry, path=references[entry], profiles=[profiles[entry]], replace_canonical=True,
                owned_code_data=ledger['functions'][entry]['state'] == 'FUNCTION_WITH_DATA_MATCH',
                member_sources={fid: references[fid] for fid in fids if fid != entry},
                natural_interval='0x%X..0x%X' % (start, end), object_groups=groups or None,
                per_member_profiles=bool(others), member_profiles=others,
                with_m_lib=any('m.lib' in libraries(proof) for proof in proofs.values()),
                canonical_refs={fid: references[fid] for fid in fids})


def plan(modules, ledger, only=(), root=ROOT):
    """(requests for the function checker, units for the unit checker, {id: reference}).

    The functions of an overlay module form one unit. A resident function, and one beside a
    function with a recorded behavioral claim, is proved by the recipe of its accepted receipt.
    """
    references = {}; requests, units = [], []
    for module in modules:
        own = module_functions(module, root)
        twice = set(own) & set(references)
        require(not twice, 'two modules define ' + ', '.join(sorted(twice)))
        references.update(own)
        changed = []
        for fid, reference in own.items():
            if only and fid not in only or fid in ledger.get('dead_code_functions', {}) or fid in ledger.get('behavioral_functions', {}):
                continue
            item, _, _ = recipe(fid, ledger, root)
            if item['source'] != reference or item['source_sha256'] != sha256(names.read_source(root, reference)):
                changed.append(fid)
        node = changed[0].split('_')[0] if changed else None
        behavioral = any(fid.startswith(str(node)) for fid in ledger.get('behavioral_functions', {}))
        if len(changed) > 1 and node != 'resident' and not behavioral:
            units.append(one_unit(changed, references, ledger, root))
            continue
        taken = set()
        for fid in changed:
            item, proof, unit = recipe(fid, ledger, root)
            reference = references[fid]
            if unit is None or not any(unit.get(key) for key in ('natural_interval', 'object_groups', 'member_sources', 'per_member_profiles')):
                requests.append(dict(id=fid, source=reference, canonical_ref=reference, profiles=[profile(fid, proof)],
                                     replace_canonical=True, extra_libraries=libraries(proof),
                                     **({'owned_code_data': True} if item['state'] == 'FUNCTION_WITH_DATA_MATCH' else {}),
                                     **({'per_member_profiles': True} if unit and unit.get('per_member_profiles') else {})))
                continue
            entry = unit['id']
            if entry in taken:continue
            taken.add(entry)
            members = [x for x in unit.get('member_sources') or {} if x != entry]
            require(set(members) | {entry} <= set(own), 'functions proved together must stand in one module: ' + entry)
            natural = (unit.get('natural_interval') or {}).get('interval')
            own_profiles = proof['compiler'].get('member_profiles', {})
            units.append(dict(fid=entry, path=references[entry], profiles=[profile(entry, proof)], replace_canonical=True,
                              owned_code_data=ledger['functions'][entry]['state'] == 'FUNCTION_WITH_DATA_MATCH',
                              member_sources={x: references[x] for x in members},
                              natural_interval='0x%X..0x%X' % tuple(natural) if natural else None,
                              allow_gaps=natural is None and unit['verification_policy'].startswith('Every compact'),
                              object_groups=unit.get('object_groups'), per_member_profiles=bool(unit.get('per_member_profiles')),
                              member_profiles={x: own_profiles[x] for x in members if own_profiles.get(x, profile(entry, proof)) != profile(entry, proof)},
                              with_m_lib='m.lib' in libraries(proof),
                              canonical_refs={x: references[x] for x in (entry, *members)}))
    unknown = set(only) - set(references)
    require(not unknown, 'not in these modules: ' + ', '.join(sorted(unknown)))
    return requests, units, references


def verify(requests, units, **options):
    """Reports of all functions, by id, each linked with the new sources of the others."""
    from check_unit import rewritten_sources
    new = {r['id']: r['canonical_ref'] for r in requests}
    for unit in units:new.update(unit['canonical_refs'])
    with rewritten_sources(new):
        return _verify(requests, units, **options)


def _verify(requests, units, **options):
    from check_function import check_many
    from check_unit import check
    reports = {r['id']: r for r in check_many(requests, **options)} if requests else {}
    promote = options.pop('promote_equal', True)
    for unit in units:
        report = check(**unit, promote_equal=promote, **options)[0]
        for fid in unit['canonical_refs']:
            member = next((m for m in report['members'] if m['id'] == fid), None)
            reports[fid] = dict(member or report, id=fid, verdict=member['verdict'] if member and report['verdict'] == 'EQUAL' else report['verdict'],
                                reason=(member or {}).get('reason') or report.get('reason'))
    return reports


def complete_objects(ledger, references, changed, root=ROOT):
    """Objects with unreachable code whose registered unit contains a function that changed."""
    from dead_code_promotion import records
    found = []
    for fid, record in records(root).items():
        accepted = ledger.get('dead_code_functions', {}).get(fid)
        if accepted is None:continue
        receipt = json.loads((root / record['receipt']['path']).read_bytes())
        reference = references.get(fid)
        rewritten = reference and accepted['source_sha256'] != sha256(names.read_source(root, reference))
        if rewritten or changed & {m['id'] for m in receipt['ordered_members']}:
            found.append(fid)
    return found


def describe(report):
    line = '%s %s' % (report['id'], report['verdict'])
    if report['verdict'] == 'EQUAL':
        return line
    difference = report.get('normalized_first_difference')
    line += ' expected %s bytes, compiled %s, first difference %s' % (
        report.get('expected_length'), report.get('actual_length'), hex(difference['offset']) if difference else 'none')
    details = [report.get('reason'), report.get('unit_blocker')]
    details += [f['text'] for f in report.get('compiler_feedback') or ()]
    details += [json.dumps(i)[:300] for i in (report.get('relocation_issues') or ())[:4]]
    return line + ''.join('\n    ' + str(d)[:900] for d in details if d)


def retire(before, references, root=ROOT):
    """Move the files whose only function now stands in a module."""
    from recovery_state import recovery
    now = {item['source'].partition('#')[0] for kind in ('functions', 'behavioral_functions', 'dead_code_functions', 'mixed_source_objects')
           for item in recovery().get(kind, {}).values()}
    moved = []
    for fid, old in before:
        if fid not in references or '#' in old or old in now or not (root / old).is_file():continue
        target = root / 'to_delete' / 'replaced-by-modules' / old
        target.parent.mkdir(parents=True, exist_ok=True)
        (root / old).replace(target)
        moved.append((old, references[fid]))
    if moved:
        manifest = root / 'to_delete' / 'MANIFEST.md'
        text = manifest.read_text(encoding='utf-8') if manifest.exists() else (
            '# Retired files\n\nKept until the owner removes them. No tool reads this folder.\n\n'
            '## One-function sources replaced by modules\n\nBelow `replaced-by-modules/`; the same bytes are proved from the module.\n\n')
        manifest.write_text(text + ''.join('- `%s` -> `%s`\n' % row for row in moved), encoding='utf-8', newline='\n')
    return moved


def bring_back(moved, root=ROOT):
    """Undo ``retire`` when the publication is rolled back."""
    manifest = root / 'to_delete' / 'MANIFEST.md'
    for old, reference in moved:
        (root / 'to_delete' / 'replaced-by-modules' / old).replace(root / old)
        text = manifest.read_text(encoding='utf-8')
        manifest.write_text(text.replace('- `%s` -> `%s`\n' % (old, reference), ''), encoding='utf-8', newline='\n')


def publish(modules, *, only=(), check=False):
    from check_function import LEDGER, recovery, regression_receipt
    from recovery_transaction import replacement_scope
    from consumer_rebinding import provider_batch
    import census
    import dead_code_promotion
    started = time.time()
    def say(text):print('%6.0f s  %s' % (time.time() - started, text), flush=True)
    ledger = recovery()
    before = [(fid, item['source']) for kind in ('dead_code_functions', 'functions') for fid, item in ledger.get(kind, {}).items()]
    requests, units, references = plan(modules, ledger, only)
    changed = {r['id'] for r in requests} | {fid for u in units for fid in u['canonical_refs']}
    new = {fid: references[fid] for fid in references if not only or fid in only}
    whole = complete_objects(ledger, new, changed)
    if not changed and not whole:
        say('nothing to publish')
        return 0
    with snapshot():
        reports = verify(requests, units, isolated=True)
        for fid in whole:
            try:
                dead_code_promotion.reproduce(ROOT, fid, new)
                reports.setdefault(fid, dict(id=fid, verdict='EQUAL'))
            except FormatError as error:
                reports[fid] = dict(id=fid, verdict='DIFFER', reason=str(error))
    for report in reports.values():say(describe(report))
    if any(r['verdict'] != 'EQUAL' for r in reports.values()):return 1
    if check:return 0
    # The observed declarations come from every file of src/, so the waiting modules belong to them.
    run([sys.executable, str(ROOT / 'tools/type_evidence.py'), '--write'], cwd=ROOT, check=True, capture_output=True)
    gate = regression_receipt()
    say('gate passed (%s)' % gate['tier'])
    moved = []
    def replay():
        # The transaction restores what it wrote only when nothing else touched it since.
        written = []
        try:
            for fid in whole:written.append(dead_code_promotion.refresh(ROOT, fid, new, gate))
            say('published %d functions, replaying the canonical state' % len(reports))
            census.derive(ROOT, promotion_evidence=True)
        except BaseException:
            for saved in reversed(written):dead_code_promotion.restore(saved)
            bring_back(moved)
            raise
    with snapshot(), replacement_scope(ROOT, LEDGER, replay):
        try:
            with provider_batch(ROOT, LEDGER):
                verify(requests, units, regression=gate)
                current = recovery()['functions']
                require(all(current[fid]['source'] == references[fid] for fid in changed), 'a function was not published')
                # The replay must see the tree as it will stay: a replaced file is no source any more.
                moved.extend(retire(before, references))
        except BaseException:
            bring_back(moved)
            raise
    moved += retire(before, references)  # complete objects, which the replay published
    say('done; %d replaced files moved to to_delete/' % len(moved))
    return 0


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('modules', nargs='+')
    parser.add_argument('--check', action='store_true', help='compare with the executable and write nothing canonical')
    parser.add_argument('--only', nargs='+', default=(), metavar='ID')
    args = parser.parse_args(argv)
    try:
        return publish(args.modules, only=args.only, check=args.check)
    except (FormatError, OSError, ValueError) as error:
        print('REFUSED: ' + str(error), file=sys.stderr)
        return 2


if __name__ == '__main__':
    sys.exit(main())
