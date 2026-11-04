#!/usr/bin/env python3
"""Order this slice (part4) ascending by size and annotate each unit with its measured wall.

Reads the operator's slice file, joins project.db `queue` and `wall_atlas_unit`, and prints the
worklist. Ascending by size is the mandate: small units close first and each one pays for the next.

    python3 tools/w_part4_plan.py                # full list
    python3 tools/w_part4_plan.py --limit 40     # first 40
    python3 tools/w_part4_plan.py --skip-done    # drop anything already installed/queued
    python3 tools/w_part4_plan.py --json         # machine form
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
SLICE = Path("/tmp/opencode/part4.json")


def load() -> list[dict]:
    want = set(json.loads(SLICE.read_text())["units"])
    con = sqlite3.connect(DB)
    con.row_factory = sqlite3.Row
    q = {f"{r['module']}:{r['unit']}": dict(r)
         for r in con.execute("SELECT * FROM queue")}
    w = {}
    for r in con.execute("SELECT * FROM wall_atlas_unit"):
        w[f"{r['module']}:{r['unit']}"] = dict(r)
    sys.path.insert(0, str(ROOT / "tools"))
    import pending_units as P  # noqa: PLC0415
    d = P.collect()
    done = set(d["backlog"]) | set(d["installed"])
    rows = []
    for u in want:
        r = q.get(u, {})
        a = w.get(u, {})
        rows.append({
            "unit": u,
            "bytes": r.get("bytes") or a.get("bytes") or 0,
            "blocker": r.get("blocker") or a.get("blocker") or "?",
            "functions": r.get("functions") or 0,
            "band": r.get("band") or a.get("band") or 0,
            "wall": a.get("wall") or "",
            "best_pct": a.get("best_pct"),
            "best_compiler": a.get("best_compiler") or "",
            "best_flags": a.get("best_flags") or "",
            "extab": r.get("extab") or 0,
            "pending": u not in done,
        })
    rows.sort(key=lambda x: (x["bytes"], x["unit"]))
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--skip-done", action="store_true")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--blocker")
    args = ap.parse_args(argv)
    rows = load()
    if args.skip_done:
        rows = [r for r in rows if r["pending"]]
    if args.blocker:
        rows = [r for r in rows if r["blocker"] == args.blocker]
    if args.limit:
        rows = rows[:args.limit]
    if args.json:
        print(json.dumps(rows, indent=1))
        return 0
    total = sum(r["bytes"] for r in rows)
    print(f"{len(rows)} units, {total} B")
    for r in rows:
        print(f"{r['bytes']:>7} {r['unit']:<44} {r['blocker']:<9} "
              f"f={r['functions']:<3} wall={r['wall'][:28]:<28} pct={r['best_pct']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
