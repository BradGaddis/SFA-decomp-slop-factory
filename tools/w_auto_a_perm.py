#!/usr/bin/env python3
"""Run decl_permute over w_auto_a's slice and keep every body that improves.

Register-home residuals are the cheapest remaining class in this slice: the prior body
already has retail's instruction sequence and only sits in the wrong callee-saved homes.
Metrowerks allocates those in declaration order, so a permutation search over the
declaration block either closes the unit or proves the residual is structural.

    python3 tools/w_auto_a_perm.py [--min 20] [--top 30] [--jobs 3]

Best source per unit is copied to /var/tmp/w_auto_a/best/<unit>.c and the score is
recorded in scratch/data/project.db:w_auto_a_score.
"""
from __future__ import annotations

import argparse
import json
import os
import shutil
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
os.environ.setdefault("SFA_NO_RECORD", "1")
DB = ROOT / "scratch" / "data" / "project.db"
OUT = Path("/var/tmp/w_auto_a/best")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min", type=float, default=15.0)
    ap.add_argument("--top", type=int, default=30)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--max", type=int, default=720)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    rows = conn.execute(
        "select unit, src, pct from w_auto_a_score where pct >= ? order by pct desc limit ?",
        (a.min, a.top)).fetchall()
    OUT.mkdir(parents=True, exist_ok=True)
    for unit, src, pct in rows:
        if not src or not Path(src).is_file():
            print(f"{unit}: no source")
            continue
        t0 = time.time()
        proc = subprocess.run(
            [sys.executable, str(ROOT / "tools" / "decl_permute.py"),
             "--unit", f"main:{unit}", "--source", src,
             "--jobs", str(a.jobs), "--max", str(a.max)],
            capture_output=True, text=True, cwd=ROOT)
        text = proc.stdout
        i = text.find("{")
        try:
            d = json.loads(text[i:]) if i >= 0 else {}
        except ValueError:
            d = {}
        best = d.get("best") or {}
        bp = best.get("src")
        new = best.get("pct") or 0.0
        tag = ""
        if bp and Path(bp).is_file() and new > pct + 0.01:
            keep = OUT / f"{unit}.c"
            shutil.copyfile(bp, keep)
            conn.execute("insert or replace into w_auto_a_score values (?,?,?,?,?,?)",
                         (unit, str(keep), new, int(bool(best.get("ok"))),
                          "" if best.get("ok") else "decl_permute", time.time()))
            conn.commit()
            tag = f" -> {keep}"
        print(f"{unit}: {pct:.2f} -> {new:.2f} ({time.time() - t0:.0f}s){tag}", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
