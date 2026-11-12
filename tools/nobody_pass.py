#!/usr/bin/env python3
"""Turn an m2c lift that mwcc refuses into a body that compiles, in one command.

The no-body pool is not a pool of hard functions. It is a pool of bodies that die on the
*declaration side* of m2c's output: `__typeof__(call(...)) __m2c_bw1;`, `M2C_ERROR(...)`
operands, a temp typed from its first use, a declaration printed after a statement. Each of
those has exactly one faithful repair, they are already implemented in
`tools/m2c_repair.py` and `tools/m2c_typefix.py`, and neither tool is enough on its own:
repair fixes declarations and then hands typefix a body with no illegal types; typefix
compiles, but only after repair has declared what it needs.

This driver runs the two in order, against the unit's OWN compiler and flags (the pool spans
GC/1.3 and GC/2.6, and a body scored under the wrong compiler is a measurement of nothing),
and reports what stands between the lift and a scored object:

    python3 tools/nobody_pass.py --unit main:fn_80183240 --compiler GC/2.6 \\
        --flags "-O4,p" --src scratch/cand/lane284/main/fn_80183240.default.c \\
        -o scratch/work/w_lane284/fix/fn_80183240.c

It never writes to src/. The output is a candidate body for a lane to finish and for the
orchestrator to install, not an install.
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import m2c_repair  # noqa: E402
import m2c_typefix  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("-o", "--out", required=True)
    ap.add_argument("--list", action="store_true",
                    help="print every diagnostic instead of repairing")
    args = ap.parse_args(argv)

    flags = args.flags.split()
    if args.list:
        work = ROOT / "build" / "scratch" / "nobody_pass" / "list"
        work.mkdir(parents=True, exist_ok=True)
        text = Path(args.src).read_text()
        suffix = Path(args.src).suffix if Path(args.src).suffix in (
            ".cp", ".cpp", ".cc") else ".c"
        errs = m2c_typefix.compile_errors(text, args.unit, work,
                                         args.compiler, flags, suffix)
        if not errs:
            print(f"{args.unit}: COMPILES")
            return 0
        for line, msg in errs:
            print(f"{args.unit}:{line}: {msg.splitlines()[0][:150]}")
        return 1
    text = Path(args.src).read_text()
    suffix = Path(args.src).suffix if Path(args.src).suffix in (
        ".cp", ".cpp", ".cc") else ".c"
    work = ROOT / "build" / "scratch" / "nobody_pass"
    work.mkdir(parents=True, exist_ok=True)

    repaired, rules = m2c_repair.repair(text, args.compiler, flags,
                                       work / ("repair" + suffix))
    tf = work / "typefix"
    tf.mkdir(parents=True, exist_ok=True)
    fixed, applied, why = m2c_typefix.fix(repaired, args.unit, tf,
                                          compiler=args.compiler, flags=flags,
                                          suffix=suffix)
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(fixed)
    print(f"{args.unit}: {'COMPILES' if not why else 'broken'}"
          f" repair={rules} typefix={len(applied)}")
    if why:
        print(f"  stopped: {why}")
    return 0 if not why else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
