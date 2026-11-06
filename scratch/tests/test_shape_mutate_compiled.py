#!/usr/bin/env python3
"""`shape_mutate` must never let a variant that did not compile win.

`_job` reported `pct=0.0` for a source the compiler refused, which is the same number as a
source that compiled and matched nothing.  A driver that adopted `pct` unconditionally
therefore regressed six units in `w_tools_first` on variants that were never built.

The reproducer pins the two facts that make the difference visible without compiling:
`usable()` is false for a row that did not compile, and the ranking helpers drop such rows.
"""
from __future__ import annotations

import shape_mutate as S


def _row(built: bool, pct: float) -> dict:
    return {"built": built, "compiled": built, "pct": pct, "diff_words": 0,
            "text_equal": False, "src": "/dev/null", "variant": "v", "transform": "t"}


def check_uncompiled_row_is_not_usable():
    assert S.usable(_row(False, 0.0)) is False
    assert S.usable(_row(True, 0.0)) is True


def check_a_compiled_zero_beats_an_uncompiled_zero():
    """The defect: both rows read 0.0, so the driver could not tell them apart."""
    bad, good = _row(False, 0.0), _row(True, 0.0)
    assert bad["pct"] == good["pct"] == 0.0
    assert S.usable(good) and not S.usable(bad)


def check_top_variants_drops_uncompiled_rows():
    rows = [_row(False, 0.0), _row(True, 50.0)]
    rows[0]["src"] = rows[1]["src"] = __file__
    picked = S._top_variants(rows, 4)
    assert len(picked) == 1, picked
    assert picked[0][0] == "v"
