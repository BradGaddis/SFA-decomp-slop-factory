#!/usr/bin/env python3
"""Sweep recipes for one already-written candidate source and rank them.

The per-unit recipe in config/GF7E01/unit_flags.json is the *install* recipe, not
necessarily the one that reproduces retail's block layout: mwcc's optimizer is the
thing that decides whether a conditional keeps its branch-over, so the level
(-O2/-O3/-O4, -O4,s) has to be searched like any other lever.

    python3 tools/w_asm_recipe.py --unit mb02:fn_16_1E78 --source a.c
    python3 tools/w_asm_recipe.py --unit mb02:fn_16_1E78 --source a.c --quick
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

from w_auto_b_probe import measure  # noqa: E402

COMPILERS = ["GC/1.3", "GC/1.3.2", "GC/1.2.5n", "GC/2.0", "GC/2.6"]
LEVELS = [["-O4,p"], ["-O3,p"], ["-O2,p"], ["-O4,s"], ["-O3,s"],
          ["-O4,p", "-opt", "nopropagation"], ["-O4,p", "-opt", "nocse"],
          ["-O4,p", "-opt", "nopeephole"]]
SDATA = [["-sdata", "0", "-sdata2", "0"], [], ["-sdata", "0"]]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--quick", action="store_true")
    a = ap.parse_args(argv)
    src = Path(a.source)
    comps = COMPILERS[:2] if a.quick else COMPILERS
    rows = []
    for comp in comps:
        for lv in LEVELS:
            for sd in SDATA:
                flags = lv + sd
                try:
                    r = measure(a.unit, src, comp, flags)
                except Exception as exc:  # noqa: BLE001
                    continue
                if not r.get("built"):
                    continue
                ok = (r.get("pct") == 100.0 and r.get("reloc_equal")
                      and r.get("sections_ok") and r.get("defined_ok"))
                rows.append((0 if ok else 1, r.get("words_off") or 10**9,
                             abs((r.get("cand_len") or 0) - (r.get("retail_len") or 0)),
                             comp, flags, r))
    rows.sort(key=lambda t: (t[0], t[1], t[2]))
    for ord_, off, dsz, comp, flags, r in rows[:15]:
        print(f"  {'EXACT' if ord_ == 0 else '     '} {comp:<10} {' '.join(flags):<42} "
              f"pct={r.get('pct'):<8.4g} off={r.get('words_off')} "
              f"size={r.get('cand_len')}/{r.get('retail_len')} "
              f"shape={r.get('shape')} reloc={r.get('reloc_equal')}")
    return 0 if rows and rows[0][0] == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
