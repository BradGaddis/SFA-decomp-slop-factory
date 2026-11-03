#!/usr/bin/env python3
"""w_m89_5: one candidate, every compiler, aligned diff for the best one.

    python3 tools/w_m89_5_try.py m8:fn_11_1A958 /var/tmp/w_m89_5/s/fn_11_1A958.c
    python3 tools/w_m89_5_try.py m8:... src.c --compilers GC/1.3 GC/2.6 --show 30

Default compiler set is the five mwcc builds the project carries.  Scoring goes
through handlers.lanes.prepare_candidate, so a 100 here is the installer's
preflight pct (the post chain still has to run at install time).
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DEFAULT = ["GC/1.3", "GC/1.2.5n", "GC/2.6", "GC/2.0", "GC/1.3.2"]


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--compilers", nargs="+", default=DEFAULT)
    ap.add_argument("--flags", default=None)
    ap.add_argument("--ctx", type=int, default=3)
    ap.add_argument("--show", type=int, default=25)
    a = ap.parse_args(argv)
    import m89b_score  # noqa: PLC0415

    best = None
    for c in a.compilers:
        r = m89b_score.one(a.unit, a.src, c, a.flags, "", a.ctx, 0)
        if not r.get("built"):
            print(f"  {c:12s} COMPILE FAIL")
            continue
        print(f"  {c:12s} pct={r['pct']:6.2f} words={r.get('cand_words')}/{r.get('retail_words')} "
              f"pos={r.get('pos_equal')} first@{r.get('first_diff')} reloc={r['reloc_equal']}")
        if best is None or r["pct"] > best[1]["pct"]:
            best = (c, r)
    if best:
        print(f"== best {best[0]}")
        r = m89b_score.one(a.unit, a.src, best[0], a.flags, "", a.ctx, a.show)
        m89b_score.report(r)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
