#!/usr/bin/env python3
"""DEFECT #2264: `experiment` wrote scores into a hash column and counted regressions.

Measured on `auto249_234343` (pass 7): every piece trial stored its objective JSON
("[0, 0, 54.17, ...]") in `candidate_try.src_sha1` because `body_sweep.one()` returns a
`path` but no `sha1`.  The same pass marked a 54.65 -> 53.76 body "improved" because it
lost one residual block: the old test was a columnwise `any(delta > 0)`, and `objective`
puts size/bag and seq ahead of `-blocks`.  `factory_pass_read._seeders` then reported six
unchanged replay bodies as "published".  These cases pin both halves of the fix.
"""
from __future__ import annotations

import hashlib


def _row(**kw):
    """A measured-body row with every field `cand_search.objective` reads."""
    base = {"size_equal": 0, "multiset_equal": 1, "seq_exact": 0.0,
            "folded_exact": 0.0, "residual_blocks": 0, "section_gap": 0,
            "built": 1, "installable": 0}
    base.update(kw)
    return base


def check_trial_sha1_never_stores_an_objective():
    """A provenance column must be empty, not a score, when no body hash is available."""
    import handlers.candidate as HC
    import paths

    # The exact defect: a row with an objective and no sha/path used to store the score.
    assert HC.trial_sha1({"objective": [0, 0, 54.17]}) == ""
    assert HC.trial_sha1({"objective": [0, 0, 54.17], "path": ""}) == ""
    # No body on disk is an honest empty hash, never an exception.
    assert HC.trial_sha1({"path": "scratch/does-not-exist.c"}) == ""
    # An explicit sha always wins.
    assert HC.trial_sha1({"sha1": "deadbeef", "path": "ignored.c"}) == "deadbeef"
    # A real body is hashed from its bytes, the same way cand_store/body_sweep do.  The
    # fixture lives under the project tree because `trial_sha1` resolves against ROOT.
    rooted = paths.ROOT / "scratch" / "tmp" / "tests" / "sha1probe.c"
    rooted.parent.mkdir(parents=True, exist_ok=True)
    body_text = "int f(void) { return 0; }\n"
    rooted.write_text(body_text)
    try:
        got = HC.trial_sha1({"path": str(rooted.relative_to(paths.ROOT))})
    finally:
        rooted.unlink(missing_ok=True)
    assert got == hashlib.sha1(body_text.encode()).hexdigest(), got


def check_a_seq_regression_with_fewer_blocks_is_not_improved():
    """The measured case: losing one residual block does not outrank a seq loss."""
    import handlers.candidate as HC

    base = _row(seq_exact=54.65, folded_exact=54.65, residual_blocks=91)
    trial = _row(seq_exact=53.76, folded_exact=53.76, residual_blocks=90)

    # The old rule: elementwise any(delta > 0) is True only on the -blocks column.
    import cand_search as CS
    b, t = CS.objective(base), CS.objective(trial)
    delta = [x - y for x, y in zip(t, b)]
    assert any(v > 0 for v in delta), delta
    # The fixed rule compares lexicographically, and seq outranks -blocks.
    assert HC.trial_improved(trial, b, None) is False
    # A real seq gain still counts.
    better = _row(seq_exact=54.66, folded_exact=54.66, residual_blocks=91)
    assert HC.trial_improved(better, b, None) is True


def check_a_tie_against_the_ledger_is_not_an_improvement():
    """#2261: the ledger is the baseline, so beating a stale in-call base is not a gain."""
    import handlers.candidate as HC
    import cand_search as CS

    prior = _row(size_equal=1, multiset_equal=1, seq_exact=100.0,
                 folded_exact=100.0, residual_blocks=0)
    stale_base = _row(seq_exact=80.0, folded_exact=80.0, residual_blocks=10)
    tie = dict(prior)  # rebuilds the already-published body, measures 100 again

    assert CS.objective(tie) == CS.objective(prior)
    assert HC.trial_improved(tie, CS.objective(stale_base), CS.objective(prior)) is False
    # Strictly beating the ledger IS an improvement, even with no in-call base.
    lifted = _row(size_equal=1, multiset_equal=1, seq_exact=100.0,
                  folded_exact=100.0, residual_blocks=0, section_gap=0)
    assert HC.trial_improved(lifted, None, CS.objective(stale_base)) is True


def check_only_a_built_body_can_be_improved_and_an_install_always_counts():
    import handlers.candidate as HC

    worse = _row(seq_exact=1.0, folded_exact=1.0, residual_blocks=999, built=1)
    base_obj = (1, 1, 100.0, 100.0, 0, 0)
    assert HC.trial_improved(worse, base_obj, None) is False
    # An install is a real event even when the tuple cannot beat the ledger.
    installed = _row(seq_exact=1.0, installable=1)
    assert HC.trial_improved(installed, base_obj, base_obj) is True
    # A body that did not compile never counts.
    broken = _row(seq_exact=100.0, built=0)
    assert HC.trial_improved(broken, None, None) is False


def check_experiment_writes_the_helpers_not_the_old_fallbacks():
    from pathlib import Path

    src = (Path(__file__).resolve().parents[2] / "tools" / "mcp" / "handlers"
           / "candidate.py").read_text()
    assert 'row.get("sha1") or json.dumps(row.get("objective"))' not in src
    assert "trial_sha1(row)" in src
    assert "trial_improved(row, base_obj, prior_obj)" in src
    assert 'any(v and v > 0 for v in row["delta"])' not in src
