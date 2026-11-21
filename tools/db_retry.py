#!/usr/bin/env python3
"""Bounded retry for the short bookkeeping writes that carry findings and defects.

A prune (tools/db_prune.py) can own project.db's write lock for minutes.  Until
2026-11-20 the two MCP filing paths dropped the row on the FIRST OperationalError
(defect #1544, auto128 pass 9: two finding_add calls lost the pass-8 finding while
db_prune PID 87262 held the lock for 3m28s), even though cand_store.save survived
the very same prune because it retried (defect #1534).  A filing is evidence the
next wave inherits; losing it silently is worse than waiting.  One bounded backoff
for every short write path, with a wall-clock budget kept under the calling MCP
tool's own timeout (finding_add 60 s, defect_add 30 s).
"""
from __future__ import annotations

import os
import sqlite3
import time

WRITE_BUDGET_S = float(os.environ.get("SFA_DB_WRITE_BUDGET") or "40.0")
WRITE_BACKOFF_S = 0.5


def locked(exc: sqlite3.OperationalError) -> bool:
    return any(k in str(exc).lower() for k in ("locked", "busy"))


def write_with_retry(conn: sqlite3.Connection, fn, budget_s: float | None = None):
    """Run one complete write transaction (`fn` executes and commits) with backoff.

    `fn` is re-called from the start on a transient lock, so it must rebuild every
    statement from its arguments rather than reuse a prepared cursor.  Raises the
    last OperationalError once the budget is spent or the failure is not a lock.
    """
    budget = WRITE_BUDGET_S if budget_s is None else float(budget_s)
    deadline = time.monotonic() + max(0.0, budget)
    while True:
        try:
            return fn()
        except sqlite3.OperationalError as exc:
            left = deadline - time.monotonic()
            if not locked(exc) or left <= 0:
                raise
            try:
                conn.rollback()      # a failed INSERT leaves an implicit transaction open
            except sqlite3.Error:
                pass
            time.sleep(min(WRITE_BACKOFF_S, left))
