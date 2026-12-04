#!/usr/bin/env python3
"""The streak gates must scan an index, not fetch every candidate row (#2265).

auto250_191035 (the first `--limit 50 --order shuffled` pass) spent 42 minutes inside
`stagnant_close_units` before searching a single unit.  Each of the five gate functions runs

    SELECT ... FROM candidate WHERE ts IS NOT NULL ORDER BY unit, ts DESC

over 135,940 rows of a 20 GB table.  `candidate_unit` was the chosen index, so every row was
an index hit plus a row-page fetch: 21 GB read from disk for one selection.  The gates need
nine narrow columns, so a covering index (unit, ts DESC, ...payload) answers the scan in
index order, with no row fetch and no sort.  This test builds the real `candidate` shape,
lets `db._ensure_hot_partial_indexes` create the index, and then EXECUTES the four gate
functions so the SQL under test cannot drift from the SQL in `candidate_factory.py`.
"""
from __future__ import annotations

import random
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import db  # noqa: E402

STREAK_SQL = "FROM candidate WHERE ts IS NOT NULL ORDER BY unit, ts DESC"


def _bench(units: int = 8, rows: int = 5, seed: int = 2265) -> sqlite3.Connection:
    """A miniature `candidate` table with the columns the gates read."""
    con = sqlite3.connect(":memory:")
    con.executescript(
        "CREATE TABLE candidate ("
        " wave TEXT NOT NULL, unit TEXT NOT NULL, module TEXT NOT NULL,"
        " name TEXT NOT NULL, path TEXT, sha1 TEXT NOT NULL DEFAULT '',"
        " built INTEGER NOT NULL DEFAULT 1, size_equal INTEGER NOT NULL DEFAULT 0,"
        " multiset_equal INTEGER NOT NULL DEFAULT 0, seq_exact REAL, folded_exact REAL,"
        " residual_blocks INTEGER, installable INTEGER NOT NULL DEFAULT 0,"
        " not_installable TEXT NOT NULL DEFAULT '[]',"
        " residual_json TEXT NOT NULL DEFAULT '{}', ts REAL NOT NULL,"
        " asm_block INTEGER NOT NULL DEFAULT 0, PRIMARY KEY (wave, unit));"
        "CREATE TABLE candidate_try (unit TEXT, wave TEXT, stage TEXT, strategy TEXT,"
        " ts REAL);")
    rng = random.Random(seed)
    wide = "r" * 4000
    # A clock AFTER every fixer mtime: the gates are gated on `newest_fixer <= oldest`, so
    # rows written "now" are the only ones that can actually classify and iterate.
    import time  # noqa: PLC0415
    base = time.time() + 3600.0
    for u in range(units):
        unit = f"main:fn_{u:08X}"
        for r in range(rows):
            con.execute(
                "INSERT INTO candidate (wave,unit,module,name,path,sha1,size_equal,"
                "multiset_equal,seq_exact,folded_exact,installable,residual_json,ts,"
                "asm_block) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,0)",
                (f"w{r}", unit, "main", f"fn_{u:08X}", f"scratch/cand/{unit}.c",
                 f"{u:04x}{r:04x}", 1, 1, round(rng.uniform(90, 100), 2),
                 round(rng.uniform(90, 100), 2), 0, wide, base + r))
            con.execute("INSERT INTO candidate_try VALUES (?,?,?,?,?)",
                        (unit, f"w{r}", "post", "corpus-chain:x", base + r))
    con.commit()
    return con


class _Recorder:
    """Connection proxy that remembers every statement the gate functions run."""

    def __init__(self, inner):
        self._inner = inner
        self.sql: list[str] = []

    def execute(self, sql, *args, **kwargs):
        self.sql.append(sql)
        return self._inner.execute(sql, *args, **kwargs)


def _gates():
    import candidate_factory as CF  # noqa: PLC0415 - heavy module, only this test needs it
    return (
        ("_ladder_saturated_units", CF._ladder_saturated_units),
        ("chronic_repeat_units", CF.chronic_repeat_units),
        ("stagnant_close_units", CF.stagnant_close_units),
        ("stagnant_tuple_units", CF.stagnant_tuple_units),
    )


def _run_all(con) -> dict:
    out = {}
    for name, fn in _gates():
        rec = _Recorder(con)
        out[name] = fn(rec)
        streak = [s for s in rec.sql if STREAK_SQL in " ".join(s.split())]
        assert streak, (f"{name} no longer runs the streak scan; the index covers the "
                        f"wrong query now: {rec.sql!r}")
        for sql in streak:
            plan = [r[3] for r in con.execute("EXPLAIN QUERY PLAN " + sql)]
            joined = " ".join(plan)
            assert "candidate_streak_scan" in joined, (
                f"{name} does not use the covering streak index: {plan!r}")
            assert "COVERING INDEX" in joined, (
                f"{name} still fetches row pages for the streak scan: {plan!r}")
            assert "TEMP B-TREE" not in joined, (
                f"{name} still sorts the streak scan: {plan!r}")
    return out


def check_streak_gates_scan_the_covering_index():
    con = _bench()
    without = _run_all_as_plain(con)     # reference answers, rows still bare
    db._ensure_hot_partial_indexes(con)
    names = {r[0] for r in con.execute(
        "SELECT name FROM sqlite_master WHERE type='index'")}
    assert "candidate_streak_scan" in names, (
        "the streak index was not created: %r" % (names,))
    with_index = _run_all(con)
    assert with_index == without, (
        "the covering index changed a gate's answer - it must only change the plan")


def _run_all_as_plain(con) -> dict:
    # Same calls, no recorder: the functions must produce identical results with and without
    # the index, so this doubles as the correctness half of the test.
    return {name: fn(con) for name, fn in _gates()}


def check_streak_index_is_in_the_stamped_generation():
    """An existing project.db never re-runs DDL unless the stamp moves (#1908)."""
    assert "candidate_streak_scan" in db._schema_payload(), (
        "HOT_SCAN_INDEXES is not part of the schema generation: a live database that is "
        "already stamped would keep reading tens of GB per selection")


def check_index_is_skipped_when_a_reduced_fixture_lacks_a_column():
    """A fixture that does not declare the payload columns must not fail the DDL."""
    con = sqlite3.connect(":memory:")
    con.execute(
        "CREATE TABLE candidate (unit TEXT, ts REAL, wave TEXT, sha1 TEXT,"
        " built INTEGER, asm_block INTEGER, path TEXT, size_equal INTEGER,"
        " multiset_equal INTEGER, seq_exact REAL, folded_exact REAL)")
    db._ensure_hot_partial_indexes(con)      # must not raise
    names = {r[0] for r in con.execute(
        "SELECT name FROM sqlite_master WHERE type='index'")}
    assert "candidate_streak_scan" not in names, (
        "the index was built on a table missing its payload columns: %r" % (names,))
