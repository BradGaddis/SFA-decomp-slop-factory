#!/usr/bin/env python3
"""Run the canonical post chain on every staged body and print the one-line outcome.

`post_step` no longer aborts a chain when a fixer refuses, so a chain can be run on a body
that is still far from retail and the answer is still useful: which fixers applied, and what
the residual classes are afterwards. This driver exists so a lane can answer that for a whole
batch in one command instead of one MCP call per unit (each of which returns a 60-step
transcript). It writes `w_lane311_chain` and prints one row per unit.

    python3 tools/w_lane311_chain.py --units scratch/work/w_lane311/units.json
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import db  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True)
    ap.add_argument("--post", default="all")
    ap.add_argument("--only", default="", help="comma separated unit keys")
    args = ap.parse_args(argv)
    entries = json.loads(Path(args.units).read_text())
    only = {u for u in args.only.split(",") if u}
    if only:
        entries = [e for e in entries if e["unit"] in only]

    conn = db.connect()
    conn.execute("""CREATE TABLE IF NOT EXISTS w_lane311_chain(
        ts REAL, unit TEXT, post TEXT, ok INTEGER, pct REAL, applied INTEGER,
        reason TEXT, classes TEXT, src TEXT)""")

    for e in entries:
        unit = e["unit"]
        cmd = [sys.executable, "tools/post_chain.py", unit, "--src", e["src"],
               "--post", args.post]
        if e.get("compiler"):
            cmd += ["--compiler", e["compiler"]]
        if e.get("flags"):
            cmd += ["--flags", " ".join(e["flags"])]
        p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
        try:
            d = json.loads(p.stdout)
        except json.JSONDecodeError:
            print(f"{unit:40s} CHAIN-FAILED {p.stdout[:80]!r} {p.stderr[:80]!r}", flush=True)
            continue
        applied = (d.get("steps_summary") or {}).get("applied")
        verdict = d.get("after_verdict") or {}
        reason = verdict.get("reason") if isinstance(verdict, dict) else str(verdict)
        classes = verdict.get("residual_classes") if isinstance(verdict, dict) else None
        conn.execute("INSERT INTO w_lane311_chain VALUES(?,?,?,?,?,?,?,?,?)",
                     (time.time(), unit, args.post, 1 if d.get("post_ok") else 0,
                      d.get("after_pct"), applied, reason,
                      json.dumps(classes, sort_keys=True), e["src"]))
        print(f"{unit:40s} pct={d.get('after_pct')} applied={applied} "
              f"{(reason or '')[:90]}", flush=True)
        conn.commit()
    conn.commit()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
