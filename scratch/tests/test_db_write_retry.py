#!/usr/bin/env python3
"""MCP filings must survive a transient project.db write lock (defect #1544).

auto128 pass 9: a background db_prune held the write lock for 3m28s and two
consecutive finding_add calls returned 'database is locked; row was NOT
recorded'.  cand_store.save survived the same prune because it retried.  These
cases pin the shared retry helper and the two filing paths that now use it.
"""
from __future__ import annotations

import sqlite3
import tempfile
import threading
import time
from pathlib import Path

import db
import db_retry
import factory_ops
import handlers.database as HDB


def _temp_db():
    return Path(tempfile.mkdtemp(prefix="filing-lock-")) / "project.db"


def _hold_and_file(path, file_fn, busy_timeout_ms=50):
    """Hold BEGIN IMMEDIATE, call `file_fn` in a thread, release, return its result."""
    holder = sqlite3.connect(path, timeout=30)
    holder.execute("PRAGMA busy_timeout=50")
    saved_backoff = db_retry.WRITE_BACKOFF_S
    db_retry.WRITE_BACKOFF_S = 0.01    # keep the regression to a fraction of a second
    result = {}
    thread = None
    try:
        holder.execute("CREATE TABLE IF NOT EXISTS probe(x INTEGER)")
        holder.commit()
        holder.execute("BEGIN IMMEDIATE")
        holder.execute("INSERT INTO probe VALUES(1)")
        thread = threading.Thread(target=lambda: result.update(out=file_fn()))
        thread.start()
        time.sleep(0.15)               # several locked attempts happen here
        holder.rollback()              # the prune finishes and yields the lock
        thread.join(timeout=20)
    finally:
        db_retry.WRITE_BACKOFF_S = saved_backoff
        try:
            holder.rollback()
        except sqlite3.Error:
            pass
        holder.close()
    assert thread is not None and not thread.is_alive(), "filing did not return"
    return result.get("out")


def check_write_with_retry_survives_a_transient_lock():
    path = _temp_db()
    holder = sqlite3.connect(path, timeout=30, check_same_thread=False)
    holder.execute("CREATE TABLE t(x INTEGER)")
    holder.commit()
    saved_backoff = db_retry.WRITE_BACKOFF_S
    db_retry.WRITE_BACKOFF_S = 0.01
    calls = []
    writer = sqlite3.connect(path, timeout=30, check_same_thread=False)
    writer.execute("PRAGMA busy_timeout=50")
    result = {}
    thread = None
    try:
        holder.execute("BEGIN IMMEDIATE")
        holder.execute("INSERT INTO t VALUES(1)")
        def _write():
            calls.append(1)
            writer.execute("INSERT INTO t VALUES(2)")
            writer.commit()
        thread = threading.Thread(target=lambda: result.update(out=db_retry.write_with_retry(
            writer, _write, budget_s=10.0)))
        thread.start()
        time.sleep(0.15)
        holder.rollback()
        thread.join(timeout=10)
    finally:
        db_retry.WRITE_BACKOFF_S = saved_backoff
        holder.close()
        writer.close()
    assert thread is not None and not thread.is_alive(), "write_with_retry did not return"
    assert len(calls) >= 2, f"the first attempt should have lost the lock: {calls}"
    # The holder's uncommitted row is rolled back with the lock; the retried write
    # is the one that must survive.
    assert sqlite3.connect(path).execute("SELECT x FROM t ORDER BY x").fetchall() == [(2,)]


def check_write_with_retry_does_not_retry_a_non_lock_error():
    path = _temp_db()
    con = sqlite3.connect(path)
    calls = []
    def _bad():
        calls.append(1)
        raise sqlite3.OperationalError("no such table: nowhere")
    try:
        db_retry.write_with_retry(con, _bad, budget_s=5.0)
    except sqlite3.OperationalError as exc:
        assert "no such table" in str(exc)
    else:
        raise AssertionError("a non-lock OperationalError was swallowed")
    assert len(calls) == 1, f"a schema error was retried {len(calls)} times"
    con.close()


def check_finding_add_survives_a_transient_lock():
    path = _temp_db()
    saved_path, saved_con = db.DB_PATH, HDB._write_con
    try:
        db.DB_PATH = path
        db.connect()                   # creates the finding + finding_unit schema
        def slow_con(busy_ms=4000):
            con = db.connect()
            con.execute("PRAGMA busy_timeout=50")
            return HDB._ensure_finding_unit(con)
        HDB._write_con = slow_con
        out = _hold_and_file(path, lambda: HDB.finding_add(
            claim="a filing that must not be lost", topic="retry-regression",
            evidence="synthetic lock", confidence="high", author="mcp:test"))
    finally:
        db.DB_PATH, HDB._write_con = saved_path, saved_con
    assert out and out.get("recorded"), f"finding_add dropped the row: {out}"
    rows = sqlite3.connect(path).execute(
        "SELECT topic FROM finding WHERE topic='retry-regression'").fetchall()
    assert rows == [("retry-regression",)], rows


def check_defect_add_survives_a_transient_lock():
    path = _temp_db()
    saved_path, saved_connect = db.DB_PATH, factory_ops.connect
    try:
        db.DB_PATH = path
        boot = db.connect()                 # creates the project schema
        db.ensure_schema(boot)
        boot.executescript(factory_ops._CAL_SCHEMA)   # before the lock is taken
        boot.commit()
        boot.close()
        def slow_connect(busy_ms=None):
            con = db.connect()
            con.execute("PRAGMA busy_timeout=50")
            return con
        factory_ops.connect = slow_connect
        out = _hold_and_file(path, lambda: factory_ops.defect_add(
            tool="tools/mcp/handlers/database.py::finding_add",
            detail="synthetic lock", severity="warn", wave="test"))
    finally:
        db.DB_PATH, factory_ops.connect = saved_path, saved_connect
    assert out and out.get("id"), f"defect_add dropped the row: {out}"
    rows = sqlite3.connect(path).execute(
        "SELECT detail FROM tool_defect WHERE detail='synthetic lock'").fetchall()
    assert rows == [("synthetic lock",)], rows
