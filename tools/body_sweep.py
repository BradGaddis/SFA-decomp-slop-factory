#!/usr/bin/env python3
"""Sweep the MWCC recipe matrix for one authored body and report the best cells.

The per-unit recipe is the dominant variable in this project, and the recipes the
71 matched mbg units actually use are not one value: 24 use
`-O4,s -use_lmw_stmw off -sdata 0 -sdata2 0`, 11 `-O4,p -sdata 0`, 9 `-O4,p`,
8 `-O4,p -sdata 0 -sdata2 0`, 4 `-O2,p ... -use_lmw_stmw off`, and so on.  A body
that measures 416/416 under one cell can be exact under another, so a wave must
search the matrix rather than guess a cell.

This tool compiles one source under every (compiler x optimisation x sub-flag)
cell and prints, per cell, the instruction count, the positional word match, and
the first diff op.  Cells whose `.text` is byte-identical are reported first and
in full, because that is the only result that installs.

    python3 tools/body_sweep.py mbg0:fn_19_8D00 scratch/work/w_mbg/v8D00/a1.c
    python3 tools/body_sweep.py mbg0:fn_19_1A0 src.c --compilers GC/1.3 GC/1.3.2
    python3 tools/body_sweep.py mbg0:fn_19_1A0 src.c --exact-only
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import itertools
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import unit_sections  # noqa: E402
from handlers.lanes import prepare_candidate  # noqa: E402

DEFAULT_COMPILERS = ["GC/1.3", "GC/1.3.2", "GC/1.2.5n", "GC/2.0", "GC/2.6", "GC/1.0"]
DEFAULT_FLOATS = ["-O4,p", "-O4,s", "-O3,p", "-O2,p"]
DEFAULT_STMW = ["-use_lmw_stmw off", ""]
DEFAULT_DATA = ["-sdata 0 -sdata2 0", "-sdata 0", ""]


def cells(compilers, floats, stmw, data):
    seen = set()
    for c, f, s, d in itertools.product(compilers, floats, stmw, data):
        flags = " ".join(x for x in (f, s, d) if x)
        if (c, flags) in seen:
            continue
        seen.add((c, flags))
        yield c, flags


def measure(job):
    unit, src, compiler, flags, post = job
    parsed = unit_sections.parse_flags(flags)
    try:
        out = prepare_candidate(unit, src, compiler, parsed, post)
        if not out.get("built"):
            err = (out.get("error") or "no compile").strip().splitlines()
            return (unit, compiler, flags, None, None, f"FAIL {err[-1][:80] if err else ''}")
        retail = M.unit_paths(*_split(unit))["retail"]
        cand = Path(out["obj"])
        ct = M.section_bytes(cand).get(".text", b"")
        rt = M.section_bytes(retail).get(".text", b"")
        exact = ct == rt
        words = len(rt) // 4
        same = sum(1 for i in range(0, min(len(ct), len(rt)), 4) if ct[i:i + 4] == rt[i:i + 4])
        pct = 100.0 * same / words if words else 0.0
        return (unit, compiler, flags, len(ct) // 4, pct, "EXACT" if exact else "")
    except Exception as exc:  # a compiler abort is a measurement, not a score
        return (unit, compiler, flags, None, None, f"ERR {type(exc).__name__}: {exc}"[:90])


def _split(unit):
    module, _, stem = unit.rpartition(":")
    return (module or "main"), stem


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compilers", nargs="*", default=DEFAULT_COMPILERS)
    ap.add_argument("--floats", nargs="*", default=DEFAULT_FLOATS)
    ap.add_argument("--stmw", nargs="*", default=DEFAULT_STMW)
    ap.add_argument("--data", nargs="*", default=DEFAULT_DATA)
    ap.add_argument("--post", default="")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--exact-only", action="store_true")
    args = ap.parse_args(argv)

    jobs = [(args.unit, args.source, c, f, args.post)
            for c, f in cells(args.compilers, args.floats, args.stmw, args.data)]
    rows = []
    with cf.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for row in pool.map(measure, jobs):
            rows.append(row)

    exact = [r for r in rows if r[5] == "EXACT"]
    scored = [r for r in rows if r[4] is not None]
    scored.sort(key=lambda r: (-(r[4] or 0), abs((r[3] or 0) - (scored[0][3] or 0)) if scored else 0))
    print(f"{args.unit}: {len(rows)} cells, {len(exact)} exact, {len(scored)} compiled")
    if exact:
        for r in exact:
            print(f"  EXACT  {r[1]:10s} {r[2]}")
        return 0
    if args.exact_only:
        return 1
    best = scored[:12]
    for r in best:
        print(f"  {r[4]:6.2f}% {r[3]:5d} insn  {r[1]:10s} {r[2]}  {r[5]}")
    fails = [r for r in rows if r[4] is None]
    if fails:
        print(f"  ({len(fails)} cells failed to compile)")
    return 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
