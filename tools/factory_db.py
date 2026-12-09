#!/usr/bin/env python3
"""A small, fast evidence database for the factory's own bookkeeping.

WHY THIS EXISTS
---------------
The orchestration database is 60 GB and the orchestrator holds long write transactions while it
lands. Every factory tweak that touched it - the variant seen-set, the proof cache, the runtime
evidence, the pending-proof queue - paid that contention: heartbeats show 30 s busy waits and a
close pass spends its wall clock waiting, not compiling.

None of those tables is read by the orchestrator. They live here instead: a separate SQLite
file in WAL mode with a short busy timeout, so a lock in the big database cannot stall a search.
Tables that the orchestrator DOES read (installable_handoff, source_wall_handoff, candidate)
stay where they are.
"""
from __future__ import annotations

import sqlite3
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "factory_evidence.db"

SCHEMA = """
CREATE TABLE IF NOT EXISTS unit_variant_seen(
  unit TEXT, sha1 TEXT, recipe TEXT, ts REAL, PRIMARY KEY(unit, sha1, recipe));
CREATE TABLE IF NOT EXISTS image_proof(
  unit TEXT, sha1 TEXT, result TEXT, ts REAL, note TEXT, PRIMARY KEY(unit, sha1));
CREATE TABLE IF NOT EXISTS unit_runtime(
  unit TEXT, ts REAL, hit INTEGER, regs TEXT, r3_mem TEXT, r4_mem TEXT, note TEXT,
  PRIMARY KEY(unit, ts));
CREATE TABLE IF NOT EXISTS candidate_proof_pending(
  unit TEXT PRIMARY KEY, sha1 TEXT, src TEXT, compiler TEXT, flags TEXT,
  wave TEXT, ts REAL, tried INTEGER DEFAULT 0, note TEXT);
"""


def connect(timeout: float = 2.0) -> sqlite3.Connection:
    DB.parent.mkdir(parents=True, exist_ok=True)
    con = sqlite3.connect(DB, timeout=timeout)
    con.execute("PRAGMA journal_mode=WAL")
    con.execute(f"PRAGMA busy_timeout={int(timeout * 1000)}")
    con.executescript(SCHEMA)
    return con


def migrate_from(big_db: Path) -> dict:
    """Copy the evidence tables out of the orchestration DB once. Safe to re-run."""
    moved = {}
    if not Path(big_db).is_file():
        return moved
    try:
        src = sqlite3.connect(f"file:{big_db}?mode=ro", uri=True, timeout=5)
    except sqlite3.Error:
        return moved
    dst = connect()
    for table, cols in (
        ("unit_variant_seen", "unit, sha1, recipe, ts"),
        ("image_proof", "unit, sha1, result, ts, note"),
        ("unit_runtime", "unit, ts, hit, regs, r3_mem, r4_mem, note"),
        ("candidate_proof_pending", "unit, sha1, src, compiler, flags, wave, ts, tried, note"),
    ):
        try:
            rows = src.execute(f"SELECT {cols} FROM {table}").fetchall()
        except sqlite3.Error:
            continue
        if rows:
            dst.executemany(
                f"INSERT OR REPLACE INTO {table}({cols}) VALUES "
                f"({','.join('?' * len(cols.split(',')))})", rows)
            moved[table] = len(rows)
    dst.commit()
    dst.close()
    src.close()
    return moved


if __name__ == "__main__":
    print(migrate_from(ROOT / "scratch" / "data" / "project.db"))
