#!/usr/bin/env python3
"""Sweep one body across every shipped compiler and the flag space, and report the best.

`tools/score_unit.py` takes one compiler; the hand-write loop needs the answer to "does this
body match under *any* of the 22 CodeWarrior builds the project pins, with any of the option
sets the shipped TUs plausibly used". Compiles are ~11 ms, so the whole cross product is cheap
and asking once is much cheaper than a human cycling `--compiler`.

    python3 tools/sweep_body.py --unit main:auto_fn_80012900_text --source /var/tmp/w_extab3/h/s0.c
    python3 tools/sweep_body.py --unit main:auto_fn_80012900_text --dir /var/tmp/w_extab3/h/v1

Prints every exact result, else the best percentage and its first differing word. Exit 0 on an
exact match. `--blame` adds the per-word diff for the best combination.
"""
from __future__ import annotations

import argparse
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

OUT = ROOT / "build" / "scratch" / "sweep_body"
COMPILERS = ["GC/" + p.name for p in (ROOT / "build" / "tools" / "compilers" / "GC").iterdir()]
FLAGSETS = [
    ["-O4,p", "-Cpp_exceptions", "on"],
    ["-O4,s", "-Cpp_exceptions", "on"],
    ["-O3,p", "-Cpp_exceptions", "on"],
    ["-O2,p", "-Cpp_exceptions", "on"],
    ["-O4,p", "-Cpp_exceptions", "on", "-opt", "nopeephole"],
    ["-O4,p", "-Cpp_exceptions", "on", "-opt", "nocse"],
    ["-O4,p", "-Cpp_exceptions", "on", "-opt", "nopropagation"],
    ["-O4,p", "-Cpp_exceptions", "on", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-Cpp_exceptions", "on", "-inline", "off"],
    ["-O4,p", "-Cpp_exceptions", "on", "-use_lmw_stmw", "off"],
    ["-O4,p", "-Cpp_exceptions", "on", "-fp_contract", "off"],
    ["-O3,p", "-Cpp_exceptions", "on", "-fp_contract", "off"],
]


def one(job):
    unit, src, cc, flags, retail = job
    obj = OUT / f"{unit}_{src.stem}_{cc.replace('/', '_')}_{abs(hash(tuple(flags))) % 9973}.o"
    ok, _log = M.build(src, obj, cc, flags)
    if not ok:
        return None
    d = D.diff(obj, retail, 1)
    return {"src": src, "compiler": cc, "flags": flags, "pct": d["text_pct"],
            "diff": d["difference_count"], "reloc": d["relocations_equal"],
            "size": d["candidate_bytes"], "obj": obj}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source", action="append", default=[])
    ap.add_argument("--dir")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--blame", action="store_true")
    ap.add_argument("--all", action="store_true",
                    help="full 22 compiler x 10 flag matrix (default: 5 compilers, base flags)")
    ap.add_argument("--quiet", action="store_true", help="only print exact hits")
    args = ap.parse_args(argv)
    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    retail = M.unit_paths(module, stem)["retail"]
    srcs = [Path(p) for p in args.source]
    if args.dir:
        srcs += sorted(Path(args.dir).glob("*.c")) + sorted(Path(args.dir).glob("*.cp"))
    if not srcs:
        raise SystemExit("need --source or --dir")
    OUT.mkdir(parents=True, exist_ok=True)
    compilers, flagsets = COMPILERS, FLAGSETS
    if not args.all:
        compilers = ["GC/2.6", "GC/1.3", "GC/1.2.5n", "GC/1.3.2", "GC/2.0"]
        flagsets = [FLAGSETS[0], FLAGSETS[-2]]
    jobs = [(stem, s, cc, f, retail) for s in srcs for cc in compilers for f in flagsets]
    results = []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for r in pool.map(one, jobs):
            if r:
                results.append(r)
    if not results:
        print("nothing compiled")
        return 2
    exact = [r for r in results if r["pct"] == 100.0]
    best = max(results, key=lambda r: (r["pct"], r["reloc"]))
    if exact:
        for r in exact[:8]:
            print(f"EXACT {r['src']} {r['compiler']} {' '.join(r['flags'])}")
        return 0
    print(f"best {best['pct']}% {best['src'].name} {best['compiler']} "
          f"{' '.join(best['flags'])} diff={best['diff']} size={best['size']}")
    if args.blame:
        d = D.diff(best["obj"], retail, 12)
        for r in d["first_differences"]:
            print(f"   {r['offset']}  R {r['retail']:<30} C {r['candidate']}")
        for x in d["relocation_deltas"]:
            print(f"   reloc {x}")
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
