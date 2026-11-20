#!/usr/bin/env python3
"""`w_cand_src` keeps the body, not just the score (journal `w_small_tool` 1).

The defect: a 97.14 % draft (`auto_fn_800D782C_text`) existed only as a file under a scratch
lane, and `attempt`/`w_small_ledger` recorded the percentage and the path, never the source.
Once the lane was cleaned the body was gone. These cases pin the three properties that make
the next wave able to use it: the body is stored, re-storing it does not duplicate it, and a
ledger's `src=`/`drafts:` note is enough to recover a whole draft set.
"""
from __future__ import annotations

import os
import sqlite3
import tempfile
import threading
import time
from pathlib import Path

import cand_store
import match


def _db() -> sqlite3.Connection:
    tmp = Path(tempfile.mkdtemp(prefix="cand-")) / "t.db"
    conn = cand_store.connect(tmp)
    conn.execute("CREATE TABLE unit(name TEXT, module TEXT, text_size INTEGER, status TEXT)")
    conn.execute("INSERT INTO unit VALUES('fn_x','main',80,'asm')")
    conn.commit()
    return conn


def check_save_is_content_addressed_and_best_recipe_wins():
    conn = _db()
    body = "void fn_x(void) { }\n"
    a = cand_store.save("fn_x", body, "GC/1.3", ["-O4,p"], 50.0, conn=conn)
    b = cand_store.save("fn_x", body, "GC/2.6", ["-O4,p", "-sdata", "0"], 90.0, conn=conn)
    assert a and b and a["sha1"] == b["sha1"]
    rows = conn.execute("SELECT compiler, flags, pct FROM w_cand_src").fetchall()
    assert len(rows) == 1, f"the same body was stored {len(rows)} times"
    assert rows[0] == ("GC/2.6", "-O4,p -sdata 0", 90.0), rows
    # A worse recipe on the same body must not overwrite the winner.
    cand_store.save("fn_x", body, "GC/1.0", ["-O2,p"], 10.0, conn=conn)
    assert conn.execute("SELECT compiler, pct FROM w_cand_src").fetchone() == ("GC/2.6", 90.0)


def check_save_retries_a_transient_write_lock():
    """A concurrent prune must not silently drop a measured body (defect 1534).

    auto126 pass 2 persisted only 9/50 rows while db_prune held the lock; killing the
    prune raised it to 41/50.  The body must survive the lock, not print 'not persisted'.
    """
    path = Path(tempfile.mkdtemp(prefix="lock-")) / "l.db"
    holder = cand_store.connect(path)
    holder.execute("CREATE TABLE unit(name TEXT, module TEXT, text_size INTEGER, status TEXT)")
    holder.execute("INSERT INTO unit VALUES('fn_x','main',80,'asm')")
    holder.commit()
    # A short busy timeout makes the first attempts fail fast instead of blocking for the
    # 60 s default; this keeps the regression at a fraction of a second.
    writer = sqlite3.connect(path, check_same_thread=False)
    writer.execute("PRAGMA busy_timeout=50")
    saved = (cand_store.WRITE_ATTEMPTS, cand_store.WRITE_BACKOFF)
    cand_store.WRITE_ATTEMPTS, cand_store.WRITE_BACKOFF = 30, 0.02
    body = "void fn_x(void) { int a = 7; }\n"
    result = {}

    def worker():
        result["out"] = cand_store.save("fn_x", body, "GC/1.3", ["-O4,p"], 50.0,
                                        conn=writer)

    thread = None
    try:
        holder.execute("BEGIN IMMEDIATE")
        holder.execute("INSERT INTO w_cand_src(unit,src,compiler,flags,pct,ts,sha1,suffix)"
                       " VALUES('seed','seed','','',0,0,'seed','.c')")
        thread = threading.Thread(target=worker)
        thread.start()
        time.sleep(0.3)              # several locked attempts happen here
        holder.rollback()            # the prune finishes and yields the lock
        thread.join(timeout=5)
    finally:
        cand_store.WRITE_ATTEMPTS, cand_store.WRITE_BACKOFF = saved
        try:
            holder.rollback()
        except sqlite3.Error:
            pass
        holder.close()
        writer.close()
    assert thread is not None and not thread.is_alive(), "save() did not return"
    assert result.get("out"), f"body was dropped on a transient lock: {result}"
    rows = sqlite3.connect(path).execute("SELECT src FROM w_cand_src WHERE unit='main:fn_x'").fetchall()
    assert rows == [(body,)], rows


def check_backfill_recovers_a_draft_set():
    conn = _db()
    draft = Path(tempfile.mkdtemp(prefix="draft-"))
    (draft / "v1.c").write_text("void fn_x(void) { int a = 1; }\n")
    (draft / "v2.c").write_text("void fn_x(void) { int a = 2; }\n")
    conn.execute("CREATE TABLE w_small_ledger(unit TEXT, bytes INT, compiler TEXT, flags TEXT,"
                 " verdict TEXT, note TEXT, ts REAL)")
    conn.execute("INSERT INTO w_small_ledger VALUES(?,?,?,?,?,?,?)",
                 ("fn_x", 80, "GC/2.6", "-O4,p", "near:97.14", f"drafts: {draft}", 1.0))
    conn.commit()
    stats = cand_store.backfill(conn=conn)
    assert stats["stored"] == 2, stats
    rows = cand_store.get("fn_x", conn=conn)
    assert len(rows) == 2 and all(r["pct"] == 97.14 for r in rows), rows
    assert {r["src"] for r in rows} == {"void fn_x(void) { int a = 1; }\n",
                                       "void fn_x(void) { int a = 2; }\n"}


def check_record_persists_with_attempt_log_off():
    """`SFA_NO_RECORD=1` skips the attempt row; it must not skip the body."""
    saved = cand_store.DB
    old = os.environ.get("SFA_NO_RECORD")
    old_cand = os.environ.pop("SFA_NO_CAND", None)
    cand_store.DB = Path(tempfile.mkdtemp(prefix="rec-")) / "r.db"
    os.environ["SFA_NO_RECORD"] = "1"
    try:
        src = Path(tempfile.mkdtemp(prefix="src-")) / "fn_x.c"
        src.write_text("void fn_x(void) { }\n")
        match.record({"unit": "fn_x", "module": "main", "pct": 97.14, "ok": False},
                     "test", "test", source=src, compiler="GC/2.6", flags=["-O4,p"])
        rows = cand_store.get("main:fn_x")
        assert len(rows) == 1 and rows[0]["pct"] == 97.14, rows
    finally:
        cand_store.DB = saved
        if old is None:
            os.environ.pop("SFA_NO_RECORD", None)
        else:
            os.environ["SFA_NO_RECORD"] = old
        if old_cand is not None:
            os.environ["SFA_NO_CAND"] = old_cand


def check_source_suffix_follows_the_retail_sections():
    assert match.source_suffix("main", "auto_fn_80012900_text") == ".cp"
    assert match.source_suffix("main", "fn_801D87CC") == ".c"


def check_prepare_candidate_persists_the_body():
    """The MCP measurement path is the one a wave actually calls; prove it stores the source."""
    import handlers.lanes as L

    saved = (cand_store.DB, match.build_like_install, match.score,
             L._apply_post, L._prune_stale_lane_dirs)
    old_record = os.environ.get("SFA_NO_RECORD")
    old_cand = os.environ.pop("SFA_NO_CAND", None)
    cand_store.DB = Path(tempfile.mkdtemp(prefix="mcp-")) / "m.db"
    os.environ["SFA_NO_RECORD"] = "1"

    def fake_build(src, obj, comp, flags, retail):
        Path(obj).parent.mkdir(parents=True, exist_ok=True)
        Path(obj).write_bytes(b"")
        return True, "", list(flags)

    def fake_score(module, unit, obj, retail=None):
        return {"pct": 66.67, "ok": False, "reloc_equal": False, "sections": {},
                "extra_sections": []}

    match.build_like_install = fake_build
    match.score = fake_score
    L._apply_post = lambda *a, **k: ([], "")
    L._prune_stale_lane_dirs = lambda *a, **k: 0
    try:
        src = Path(tempfile.mkdtemp(prefix="mcpsrc-")) / "fn_801551DC.c"
        src.write_text("void fn_801551DC(void) { }\n")
        out = L.prepare_candidate("fn_801551DC", str(src), "GC/1.3", ["-O4,p"])
        assert out.get("built"), out
        rows = cand_store.get("fn_801551DC")
        assert rows and rows[0]["pct"] == 66.67, rows
        assert rows[0]["src"] == "void fn_801551DC(void) { }\n", rows[0]["src"]
    finally:
        (cand_store.DB, match.build_like_install, match.score,
         L._apply_post, L._prune_stale_lane_dirs) = saved
        if old_record is None:
            os.environ.pop("SFA_NO_RECORD", None)
        else:
            os.environ["SFA_NO_RECORD"] = old_record
        if old_cand is not None:
            os.environ["SFA_NO_CAND"] = old_cand


def check_wrap_cpp_linkage_keeps_includes_outside():
    text = '#include "types.h"\n\nvoid fn_x(void) { }\n'
    out = match.wrap_cpp_linkage(text)
    assert out.startswith('#include "types.h"'), out
    assert 'extern "C" {' in out and out.rstrip().endswith("}"), out
    assert match.wrap_cpp_linkage(out) == out, "already-wrapped source was wrapped again"
