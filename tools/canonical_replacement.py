"""Replace a canonical source by one with an identical exact result, or change nothing.

Receipts of other functions name the source hashes they were linked with. They are not proved
again: ``consumer_rebinding`` accepts a replacement only when the compiled result is the same as
before - CODE, literal tail and the address behind every reference - and keeps the earlier hash in
``equal_sources``. The strict canonical replay runs before the transaction commits, and a failure
restores the prior ledger, proofs, facts and sources.
"""
from analysis_support import ROOT
from names import source_path


def replace(fid, write, *, regression=None):
    """Run ``write(regression)``, the replacement promotion, inside a recoverable transaction."""
    import check_function
    from recovery_transaction import replacement_scope
    from consumer_rebinding import pin_scope
    import census
    prior = check_function.recovery()['functions'][fid]
    if regression is None:regression = check_function.regression_receipt()
    with replacement_scope(ROOT, check_function.LEDGER, lambda:census.derive(ROOT, promotion_evidence=True)) as transaction, pin_scope(ROOT):
        transaction.snapshot([source_path(ROOT, prior['source'])])
        return write(regression)
