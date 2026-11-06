#!/usr/bin/env python3
"""One measured row per mbg0 body: instruction counts and the FIRST differing word.

The mbg0 lane has 31 distinct bodies that install three times each.  Every wave so
far measured them by auto-lift and recorded a *class* ("unliftable:r4",
"size:+1insn"), which cannot be acted on.  This tool records the thing the next
author actually needs: for each body, the best available source, its instruction
count against retail's, the alignment ratios, and the first differing instruction
pair in `retail -> candidate` form.

Sources are searched in this order (first hit wins), so a hand-authored body from
any earlier wave is preferred over the repaired m2c lift:

    scratch/work/w_mbg2/v<UNIT>/*.c     this wave's own candidates
    scratch/cand/<UNIT>/*.c             a stored candidate from any lane
    scratch/work/w_dissolve/qm/src/mbg0__fn_19_<UNIT>.c   repaired lift

Writes `w_mbg2_census` (one row per body).  A row is a measurement, never a
verdict: the install bar stays tools/unit_sections.py.

    python3 tools/mbg2_census.py                # every body in the lane
    python3 tools/mbg2_census.py 9160 9340      # named bodies only
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import insn_seq  # noqa: E402
import match as M  # noqa: E402
from handlers.lanes import prepare_candidate  # noqa: E402
from unit_sections import parse_flags  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
FLAGS = parse_flags("-O4,p -sdata 0 -sdata2 0 -use_lmw_stmw off")
MODULES = ("mbg0", "mbg1", "mbg2")

# The 31 distinct bodies still open in this lane (mbg1/mbg2 install the same bytes).
BODIES = """820 9340 79C0 8340 8F20 68C0 6FA0 7680 6360 80A0 6600 D3C A44 8600
4DE0 1D14 3890 1088 4148 1DEC 36B4 7EA0 1A0 8D00 98A0 7900 8580 7E60 7CA0 9160
9560""".split()

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_mbg2_census(
  unit text primary key, module text, src text, candidate_insns int,
  retail_insns int, seq real, shape real, bag real, ops int,
  first_diff text, ts real);
"""


def pick_source(unit: str) -> Path | None:
    d = ROOT / "scratch" / "work" / "w_mbg2" / f"v{unit}"
    if (d / "best.c").is_file():
        return d / "best.c"
    if d.is_dir():
        best = None
        for f in sorted(d.glob("*.c")):
            best = f if best is None else best
        if best is not None:
            return best
    f = ROOT / "scratch" / "work" / "w_mbg2" / "liftfix" / f"fn_19_{unit}.c"
    if f.is_file():
        return f
    d = ROOT / "scratch" / "cand" / unit
    if d.is_dir():
        for f in sorted(d.glob("*.c")):
            return f
    f = ROOT / "scratch" / "work" / "w_dissolve" / "qm" / "src" / f"mbg0__fn_19_{unit}.c"
    return f if f.is_file() else None


def first_diff(res: dict) -> str:
    for o in res["ops"]:
        r = " ".join(o["retail"]) or "-"
        c = " ".join(o["candidate"]) or "-"
        return f"{o['kind']}@c{o['candidate_index']} R:{r} C:{c}"
    return ""


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("bodies", nargs="*", default=None)
    args = ap.parse_args(argv)
    bodies = args.bodies or BODIES

    import time

    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    unit_retail = {}
    for body in bodies:
        want = f"fn_19_{body}"
        module = "mbg0"
        src = pick_source(body)
        if src is None:
            print(f"{body:6} no source")
            continue
        out = prepare_candidate(f"{module}:{want}", str(src), "GC/1.3", FLAGS)
        if not out.get("built"):
            err = (out.get("error") or "did not compile").strip().splitlines()
            print(f"{body:6} FAIL {err[-1][:110] if err else ''}")
            conn.execute(
                "INSERT OR REPLACE INTO w_mbg2_census VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                (want, module, str(src.relative_to(ROOT)), 0, 0, 0.0, 0.0, 0.0,
                 0, "does not compile: " + (err[-1][:110] if err else ""), time.time()))
            conn.commit()
            continue
        retail = M.unit_paths(module, want)["retail"]
        res = insn_seq.compare(Path(out["obj"]), retail, 4000)
        n = res["candidate_instructions"]
        rn = res["retail_instructions"]
        fd = first_diff(res)
        print(f"{body:6} {n:5}/{rn:<5} seq {res['seq_ratio']:6.2f} "
              f"shape {res['shape_ratio']:6.2f} bag {res['bag_ratio']:6.2f} "
              f"ops {len(res['ops']):3} {fd[:120]}")
        conn.execute(
            "INSERT OR REPLACE INTO w_mbg2_census VALUES (?,?,?,?,?,?,?,?,?,?,?)",
            (want, module, str(src.relative_to(ROOT)), n, rn,
             res["seq_ratio"], res["shape_ratio"], res["bag_ratio"],
             len(res["ops"]), fd, time.time()))
        conn.commit()
    conn.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
