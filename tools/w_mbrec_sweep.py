#!/usr/bin/env python3
"""Sweep recipe x source for a small set of units and rank by residual words.

`w_asm_recipe.py` sweeps one unit/source over a fixed matrix and `w_asm_blame.py --dir`
scores several sources at one recipe. Reconstructing a unit needs both at once: several
spellings of the body, each under several compiler/optimiser/-opt combinations, ranked by
words_off, with every measurement written to `w_mbrec_score` so a later pass never buys the
same compile twice.

    python3 tools/w_mbrec_sweep.py --unit mb01b:fn_15_5698 --src /var/tmp/w_mbrec/work/v5698/*.c
    python3 tools/w_mbrec_sweep.py --unit mb01b:fn_15_5698 --src a.c --fast
    python3 tools/w_mbrec_sweep.py --unit mb01b:fn_15_5698 --src a.c --flags "-O4,p -opt nocse"

One process per unit; units are independent (`--jobs 3` runs three units at once), but the
same unit is never compiled concurrently - a shared per-unit object path made two builders
overwrite each other's output and both report phantom scores.
"""
from __future__ import annotations

import argparse
import itertools
import os
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"

COMPILERS = ["GC/1.3", "GC/1.3.2", "GC/1.2.5n", "GC/2.0", "GC/2.6", "GC/1.0", "GC/3.0a3"]
LEVELS = ["-O4,p", "-O3,p", "-O2,p", "-O4,s"]
OPTS = [
    "",
    "-opt nocse",
    "-opt nopropagation",
    "-opt nolifetimes",
    "-opt nopeephole",
    "-opt nocse,nolifetimes",
    "-opt nopropagation,nolifetimes",
]
SDATA = ["-sdata 0 -sdata2 0", "-sdata 0", ""]


def _matrix(fast: bool) -> list[tuple[str, list[str]]]:
    comps = COMPILERS[:2] if fast else COMPILERS
    levels = LEVELS[:1] if fast else LEVELS
    opts = ["", "-opt nocse", "-opt nolifetimes"] if fast else OPTS
    sds = SDATA[:1] if fast else SDATA
    out = []
    for comp, lv, op, sd in itertools.product(comps, levels, opts, sds):
        flags = lv.split() + (op.split() if op else []) + sd.split()
        out.append((comp, flags))
    return out


def _key(unit: str, src: Path, comp: str, flags: list[str]) -> tuple:
    return (unit, str(src), comp, " ".join(flags))


def _record(rows: list[tuple]) -> None:
    conn = sqlite3.connect(DB, timeout=60)
    conn.executemany(
        "insert or replace into w_mbrec_score(unit,src,compiler,flags,pct,words_off,shape,built,ts)"
        " values(?,?,?,?,?,?,?,?,?)", rows)
    conn.commit()
    conn.close()


def _one(args) -> list[tuple]:
    unit, srcs, matrix = args
    from w_auto_b_probe import measure  # noqa: PLC0415
    out = []
    seen = set()
    for src in srcs:
        p = Path(src)
        for comp, flags in matrix:
            try:
                r = measure(unit, p, comp, flags)
            except Exception as exc:  # noqa: BLE001
                out.append((unit, str(p), comp, " ".join(flags), None, None, None, 0, time.time(),
                            str(exc)[:200]))
                continue
            built = 1 if r.get("built") else 0
            out.append((unit, str(p), comp, " ".join(flags), r.get("pct"), r.get("words_off"),
                        r.get("shape"), built, time.time(), None))
            seen.add(_key(unit, p, comp, flags))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", action="append", required=True)
    ap.add_argument("--src", nargs="+", action="append", required=True)
    ap.add_argument("--fast", action="store_true")
    ap.add_argument("--flags", action="append", default=[],
                    help="exact flag string(s); repeatable. Replaces the built-in matrix.")
    ap.add_argument("--compiler", action="append", default=[])
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--top", type=int, default=8)
    a = ap.parse_args(argv)

    srcs: dict[str, list[str]] = {}
    for unit, group in zip(a.unit, a.src):
        srcs.setdefault(unit, []).extend(group)
    matrix = [] if a.flags else _matrix(a.fast)
    if a.flags:
        comps = a.compiler or ["GC/1.3"]
        matrix = [(c, f.split()) for c in comps for f in a.flags]
    tasks = [(u, sorted(set(ss)), matrix) for u, ss in srcs.items()]

    results: list[tuple] = []
    if a.jobs > 1 and len(tasks) > 1:
        with ProcessPoolExecutor(max_workers=min(a.jobs, len(tasks))) as pool:
            for chunk in pool.map(_one, tasks):
                results.extend(chunk)
    else:
        for t in tasks:
            results.extend(_one(t))

    good = [r for r in results if r[4] is not None]
    if good:
        _record([(r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7], r[8]) for r in good])
    per_unit: dict[str, list[tuple]] = {}
    for r in results:
        per_unit.setdefault(r[0], []).append(r)
    for unit, rows in per_unit.items():
        rows.sort(key=lambda r: (0 if r[4] is None else 1,
                                 0 if (r[4] == 100.0) else 1,
                                 r[5] if r[5] is not None else 10 ** 9,
                                 abs((r[2] or "").__len__())))
        print(f"== {unit}")
        shown = 0
        for r in rows:
            if r[4] is None:
                continue
            mark = "EXACT" if (r[4] == 100.0 and r[5] == 0) else "     "
            print(f"  {mark} {r[1].split('/')[-1]:<34} {r[2]:<10} {r[3]:<48} "
                  f"pct={r[4]:<9.4g} off={r[5]} shape={r[6]}")
            shown += 1
            if shown >= a.top:
                break
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
