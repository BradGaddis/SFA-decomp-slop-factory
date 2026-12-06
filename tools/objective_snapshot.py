#!/usr/bin/env python3
"""Cheap, repeatable per-unit objective snapshot for cadence comparisons.

`cadence_check.snapshot()` is deliberately rich but costs ~45-120 s under factory DB
contention (it runs `_live_close_cell_stats` over every open unit).  This tool answers only
"what is each unit's best admissible objective right now?", which is the one question a
10-minute progress window needs, in one indexed scan of `candidate`.

Usage:
    python3 tools/objective_snapshot.py --prefix auto147 > scratch/tmp/before.json
    python3 tools/objective_snapshot.py --prefix auto147 > scratch/tmp/after.json
    python3 tools/objective_snapshot.py --prefix auto147 --compare scratch/tmp/before.json
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
DB = ROOT / "scratch" / "data" / "project.db"

import cand_search as CS  # noqa: E402

# Waves that are measurement scaffolding, not factory output.  Same set the cadence
# reader excludes when it counts finished waves.
_SKIP = ("smoke", "stub", "kill", "partial", "running", "autotest", "usertest", "test")


def take(con: sqlite3.Connection, prefix: str | None) -> dict:
    con.row_factory = sqlite3.Row
    rows = con.execute(
        "SELECT c.unit, c.wave, c.ts, c.asm_block, c.installable, c.built, "
        "c.size_equal, c.multiset_equal, c.seq_exact, c.folded_exact, "
        "c.residual_blocks "
        "FROM candidate c JOIN candidate_wave w ON w.wave=c.wave "
        "WHERE w.finished IS NOT NULL")
    best: dict[str, dict] = {}
    skipped = 0
    for r in rows:
        wave = r["wave"]
        row = dict(r)
        if prefix and not wave.startswith(prefix):
            continue
        if any(s in wave.lower() for s in _SKIP):
            skipped += 1
            continue
        key = (1 if CS._admissible(row) else 0, CS.objective(row))
        cur = best.get(r["unit"])
        if cur is None or key > tuple(cur["key"]):
            best[r["unit"]] = {
                "key": list(key),
                "objective": list(CS.objective(row)),
                "admissible": CS._admissible(row),
                "wave": wave,
                "ts": r["ts"],
                "installable": bool(r["installable"]),
                "built": bool(r["built"]),
            }
    return {
        "prefix": prefix,
        "units": len(best),
        "skipped_waves": skipped,
        "installable_units": sorted(
            u for u, v in best.items() if v["installable"]),
        "best": {u: v for u, v in best.items()},
    }


def compare(before: dict, after: dict) -> dict:
    gains, losses, same, new, gone = [], [], 0, [], []
    for unit, a in after["best"].items():
        b = before["best"].get(unit)
        if b is None:
            new.append(unit)
            continue
        ka, kb = tuple(a["key"]), tuple(b["key"])
        kb = (kb[0], tuple(kb[1]))
        if ka > kb:
            gains.append([unit, b["objective"], a["objective"], a["wave"]])
        elif ka < kb:
            losses.append([unit, b["objective"], a["objective"], a["wave"]])
        else:
            same += 1
    for unit in before["best"]:
        if unit not in after["best"]:
            gone.append(unit)
    return {
        "gains": sorted(gains), "losses": sorted(losses),
        "same": same, "new": new, "gone": gone,
        "installable_added": sorted(
            set(after["installable_units"]) - set(before["installable_units"])),
        "installable_removed": sorted(
            set(before["installable_units"]) - set(after["installable_units"])),
    }


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--prefix", default=None)
    ap.add_argument("--compare", default=None, help="prior snapshot JSON to diff against")
    ap.add_argument("--db", default=str(DB))
    a = ap.parse_args()
    con = sqlite3.connect(f"file:{a.db}?mode=ro", uri=True, timeout=60)
    try:
        now = take(con, a.prefix)
    finally:
        con.close()
    if a.compare:
        with open(a.compare) as fh:
            prior = json.load(fh)
        print(json.dumps(compare(prior, now), indent=2))
    else:
        print(json.dumps(now, indent=2, sort_keys=True))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
