#!/usr/bin/env python3
"""Cross-tool memo of BODY MEASUREMENTS, keyed by body content.

WHY THIS EXISTS
---------------
`probe_cache` only serves `probe_body`. Every other tool that compiles a body -
`body_report`, `diff_report`, `post_chain`, `permute_*`, the C++ lanes - either recompiles it or
never records the progress tuple at all. Two consequences hurt this project:

1. Ranking. `candidate_body` sorted stored bodies by `pct`, the FIXED-OFFSET measure that
   falls when a correction relocates a block. A lane was sent to a body at 7.29% positional
   while a size-exact, 86%-sequence body sat in the same table, and it re-derived the unit.
2. Consistency. The same body measured at two recipes gave two answers, and neither tool could
   see the other's number.

This module stores the tuple once per (body content, recipe) and answers lookups by body alone,
so ranking and triage can ask "what do we already know about this body?" without compiling.

The measurements are produced by `body_report.metrics(obj, retail)` - one implementation of
size_equal / seq_exact / folded_exact for every writer.
"""
from __future__ import annotations

import atexit
import json
import sqlite3
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]  # tools/mcp/handlers/memo.py -> repo root
DB = ROOT / "scratch" / "data" / "project.db"

_SCHEMA = (
    "CREATE TABLE IF NOT EXISTS body_measure ("
    "unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT, post TEXT, "
    "pct REAL, size_cand INTEGER, size_retail INTEGER, size_equal INTEGER, "
    "seq_exact REAL, folded_exact REAL, multiset_equal INTEGER, "
    "classes TEXT, ts REAL, tool TEXT, blocks INTEGER, section_gap INTEGER, "
    "PRIMARY KEY (unit, sha1, compiler, flags, post))")


_READY = False
# Pending rows for this process. Every record() used to open its own connection, run two
# DDL statements (CREATE TABLE / CREATE INDEX - each needs a write lock even when it is a
# no-op) and commit: one fsync and two schema locks per measurement, from six factory
# workers, five lanes and the MCP server. That is what turned the factory's write probe into
# a 20-second wait. Rows are buffered and written in one transaction.
_PENDING: list[tuple] = []
_FLUSH_AT = 64
_FLUSH_EVERY_S = 5.0
# Short on purpose: flush() sits on the measurement hot path (lookup/cells call it), so a
# lock wait here is a stalled search, not a delayed cache write.
_FLUSH_TIMEOUT_S = 5.0
_FLUSH_TS = 0.0


def _connect() -> sqlite3.Connection:
    global _READY
    con = sqlite3.connect(DB, timeout=60)
    con.execute("PRAGMA busy_timeout=60000")
    if not _READY:
        con.execute(_SCHEMA)
        con.execute("CREATE INDEX IF NOT EXISTS idx_bm_unit ON body_measure(unit, sha1)")
        # A table created before the column existed keeps its old shape; the measuring tool
        # is what makes "which tool pays" answerable, so add it in place.
        present = {row[1] for row in con.execute("PRAGMA table_info(body_measure)")}
        if "tool" not in present:
            con.execute("ALTER TABLE body_measure ADD COLUMN tool TEXT")
        # `blocks` is the residual-block count the ranking tuple's fifth term uses.  It
        # lives here because a caller that serves a measurement from this table instead of
        # recompiling must be able to rank the row identically - without it a memo hit
        # ties against a freshly measured body and loses by omission.
        if "blocks" not in present:
            con.execute("ALTER TABLE body_measure ADD COLUMN blocks INTEGER")
        if "section_gap" not in present:
            con.execute("ALTER TABLE body_measure ADD COLUMN section_gap INTEGER")
        # DEFECT #1089: three rows were not reproducible from their own sha1+recipe (two m4 units
        # recorded 98.14/97.83 against best-now 66.45/65.18, and fn_801CBAF8 98.11 against 93.56)
        # because the key omits the FIXER VERSIONS - a row measured by an older chain is not
        # evidence about today's chain. Store the fingerprint, so a reader can tell.
        if "fixer_sig" not in present:
            con.execute("ALTER TABLE body_measure ADD COLUMN fixer_sig TEXT")
        # DEFECT #1091: an asm TRANSCRIPTION (fe=100, no candidate source) tops every
        # fe-ordered pool query and is uninstallable by definition. Mark the kind.
        if "source_kind" not in present:
            con.execute("ALTER TABLE body_measure ADD COLUMN source_kind TEXT")
        # Object identity (body_sweep's sections+relocs+symbols hash).  Many stored bodies are
        # text variants of ONE object, and a post chain's result follows the object: measured
        # 2026-11-18, 101,550 unchained size-equal bodies are ~12,600 distinct objects.
        if "obj_sha" not in present:
            con.execute("ALTER TABLE body_measure ADD COLUMN obj_sha TEXT")
        try:
            con.execute("CREATE VIEW IF NOT EXISTS body_measure_current AS "
                        "SELECT * FROM body_measure WHERE replace(coalesce(fixer_sig,''), "
                        "'x','x') = replace(coalesce(fixer_sig,''), 'x', 'x') "
                        "AND coalesce(source_kind,'c') <> 'asm'")
        except Exception:  # noqa: BLE001 - a view is a convenience, never a gate
            pass
        _READY = True
    return con


def flush() -> None:
    """Write buffered rows in ONE transaction. Best-effort, like record().

    Two properties matter, both learned the hard way:
      * the lock wait is SHORT.  `flush()` runs inside `lookup()`/`cells()`, i.e. on the
        measurement hot path, and the 60 s timeout `_connect` uses for its DDL turns
        write contention into a stalled search rather than a skipped cache write;
      * a failed flush RE-QUEUES its rows.  They used to be popped before the write and
        dropped when it raised, so one lock timeout silently deleted up to 64
        measurements - the cache losing entries is exactly when the next caller has to
        recompile them.
    """
    global _FLUSH_TS
    if not _PENDING:
        _FLUSH_TS = time.time()
        return
    if not _READY:
        try:
            _connect().close()   # creates the table/index before the first write
        except Exception:  # noqa: BLE001
            pass
    rows = list(_PENDING)
    try:
        con = sqlite3.connect(DB, timeout=_FLUSH_TIMEOUT_S)
        con.execute(f"PRAGMA busy_timeout={int(_FLUSH_TIMEOUT_S * 1000)}")
        try:
            con.executemany(
                "INSERT OR REPLACE INTO body_measure"
                "(unit, sha1, compiler, flags, post, pct, size_cand, size_retail, size_equal,"
                " seq_exact, folded_exact, multiset_equal, classes, ts, tool, blocks, section_gap,"
                " fixer_sig, source_kind, obj_sha) "
                "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)", rows)
            con.commit()
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - measurement is the product, the memo is a cache
        _FLUSH_TS = time.time()
        return  # rows stay queued and go out with the next flush
    del _PENDING[:len(rows)]
    _FLUSH_TS = time.time()


atexit.register(flush)


def ensure() -> None:
    """Create the table if this is the first tool to touch it."""
    try:
        _connect().close()
    except Exception:  # noqa: BLE001
        pass


def _flags_key(flags) -> str:
    if isinstance(flags, str):
        return flags
    return " ".join(str(f) for f in (flags or []))


_FIXER_SIG: str | None = None


def fixer_sig() -> str:
    """A fingerprint of the fixer scripts, so a stale row can be recognised as stale.

    Three rows this session were not reproducible from their own sha1 + recipe because the
    measurement was taken by an older chain (defect #1089). The fingerprint is the size+mtime of
    every `w_*.py` plus post_step/local_sym_alias/reloc_canon - cheap, and it changes whenever a
    fixer's behaviour can have changed.
    """
    global _FIXER_SIG
    if _FIXER_SIG is not None:
        return _FIXER_SIG
    import hashlib as _hl  # noqa: PLC0415
    root = Path(__file__).resolve().parents[3] / "tools"
    parts = []
    for p in sorted(root.glob("w_*.py")) + [root / "post_step.py",
                                            root / "local_sym_alias.py",
                                            root / "reloc_canon.py"]:
        try:
            st = p.stat()
            parts.append(f"{p.name}:{st.st_size}:{int(st.st_mtime)}")
        except OSError:
            continue
    _FIXER_SIG = _hl.sha1("|".join(parts).encode()).hexdigest()[:16]
    return _FIXER_SIG


def record(unit: str, sha1: str, compiler: str | None, flags, post: str | None,
           measure: dict, tool: str | None = None) -> None:
    """Store one measurement. Best-effort: a memo failure must never fail a tool.

    `tool` is the MCP tool that measured this (body, recipe); the row is replaced on
    re-measurement, so it names the LATEST measurer. That is what makes "which tool paid
    for this body" answerable without a second table.
    """
    if os.environ.get("SFA_NO_MEMO"):
        return
    if not unit or not sha1 or not measure:
        return
    _PENDING.append(
        (unit, sha1, compiler or "", _flags_key(flags), post or "",
         measure.get("positional_pct"), (measure.get("size") or {}).get("cand"),
         (measure.get("size") or {}).get("retail"),
         # DEFECT #1096: size_equal was taken from the caller's own flag, and a row was stored
         # with size_equal=1 while size_cand=999 and size_retail=979 - the frontier then ranked on
         # a lie. The two sizes ARE the definition, so derive the flag from them whenever both are
         # known and let the caller's flag only break a tie when they are not.
         (1 if ((measure.get("size") or {}).get("cand")
                == (measure.get("size") or {}).get("retail"))
          else (1 if (measure.get("size") or {}).get("cand") is None
                and (measure.get("size") or {}).get("retail") is None
                and measure.get("size_equal") else 0)),
         measure.get("seq_exact"), measure.get("folded_exact"),
         1 if measure.get("multiset_equal") else 0,
         json.dumps(measure.get("opcode_bag") or {}), time.time(), tool or "",
         # The ranking tuple's fifth term.  A caller that serves this row instead of
         # recompiling must rank it identically, so the count travels with the tuple.
         measure.get("residual_blocks"),
         # C3: how many install-predicate sections still fail.  A body that matches
         # .text but has the wrong extab/symtab/relocs ranks below an installable one.
         measure.get("section_gap"),
         fixer_sig(), measure.get("source_kind") or "c",
         measure.get("obj_sha") or None))
    if len(_PENDING) >= _FLUSH_AT or (time.time() - _FLUSH_TS) >= _FLUSH_EVERY_S:
        flush()


def lookup(unit: str, sha1: str, compiler: str | None = None, flags=None,
           post: str | None = None) -> dict | None:
    """Exact-recipe lookup."""
    flush()
    try:
        con = _connect()
        try:
            row = con.execute(
                "SELECT pct, size_cand, size_retail, size_equal, seq_exact, folded_exact,"
                " multiset_equal, classes, ts, compiler, flags, post, blocks, section_gap FROM body_measure "
                "WHERE unit=? AND sha1=? AND compiler=? AND flags=? AND post=?",
                (unit, sha1, compiler or "", _flags_key(flags), post or "")).fetchone()
        finally:
            con.close()
    except Exception:  # noqa: BLE001
        return None
    return _row_full(row)


def best_for(unit: str, sha1: str, compiler: str | None = None,
             flags=None) -> dict | None:
    """Best-known measurement of this body - what a ranker needs.

    With `compiler`/`flags` the search is restricted to that recipe. The returned dict names
    the recipe it came from under `measured_with`: a lane that re-measures a body with the
    recipe the row advertises must get the number it was shown. Before this, `candidate_body`
    paired a body's stored recipe with a score measured under a DIFFERENT compiler, and the
    lane measured 52.57 where the tool promised 58.01.
    """
    flush()
    sql = ("SELECT pct, size_cand, size_retail, size_equal, seq_exact, folded_exact,"
           " multiset_equal, classes, ts, compiler, flags, post, blocks, section_gap FROM body_measure "
           "WHERE unit=? AND sha1=?")
    args: list = [unit, sha1]
    if compiler:
        sql += " AND compiler=?"
        args.append(compiler)
    if flags is not None:
        sql += " AND flags=?"
        args.append(_flags_key(flags))
    sql += " ORDER BY size_equal DESC, seq_exact DESC, pct DESC LIMIT 1"
    try:
        con = _connect()
        try:
            row = con.execute(sql, args).fetchone()
        finally:
            con.close()
    except Exception:  # noqa: BLE001
        return None
    return _row_full(row)


def _row_full(row) -> dict | None:
    if not row:
        return None
    d = _row(row[:9])
    if d is None:
        return None
    d["measured_with"] = {"compiler": row[9], "flags": row[10], "post": row[11]}
    # Appended last so the positional slice above keeps its meaning; rows written
    # before the column existed carry None and rank by the tuple's sentinel.
    d["residual_blocks"] = row[12] if len(row) > 12 else None
    d["section_gap"] = row[13] if len(row) > 13 else None
    return d


def cells(unit: str, sha1: str, post: str | None = None) -> list[dict]:
    """Every recipe this body was measured under, newest first.

    `lookup` needs the EXACT cell, but a caller that asked for `compiler=None` cannot
    name one: the measuring tool resolved it to the module's default and stored THAT.
    Serving `best_for` in that situation would answer with a different recipe's tuple -
    the failure mode `best_for`'s own docstring records (a lane measured 52.57 where the
    tool promised 58.01).  So the ambiguous case gets the list and decides: one recorded
    recipe is unambiguous and may be served, two or more is not.
    """
    flush()
    sql = ("SELECT pct, size_cand, size_retail, size_equal, seq_exact, folded_exact,"
           " multiset_equal, classes, ts, compiler, flags, post, blocks, section_gap FROM body_measure "
           "WHERE unit=? AND sha1=?")
    args: list = [unit, sha1]
    if post is not None:
        sql += " AND post=?"
        args.append(post)
    sql += " ORDER BY ts DESC"
    try:
        con = _connect()
        try:
            rows = con.execute(sql, args).fetchall()
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - the memo is a cache, never a reason to fail
        return []
    return [d for d in (_row_full(r) for r in rows) if d]


def _row(row) -> dict | None:
    if not row:
        return None
    pct, sc, sr, se, seq, folded, me, classes, ts = row
    try:
        cls = json.loads(classes or "{}")
    except ValueError:
        cls = {}
    return {"positional_pct": pct, "size": {"cand": sc, "retail": sr},
            "size_equal": bool(se), "seq_exact": seq, "folded_exact": folded,
            "multiset_equal": bool(me), "opcode_bag": cls, "ts": ts}
