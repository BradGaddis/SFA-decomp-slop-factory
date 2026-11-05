#!/usr/bin/env python3
"""`unit.c_path` must not outlive the source it names.

Journal defect (`audit_finding` 19): the upsert used
`c_path=COALESCE(excluded.c_path, unit.c_path)`, so a unit whose source was deleted kept
the old path. 155 rows with status != 'matched' pointed at files that do not exist, and a
consumer had to use the filesystem instead of the database.
"""
from __future__ import annotations

import sqlite3

import db

ARGS = ("fn_x", "main", "code", 100, 0, 1, "matched", 100.0, "src/GF7E01/fn_x.c")


def _db() -> sqlite3.Connection:
    conn = sqlite3.connect(":memory:")
    conn.executescript(db.SCHEMA)
    return conn


def check_deleted_source_clears_c_path():
    conn = _db()
    conn.execute(db.UNIT_UPSERT, ARGS)
    assert conn.execute("select c_path from unit").fetchone()[0] == "src/GF7E01/fn_x.c"
    gone = list(ARGS)
    gone[6], gone[7], gone[8] = "asm", 0.0, None
    conn.execute(db.UNIT_UPSERT, tuple(gone))
    row = conn.execute("select status, c_path from unit").fetchone()
    assert row[0] == "asm"
    assert row[1] is None, f"a deleted source still has c_path={row[1]!r}"


def check_needs_tu_without_source_keeps_status_but_clears_path():
    conn = _db()
    conn.execute(db.UNIT_UPSERT, ARGS)
    conn.execute("update unit set status='needs-tu'")
    gone = list(ARGS)
    gone[6], gone[7], gone[8] = "asm", 0.0, None
    conn.execute(db.UNIT_UPSERT, tuple(gone))
    status, c_path = conn.execute("select status, c_path from unit").fetchone()
    assert status == "needs-tu", status
    assert c_path is None, c_path
