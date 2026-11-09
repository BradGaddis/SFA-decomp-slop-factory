#!/usr/bin/env python3
"""Cross-tool memo of BODY MEASUREMENTS, keyed by body content.

WHY THIS EXISTS
---------------
`probe_cache` only serves `probe_body`. Every other tool that compiles a body -
`body_report`, `diff_report`, `post_chain`, `permute_*`, the C++ lanes - either recompiles it or
never records the progress tuple at all. Two consequences hurt this project:

1. Ranking. `candidate_body` sorted stored bodies by `pct`, the FIXED-OFFSET measure that
   falls when a correction relocates a block. A lane was sent to a body at 7.29% positional
   while a size-exact, 86%-sequence body sat in the same table, and it re-derived the unit.
2. Consistency. The same body measured at two recipes gave two answers, and neither tool could
   see the other's number.

This module stores the tuple once per (body content, recipe) and answers lookups by body alone,
so ranking and triage can ask "what do we already know about this body?" without compiling.

The measurements are produced by `body_report.metrics(obj, retail)` - one implementation of
size_equal / seq_exact / folded_exact for every writer.
"""
from __future__ import annotations

import json
import sqlite3
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]  # tools/mcp/handlers/memo.py -> repo root
DB = ROOT / "scratch" / "data" / "project.db"

_SCHEMA = (
    "CREATE TABLE IF NOT EXISTS body_measure ("
    "unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT, post TEXT, "
    "pct REAL, size_cand INTEGER, size_retail INTEGER, size_equal INTEGER, "
    "seq_exact REAL, folded_exact REAL, multiset_equal INTEGER, "
    "classes TEXT, ts REAL, "
    "PRIMARY KEY (unit, sha1, compiler, flags, post))")


def _connect() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=60)
    con.execute("PRAGMA busy_timeout=60000")
    con.execute(_SCHEMA)
    con.execute("CREATE INDEX IF NOT EXISTS idx_bm_unit ON body_measure(unit, sha1)")
    return con


def ensure() -> None:
    """Create the table if this is the first tool to touch it."""
    try:
        _connect().close()
    except Exception:  # noqa: BLE001
        pass


def _flags_key(flags) -> str:
    if isinstance(flags, str):
        return flags
    return " ".join(str(f) for f in (flags or []))


def record(unit: str, sha1: str, compiler: str | None, flags, post: str | None,
           measure: dict) -> None:
    """Store one measurement. Best-effort: a memo failure must never fail a tool."""
    if not unit or not sha1 or not measure:
        return
    try:
        con = _connect()
        try:
            con.execute(
                "INSERT OR REPLACE INTO body_measure"
                "(unit, sha1, compiler, flags, post, pct, size_cand, size_retail, size_equal,"
                " seq_exact, folded_exact, multiset_equal, classes, ts) "
                "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                (unit, sha1, compiler or "", _flags_key(flags), post or "",
                 measure.get("positional_pct"), (measure.get("size") or {}).get("cand"),
                 (measure.get("size") or {}).get("retail"),
                 1 if measure.get("size_equal") else 0,
                 measure.get("seq_exact"), measure.get("folded_exact"),
                 1 if measure.get("multiset_equal") else 0,
                 json.dumps(measure.get("opcode_bag") or {}), time.time()))
            con.commit()
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - measurement is the product, the memo is a cache
        pass


def lookup(unit: str, sha1: str, compiler: str | None = None, flags=None,
           post: str | None = None) -> dict | None:
    """Exact-recipe lookup."""
    try:
        con = _connect()
        try:
            row = con.execute(
                "SELECT pct, size_cand, size_retail, size_equal, seq_exact, folded_exact,"
                " multiset_equal, classes, ts, compiler, flags, post FROM body_measure "
                "WHERE unit=? AND sha1=? AND compiler=? AND flags=? AND post=?",
                (unit, sha1, compiler or "", _flags_key(flags), post or "")).fetchone()
        finally:
            con.close()
    except Exception:  # noqa: BLE001
        return None
    return _row_full(row)


def best_for(unit: str, sha1: str, compiler: str | None = None,
             flags=None) -> dict | None:
    """Best-known measurement of this body - what a ranker needs.

    With `compiler`/`flags` the search is restricted to that recipe. The returned dict names
    the recipe it came from under `measured_with`: a lane that re-measures a body with the
    recipe the row advertises must get the number it was shown. Before this, `candidate_body`
    paired a body's stored recipe with a score measured under a DIFFERENT compiler, and the
    lane measured 52.57 where the tool promised 58.01.
    """
    sql = ("SELECT pct, size_cand, size_retail, size_equal, seq_exact, folded_exact,"
           " multiset_equal, classes, ts, compiler, flags, post FROM body_measure "
           "WHERE unit=? AND sha1=?")
    args: list = [unit, sha1]
    if compiler:
        sql += " AND compiler=?"
        args.append(compiler)
    if flags is not None:
        sql += " AND flags=?"
        args.append(_flags_key(flags))
    sql += " ORDER BY size_equal DESC, seq_exact DESC, pct DESC LIMIT 1"
    try:
        con = _connect()
        try:
            row = con.execute(sql, args).fetchone()
        finally:
            con.close()
    except Exception:  # noqa: BLE001
        return None
    return _row_full(row)


def _row_full(row) -> dict | None:
    if not row:
        return None
    d = _row(row[:9])
    if d is None:
        return None
    d["measured_with"] = {"compiler": row[9], "flags": row[10], "post": row[11]}
    return d


def _row(row) -> dict | None:
    if not row:
        return None
    pct, sc, sr, se, seq, folded, me, classes, ts = row
    try:
        cls = json.loads(classes or "{}")
    except ValueError:
        cls = {}
    return {"positional_pct": pct, "size": {"cand": sc, "retail": sr},
            "size_equal": bool(se), "seq_exact": seq, "folded_exact": folded,
            "multiset_equal": bool(me), "opcode_bag": cls, "ts": ts}
