#!/usr/bin/env python3
"""A TU cluster verdict may only say EXACT for bytes it actually measured.

Journal defect: `tu_decls.py --cluster main:fn_80170E7C --score` printed
`joined TU: EXACT` while `fn_80170E7C` (1,716 B) had no source and only its 100 B
matched sibling was compiled. The verdict was computed over `present` members only, so
"EXACT" meant "exact among the members we could measure", not "exact".
"""
from __future__ import annotations

import io
import contextlib

import tu_decls


def _report(missing: list[str], all_exact: bool = True) -> dict:
    return {
        "cluster": "main:fn_80170E7C",
        "units": ["main:fn_80170E7C", "main:fn_80171594"],
        "source": "/tmp/x.c",
        "missing": missing,
        "scored": ["main:fn_80171594"] if missing else ["main:fn_80170E7C", "main:fn_80171594"],
        "conflicts": [],
        "classes": {},
        "fatal": False,
        "recipes": [],
        "recipe_conflict": False,
        "score": {"compiled": True, "all_exact": all_exact, "exact": 1, "total": 1,
                  "text_len": 100, "want_len": 100,
                  "members": [{"unit": "fn_80171594", "bytes": 100, "pct": 100.0,
                               "exact": True}]},
        "unmeasured": [{"unit": "main:fn_80170E7C", "bytes": 1716}] if missing else [],
    }


def check_phantom_exact_is_refused():
    """A cluster with an unmeasured member must not print EXACT or 'closed'."""
    rep = _report(["main:fn_80170E7C"])
    verdict = tu_decls.verdict(rep)
    assert "EXACT" not in verdict, f"phantom win survived: {verdict!r}"
    assert "fn_80170E7C" in verdict, f"the unmeasured member is not named: {verdict!r}"
    assert "1716" in verdict.replace(",", ""), f"the unmeasured bytes are not priced: {verdict!r}"
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        tu_decls.show(rep)
    printed = buf.getvalue()
    assert "joined TU: EXACT" not in printed, f"--score still prints a phantom win:\n{printed}"
    assert "fn_80170E7C" in printed


def check_full_coverage_can_be_exact():
    """The same cluster with every member measured still reports EXACT (no over-refusal)."""
    verdict = tu_decls.verdict(_report([]))
    assert verdict.strip() == "EXACT", verdict


def check_not_exact_still_says_so():
    verdict = tu_decls.verdict(_report([], all_exact=False))
    assert "EXACT" != verdict.strip(), verdict
    assert "0/1" in verdict or "1/1" in verdict, verdict
