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
# `-func_align 8` is load-bearing for REL units: a retail function that is 8-byte
# aligned gets a `nop` before an interior bdnz loop, and without the flag mwcc emits
# the same instructions shifted one word earlier (measured: mbg0:fn_19_9720 68% ->
# 100%). `-O4,s` + `-use_lmw_stmw off` is what makes a 4-register frame use
# `bl _savegpr_N` instead of four `stw` (retail's shape in these modules).
FLAGSETS = [["-O4,p"], ["-O3,p"], ["-O2,p"], ["-O1,p"], ["-O4,s"], ["-O3,s"],
            ["-O4,p", "-sdata", "0"], ["-O3,p", "-sdata", "0"],
            ["-O4,p", "-sdata", "0", "-sdata2", "0", "-func_align", "8"],
            ["-O4,s", "-sdata", "0", "-sdata2", "0", "-func_align", "8"],
            ["-O4,s", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off",
             "-func_align", "8"],
            ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off",
             "-func_align", "8"]]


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
    # Not every lift can be exact, but the best-scoring compiler/flag pair is still worth
    # keeping: it is the draft the next wave starts from, and it tells that wave where the
    # body already agrees instead of re-deriving it.
    best: dict | None = None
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
            pct = r.get("pct") or 0.0
            if best is None or pct > best["pct"]:
                best = {"unit": f"{module}:{unit}" if module != "main" else unit,
                        "pct": pct, "compiler": comp, "flags": flags,
                        "first_diff": r.get("first_diff"),
                        "extra_sections": r.get("extra_sections") or [],
                        "reloc_equal": bool(r.get("reloc_equal")),
                        "src": str(src)}
            if pct == 100.0 and r.get("reloc_equal") and not r.get("extra_sections"):
                keep = OUT / f"{stem}__{comp.replace('/', '_')}_{'_'.join(flags)}.c"
                keep.write_text(src.read_text())
                return {"unit": f"{module}:{unit}" if module != "main" else unit,
                        "src": str(keep), "compiler": comp, "flags": flags,
                        "exact": True, "pct": 100.0}
    if best is not None:
        keep = OUT / f"{stem}__best.c"
        keep.write_text(src.read_text())
        best["src"] = str(keep)
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--band", type=int, default=256)
    ap.add_argument("--band-min", type=int, default=0,
                    help="ignore units smaller than this; lets a wave target one size band")
    ap.add_argument("--blocker", default="text")
    ap.add_argument("--module")
    ap.add_argument("--limit", type=int, default=50)
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--manifest", default=str(OUT / "manifest.json"))
    ap.add_argument("--best", default=str(OUT / "best.json"),
                    help="best non-exact drafts, ranked, for the next wave to hand-finish")
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    q = "SELECT module, unit FROM queue WHERE blocker = ? AND band <= ? AND bytes >= ?"
    params: list = [args.blocker, args.band, args.band_min]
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
    near: list[dict] = []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for res in pool.map(one, jobs, chunksize=1):
            if not res:
                continue
            if res.get("exact"):
                hits.append(res)
                print(f"  hit {res['unit']} {res['compiler']} {' '.join(res['flags'])}")
            else:
                near.append(res)
    Path(args.manifest).parent.mkdir(parents=True, exist_ok=True)
    Path(args.manifest).write_text(json.dumps(hits, indent=1) + "\n")
    near.sort(key=lambda r: r["pct"], reverse=True)
    Path(args.best).write_text(json.dumps(near[:200], indent=1) + "\n")
    print(f"{len(hits)} exact of {len(jobs)} lifted "
          f"({100.0 * len(hits) / max(len(jobs), 1):.1f}%)")
    if near:
        top = ", ".join(f"{r['unit']}={r['pct']:.1f}" for r in near[:10])
        print(f"best non-exact: {top}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
