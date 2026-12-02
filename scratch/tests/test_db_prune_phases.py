#!/usr/bin/env python3
"""A bounded prune must free raw evidence even when its keep sets do not fit (defect #2260).

auto249: the 60 GB project.db went 24 h without one row deleted.  `db_prune --apply
--wall-seconds 120` ran `prepare_keep()` first, which scans all 7.2 GB of `w_cand_src` to
build the keep tables; the progress handler interrupted it at 120 s, and `main()` returned 0
with "prune skipped".  The supervisor read rc 0 as success, stamped `last_prune`, and waited
another 6 h.  Meanwhile `permute_word` (15.3 GB) and `object_cache` (5.0 GB) - both of which
need NO keep set - were never touched.

These cases pin the three mechanisms that let that happen:
  1. the keep-set-free deletes run before any keep set is built,
  2. the row cap is an ordered seek, not a full sort, when `ts` has no index,
  3. a prune that cannot finish exits non-zero so the supervisor retries it.
"""
from __future__ import annotations

import sqlite3
import tempfile
import time
from pathlib import Path

import db_prune as PR

DAY = 86400.0


def _db():
    con = sqlite3.connect(":memory:")
    for ddl in (
        "CREATE TABLE permute_word (try_hash TEXT, unit TEXT, off INTEGER, ts REAL, "
        "strategy TEXT DEFAULT '')",
        "CREATE TABLE permute_pair (a TEXT, last_ts REAL)",
        "CREATE TABLE object_cache (sha TEXT, unit TEXT, ts REAL, payload TEXT)",
        "CREATE TABLE scratch_artifact (unit TEXT, wave TEXT, ts REAL)",
    ):
        con.execute(ddl)
    con.commit()
    return con


def _seed_old(con, table, col, n, age_days=9.0):
    now = time.time()
    for i in range(n):
        if table == "permute_word":
            con.execute(f"INSERT INTO {table}(unit, off, ts) VALUES(?,?,?)",
                        (f"u{i}", i, now - age_days * DAY))
        elif table == "permute_pair":
            con.execute(f"INSERT INTO {table}(a, last_ts) VALUES(?,?)",
                        (f"u{i}", now - age_days * DAY))
        else:
            con.execute(f"INSERT INTO {table}(unit, ts) VALUES(?,?)",
                        (f"u{i}", now - age_days * DAY))
    con.commit()


def check_plain_phase_deletes_without_any_keep_set():
    """permute_word/object_cache must be freed on a DB that has no keep-set tables at all."""
    con = _db()
    _seed_old(con, "permute_word", "ts", 500)
    _seed_old(con, "permute_pair", "last_ts", 300)
    _seed_old(con, "object_cache", "ts", 200)
    _seed_old(con, "scratch_artifact", "ts", 100)

    freed = PR.apply(con, keep_days=0.5, cache_days=0.5, keep_src_days=3.0,
                     keep_artifact_days=7.0, max_rows=0, deadline=None,
                     phases=(PR.PLAIN,))
    con.commit()
    assert freed["permute_word"] == 500, freed
    assert freed["permute_pair"] == 300, freed
    assert freed["object_cache"] == 200, freed
    assert freed["scratch_artifact"] == 100, freed
    # The kept phase is the one that needs the temp keep tables; selecting it alone on a
    # keep-set-free DB must fail loudly instead of silently deleting nothing.
    try:
        PR.apply(con, 0.5, 0.5, 3.0, 7.0, deadline=None, phases=(PR.KEPT,))
    except sqlite3.OperationalError:
        pass
    else:
        raise AssertionError("the kept phase must require prepare_keep()")
    con.close()


def check_cap_seeks_rowid_when_ts_has_no_index():
    """The hard row cap used `ORDER BY ts` with no ts index: a full sort per 20k batch.

    permute_word carries only `(unit, off)`, so every batch sorted 95.9M rows and the cap
    could not finish a single batch in 120 s.  The table is append-only in ts, so the
    ordered-rowid seek selects the same oldest rows in indexed time.
    """
    con = _db()
    now = time.time()
    for i in range(1000):
        con.execute("INSERT INTO permute_word(unit, off, ts) VALUES(?,?,?)",
                    (f"u{i:04d}", i, now - (1000 - i) * DAY))
    con.commit()
    plan = con.execute(
        "EXPLAIN QUERY PLAN SELECT rowid FROM permute_word ORDER BY rowid ASC LIMIT 10"
    ).fetchall()
    assert not any("B-TREE" in str(p[-1]).upper() for p in plan), plan

    t0 = time.monotonic()
    deleted = PR._cap(con, "permute_word", "ts", max_rows=100, out_of_time=None)
    elapsed = time.monotonic() - t0
    con.commit()
    assert deleted == 900, deleted
    left = [r[0] for r in con.execute("SELECT unit FROM permute_word ORDER BY ts ASC")]
    assert left == [f"u{i:04d}" for i in range(900, 1000)], left[:3]
    assert elapsed < 5.0, f"cap took {elapsed:.1f}s on 1000 rows; it is still sorting"
    con.close()


def check_cap_uses_ts_when_an_index_leads_with_it():
    """With a ts index the seek stays on ts, so a row inserted with an old timestamp is
    still the first row deleted even though its rowid is the newest."""
    con = _db()
    now = time.time()
    con.execute("CREATE INDEX pw_ts ON permute_word(ts)")
    for i in range(100):
        con.execute("INSERT INTO permute_word(unit, off, ts) VALUES(?,?,?)",
                    (f"u{i:03d}", i, now - (100 - i) * DAY))
    con.execute("INSERT INTO permute_word(unit, off, ts) VALUES('straggler', 0, ?)",
                (now - 999 * DAY,))
    con.commit()
    assert PR._ts_indexed(con, "permute_word", "ts") is True
    deleted = PR._cap(con, "permute_word", "ts", max_rows=100, out_of_time=None)
    con.commit()
    assert deleted == 1, deleted
    assert con.execute(
        "SELECT COUNT(*) FROM permute_word WHERE unit='straggler'").fetchone()[0] == 0
    con.close()


def check_interrupted_prune_exits_non_zero_but_keeps_plain_progress():
    """`main()` returned 0 after deleting nothing; the supervisor must see rc != 0."""
    path = Path(tempfile.mkdtemp(prefix="prune-phases-")) / "project.db"
    con = sqlite3.connect(path)
    con.execute("CREATE TABLE permute_word (unit TEXT, off INTEGER, ts REAL)")
    con.execute("CREATE TABLE permute_pair (a TEXT, last_ts REAL)")
    con.execute("CREATE TABLE object_cache (sha TEXT, unit TEXT, ts REAL)")
    con.execute("CREATE TABLE scratch_artifact (unit TEXT, wave TEXT, ts REAL)")
    old = time.time() - 9 * DAY
    for i in range(400):
        con.execute("INSERT INTO permute_word VALUES(?,?,?)", (f"u{i}", i, old))
    for i in range(10):
        con.execute("INSERT INTO permute_pair VALUES(?,?)", (f"u{i}", old))
        con.execute("INSERT INTO object_cache VALUES(?,?,?)", (f"s{i}", f"u{i}", old))
        con.execute("INSERT INTO scratch_artifact VALUES(?,?,?)", (f"u{i}", "w", old))
    con.commit()
    con.close()

    saved = (PR.connect, PR.prepare_keep)
    try:
        real = sqlite3.connect

        def connect():
            c = real(path, timeout=5)
            c.execute("PRAGMA busy_timeout=5000")
            return c

        def interrupted(_con):
            raise sqlite3.OperationalError("interrupted")

        PR.connect = connect
        PR.prepare_keep = interrupted
        rc = PR.main(["--apply", "--wall-seconds", "60", "--no-dbstat"])
    finally:
        PR.connect, PR.prepare_keep = saved

    assert rc == 3, f"an interrupted prune must not report success, got rc={rc}"
    con = sqlite3.connect(path)
    assert con.execute("SELECT COUNT(*) FROM permute_word").fetchone()[0] == 0, \
        "the keep-set-free phase must still have deleted its rows"
    assert con.execute("SELECT COUNT(*) FROM object_cache").fetchone()[0] == 0
    con.close()


def check_supervisor_reports_incomplete_prune_and_retries():
    """rc 0 with "prune skipped" is what told the supervisor the DB was bounded.

    A prune that could not finish now exits 3; the reaper must say so and clear the mark so
    the next pass retries instead of waiting out another 6 h window.
    """
    import contextlib
    import io
    import json
    import factory_loop as FL

    class _Proc:
        def __init__(self, rc):
            self.rc = rc

        def poll(self):
            return self.rc

    saved = (FL._PRUNE_PROC, FL._prune_mark)
    marks = []
    try:
        FL._prune_mark = lambda reset=False: marks.append(reset)
        FL._PRUNE_PROC = _Proc(3)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            FL._prune_reap()
        assert FL._PRUNE_PROC is None
        out = json.loads(buf.getvalue().strip().splitlines()[-1])
        assert out.get("prune_incomplete") is True and out.get("rc") == 3, out
        assert marks == [True], marks

        marks.clear()
        FL._PRUNE_PROC = _Proc(0)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            FL._prune_reap()
        out = json.loads(buf.getvalue().strip().splitlines()[-1])
        assert out.get("prune_done") is True and out.get("rc") == 0, out
        assert marks == [], marks
    finally:
        FL._PRUNE_PROC, FL._prune_mark = saved

