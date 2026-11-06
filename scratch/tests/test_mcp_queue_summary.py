#!/usr/bin/env python3
"""The MCP queue summary must not present `blocker` as a work classification.

Measured: a sweep of all 2,804 open units classified every `blocker` label across every
measured class - `extab` 1,033 broke down as 388 lift-fails / 310 shape 75-95 / 306 shape<75 /
28 shape>=95, and 1,026 of them own nothing but the automatic 8-byte `.extab` + 12-byte
`.extabindex` pair that mwcc emits for any function containing a call. Two waves were sent at
that label as if it were a work class. The summary now carries the measured taxonomy next to
it and says, in the payload, which one to choose from, so the next reader does not have to
find this out by measuring it again.
"""
from __future__ import annotations

import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import workqueue  # noqa: E402
from handlers import knowledge  # noqa: E402


def _conn(with_rollup: bool) -> sqlite3.Connection:
    conn = sqlite3.connect(":memory:")
    conn.execute(workqueue.SCHEMA)
    conn.executemany(
        "INSERT INTO queue(module,unit,bytes,band,functions,blocker,detail,extab,jumptable,"
        "owns_data,cluster,compiler) VALUES(?,?,?,?,?,?,?,?,?,?,?,?)",
        [("main", "a", 100, 128, 1, "extab", "", 1, 0, "", "", ""),
         ("main", "b", 300, 512, 1, "pool", "", 0, 0, "", "", ""),
         ("main", "c", 500, 1024, 1, "text", "", 0, 0, "", "", "")])
    if with_rollup:
        conn.execute("CREATE TABLE queue_measured (module TEXT, unit TEXT, bytes INTEGER, "
                     "cls TEXT, ts REAL)")
        conn.executemany("INSERT INTO queue_measured VALUES(?,?,?,?,1.0)",
                         [("main", "a", 100, "lift-fails"),
                          ("main", "b", 300, "shape 75-95"),
                          ("main", "c", 500, "shape 75-95")])
        conn.execute("CREATE TABLE queue_measured_rollup (cls TEXT, units INTEGER, "
                     "bytes INTEGER, ts REAL)")
        conn.executemany("INSERT INTO queue_measured_rollup VALUES(?,?,?,1.0)",
                         [("lift-fails", 1, 100), ("shape 75-95", 2, 800)])
    conn.commit()
    return conn


def _patch(conn):
    # Replace the handler's module-level reference, NOT the shared `db` module. Assigning
    # `knowledge.db.connect = ...` mutates the one module object every other test imports, so
    # the in-memory connection leaked into later tests ("no such table: unit"). A stub keeps
    # the patch inside this handler.
    class _Stub:
        @staticmethod
        def connect(*a, **k):
            return conn

        @staticmethod
        def init(*a, **k):
            return None

    knowledge.db = _Stub


def check_summary_reports_the_measured_taxonomy():
    conn = _conn(with_rollup=True)
    _patch(conn)
    out = knowledge.workqueue_summary()
    assert out["total"] == 3
    assert [r["cls"] for r in out["by_measured_class"]] == ["shape 75-95", "lift-fails"], out
    assert out["measured_units"] == 3
    assert "not a work classification" in out["note"], out["note"]


def check_summary_is_graceful_without_a_census():
    conn = _conn(with_rollup=False)
    _patch(conn)
    out = knowledge.workqueue_summary()
    assert out["total"] == 3
    assert out["by_measured_class"] == []
    assert "queue_measure.py" in out["note"], out["note"]


def check_partial_census_says_unmeasured_not_blocked():
    conn = _conn(with_rollup=True)
    conn.execute("DELETE FROM queue_measured WHERE unit='c'")
    conn.commit()
    _patch(conn)
    out = knowledge.workqueue_summary()
    assert out["measured_units"] == 2, out
    assert "unmeasured, not blocked" in out["note"], out["note"]
