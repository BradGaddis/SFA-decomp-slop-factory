#!/usr/bin/env python3
"""Regression gates for the factory watcher's run-level progress panel.

The watcher's per-pass SWEEP row reports what one pass did.  That is not the same as
what the RUN did: a pass can "gain" by bouncing a unit between stored bodies, or by
comparing against a prior body whose path was invalidated.  `_run_summary` is the
authoritative view, so these fixtures pin its three verdicts:

    improved   the best run body beats the best body the unit held BEFORE the run
    first      the unit had no body before the run
    churn      repeated attempts but no body above the run-start baseline
"""
from __future__ import annotations

import sqlite3

import factory_watch as FW


CAND_COLS = ("unit, wave, ts, size_equal, multiset_equal, seq_exact, folded_exact, "
             "residual_blocks, asm_block, installable, built, next_lever")


def _fixture() -> sqlite3.Connection:
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE candidate_wave (wave TEXT, started REAL, finished REAL, "
                "units INT, exact INT, installable INT, new_installable INT, cpu_s REAL)")
    con.execute(f"CREATE TABLE candidate ({CAND_COLS})")
    con.execute("CREATE TABLE unit (module TEXT, name TEXT, status TEXT, "
                "text_size INT, kind TEXT)")
    con.execute("INSERT INTO unit VALUES ('u','gain','asm',100,'code')")
    for wave, started, finished in (("auto9_100000", 1000.0, 1060.0),
                                    ("auto9_100100", 1100.0, 1160.0)):
        con.execute("INSERT INTO candidate_wave VALUES (?,?,?,50,0,0,0,10.0)",
                    (wave, started, finished))

    def add(unit, wave, ts, seq, fold, size=0, multi=0, installable=0, blocks=0,
            asm=0, lever=""):
        con.execute(f"INSERT INTO candidate ({CAND_COLS}) VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    (unit, wave, ts, size, multi, seq, fold, blocks, asm,
                     installable, 0, lever))

    # Pre-run baselines.  `churn` starts at 50, so cycling 45..48 must never be a gain.
    add("u:churn", "auto8_090000", 900.0, 50.0, 60.0)
    add("u:gain", "auto8_090000", 901.0, 40.0, 40.0)
    # Run pass 1: churn cycles below its baseline, gain buys size_equal, first appears.
    add("u:churn", "auto9_100000", 1001.0, 45.0, 55.0)
    add("u:churn", "auto9_100000", 1002.0, 46.0, 56.0)
    add("u:churn", "auto9_100000", 1003.0, 47.0, 57.0)
    add("u:first", "auto9_100000", 1004.0, 20.0, 25.0)
    add("u:gain", "auto9_100000", 1005.0, 44.0, 44.0, size=1)
    # Run pass 2: gain lifts again (a second gain event, same improved unit); churn keeps
    # cycling; a lane writes a perfect body under a different prefix and must be ignored.
    add("u:gain", "auto9_100100", 1101.0, 46.0, 46.0, size=1)
    add("u:churn", "auto9_100100", 1102.0, 48.0, 58.0)
    add("u:churn", "auto9_100100", 1103.0, 47.0, 57.0)
    add("u:lane", "laneP_100200", 1104.0, 100.0, 100.0, size=1, multi=1, installable=1)
    return con


def check_run_summary_reports_net_gain_not_per_pass_churn():
    con = _fixture()
    try:
        got = FW._run_summary(con, now=1200.0)
    finally:
        con.close()
    assert got["prefix"] == "auto9", got["prefix"]
    assert got["passes"] == 2, got["passes"]
    # The lane's `u:lane` row is outside the prefix: it must not enter any count.
    assert got["units"] == 3, got["units"]
    assert got["measurements"] == 8, got["measurements"]
    assert got["improved_units"] == 1, got["improved_units"]
    assert got["gain_events"] == 2, got["gain_events"]
    assert got["first_units"] == 1, got["first_units"]
    assert got["new_installable"] == 0, got["new_installable"]
    assert got["gain_series"] == [1, 1], got["gain_series"]
    assert got["attempt_series"] == [5, 3], got["attempt_series"]
    mover = got["movers"][0]
    assert mover["unit"] == "u:gain", mover
    assert (mover["dsize"], mover["dseq"], mover["dfold"]) == (1, 6.0, 6.0), mover
    assert mover["best"][2] == 46.0 and mover["best"][3] == 46.0, mover
    # `u:churn` was tried five times across both passes and never beat 50.0.
    churn = {item["unit"]: item for item in got["churn"]}
    assert set(churn) == {"u:churn"}, churn
    assert churn["u:churn"]["attempts"] == 5, churn["u:churn"]
    assert churn["u:churn"]["passes"] == 2, churn["u:churn"]
    assert churn["u:churn"]["best_seq"] == 48.0, churn["u:churn"]
    assert churn["u:churn"]["net"] == -2.0, churn["u:churn"]


def check_run_summary_ignores_a_block_only_regression():
    """A pre-run row with no block count (0) must not make a later body look worse."""
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE candidate_wave (wave TEXT, started REAL, finished REAL, "
                "units INT, exact INT, installable INT, new_installable INT, cpu_s REAL)")
    con.execute(f"CREATE TABLE candidate ({CAND_COLS})")
    con.execute("CREATE TABLE unit (module TEXT, name TEXT, status TEXT, "
                "text_size INT, kind TEXT)")
    con.execute("INSERT INTO candidate_wave VALUES ('auto9_100000',1000.0,1060.0,"
                "50,0,0,0,10.0)")
    con.execute(f"INSERT INTO candidate ({CAND_COLS}) VALUES "
                "('u:a','auto8_090000',900.0,0,0,40.0,40.0,0,0,0,0,'')")
    con.execute(f"INSERT INTO candidate ({CAND_COLS}) VALUES "
                "('u:a','auto9_100000',1001.0,0,0,40.0,40.0,54,0,0,0,'')")
    try:
        got = FW._run_summary(con, now=1200.0)
    finally:
        con.close()
    assert got["improved_units"] == 0, got
    assert got["regressed_units"] == 0, got
    assert got["churn"] == [], got["churn"]


def check_run_summary_empty_without_passes():
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE candidate_wave (wave TEXT, started REAL, finished REAL, "
                "units INT, exact INT, installable INT, new_installable INT, cpu_s REAL)")
    con.execute(f"CREATE TABLE candidate ({CAND_COLS})")
    try:
        assert FW._run_summary(con, now=1.0) == {}
    finally:
        con.close()


def check_spark_keeps_a_single_spike():
    assert FW._spark([]) == ""
    assert FW._spark([0, 0, 0]) == "▁▁▁", FW._spark([0, 0, 0])
    # Down-sampling takes the MAX of each bucket, so a one-pass gain is never averaged out.
    assert "█" in FW._spark([0] * 20 + [9] + [0] * 20, 10)
    assert FW._wave_prefix("auto254_153346-piece") == "auto254"
    assert FW._wave_parent("auto254_153346-piece") == "auto254_153346"
    assert FW._wave_prefix("lane-not-a-pass") == ""
