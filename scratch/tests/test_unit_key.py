#!/usr/bin/env python3
"""One canonical unit key, and views that apply it where the column mixes both forms.

Journal defect (`audit_finding` 26): `reloclass` is 70 % prefixed (`m0:fn_4_1FC0`), 30 %
bare (`fn_14_33E4`), and `asm_triage` / `jt_class` do the same. A join on the raw column
silently loses the prefixed rows (an audit reported 4,998 dangling rows when 40 were).
"""
from __future__ import annotations

import sqlite3

import db


def check_key_helper():
    assert db.unit_key("m0", "fn_14_33E4") == "m0:fn_14_33E4"
    assert db.unit_key(None, "fn_14_33E4") == "main:fn_14_33E4"
    assert db.unit_key("main", "m0:fn_4_1FC0") == "m0:fn_4_1FC0"
    assert db.split_unit_key("m0:fn_4_1FC0") == ("m0", "fn_4_1FC0")
    assert db.normalise_unit_key("fn_14_33E4", "m0") == "m0:fn_14_33E4"
    assert db.normalise_unit_key("m0:fn_4_1FC0") == "m0:fn_4_1FC0"


def check_views_normalise_and_join():
    conn = sqlite3.connect(":memory:")
    conn.executescript(db.SCHEMA)
    conn.executescript("""
        create table asm_triage(unit text, function text, module text);
        create table jt_class(ts text, unit text, module text, klass text);
    """)
    conn.execute("insert into reloclass values (1,'fn_14_33E4','m0','a.c',NULL,NULL,0,0,0,NULL,NULL,'x')")
    conn.execute("insert into reloclass values (1,'m0:fn_4_1FC0','m0','b.c',NULL,NULL,0,0,0,NULL,NULL,'x')")
    conn.execute("insert into asm_triage values ('fn_14_33E4','f','m0')")
    conn.execute("insert into jt_class values ('1','m0:fn_4_1FC0','m0','j')")
    conn.execute("insert into unit values ('fn_14_33E4','m0','code',1,0,1,'matched',100,NULL,NULL)")
    db.install_unit_key_views(conn)
    keys = [r[0] for r in conn.execute("select unit_key from v_reloclass order by unit_key")]
    assert keys == ["m0:fn_14_33E4", "m0:fn_4_1FC0"], keys
    dangling = conn.execute(
        "select count(*) from v_reloclass r where not exists "
        "(select 1 from unit u where u.module = substr(r.unit_key,1,instr(r.unit_key,':')-1) "
        " and u.name = substr(r.unit_key,instr(r.unit_key,':')+1))").fetchone()[0]
    assert dangling == 1, f"expected only the genuinely absent unit to dangle, got {dangling}"
    assert conn.execute("select count(*) from v_asm_triage").fetchone()[0] == 1
    assert conn.execute("select count(*) from v_jt_class").fetchone()[0] == 1


def check_views_are_idempotent():
    conn = sqlite3.connect(":memory:")
    conn.executescript(db.SCHEMA)
    conn.executescript("create table asm_triage(unit text, module text);")
    conn.executescript("create table jt_class(ts text, unit text, module text);")
    db.install_unit_key_views(conn)
    db.install_unit_key_views(conn)          # must not raise "view already exists"
