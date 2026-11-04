#!/usr/bin/env python3
"""Score every candidate in a directory (or a glob) against one unit, best first.

    python3 tools/w_r2p4_try.py --unit main:fn_801A0F3C --dir /var/tmp/w_r2p4/v \
        --compiler GC/2.6 --flags=-O4,p

Prints one line per candidate: pct, retail/candidate size, differing words, first diff.
Compiles in parallel (default 3 jobs), never writes the measurement ledger.
"""
from __future__ import annotations

import argparse
import glob
import json
import multiprocessing as mp
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def run(job):
    os.environ["SFA_NO_RECORD"] = "1"
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import match as M
    from handlers.lanes import prepare_candidate
    try:
        res = prepare_candidate(job["unit"], job["src"], job["compiler"], job["flags"])
    except Exception as exc:  # noqa: BLE001
        return (job["src"], -1.0, 0, 0, 99, str(exc)[:120], "err", job["compiler"])
    if not res.get("built"):
        return (job["src"], -1.0, 0, 0, 99, (res.get("error") or "")[-160:], "nocompile",
            job["compiler"])
    module, _, stem = job["unit"].rpartition(":")
    if not stem:
        module, stem = "main", job["unit"]
    retail = M.unit_paths(module, stem)["retail"]
    import insn_diff as D
    d = D.diff(Path(res["obj"]), retail, limit=1)
    first = ""
    if d["first_differences"]:
        r = d["first_differences"][0]
        first = f"{r['offset']} R[{r['retail']}] C[{r['candidate']}]"
    return (job["src"], d["text_pct"], d["retail_bytes"], d["candidate_bytes"],
            d["difference_count"], first, "ok" if d["relocations_equal"] else "reloc",
            job["compiler"])


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--dir", default="")
    ap.add_argument("--glob", default="")
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--compilers", default="", help="comma list; overrides --compiler")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    files = sorted(glob.glob(a.glob or str(Path(a.dir) / "*")))
    files = [f for f in files if f.endswith((".c", ".cp", ".cpp"))]
    import re
    raw = None
    if a.flags:
        raw = [t for chunk in re.split(r",(?=-)", a.flags) for t in chunk.split()]
    comps = a.compilers.split(",") if a.compilers else [a.compiler]
    jobs = [{"unit": a.unit, "src": f, "compiler": c, "flags": raw}
            for f in files for c in comps]
    rows = []
    with mp.Pool(a.jobs) as pool:
        for r in pool.imap_unordered(run, jobs):
            rows.append(r)
    rows.sort(key=lambda r: -r[1])
    for r in rows:
        print(f"{r[1]:7.2f} {r[2]:4d}/{r[3]:4d} d{r[4]:3d} {r[6]:9s} "
              f"{r[7]:10s} {Path(r[0]).name:24s} {r[5]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
