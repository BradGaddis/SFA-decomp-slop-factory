#!/usr/bin/env python3
"""`w_tu2_status` must store measurements, not literals.

Journal defect (`audit_finding` 10): `w_tu2_auto.py` wrote
    (cluster, module, members, json.dumps([]), 0, src, state, best_pct, ..., 0.0)
so `sum(bytes)` was 0, `open` was always `[]` and `ts` was always 0.0 - the table reads
"no work here" while `w_tu2_residual` lists 288 clusters / 443 KB.
"""
from __future__ import annotations

import json
import sqlite3

import w_tu2_auto


def _conn() -> sqlite3.Connection:
    conn = sqlite3.connect(":memory:")
    conn.execute("create table unit(module text, name text, status text, text_size int)")
    conn.execute("insert into unit values ('m2','fn_6_65FC','matched',796)")
    conn.execute("insert into unit values ('m2','fn_6_6918','needs-tu',12348)")
    return conn


def _result() -> dict:
    return {"cluster": "m2:fn_6_65FC", "module": "m2",
            "units": ["m2:fn_6_65FC", "m2:fn_6_6918"],
            "open": ["m2:fn_6_6918"], "src": "/scratch/x.c", "exact": 1,
            "state": "near", "best_pct": 42.5, "compiler": "GC/1.3", "flags": "-O4,p",
            "note": ""}


def check_status_row_is_measured():
    row = w_tu2_auto.status_row(_result(), _conn())
    cluster, module, members, open_members, bytes_open, src, state, pct = row[:8]
    assert cluster == "m2:fn_6_65FC"
    assert json.loads(open_members) == ["m2:fn_6_6918"], open_members
    assert bytes_open == 12348, f"open bytes are {bytes_open}, not the measured 12,348"
    ts = row[-1]
    assert ts > 1_700_000_000, f"ts is a literal ({ts}), not a measurement time"


def check_open_bytes_follow_the_open_set():
    res = _result()
    res["open"] = []
    row = w_tu2_auto.status_row(res, _conn())
    assert row[4] == 0
    assert json.loads(row[3]) == []


def check_backfill_measures_stored_rows():
    conn = _conn()
    conn.execute("create table tu_cluster(cluster text primary key, units text)")
    conn.execute("create table w_tu2_status(cluster text primary key, module text, "
                 "members text, open text, bytes int, src text, state text, best_pct real, "
                 "compiler text, flags text, note text, ts real)")
    conn.execute("insert into tu_cluster values ('m2:fn_6_65FC', ?)",
                 (json.dumps(["m2:fn_6_65FC", "m2:fn_6_6918"]),))
    conn.execute("insert into w_tu2_status values ('m2:fn_6_65FC','m2','[]','[]',0,'',"
                 "'near',42.5,'','','',0.0)")
    n = w_tu2_auto.backfill_status(conn)
    bytes_open, open_members, ts = conn.execute(
        "select bytes, open, ts from w_tu2_status").fetchone()
    assert n == 1
    assert bytes_open == 12348, bytes_open
    assert json.loads(open_members) == ["m2:fn_6_6918"], open_members
    assert ts > 1_700_000_000, ts
