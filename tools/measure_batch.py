#!/usr/bin/env python3
"""Batch measurement that always goes through the install path (and the object cache).

`body_sweep` is the sweep front-end; this is the compact one a lane calls in code while
iterating: N bodies x M recipes in one call, one row per cell, with the install predicate and
the residual classes, and no silent loss of a cell that failed.

    python3 tools/measure_batch.py --unit m9:fn_12_156AC --src a.c --src b.c \
        --compilers GC/1.3,GC/2.6 --flags "-O4,p"
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def measure(unit: str, srcs: list[str], compilers: list[str] | None = None,
            flagsets: list[list[str]] | None = None, post: str = "") -> dict:
    """Compile every (source, compiler, flags) cell and report the install verdict per cell."""
    import body_report as BR  # noqa: PLC0415
    import handlers.lanes as L  # noqa: PLC0415
    import unit_sections as US  # noqa: PLC0415
    from pathlib import Path as P  # noqa: PLC0415

    if not srcs:
        raise ValueError("need at least one source")
    comps = compilers or [None]
    # Split whole-string flag sets into tokens: "-sdata 0" as one element aborts mwcc with
    # `Unknown option 'sdata 0'` (body_sweep already split; this did not).
    fls = [([t for item in f for t in (str(item).split() if any(c.isspace()
           for c in str(item)) else [str(item)])] if f is not None else None)
           for f in (flagsets or [None])]
    rows = []
    for src in srcs:
        for comp in comps:
            for fl in fls:
                cell = {"src": str(src), "compiler": comp, "flags": fl, "post": post}
                try:
                    out = L.prepare_candidate(unit, str(src), comp, fl, post or "")
                except Exception as exc:  # noqa: BLE001 - a bad cell is data
                    cell.update(built=False, error=f"{type(exc).__name__}: {exc}",
                                size=None, seq_exact=None, folded_exact=None,
                                multiset_equal=False, reloc_equal=False,
                                installable=False, not_installable=["compile failed"],
                                classes={})
                    rows.append(cell)
                    continue
                cell["cached"] = bool(out.get("cached"))
                if not out.get("built"):
                    # A failed cell used to carry ONLY {built, error}: a caller ranking cells
                    # by size/seq or filtering on not_installable read an absent key as a pass
                    # (lane112 #263).
                    cell.update(built=False, error=(out.get("error") or "")[-400:],
                                size=None, seq_exact=None, folded_exact=None,
                                multiset_equal=False, reloc_equal=False,
                                installable=False, not_installable=["compile failed"],
                                classes={})
                    rows.append(cell)
                    continue
                m = BR.metrics(P(out["obj"]), P(out["retail"]))
                ok, why = US.verdict(unit, str(src), out, post or "")
                cell.update(built=True, size=m["size"], seq_exact=m["seq_exact"],
                            folded_exact=m["folded_exact"],
                            multiset_equal=m["multiset_equal"],
                            reloc_equal=(out.get("score") or {}).get("reloc_equal"),
                            installable=bool(ok), not_installable=why[:3],
                            classes=m.get("opcode_bag") or {},
                            effective_compiler=out.get("compiler"),
                            effective_flags=out.get("flags"))
                rows.append(cell)
    made = [r for r in rows if r.get("built")]
    made.sort(key=lambda r: (0 if r.get("installable") else 1,
                             0 if r.get("size", {}).get("delta") == 0 else 1,
                             -(r.get("seq_exact") or -1)))
    # `cells`/`built` used to be COUNTS while the rows lived under `ranked`, so a caller that
    # read the tool's own words as lists got `TypeError: 'int' object is not iterable`.
    # Counts are named *_count; `cells` and `rows` are the per-cell lists.
    return {"unit": unit, "cell_count": len(rows), "built_count": len(made),
            "cells": rows, "rows": rows,
            "installable": [r for r in made if r.get("installable")],
            "ranked": made, "failures": [r for r in rows if not r.get("built")],
            "cache_hits": sum(1 for r in rows if r.get("cached")),
            "grading": "install predicate first, then size equal, then seq_exact"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", action="append", required=True)
    ap.add_argument("--compilers")
    # REMAINDER: a flag value starts with a dash (`-O4,p`), which argparse reads as an
    # option; the documented `--flags "-O4,p"` invocation failed with "expected one
    # argument".
    ap.add_argument("--flags", nargs=argparse.REMAINDER)
    ap.add_argument("--post", default="")
    a = ap.parse_args(argv)
    # `--flags` is REMAINDER (a value starts with a dash), so a second `--flags` is swallowed
    # into the first list and mwcc saw "--flags". Split the remainder on the literal token.
    sets: list[list[str]] = []
    cur: list[str] = []
    for tok in (a.flags or []):
        if tok == "--flags":
            if cur:
                sets.append(cur)
            cur = []
        else:
            cur.append(tok)
    if cur:
        sets.append(cur)
    out = measure(a.unit, a.src,
                  [c for c in (a.compilers or "").split(",") if c] or None,
                  sets or None, a.post)
    print(json.dumps(out, indent=1, default=str))
    return 0 if out["installable"] else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
