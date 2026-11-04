#!/usr/bin/env python3
"""Classify the residual of each unit's best candidate: register, order, or semantic.

The three classes need different work and only one of them is worth doing:

  regs      the mnemonic+operand-shape streams are identical once register *names* are
            masked, so the body is right and only mwcc's colouring differs
  order     the same instructions appear in a different order (scheduling / statement order)
  semantic  an instruction differs in kind (a bound, a comparison, a call form), which is a
            source fact and can be repaired
  size      the candidate and retail differ in length, so a statement is missing or extra

    python3 tools/w_r2p4_classify.py --jobs 3

Reads the best row per unit from `w_r2p4_score` (any tag), compiles it, classifies, and
stores into `w_r2p4_class` (unit, cls, detail, pct, insns, retail_insns, ts).
"""
from __future__ import annotations

import argparse
import difflib
import json
import multiprocessing as mp
import os
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
SCHEMA = """create table if not exists w_r2p4_class (
  unit text primary key, cls text, detail text, pct real, insns int, retail_insns int,
  compiler text, flags text, src text, ts real)"""

REG = re.compile(r"\b(r\d+|f\d+|cr\d\w*|vs\d+|qr\d+)\b")


def norm(instr: str) -> str:
    """Mnemonic plus operand shape with register names and branch offsets masked."""
    parts = instr.split(" ", 1)
    mn = parts[0]
    ops = parts[1] if len(parts) > 1 else ""
    ops = REG.sub("R", ops)
    ops = re.sub(r"0x[0-9a-f]+|-?\d+", "N", ops)
    return mn + " " + ops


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
        return (unit, "error", str(exc)[:80], -1.0, 0, 0, job["compiler"],
                json.dumps(job["flags"]), job["src"])
    if not res.get("built"):
        return (unit, "nocompile", "nocompile", -1.0, 0, 0, job["compiler"],
                json.dumps(job["flags"]), job["src"])
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = M.unit_paths(module, stem)["retail"]
    cand = Path(res["obj"])
    ia, ib = D.instructions(cand), D.instructions(retail)
    pct = (res.get("score") or {}).get("pct") or 0.0
    if len(ia) != len(ib):
        return (unit, "size", f"{len(ia)} vs {len(ib)}", pct, len(ia), len(ib),
                res.get("compiler"), json.dumps(res.get("flags")), job["src"])
    na = [norm(x) for x in ia]
    nb = [norm(x) for x in ib]
    if na == nb:
        return (unit, "regs", "", pct, len(ia), len(ib), res.get("compiler"),
                json.dumps(res.get("flags")), job["src"])
    if sorted(na) == sorted(nb):
        return (unit, "order", "", pct, len(ia), len(ib), res.get("compiler"),
                json.dumps(res.get("flags")), job["src"])
    sm = difflib.SequenceMatcher(a=na, b=nb, autojunk=False)
    edits = sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes()
                if tag != "equal")
    first = ""
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != "equal":
            first = (f"R[{ib[j1] if j1 < len(ib) else ''}] "
                     f"C[{ia[i1] if i1 < len(ia) else ''}]")
            break
    detail = f"{edits} norm-edits; {first}"
    return (unit, "semantic", detail, pct, len(ia), len(ib), res.get("compiler"),
            json.dumps(res.get("flags")), job["src"])


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--units", default="")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=180)
    conn.execute(SCHEMA)
    mine = set(json.loads(Path("/tmp/opencode/r2_part4.json").read_text())["units"])
    if a.units:
        mine = set(json.loads(Path(a.units).read_text()))
    best = {}
    for unit, src, comp, flags, pct, tag in conn.execute(
            "select unit,src,compiler,flags,pct,tag from w_r2p4_score"):
        if unit not in mine or pct < 0:
            continue
        cur = best.get(unit)
        if cur is None or pct > cur[4]:
            best[unit] = (unit, src, comp, flags, pct, tag)
    jobs = [{"unit": u, "src": s, "compiler": c, "flags": json.loads(f)}
            for u, s, c, f, p, t in best.values()]
    print(f"{len(jobs)} units to classify", flush=True)
    import time
    t0 = time.time()
    n = 0
    batch = []
    with mp.Pool(a.jobs) as pool:
        for r in pool.imap_unordered(run, jobs, chunksize=1):
            n += 1
            batch.append(r + (time.time(),))
            if n % 25 == 0:
                conn.executemany("insert or replace into w_r2p4_class values "
                                 "(?,?,?,?,?,?,?,?,?,?)", batch)
                conn.commit()
                batch = []
                print(f"  {n}/{len(jobs)} {time.time()-t0:.0f}s", flush=True)
    if batch:
        conn.executemany("insert or replace into w_r2p4_class values (?,?,?,?,?,?,?,?,?,?)",
                         batch)
        conn.commit()
    for row in conn.execute("select cls,count(*) from w_r2p4_class group by cls"):
        print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
