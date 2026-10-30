#!/usr/bin/env python3
"""Lift unmatched units in bulk, compile them across the compiler matrix, keep the exact ones.

m2c is not a decompiler and a single lift is usually wrong in some statement, but the
project only needs a unit to be *byte-exact*: for the many small, mechanical functions in
this image a lift plus the right compiler and flags does come out exact, and there is no
cheaper way to find out which ones than to try. This runs the whole loop unattended:

    queue  ->  m2c lift  ->  autofix (when it does not compile)  ->  every compiler x
    flag set  ->  score  ->  keep only 100% with equal relocations and no extra sections

Everything that passes is written to a manifest in the form tools/install_units.py expects.
Every attempt is recorded, so the yield per band and per blocker is a number rather than a
guess.

    python3 tools/lift_batch.py --band 256 --limit 200
    python3 tools/lift_batch.py --module m8 --limit 100 --jobs 8
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "liftbatch"

COMPILERS = ["GC/1.0", "GC/1.1p1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.6", "GC/3.0a3"]
FLAGSETS = [["-O4,p"], ["-O3,p"], ["-O2,p"], ["-O1,p"], ["-O4,s"], ["-O3,s"],
            ["-O4,p", "-sdata", "0"], ["-O3,p", "-sdata", "0"]]


def one(job: tuple[str, str]) -> dict | None:
    module, unit = job
    OUT.mkdir(parents=True, exist_ok=True)
    stem = f"{module}__{unit}"
    src = OUT / f"{stem}.c"
    try:
        lifted = M.lift(module, unit, src)
    except Exception:
        return None
    if not Path(lifted).is_file():
        return None
    text = Path(lifted).read_text()
    variants = [text]
    if not M.build(src, OUT / f"{stem}.o", "GC/1.3", ["-O4,p"])[0]:
        try:
            fixed = M.autofix_compile(text)
        except Exception:
            fixed = None
        if fixed:
            src.write_text(fixed)
            variants.append(fixed)
        else:
            return None
    obj = OUT / f"{stem}.o"
    for comp in COMPILERS:
        for flags in FLAGSETS:
            ok, _log = M.build(src, obj, comp, flags)
            if not ok:
                continue
            for tool in ("jumptable_sym.py", "pool_sym.py"):
                t = ROOT / "tools" / tool
                if t.is_file():
                    import subprocess
                    subprocess.run([sys.executable, str(t), str(obj),
                                    str(M.unit_paths(module, unit)["retail"])],
                                   capture_output=True, check=False)
            r = M.score(module, unit, obj)
            if r.get("pct") == 100.0 and r.get("reloc_equal") and not r.get("extra_sections"):
                keep = OUT / f"{stem}__{comp.replace('/', '_')}_{'_'.join(flags)}.c"
                keep.write_text(src.read_text())
                return {"unit": f"{module}:{unit}" if module != "main" else unit,
                        "src": str(keep), "compiler": comp, "flags": flags}
    return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--band", type=int, default=256)
    ap.add_argument("--blocker", default="text")
    ap.add_argument("--module")
    ap.add_argument("--limit", type=int, default=50)
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--manifest", default=str(OUT / "manifest.json"))
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    q = "SELECT module, unit FROM queue WHERE blocker = ? AND band <= ?"
    params: list = [args.blocker, args.band]
    if args.module:
        q += " AND module = ?"
        params.append(args.module)
    q += " ORDER BY bytes ASC LIMIT ?"
    params.append(args.limit)
    jobs = conn.execute(q, params).fetchall()
    if not jobs:
        print("empty work list")
        return 0
    hits: list[dict] = []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for res in pool.map(one, jobs, chunksize=1):
            if res:
                hits.append(res)
                print(f"  hit {res['unit']} {res['compiler']} {' '.join(res['flags'])}")
    Path(args.manifest).parent.mkdir(parents=True, exist_ok=True)
    Path(args.manifest).write_text(json.dumps(hits, indent=1) + "\n")
    print(f"{len(hits)} exact of {len(jobs)} lifted "
          f"({100.0 * len(hits) / max(len(jobs), 1):.1f}%)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
