#!/usr/bin/env python3
"""w_rel6: score a candidate and print the full-section verdict in one step.

`tools/unit_sections.py` splits --flags on commas, so `-O4,p` cannot be passed
through its CLI (it becomes `-O4 p`, and mwcc then looks for a file named `p`).
This wrapper takes space-separated flags, exactly like the build's recipe, calls
the installer's own prepare_candidate, and then compares every section.

    python3 tools/w_rel6_check.py m8:fn_11_1720 cand.c \
        --compiler GC/1.3 --flags "-O4,p -sdata 0 -sdata2 0" [--post "..."]

Exit 0 only when text is 100 %, relocations are equal and every section matches.
"""
from __future__ import annotations

import argparse
import shlex
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import unit_sections as US  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default="")
    ap.add_argument("--post", default="")
    a = ap.parse_args(argv)
    flags = shlex.split(a.flags) if a.flags.strip() else None
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    out = prepare_candidate(a.unit, a.source, a.compiler, flags, a.post)
    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem = "main", a.unit
    if not out.get("built"):
        print(f"{a.unit}: does not compile\n{(out.get('error') or '')[-1200:]}")
        return 1
    score = out.get("score") or {}
    retail = M.unit_paths(module, stem)["retail"]
    diff = US.compare(module, stem, Path(out["obj"]), retail)
    pct = score.get("pct") or 0.0
    if diff:
        print(f"{a.unit}: {pct:.2f}% text, sections differ: " + "; ".join(diff))
        return 1
    print(f"{a.unit}: sections match ({pct:.2f}%) reloc={score.get('reloc_equal')} "
          f"obj={out['obj']}")
    return 0 if pct >= 99.999 and score.get("reloc_equal") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
