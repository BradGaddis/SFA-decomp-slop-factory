#!/usr/bin/env python3
"""Backfill the SHAPE layer from bodies already on disk.

Shapes are only registered when a pass goes through the permuter or a promote call, so the
4,500+ units already installed were invisible to shape_match / must_try_shapes. This tool
walks `unit WHERE status='matched' AND c_path` (and, with --candidates, passing lane sources),
normalizes each body and upserts shape_store / unit_shape in batched transactions. Counts are
recomputed, so re-running is idempotent.

It also seeds shape_fix from HONEST evidence only: transform strategies the permuter recorded
(permute_strategy kind='transform' with an evidence unit). It never infers which transform
"closed" a unit from the final source alone.

    python3 tools/shape_backfill.py                 # full backfill
    python3 tools/shape_backfill.py --incremental   # only units missing from unit_shape
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import handlers.permute as P  # noqa: E402


def _units() -> list[tuple[str, str, float, str]]:
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
    con.execute("PRAGMA busy_timeout=60000")
    rows = []
    for module, name, c_path, pct in con.execute(
            "SELECT module, name, c_path, match_pct FROM unit "
            "WHERE status='matched' AND c_path IS NOT NULL"):
        if not c_path:
            continue
        rows.append((f"{module}:{name}", c_path, float(pct or 0.0), ""))
    con.close()
    return rows


def _flush(con, batch: list[tuple[str, str, str, float, str, str]]) -> None:
    """batch rows: (unit, source_hash, shape_hash, pct, recipe, skeleton_json)"""
    if not batch:
        return

    def write(c):
        hashes = set()
        for unit, sh, h, pct, recipe, skel in batch:
            c.execute("INSERT OR IGNORE INTO shape_store(shape_hash, kind, skeleton, n_units, "
                      "normalizer_version, ts) VALUES (?,?,?,0,1,?)",
                      (h, "installed", skel, time.time()))
            c.execute("INSERT OR REPLACE INTO unit_shape(unit, source_hash, shape_hash, kind, "
                      "pct, recipe, ts) VALUES (?,?,?,?,?,?,?)",
                      (unit, sh, h, "installed", pct, recipe or "", time.time()))
            hashes.add(h)
        for h in hashes:
            c.execute("UPDATE shape_store SET n_units=(SELECT COUNT(*) FROM unit_shape "
                      "WHERE shape_hash=?) WHERE shape_hash=?", (h, h))
    P._run_tx(con, write)


def backfill(incremental: bool = False, limit: int = 0, fixes: bool = True) -> dict:
    con = P._connect()
    known = {r[0] for r in con.execute("SELECT unit FROM unit_shape")}
    con.close()
    units = _units()
    if incremental:
        units = [u for u in units if u[0] not in known]
    if limit:
        units = units[:limit]
    scanned = missing_file = 0
    batch = []
    con = P._connect()
    for unit, c_path, pct, recipe in units:
        p = ROOT / c_path
        if not p.is_file():
            missing_file += 1
            continue
        try:
            text = p.read_text(errors="replace")
        except OSError:
            missing_file += 1
            continue
        shape = P._shape_of(text)
        h = P._shape_hash(shape)
        batch.append((unit, P._hash(text), h, pct, recipe, json.dumps(shape)))
        scanned += 1
        if len(batch) >= 250:
            _flush(con, batch)
            batch.clear()
    _flush(con, batch)
    added_fixes = 0
    if fixes:
        added_fixes = _seed_fixes(con)
    stats = _stats(con)
    con.close()
    return {"scanned": scanned, "missing_file": missing_file,
            "incremental": incremental, "fixes_added": added_fixes, **stats}


def _seed_fixes(con) -> int:
    """shape_fix from recorded transform evidence only."""
    added = 0
    rows = list(con.execute(
        "SELECT name, params, evidence, scope FROM permute_strategy WHERE kind='transform'"))
    for _name, params, evidence, scope in rows:
        try:
            tr = (json.loads(params or "{}") or {}).get("name")
        except ValueError:
            tr = None
        if not tr:
            continue
        m = re.match(r"^([A-Za-z0-9_]+):([A-Za-z0-9_]+)", evidence or "")
        if not m:
            continue
        unit = f"{m.group(1)}:{m.group(2)}"
        src = con.execute("SELECT c_path FROM unit WHERE module=? AND name=?",
                          (m.group(1), m.group(2))).fetchone()
        if not src or not src[0] or not (ROOT / src[0]).is_file():
            continue
        text = (ROOT / src[0]).read_text(errors="replace")
        h = P._shape_hash(P._shape_of(text))
        try:
            P._record_fix(con, h, tr, unit, {}, {}, scope or "", "medium")
            added += 1
        except Exception:  # noqa: BLE001
            pass
    return added


def _stats(con) -> dict:
    n_store = con.execute("SELECT COUNT(*) FROM shape_store").fetchone()[0]
    n_unit = con.execute("SELECT COUNT(*) FROM unit_shape").fetchone()[0]
    n_fix = con.execute("SELECT COUNT(*) FROM shape_fix").fetchone()[0]
    top = [{"shape_hash": r[0], "n_units": r[1]}
           for r in con.execute("SELECT shape_hash, n_units FROM shape_store "
                                "ORDER BY n_units DESC LIMIT 5")]
    return {"shapes": n_store, "unit_shapes": n_unit, "fixes": n_fix, "top_shapes": top}


def main(argv=None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--incremental", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--no-fixes", action="store_true")
    a = ap.parse_args(argv)
    print(json.dumps(backfill(a.incremental, a.limit, not a.no_fixes), indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
