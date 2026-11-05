#!/usr/bin/env python3
"""`--unmatched` headline is the population, not the page.

Journal defect (`w_clone_tool` 1): `--limit` capped the printed count, so a wave read
"30 open unit(s) that already have a body on disk" and took a 30-unit slice when 363
units already had a body. The headline must be the total, `--limit` caps only the listing,
and the line says how many are shown of the total.
"""
from __future__ import annotations

import contextlib
import io
import sqlite3

import scratch_index


def _fake_conn():
    con = sqlite3.connect(":memory:")
    con.execute(
        "create table scratch_artifact(id integer primary key, path text, wave text, "
        "kind text, unit text, module text, bytes integer, sha text, recipe text, "
        "score real, ts real, note text)")
    con.execute("attach database ':memory:' as p")
    con.execute("create table p.unit(module text, name text, text_size integer, status text)")
    for i in range(5):
        con.execute(
            "insert into scratch_artifact(path,wave,kind,unit,module,bytes,sha,recipe,score,ts,note) "
            "values (?,?,?,?,?,?,?,?,?,?,?)",
            (f"/scratch/work/w0/src/fn_{i}.c", "w0", "source", f"fn_{i}_unit", "main",
             i, "", "", i, 0, ".c"))
        con.execute("insert into p.unit(module,name,text_size,status) values (?,?,?,?)",
                    ("main", f"fn_{i}_unit", 40 - i, "asm"))
    con.commit()
    return con


def check_headline_is_total_not_limit():
    old = scratch_index.conn
    scratch_index.conn = _fake_conn
    try:
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rc = scratch_index.main(["--unmatched", "--limit", "2"])
    finally:
        scratch_index.conn = old
    out = buf.getvalue()
    assert rc == 0, out
    # There are 5 units with a body; --limit 2 must show 2 rows but report 5.
    assert "5 open unit(s) that already have a body on disk (showing 2):" in out, out
    assert "not" not in out.split("body on disk")[0], out
