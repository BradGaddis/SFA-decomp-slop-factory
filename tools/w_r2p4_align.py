#!/usr/bin/env python3
"""Rank near-miss candidates by ALIGNED distance, not positional word equality.

A candidate that is 95 % correct but one instruction short scores 2 % under the positional
rule, and the positional score cannot tell it apart from a body that is wrong everywhere.
This recompiles each unit's best known recipe and measures the edit distance of the two
instruction streams (difflib opcodes), which is the number a hand repair actually cares about.

    python3 tools/w_r2p4_align.py --jobs 3            # best recipe per unit from w_r2p4_score
    python3 tools/w_r2p4_align.py --jobs 3 --units /var/tmp/w_r2p4/pick.json

Rows land in `w_r2p4_align` (unit, src, compiler, flags, pct, edits, insns, retail_insns,
ratio, first_diff, ts), newest measurement per unit replacing the old one.
"""
from __future__ import annotations

import argparse
import difflib
import json
import multiprocessing as mp
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """create table if not exists w_r2p4_align (
  unit text primary key, src text, compiler text, flags text, pct real,
  edits int, insns int, retail_insns int, ratio real, first_diff text, ts real)"""


def run(job):
    os.environ["SFA_NO_RECORD"] = "1"
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import match as M
    import insn_diff as D
    from handlers.lanes import prepare_candidate
    unit = job["unit"]
    try:
        res = prepare_candidate(unit, job["src"], job["compiler"], job["flags"])
    except Exception as exc:  # noqa: BLE001
        return (unit, job["src"], job["compiler"], job["flags"], -1.0, 999, 0, 0, 0.0,
                f"error {exc}"[:120])
    if not res.get("built"):
        return (unit, job["src"], job["compiler"], job["flags"], -1.0, 999, 0, 0, 0.0,
                "nocompile")
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = M.unit_paths(module, stem)["retail"]
    cand = Path(res["obj"])
    ia, ib = D.instructions(cand), D.instructions(retail)
    sm = difflib.SequenceMatcher(a=ia, b=ib, autojunk=False)
    edits = sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes()
                if tag != "equal")
    first = ""
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != "equal":
            first = (f"R[{ib[j1] if j1 < len(ib) else ''}] "
                     f"C[{ia[i1] if i1 < len(ia) else ''}]")
            break
    return (unit, job["src"], job["compiler"], job["flags"],
            (res.get("score") or {}).get("pct") or 0.0, edits, len(ia), len(ib),
            round(sm.ratio(), 4), first)


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--units", default="")
    ap.add_argument("--tag", default="")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=180)
    conn.execute(SCHEMA)
    mine = set(json.loads(Path("/tmp/opencode/r2_part4.json").read_text())["units"])
    if a.units:
        mine = set(json.loads(Path(a.units).read_text()))
    best = {}
    for unit, src, comp, flags, pct in conn.execute(
            "select unit,src,compiler,flags,pct from w_r2p4_score"):
        if unit not in mine:
            continue
        if a.tag:
            pass
        cur = best.get(unit)
        if cur is None or pct > cur[4]:
            best[unit] = (unit, src, comp, flags, pct)
    jobs = [{"unit": u, "src": s, "compiler": c, "flags": json.loads(f)}
            for u, s, c, f, p in best.values()]
    print(f"{len(jobs)} units to align", flush=True)
    t0 = time.time()
    n = 0
    with mp.Pool(a.jobs) as pool:
        for r in pool.imap_unordered(run, jobs, chunksize=1):
            n += 1
            conn.execute("insert or replace into w_r2p4_align values (?,?,?,?,?,?,?,?,?,?,?)",
                         (r[0], r[1], r[2], json.dumps(r[3]), r[4], r[5], r[6], r[7], r[8],
                          r[9], time.time()))
            if n % 50 == 0:
                conn.commit()
                print(f"  {n}/{len(jobs)} {time.time()-t0:.0f}s", flush=True)
    conn.commit()
    print(f"done {n} in {time.time()-t0:.0f}s")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
