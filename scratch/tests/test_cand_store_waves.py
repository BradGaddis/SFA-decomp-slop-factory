#!/usr/bin/env python3
"""A recorded near miss is re-derivable across waves, not just from the current one.

The defect: `mbg0:fn_19_98A0` had fourteen recorded 97.297 % rows in `attempt`, and
`python3 tools/cand_store.py show mbg0:fn_19_98A0` returned only the bodies the *current*
wave had stored (45.95 % and below). The 97 % row predates content-addressed storage, so the
body is genuinely gone - but the number, the recipe and the wave are not, and saying so is
what stopped the next wave from re-deriving the body from the disassembly.
"""
from __future__ import annotations

import sqlite3
import tempfile
from pathlib import Path

import cand_store


def _db() -> sqlite3.Connection:
    tmp = Path(tempfile.mkdtemp(prefix="cand-waves-")) / "t.db"
    conn = cand_store.connect(tmp)
    conn.execute("CREATE TABLE unit(name TEXT, module TEXT, text_size INTEGER, status TEXT)")
    conn.execute("INSERT INTO unit VALUES('fn_x','main',80,'asm')")
    conn.execute("CREATE TABLE attempt(ts REAL, unit TEXT, approach TEXT, tool TEXT,"
                 " match_pct REAL, bytes_equal INTEGER, notes TEXT)")
    conn.commit()
    return conn


def check_show_returns_bodies_and_attempt_rows_from_every_wave():
    conn = _db()
    cand_store.save("fn_x", "void fn_x(void) { }\n", "GC/1.3", ["-O4,p"], 42.0, conn=conn)
    # two waves, one bare unit name (the spelling `match.record` used before it knew the
    # module) and one qualified
    conn.execute("INSERT INTO attempt VALUES(1.0,'fn_x','mcp lane','mcp',97.297,0,'')")
    conn.execute("INSERT INTO attempt VALUES(2.0,'main:fn_x','hand lane','hand',88.0,0,'')")
    conn.commit()
    rows = cand_store.recorded("main:fn_x", conn=conn)
    pcts = [round(r["pct"], 3) for r in rows]
    assert pcts == [97.297, 88.0, 42.0], pcts
    stores = [r["store"] for r in rows]
    assert stores.count("attempt") == 2 and stores.count("w_cand_src") == 1, stores
    assert [r["body"] for r in rows] == [False, False, True]
    # and the near miss is reachable without knowing which spelling the row used
    assert cand_store.recorded("fn_x", conn=conn)[0]["pct"] == 97.297


def check_get_keeps_every_body_not_just_the_newest_twenty():
    """A default cap of 20 silently hid rows once a unit had been swept a few times."""
    conn = _db()
    for i in range(25):
        cand_store.save("fn_x", f"void fn_x(void) {{ int a = {i}; }}\n",
                        "GC/1.3", ["-O4,p"], float(i), conn=conn)
    rows = cand_store.get("fn_x", conn=conn)
    assert len(rows) == 25, len(rows)
    assert rows[0]["pct"] == 24.0 and rows[-1]["pct"] == 0.0
    assert len(cand_store.get("fn_x", limit=3, conn=conn)) == 3


def check_show_is_wired_to_the_cross_wave_query():
    """`cand_store show` must print the attempt rows, not only the stored bodies."""
    import io
    import contextlib
    conn = _db()
    conn.execute("INSERT INTO attempt VALUES(1.0,'main:fn_x','mcp lane','mcp',97.297,0,'')")
    conn.commit()
    saved = cand_store.DB
    cand_store.DB = Path(conn.execute("PRAGMA database_list").fetchone()[2])
    try:
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rc = cand_store.main(["show", "main:fn_x"])
        text = buf.getvalue()
    finally:
        cand_store.DB = saved
        conn.close()
    assert rc == 0, text
    assert "97.30%" in text and "body=no" in text, text
