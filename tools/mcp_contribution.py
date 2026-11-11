#!/usr/bin/env python3
"""Who is actually paying measurements, trials, findings and bodies into the database?

The MCP catalogue has 235 tools.  A tool that compiles a body but writes nothing the
factories read is invisible to the next wave: the lane sees a number, the factory sees
nothing.  This report answers, per layer, which tools contributed in a window:

  body_measure.tool       measurements and the recipe that produced them
  finding_unit.author     findings (blocker classes and recipes)
  permute_try.author      strategy evidence (fixed/broke words)
  candidate.source_kind   bodies the factory can acquire (lift, cpp, monkey, ...)

A tool with zero rows is not necessarily broken: read-only inspectors (db_query,
unit_info) are meant to have zero.  A *measurement* tool with zero rows is the defect.

    python3 tools/mcp_contribution.py                 # last 24h, human
    python3 tools/mcp_contribution.py --minutes 10080 # 7 days
    python3 tools/mcp_contribution.py --json
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
sys.path.insert(0, str(ROOT / "tools"))


def _rows(con, sql, args=()):
    try:
        return [dict(r) for r in con.execute(sql, args)]
    except sqlite3.Error:
        return []


def report(minutes: float = 1440.0) -> dict:
    cut = time.time() - float(minutes) * 60
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    try:
        out = {
            "minutes": minutes,
            "body_measure": _rows(
                con, "SELECT COALESCE(tool,'(unattributed)') tool, COUNT(*) n, "
                     "COUNT(DISTINCT unit) units FROM body_measure WHERE ts>? "
                     "GROUP BY 1 ORDER BY n DESC", (cut,)),
            "findings": _rows(
                con, "SELECT COALESCE(author,'(unattributed)') author, COUNT(*) n "
                     "FROM finding_unit WHERE ts>? GROUP BY 1 ORDER BY n DESC", (cut,)),
            "permute": _rows(
                con, "SELECT COALESCE(author,'(unattributed)') author, COUNT(*) n "
                     "FROM permute_try WHERE ts>? GROUP BY 1 ORDER BY n DESC", (cut,)),
            "bodies": _rows(
                con, "SELECT COALESCE(source_kind,'(unattributed)') source_kind, "
                     "COUNT(*) n, COUNT(DISTINCT unit) units FROM candidate WHERE ts>? "
                     "GROUP BY 1 ORDER BY n DESC", (cut,)),
            "candidate_try": _rows(
                con, "SELECT stage, COUNT(*) n, SUM(installable) exact, "
                     "SUM(improved) improved FROM candidate_try WHERE ts>? "
                     "GROUP BY 1 ORDER BY n DESC", (cut,)),
        }
    finally:
        con.close()
    # A compact "who contributed at all" map; the layers use different name columns.
    names: dict[str, dict] = {}
    for layer, key in (("body_measure", "tool"), ("findings", "author"),
                       ("permute", "author"), ("bodies", "source_kind")):
        for row in out[layer]:
            name = row[key]
            slot = names.setdefault(name, {})
            slot[layer] = row["n"]
    out["by_name"] = names
    return out


def _print(out: dict) -> None:
    mins = out["minutes"]
    print(f"MCP CONTRIBUTION  last {mins/60:.1f}h")
    for layer, title, key in (
            ("body_measure", "MEASUREMENTS", "tool"),
            ("findings", "FINDINGS", "author"),
            ("permute", "STRATEGY TRIALS", "author"),
            ("bodies", "ACQUIRABLE BODIES", "source_kind")):
        print(f"\n{title}")
        rows = out[layer]
        if not rows:
            print("  (none)")
            continue
        for row in rows[:15]:
            extra = f"  units {row['units']}" if "units" in row else ""
            print(f"  {row[key]:42s} {row['n']:>8,}{extra}")
    print("\nCANDIDATE_TRIES BY STAGE")
    for row in out["candidate_try"][:15]:
        print(f"  {row['stage']:42s} {row['n']:>8,}  exact {row['exact'] or 0:,}"
              f"  improved {row['improved'] or 0:,}")


def main(argv=None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--minutes", type=float, default=1440.0)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    out = report(a.minutes)
    if a.json:
        print(json.dumps(out, indent=1, default=str))
    else:
        _print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
