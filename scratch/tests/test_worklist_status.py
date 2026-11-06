#!/usr/bin/env python3
"""Derived work lists must not keep installed units (journal 5 and 6).

Both defects are the same shape: a materialized table is written from `unit.status`, the
installer then changes status, and every reader believes the snapshot.

* `queue` kept `fn_801438E4` (224 B), `fn_801439D8` (212 B), `fn_801551DC` (196 B) in
  band <= 256 after all three were installed, so every "N left" count was three high.
* `sib_template` listed `fn_801BE2A8`, `fn_801E5EC0` and `auto_fn_800D5D08_text` as open
  members while `unit.status='matched'` for all three.

The fix is a cheap refresh at every read path, not a promise to rebuild after each install.
"""
from __future__ import annotations

import sqlite3

import dup_scan
import sib_census
import workqueue


def _conn(schema: str) -> sqlite3.Connection:
    conn = sqlite3.connect(":memory:")
    conn.executescript(schema)
    return conn


def check_queue_refresh_drops_installed_and_missing_units():
    conn = _conn("""
        CREATE TABLE queue(module TEXT, unit TEXT, bytes INT, band INT, functions INT,
                           blocker TEXT, detail TEXT, extab INT, jumptable INT,
                           owns_data TEXT, cluster TEXT, compiler TEXT);
        CREATE TABLE unit(module TEXT, name TEXT, status TEXT);
        INSERT INTO unit VALUES('main','fn_801438E4','matched'),
                               ('main','fn_open','asm');
        INSERT INTO queue VALUES('main','fn_801438E4',224,256,1,'text','',0,0,'','',''),
                              ('main','fn_open',100,128,1,'text','',0,0,'','',''),
                              ('main','fn_gone',80,128,1,'text','',0,0,'','','');
    """)
    stats = workqueue.refresh(conn)
    assert stats == {"matched_removed": 1, "unit_gone_removed": 1}, stats
    left = [r[0] for r in conn.execute("SELECT unit FROM queue")]
    assert left == ["fn_open"], left


def check_sib_template_refresh_drops_now_matched_open_members():
    conn = _conn("""
        CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT);
        CREATE TABLE sib_clone(cluster TEXT, module TEXT, skel TEXT, members TEXT,
            n_matched INT, matched TEXT, n_open INT, open_members TEXT, bytes INT,
            bytes_matched INT, bytes_open INT, template TEXT);
        CREATE TABLE sib_template(skel TEXT, matched TEXT, open_members TEXT,
            n_matched INT, n_open INT, bytes_open INT);
        INSERT INTO unit VALUES('main','fn_801BE2A8','matched',44),
                               ('main','fn_801E5EC0','matched',160),
                               ('main','fn_open','asm',80);
        INSERT INTO sib_clone VALUES('c1','main','s1','["fn_801BE2A8","fn_open"]',
            1,'["fn_801BE2A8"]',1,'["fn_open"]',124,44,80,NULL);
        INSERT INTO sib_template VALUES('s1','["main:fn_801BE2A8"]',
            '["main:fn_801BE2A8"]',1,1,44);
        INSERT INTO sib_template VALUES('s2','["main:fn_801E5EC0"]',
            '["main:fn_801E5EC0"]',1,1,160);
        INSERT INTO sib_template VALUES('s3','["main:fn_801E5EC0"]',
            '["main:fn_open"]',1,1,80);
    """)
    sib_census.refresh_status(conn)
    templates = {r[0]: r for r in conn.execute(
        "SELECT skel, matched, open_members, n_open, bytes_open FROM sib_template")}
    assert set(templates) == {"s3"}, templates
    assert '"main:fn_open"' in templates["s3"][2], templates["s3"]
    clone = conn.execute(
        "SELECT n_matched, matched, n_open, open_members, bytes_open FROM sib_clone").fetchone()
    assert clone == (1, '["fn_801BE2A8"]', 1, '["fn_open"]', 80), clone


def check_dup_scan_refresh_recounts_open_members():
    conn = _conn("""
        CREATE TABLE cluster(hash TEXT, bytes INT, nrel INT, units INT, open_units INT,
                             open_bytes INT, modules TEXT, members TEXT);
        INSERT INTO cluster VALUES('h1',44,1,2,2,124,'main',
                                   '["main:fn_801BE2A8","main:fn_open"]');
        INSERT INTO cluster VALUES('h2',160,1,2,2,160,'main',
                                   '["main:fn_801E5EC0","main:fn_open"]');
    """)
    units = _conn("""
        CREATE TABLE unit(module TEXT, name TEXT, text_size INT, status TEXT);
        INSERT INTO unit VALUES('main','fn_801BE2A8',44,'matched'),
                               ('main','fn_801E5EC0',160,'matched'),
                               ('main','fn_open',80,'asm');
    """)
    status = {(m, n): s for m, n, _t, s in units.execute(
        "SELECT module, name, text_size, status FROM unit")}
    old = dup_scan.status_db
    dup_scan.status_db = lambda: units
    try:
        n = dup_scan.refresh_status(conn, status)
    finally:
        dup_scan.status_db = old
    assert n == 2
    rows = dict(conn.execute("SELECT hash, open_units || ':' || open_bytes FROM cluster"))
    assert rows == {"h1": "1:80", "h2": "1:80"}, rows
