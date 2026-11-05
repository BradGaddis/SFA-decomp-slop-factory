#!/usr/bin/env python3
"""Sweep a candidate source over the recipe grid for one unit and report exact hits.

The recipe is four axes and every one of them has decided a unit on this project:
compiler, optimiser level, `-opt` sub-option and `-schedule`.  Trying them by hand wastes
a wave, so this walks the grid and prints only the recipes whose object equals retail in
every section and whose defined text symbols match.

    python3 tools/w_gd_try.py main:fn_80184FD0 /var/tmp/w_gd/b2.c
    python3 tools/w_gd_try.py main:fn_80184FD0 cand.c --grid quick
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
from unit_sections import _defined_text, compare  # noqa: E402

COMPILERS = ["GC/2.6", "GC/1.3", "GC/1.2.5n", "GC/1.0", "GC/1.3.2"]
FLAGS = [["-O4,p"], ["-O3,p"], ["-O2,p"], ["-O1,p"], ["-O4,s"], ["-O3,s"], ["-O2,s"],
         ["-O4,p", "-opt", "nopropagation"], ["-O3,p", "-opt", "nopropagation"],
         ["-O2,p", "-opt", "nopropagation"], ["-O4,p", "-opt", "off"]]
QUICK = [["-O4,p"], ["-O2,p"], ["-O4,s"]]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--grid", default="full")
    ap.add_argument("--compilers", nargs="*", default=None)
    a = ap.parse_args(argv)
    unit = a.unit
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = M.unit_paths(module, stem)["retail"]
    want = _defined_text(retail)
    ccs = a.compilers or COMPILERS
    fls = QUICK if a.grid == "quick" else FLAGS
    src = Path(a.source)
    obj = Path("/var/tmp/w_gd/try") / (src.stem + ".o")
    hits, near = [], []
    for cc in ccs:
        for fl in fls:
            flags = list(fl)
            ok, log = M.build(src, obj, cc, flags)
            if not ok:
                continue
            diff = compare(module, stem, obj, retail)
            got = _defined_text(obj)
            pct = M.score(module, stem, obj).get("pct", 0.0)
            if not diff and want == got:
                hits.append((cc, fl))
                print(f"EXACT {cc} {fl}")
            else:
                near.append((pct, cc, fl, diff))
    if not hits:
        near.sort(key=lambda r: -r[0])
        for pct, cc, fl, diff in near[:4]:
            print(f"  {pct:6.2f}% {cc} {fl}  {diff}")
    return 0 if hits else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
