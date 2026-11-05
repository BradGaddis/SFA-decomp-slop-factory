#!/usr/bin/env python3
"""Search generated source variants of one unit for a byte-exact recipe.

The residuals in this family are ordering residuals: the same statements in a different
order, or a store written as a macro instead of an inlined function, move a load one
instruction earlier.  Hand-editing one file per idea is slower than generating the ideas,
so this takes a directory of candidate bodies, compiles each over the recipe grid, and
prints every candidate's best score with the recipe that produced it.

    python3 tools/w_gd_search.py main:fn_80189A30 /var/tmp/w_gd/variants/fn_80189A30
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
FLAGS = [["-O4,p"], ["-O3,p"], ["-O2,p"], ["-O4,s"], ["-O3,s"], ["-O2,s"],
         ["-O4,p", "-opt", "nopropagation"]]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("dir")
    ap.add_argument("--flags", nargs="*")
    a = ap.parse_args(argv)
    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem = "main", a.unit
    retail = M.unit_paths(module, stem)["retail"]
    want = _defined_text(retail)
    flags = [list(f) for f in a.flags] if a.flags else FLAGS
    obj = Path("/var/tmp/w_gd/search") / f"{stem}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    hits = 0
    for cand in sorted(Path(a.dir).glob("*.c")):
        best = (0.0, None, None, None)
        for cc in COMPILERS:
            for fl in flags:
                ok, _ = M.build(cand, obj, cc, fl)
                if not ok:
                    continue
                pct = M.score(module, stem, obj).get("pct", 0.0)
                if pct > best[0]:
                    best = (pct, cc, fl, len(M.section_bytes(obj).get(".text", b"")))
                if pct == 100.0 and not compare(module, stem, obj, retail) \
                        and _defined_text(obj) == want:
                    print(f"EXACT {cand.name} {cc} {' '.join(fl)}")
                    hits += 1
                    break
            if hits and best[0] == 100.0:
                break
        print(f"  {cand.name:28s} best {best[0]:6.2f}% {best[1]} "
              f"{' '.join(best[2] or [])} {best[3]}B")
    return 0 if hits else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
