#!/usr/bin/env python3
"""One-call iteration for a hand-written body: compile, score, and show the word diff.

`unit_score` gives a percentage; the loop needs the aligned instruction diff too, and it
needs both in one line of output so a hand reconstruction can be revised without spending
a turn per observation. Compiles across the compiler list only when the first attempt is
not exact, and stops at the first exact one.

    python3 tools/extab_hand_try.py main:auto_fn_80012900_text /var/tmp/w/x.c
    python3 tools/extab_hand_try.py main:auto_fn_80012900_text /var/tmp/w/x.c --all
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

OUT = ROOT / "build" / "scratch" / "extab_hand_try"
EXC = ["-Cpp_exceptions", "on"]
COMPILERS = ["GC/1.3", "GC/2.6", "GC/3.0a3", "GC/1.2.5n", "GC/1.1p1", "GC/1.0", "GC/1.3.2"]
FLAGS = [
    ["-O4,p"] + EXC,
    ["-O4,s"] + EXC,
    ["-O3,p"] + EXC,
    ["-O2,p"] + EXC,
    ["-O4,p"] + EXC + ["-opt", "nopeephole"],
    ["-O4,p"] + EXC + ["-opt", "nocse"],
    ["-O4,p"] + EXC + ["-opt", "nopropagation"],
    ["-O4,p"] + EXC + ["-inline", "off"],
    ["-O4,p"] + EXC + ["-sdata", "0", "-sdata2", "0"],
]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--all", action="store_true", help="try every compiler and flag set")
    ap.add_argument("--diff", type=int, default=8, help="how many differing words to show")
    a = ap.parse_args(argv)
    module, unit = a.unit.split(":", 1) if ":" in a.unit else ("main", a.unit)
    OUT.mkdir(parents=True, exist_ok=True)
    obj = OUT / f"{unit}.o"
    src = Path(a.source)
    trials = [(a.compiler, a.flags.split())]
    if a.all:
        trials = [(c, f) for c in COMPILERS for f in FLAGS]
    best = None
    for comp, flags in trials:
        ok, log = M.build(src, obj, comp, flags)
        if not ok:
            print(f"COMPILE FAIL {comp} {' '.join(flags)}")
            print(log.strip().splitlines()[-4:] if log else "")
            break
        r = M.score(module, unit, obj)
        if r.get("ok"):
            print(f"EXACT {comp} {' '.join(flags)}")
            return 0
        if best is None or (r.get("pct") or 0) > best[0]:
            best = (r.get("pct") or 0.0, comp, flags, r)
    if best is None:
        return 1
    pct, comp, flags, r = best
    print(f"best {pct:.2f}% {comp} {' '.join(flags)} sections={r.get('sections')}")
    print(D.align(obj, M.unit_paths(module, unit)["retail"], context=0)[: a.diff * 400])
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
