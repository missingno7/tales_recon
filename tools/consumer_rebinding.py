"""Rebind consumer facts only across identical exact compiler results.

DATA proofs are replayed by data_providers.verify; their embedded hashes are
never patched. A replacement scope journals the source, C proof, facts, recipes,
DATA proofs and ledger together, and commits only after strict canonical replay.
"""
from contextlib import contextmanager
from contextvars import ContextVar
from copy import deepcopy
import json
from pathlib import Path

from common import FormatError, require, sha256, json_bytes
from repo_paths import active_files

_INDEX = ContextVar('canonical_consumer_pin_index', default=None)


def result_identity(proof):
    comparison = proof.get('comparison', {})
    code = comparison.get('code_comparison', comparison)
    object_hash = proof.get('object_hash')
    require(isinstance(object_hash, str) and len(object_hash) == 64,
            'consumer rebinding needs a complete compiler object hash')
    require(comparison.get('verdict') == code.get('verdict') == 'EQUAL' and
            comparison.get('relocation_equal') is True and not comparison.get('relocation_issues'),
            'consumer rebinding requires an exact comparison and relocation proof')
    normalized = code.get('normalized_sha256')
    require(normalized and normalized == code.get('expected_sha256') and
            code.get('actual_length') == code.get('expected_length') and code.get('actual_length') is not None,
            'consumer rebinding needs a complete normalized comparison hash')
    owned = comparison.get('owned_code_data')
    if proof.get('state') == 'FUNCTION_WITH_DATA_MATCH':
        require(owned and owned == proof.get('data_ownership') and
                owned.get('actual_tail_sha256') == owned.get('expected_tail_sha256') and
                owned.get('actual_tail_sha256'), 'consumer rebinding needs an exact owned DATA tail')
    else:
        require(proof.get('state') == 'FUNCTION_CODE_MATCH' and not owned,
                'unsupported consumer replacement proof class')
    # The object hash must exist but is not compared: a module compile unit declares a
    # different set of externs, which changes the Aztec object's symbol metadata while the
    # CODE bytes, relocation targets, extent and owned tail - what a pin's evidence rests
    # on - stay identical.
    # Live comparisons use tuples for target coordinates; retained JSON proofs
    # load those same coordinates as lists. Compare their JSON representation,
    # preserving every relocation field and value rather than Python types.
    relocations = json.loads(json_bytes(proof.get('relocation_proof')))
    # A DATA cell may be spelled as a symbol of its own in one source and as a field of a
    # record in the other: symbol and addend differ, the address they resolve to must not.
    for row in relocations or []:
        target = row.get('identity') or {}
        if row.get('kind') in ('A4_D16_SYMBOL', 'HUNK_RELOCATION') and target.get('hunk') == 1:
            row['identity'] = {key: target.get(key) for key in ('hunk', 'offset')}
    return (normalized, proof.get('state'), proof.get('evidence_extent'),
            code['actual_length'], comparison.get('actual_length'), owned, relocations)


def require_identical(old, new):
    require(result_identity(old) == result_identity(new),
            'consumer rebinding refused: compiled result differs (normalized CODE, extent, tail or bindings)')


def result_digest(proof):
    return sha256(json_bytes(result_identity(proof)))


def covers(item, digest):
    """True when a receipt that pinned ``digest`` still speaks about this canonical source.

    ``equal_sources`` lists earlier accepted sources of the same function whose exact result was
    identical: the same CODE, the same literal tail and the same address behind every reference.
    A unit linked with the earlier text therefore has the same bytes with the present one.
    The strict replay compares every row with the present proof (``check_equal_sources``).
    """
    return digest is not None and (item.get('source_sha256') == digest or digest in item.get('equal_sources', {}))


def check_equal_sources(item, proof):
    rows = item.get('equal_sources', {})
    require(isinstance(rows, dict) and item['source_sha256'] not in rows, 'malformed list of equal sources')
    if rows:
        result = result_digest(proof)
        require(all(value == result for value in rows.values()), 'an equal source had another compiled result')


def with_equal_sources(item, prior, old, new):
    """The new ledger item, with the prior source as one more source of the same result."""
    require_identical(old, new)
    rows = {**prior.get('equal_sources', {}), prior['source_sha256']: result_digest(new)}
    rows.pop(item['source_sha256'], None)
    return {**item, 'equal_sources': rows} if rows else item


QUOTED = 'evidence/quoted-sources/'


def quoted_text(root, item, raw):
    """The text in which the DATA providers look for the bounds they quote.

    A provider, or a curated note on storage, quotes statements of an accepted source, letter by letter. When a readable module
    replaces that source with an identical compiled result, the statements still prove what they
    proved. So the earlier text is kept with its digest, and is used only while the ledger lists
    it among the equal sources of the function; the strict replay compares those results.
    """
    if not item.get('equal_sources'):return raw
    from repo_paths import canonical_path
    path = canonical_path(root, QUOTED + Path(item['proof']).stem + '.json')
    if not path.is_file():return raw
    row = json.loads(path.read_bytes()); text = row['text'].encode('ascii')
    require(set(row) == {'source_sha256', 'text'} and sha256(text) == row['source_sha256'], 'quoted source changed')
    require(covers(item, row['source_sha256']), 'quoted source is not an equal source of ' + Path(item['proof']).stem)
    return text


def pins(node):
    """[(key of a digest, path it speaks about)] of one record."""
    rows = [(key, node.get(key[:-7])) for key in node if key.endswith('_sha256')]
    if 'sha256' in node:rows.append(('sha256', node.get('fact')))
    return [(key, path) for key, path in rows if isinstance(path, str) and isinstance(node[key], str)]


def nodes(value):
    if isinstance(value, dict):
        yield value
        for child in value.values(): yield from nodes(child)
    elif isinstance(value, list):
        for child in value: yield from nodes(child)


class PinIndex:
    """One corpus scan per replacement batch; subsequent visits follow edges."""
    def __init__(self, root):
        self.root = Path(root).resolve()
        self.documents = {}; self.raw_hashes = {}; self.pairs = {}; self.references = {}
        self.batch = None  # providers of a whole batch (``provider_batch``)
        self.gone = set()  # digests of documents and proofs that batch replaced
        for folder in ('evidence', 'recovery', 'docs'):
            for path in active_files(self.root / folder, '.json'):
                name = path.relative_to(self.root).as_posix()
                # The specimens hold linked bytes; boundary_refresh captures those of a new proof again.
                if name in ('recovery/ledger.json', 'evidence/contributions/compiled.json'): continue
                raw = path.read_bytes()
                self.documents[name] = json.loads(raw)
                self.raw_hashes[name] = sha256(raw)
                self.index(name)

    def index(self, name):
        for group in (self.pairs, self.references):
            for paths in group.values(): paths.discard(name)
        for node in nodes(self.documents[name]):
            pair = (node.get('source_sha256'), node.get('proof_sha256'))
            if all(isinstance(v, str) for v in pair):self.pairs.setdefault(pair, set()).add(name)
            for _, path in pins(node):self.references.setdefault(path, set()).add(name)

    def changes(self, prior, new):
        old_pair = (prior['source_sha256'], prior['proof_sha256'])
        pair = (new['source_sha256'], new['proof_sha256'])
        changed = {}
        for name in sorted(self.pairs.get(old_pair, ())):
            # Canonical DATA proofs must be regenerated. Other canonical proof
            # classes need an explicit producer, never a patched receipt.
            if name.startswith('recovery/proofs/'):
                if name.startswith('recovery/proofs/data/'):continue
                require(name == prior['proof'], 'no consumer-proof producer for ' + name)
                continue
            value = deepcopy(self.documents[name])
            for node in nodes(value):
                if (node.get('source_sha256'), node.get('proof_sha256')) == old_pair:
                    node.update(source_sha256=pair[0], proof_sha256=pair[1])
                    if node.get('source') == prior['source']:node['source'] = new['source']
            changed[name] = value
        return self.propagate(changed)

    def propagate(self, changed):
        """``changed`` and every document that pins one of them, with the new digests."""
        # Rebind path+digest edges, including producer member fact hashes and
        # facts which name independently typed target facts. Iterate only the
        # affected closure. A cycle or unknown digest fails closed.
        pending = list(changed)
        steps = 0
        while pending:
            name = pending.pop(0); steps += 1
            require(steps <= max(100, len(self.documents)*4), 'cyclic fact digest dependencies')
            digest = sha256(json_bytes(changed[name]))
            for consumer in sorted(self.references.get(name, ())):
                if consumer.startswith('recovery/proofs/data/'):continue
                require(not consumer.startswith('recovery/proofs/'), 'no consumer-proof producer for ' + consumer)
                value = deepcopy(changed.get(consumer, self.documents[consumer])); touched = False
                for node in nodes(value):
                    for key, path in pins(node):
                        if path == name and node[key] != digest:
                            require(node[key] in (self.raw_hashes[name], sha256(json_bytes(self.documents[name]))),
                                    'fact digest was already stale: ' + consumer)
                            node[key] = digest; touched = True
                if touched:
                    if 'members' in value and 'cache_key' in value and 'prefixes' in value:
                        from data_providers import batch_key
                        value['cache_key'] = batch_key(value)
                    changed[consumer] = value; pending.append(consumer)
        return changed

    def naming(self, providers):
        """The providers whose proof names a digest that is gone."""
        return {ident for ident, item in providers.items() if self.gone & self.digests(item['proof'])}

    def digests(self, name):
        """Every string of a document that may be a digest."""
        def walk(value):
            if isinstance(value, dict):
                for child in value.values():yield from walk(child)
            elif isinstance(value, list):
                for child in value:yield from walk(child)
            elif isinstance(value, str) and len(value) == 64:yield value
        return set(walk(self.documents[name]))

    def committed(self, artifacts):
        for path, raw in artifacts.items():
            name = Path(path).relative_to(self.root).as_posix()
            if name in self.documents:
                self.documents[name] = json.loads(raw);self.raw_hashes[name] = sha256(raw);self.index(name)


@contextmanager
def pin_scope(root):
    current = _INDEX.get()
    if current is not None:
        require(current.root == Path(root).resolve(), 'consumer pin scope belongs to another repository')
        yield current;return
    # Index lazily: ordinary publications with no prior canonical entry do not
    # need any corpus scan.
    token = _INDEX.set(PinIndex(root))
    try:yield _INDEX.get()
    finally:_INDEX.reset(token)


@contextmanager
def provider_batch(root, ledger_path):
    """Replay the DATA providers of a whole batch of replacements once, at its end."""
    with pin_scope(root) as index:
        index.batch = set()
        try:
            yield index
            refresh_providers(Path(root).resolve(), Path(ledger_path).resolve(), index)
        finally:index.batch = None


def refresh_selector_writers(root, ledger, index, blob, model, analysis):
    """The list of every source line that writes the palette callback index, after sources moved."""
    import data_provider_selector as selectors
    if selectors.FACT not in index.documents:return {}
    measured = selectors.derive(root, blob, model, analysis, ledger)
    if measured == index.documents[selectors.FACT]:return {}
    return index.propagate({selectors.FACT: measured})


def refresh_providers(root, ledger_path, index):
    """Prove the affected DATA providers again; the compiled data must be what it was."""
    from recovery_transaction import publish as stage, digest
    import census
    import data_providers
    from evidence_snapshot import isolated_verification
    from validation_memo import scope
    from game_image import game
    from names import read_source
    affected = set(index.batch)
    if not affected:return
    ledger = json.loads(ledger_path.read_bytes())
    with census.advisory_image():blob,model,_ = game()
    analysis = json.loads((root/'evidence/functions/ledger.json').read_bytes())
    changed = refresh_selector_writers(root, ledger, index, blob, model, analysis)
    if changed:
        index.gone.update(index.raw_hashes[name] for name in changed)
        artifacts = {root/name:json_bytes(value) for name,value in changed.items()}
        stage(root, ledger_path, artifacts, ledger, digest(ledger_path));index.committed(artifacts)
        for ident, item in ledger.get('data_providers', {}).items():
            if item['fact'] in changed or index.documents[item['fact']]['producer']['batch'] in changed:affected.add(ident)
    # Strict pre-state + unchanged exact compiler results retain the
    # canonical accepted set. The final strict replay validates all
    # canonical functions and DATA proofs before this journal commits.
    promotions = [dict(id=fid) for fid in ledger['functions']]
    providers = ledger.get('data_providers', {}); rounds = 0
    affected |= index.naming(providers)
    while affected:
        # A proof may name the proof of another provider, so the next round takes those that name a new one.
        rounds += 1;require(rounds <= 8, 'cyclic DATA provider proofs')
        refreshed = {}; waiting = {}; prior = {ident: dict(providers[ident]) for ident in affected}
        # Nothing is written in the loop, so the inputs are hashed before and after it, not for every provider.
        with isolated_verification(root), scope(root):
            for ident in sorted(affected):
                item = providers[ident]
                fact = json.loads((root/item['fact']).read_bytes())
                previous = json.loads((root/item['proof']).read_bytes())
                try:report = data_providers.verify(root,blob,model,analysis,ledger,promotions,fact,read_source(root,item['source']),None)
                except FormatError as error:
                    # It may rest on a provider of this round, whose new proof is not written yet.
                    waiting[ident] = error
                    continue
                for key in ('object_sha256','actual_sha256','source_sha256','original','sections','symbols',
                            'relocation_bindings','original_relocations','candidate_relocations','data_hex','owned_literals'):
                    require(previous['comparison'].get(key) == report.get(key), 'DATA compiled result changed during consumer rebinding: '+ident+' '+key)
                raw = json_bytes(dict(fact=fact,comparison=report,regression=previous['regression']));refreshed[root/item['proof']] = raw
        moved = {}; facts = {}; index.gone = set()
        for ident in sorted(affected - set(waiting)):
            digest_now = sha256(refreshed[root/providers[ident]['proof']])
            if digest_now == prior[ident]['proof_sha256']:continue
            moved[prior[ident]['proof_sha256']] = ident;providers[ident]['proof_sha256'] = digest_now
        for ident in moved.values():
            for name, value in index.changes(prior[ident], providers[ident]).items():
                index.gone.add(index.raw_hashes[name]);facts[name] = value;index.documents[name] = value
        artifacts = {**refreshed, **{root/name: json_bytes(value) for name, value in facts.items()}}
        if not moved:
            if waiting:raise next(iter(waiting.values()))
            break
        stage(root, ledger_path, artifacts, ledger, digest(ledger_path));index.committed(artifacts)
        index.gone |= set(moved)
        affected = set(waiting) | index.naming(providers) | {ident for ident, item in providers.items()
            if item['fact'] in facts or index.documents[item['fact']]['producer']['batch'] in facts}


def publish(root, ledger_path, artifacts, ledger, prior, new_proof):
    """Publish a replacement and replay its affected typed DATA providers."""
    from recovery_transaction import publish as stage, digest, replacement_scope
    import census
    root = Path(root).resolve();ledger_path = Path(ledger_path).resolve()
    old = json.loads((root / prior['proof']).read_bytes())
    require(old.get('source') == prior['source'] and old.get('source_sha256') == prior['source_sha256'], 'old canonical source binding changed')
    require(sha256((root / prior['proof']).read_bytes()) == prior['proof_sha256'], 'old canonical proof changed')
    ledger['functions'][new_proof['id']] = with_equal_sources(ledger['functions'][new_proof['id']], prior, old, new_proof)
    with replacement_scope(root, ledger_path, lambda:census.derive(root, promotion_evidence=True)) as replacement, pin_scope(root) as index:
        if '#' in new_proof['source']:
            from names import source_path
            replacement.snapshot([source_path(root,new_proof['source'])])
        changed = index.changes(prior, ledger['functions'][new_proof['id']])
        affected = set()
        pinned_proofs = index.pairs.get((prior['source_sha256'], prior['proof_sha256']), set())
        for ident, item in ledger.get('data_providers', {}).items():
            fact = changed.get(item['fact'], index.documents[item['fact']])
            if item['proof'] in pinned_proofs or item['fact'] in changed or fact['producer']['batch'] in changed:affected.add(ident)
        combined = dict(artifacts)
        quoted = root / QUOTED / (Path(prior['proof']).stem + '.json')
        curated = index.documents.get('recovery/storage_curation.json', {})
        if not quoted.is_file() and (any(name.startswith('evidence/data-providers/') for name in pinned_proofs) or
                                     any(node.get('source') == prior['source'] for node in nodes(curated))):
            from names import read_source, source_path
            text = read_source(root, prior['source'], names_root=None) if source_path(root, prior['source']).is_file() else b''
            # Without the earlier text a provider has to find its quotations in the new one, or refuses.
            if sha256(text) == prior['source_sha256']:
                combined[quoted] = json_bytes(dict(source_sha256=prior['source_sha256'], text=text.decode('ascii')))
        combined.update({root/name:json_bytes(value) for name,value in changed.items()})
        index.gone.update([prior['proof_sha256'], prior['source_sha256'], *(index.raw_hashes[name] for name in changed)])
        transaction = stage(root, ledger_path, combined, ledger, digest(ledger_path))
        index.committed(combined)
        # Alone, a replacement proves its providers at once; in a batch they wait for its end.
        if index.batch is not None:index.batch |= affected
        else:
            index.batch = affected
            try:refresh_providers(root, ledger_path, index)
            finally:index.batch = None
        return transaction
