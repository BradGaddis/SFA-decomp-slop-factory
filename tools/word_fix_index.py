#!/usr/bin/env python3
"""Materialise `permute_word` into a residual-shape -> lever index the factory can route on.

WHY THIS EXISTS
---------------
`permute_word` is the largest table in the project (95,872,393 rows) and no factory stage
reads it.  Every row is one instruction word of one trial's residual, labelled with the
class of the disagreement, the strategy that was running, and whether that word ended up
`fixed`, `broke` or still `bad`.  That is a causal record of which source edit moves which
kind of instruction - exactly the question the shape stage asks blindly, and the reason
~159k generic shape trials bought one install.

A full scan of the raw table is ~110 s, far too slow per unit, so this aggregates it once
into a keyed index and then refreshes it incrementally from a ts watermark.  The factory's
`wall_levers` reads the aggregate.

KEY SHAPE
---------
The raw `retail`/`cand` columns are disassembly TEXT ("stw r0, 0x24(r1)"), unique per
function and therefore not generalisable.  They are normalised to an instruction FORM:
registers to rN/fN, immediates to #, sign and @-markers and addressing shape kept.  So
"stw r0, 0x24(r1)" and "stw r0, 0x14(r1)" collapse to one displacement residual, while
"stwu rN, -#(rN)" (frame size) stays distinct from "stw rN, #(rN)" (spill slot).
`cand=''` means the word is MISSING from the candidate, a different residual from a wrong
word and a different route.

WHAT IT ANSWERS
---------------
  * routing:    for this residual shape, which strategy has the best fixed/(fixed+broke)?
  * coverage:   which residual shapes have `bad` rows and NO strategy that ever fixed
                them?  Those are the missing fixers, and `--uncovered` lists them so they
                become findings/defects instead of another blind sweep.

    python3 tools/word_fix_index.py                     # dry run: what would change
    python3 tools/word_fix_index.py --apply             # incremental refresh
    python3 tools/word_fix_index.py --apply --full      # rebuild from scratch
    python3 tools/word_fix_index.py --uncovered 25      # the 25 worst unaddressed shapes
    python3 tools/word_fix_index.py --shape KLASS R C   # levers for one residual shape
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

INDEX_NAME = "word_fix_index"
BATCH = 5_000

SCHEMA = """
CREATE TABLE IF NOT EXISTS word_fix_index (
    klass    TEXT NOT NULL DEFAULT '',
    retail   TEXT NOT NULL DEFAULT '',
    cand     TEXT NOT NULL DEFAULT '',
    strategy TEXT NOT NULL DEFAULT '',
    fixed    INTEGER NOT NULL DEFAULT 0,
    broke    INTEGER NOT NULL DEFAULT 0,
    bad      INTEGER NOT NULL DEFAULT 0,
    rows     INTEGER NOT NULL DEFAULT 0,
    last_ts  REAL NOT NULL DEFAULT 0,
    PRIMARY KEY (klass, retail, cand, strategy)
);
CREATE INDEX IF NOT EXISTS wfi_shape ON word_fix_index(klass, retail, cand);
-- The factory's routing lookup keys on the instruction FORM pair alone: the atlas
-- records a residual as retail/cand words and does not know permute_word's class
-- vocabulary, so a (retail, cand) index is what makes the per-unit lookup indexed
-- instead of a 20k-row scan.
CREATE INDEX IF NOT EXISTS wfi_pair ON word_fix_index(retail, cand);
CREATE TABLE IF NOT EXISTS ledger_index (
    name       TEXT PRIMARY KEY,
    watermark  REAL NOT NULL DEFAULT 0,
    rows_seen  INTEGER NOT NULL DEFAULT 0,
    groups     INTEGER NOT NULL DEFAULT 0,
    built_ts   REAL NOT NULL DEFAULT 0,
    elapsed_s  REAL NOT NULL DEFAULT 0,
    detail     TEXT NOT NULL DEFAULT ''
);
"""

# Registers: an optional paired-single/vector prefix, then r/f and a number.  The
# lookbehind keeps `@sda21` and `@reloc` intact - those are addressing MARKERS, and
# flattening the 21 would merge the small-data area with an ordinary displacement.
_REG = re.compile(r"(?<![@\w])(?:qr|fpr|ps|cr)?[rf]\d+\b")
# Immediates, sign preserved: `-0xd0(r1)` (a frame offset) is a different wall from
# `0x8(r1)`, so the minus survives as `-#`.  The lookbehind again protects @-markers.
_IMM = re.compile(r"(?<![\w@])-?(?:0x[0-9a-fA-F]+|\d+)(?!\w)")


def _reg_form(m) -> str:
    return m.group(0).rstrip("0123456789") + "N"


def _imm_form(m) -> str:
    return "-#" if m.group(0).startswith("-") else "#"


def normalize(insn: str | None) -> str:
    """An instruction FORM: the mnemonic and addressing shape, without the specifics.

    Deliberately lossy.  The index exists to recognise that two different functions
    disagree with retail in the SAME way, and register numbers and displacement values
    are precisely what differs between them.  What must survive is the mnemonic, which
    operands are registers vs immediates vs relocations, the sign of a displacement and
    the addressing shape.
    """
    text = (insn or "").strip().lower()
    if not text or text == "-":
        return ""
    text = _REG.sub(_reg_form, text)
    text = _IMM.sub(_imm_form, text)
    return " ".join(text.split())


def _connect(readonly: bool = False) -> sqlite3.Connection:
    uri = f"file:{DB}?mode=ro" if readonly else str(DB)
    con = sqlite3.connect(uri, uri=readonly, timeout=60)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=60000")
    return con


def watermark(con) -> float:
    try:
        row = con.execute("SELECT watermark FROM ledger_index WHERE name=?",
                          (INDEX_NAME,)).fetchone()
        return float(row[0]) if row else 0.0
    except sqlite3.Error:
        return 0.0


def scan(con, since: float, limit: int = 0, include_bad: bool = False):
    """Aggregate raw rows newer than `since` into (klass, retail, cand, strategy).

    Only `fixed`/`broke` rows are read by default: those are the rows that say what a
    lever DID, and they are the routing signal the factory consumes per unit.  The
    `bad` rows say what is still wrong; the current residual of an open unit is already
    in `wall_atlas_unit.diff_words_json`, so indexing history for it costs a
    multi-minute scan to answer a question the atlas answers for free.
    `--include-bad` adds them for the offline coverage report (slower, one-off).
    """
    states = "('fixed','broke','bad')" if include_bad else "('fixed','broke')"
    inner = ("SELECT klass, retail, cand, strategy, state, ts FROM permute_word "
             f"WHERE ts > ? AND state IN {states}")
    if limit:
        inner += f" LIMIT {int(limit)}"
    sql = ("SELECT klass, retail, cand, strategy, state, COUNT(*) n, MAX(ts) last_ts "
           f"FROM ({inner}) GROUP BY klass, retail, cand, strategy, state")
    rows = con.execute(sql, (since,)).fetchall()
    agg: dict[tuple, dict] = {}
    seen = 0
    newest = since
    shapeless = 0
    for r in rows:
        n = int(r["n"] or 0)
        seen += n
        last = float(r["last_ts"] or 0.0)
        newest = max(newest, last)
        # A row with NEITHER a retail word nor a candidate word is not a residual
        # shape: it is a trial that recorded a fix without recording the words it
        # moved (345k such rows exist, all `fixed`).  Aggregating them produces one
        # giant shapeless bucket that no lever can ever be routed to, so drop them -
        # but only AFTER advancing the watermark, or a rebuild would re-read them
        # forever.
        if not (r["retail"] or "").strip() and not (r["cand"] or "").strip():
            shapeless += n
            continue
        key = (normalize(r["klass"]), normalize(r["retail"]), normalize(r["cand"]),
               (r["strategy"] or "").strip())
        slot = agg.setdefault(key, {"fixed": 0, "broke": 0, "bad": 0, "rows": 0,
                                    "last_ts": 0.0})
        state = (r["state"] or "").strip()
        if state in ("fixed", "broke", "bad"):
            slot[state] += n
        slot["rows"] += n
        slot["last_ts"] = max(slot["last_ts"], last)
    return agg, seen, newest, shapeless


def apply(con, agg: dict, newest: float, seen: int, elapsed: float, full: bool) -> dict:
    verb = ("DO UPDATE SET fixed=excluded.fixed, broke=excluded.broke, bad=excluded.bad, "
            "rows=excluded.rows, last_ts=excluded.last_ts" if full else
            "DO UPDATE SET fixed=fixed+excluded.fixed, broke=broke+excluded.broke, "
            "bad=bad+excluded.bad, rows=rows+excluded.rows, "
            "last_ts=MAX(last_ts, excluded.last_ts)")
    batch = [(*key, v["fixed"], v["broke"], v["bad"], v["rows"], v["last_ts"])
             for key, v in agg.items()]
    for i in range(0, len(batch), BATCH):
        con.executemany(
            "INSERT INTO word_fix_index(klass, retail, cand, strategy, fixed, broke, "
            f"bad, rows, last_ts) VALUES (?,?,?,?,?,?,?,?,?) ON CONFLICT(klass, retail, "
            f"cand, strategy) {verb}",
            batch[i:i + BATCH])
        con.commit()
    groups = con.execute("SELECT COUNT(*) FROM word_fix_index").fetchone()[0]
    con.execute(
        "INSERT INTO ledger_index(name, watermark, rows_seen, groups, built_ts, elapsed_s, "
        "detail) VALUES (?,?,?,?,?,?,?) "
        "ON CONFLICT(name) DO UPDATE SET watermark=excluded.watermark, "
        "rows_seen=excluded.rows_seen, groups=excluded.groups, built_ts=excluded.built_ts, "
        "elapsed_s=excluded.elapsed_s, detail=excluded.detail",
        (INDEX_NAME, newest, seen, groups, time.time(), round(elapsed, 1),
         "full rebuild" if full else "incremental"))
    con.commit()
    return {"groups_upserted": len(batch), "index_rows": groups, "watermark": newest}


def uncovered(con, limit: int) -> list[dict]:
    """Residual shapes that occur, and that NO strategy has ever fixed.

    These are the missing fixers, ranked by how many words are stuck: a shape with 40k
    bad words and zero fixes is a wall worth writing a lever for; one with three is noise.
    """
    rows = con.execute(
        "SELECT klass, retail, cand, SUM(bad) bad, SUM(fixed) fixed, SUM(broke) broke, "
        "       COUNT(DISTINCT strategy) strategies "
        "FROM word_fix_index GROUP BY klass, retail, cand "
        "HAVING SUM(fixed)=0 AND SUM(bad)>0 ORDER BY bad DESC LIMIT ?",
        (limit,)).fetchall()
    return [dict(r) for r in rows]


def levers_for(con, klass: str, retail: str, cand: str, limit: int = 5) -> list[dict]:
    """The strategies that moved this exact residual shape, best precision first."""
    rows = con.execute(
        "SELECT strategy, fixed, broke, bad, rows, "
        "       ROUND(1.0*fixed/(fixed+broke), 4) precision "
        "FROM word_fix_index WHERE klass=? AND retail=? AND cand=? AND fixed+broke>0 "
        "ORDER BY precision DESC, fixed DESC LIMIT ?",
        (klass, retail, cand, limit)).fetchall()
    return [dict(r) for r in rows]


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true", help="write the index (default: dry run)")
    ap.add_argument("--full", action="store_true",
                    help="rebuild from ts=0 and REPLACE the counts instead of adding")
    ap.add_argument("--limit", type=int, default=0,
                    help="cap the raw rows scanned (for a cheap smoke test)")
    ap.add_argument("--include-bad", action="store_true",
                    help="index the still-wrong rows too (needed for --uncovered)")
    ap.add_argument("--uncovered", type=int, default=0,
                    help="print the N residual shapes no strategy has ever fixed")
    ap.add_argument("--shape", nargs=3, metavar=("KLASS", "RETAIL", "CAND"),
                    help="print the best strategies for one residual shape")
    ap.add_argument("--self-test", action="store_true", help="check the normaliser")
    a = ap.parse_args(argv)

    if a.self_test:
        cases = [
            # Two ordinary spills collapse to the same key...
            ("stw r0, 0x24(r1)", "stw rN, #(rN)"),
            ("stw r0, 0x14(r1)", "stw rN, #(rN)"),
            # ...but a frame allocation stays distinct from a spill.
            ("stwu r1, -0xd0(r1)", "stwu rN, -#(rN)"),
            ("lfs f6, @reloc(0)", "lfs fN, @reloc(#)"),
            # @sda21 must survive: flattening its 21 would merge the SDA with a
            # plain displacement.
            ("lwz r3, @sda21(r13)", "lwz rN, @sda21(rN)"),
            ("", ""),
        ]
        bad = [(i, normalize(i), want) for i, want in cases if normalize(i) != want]
        print(json.dumps({"self_test": "ok" if not bad else "fail", "cases": cases,
                          "failures": bad}))
        return 0 if not bad else 1

    if a.uncovered or a.shape:
        con = _connect(readonly=True)
        try:
            if a.shape:
                print(json.dumps({"shape": list(a.shape),
                                  "strategies": levers_for(con, *a.shape)}, indent=1))
            else:
                print(json.dumps({"uncovered_shapes": uncovered(con, a.uncovered)},
                                 indent=1, default=str))
        finally:
            con.close()
        return 0

    con = _connect()
    try:
        con.executescript(SCHEMA)
        con.commit()
        since = 0.0 if a.full else watermark(con)
        t0 = time.time()
        agg, seen, newest, shapeless = scan(con, since, limit=a.limit,
                                            include_bad=a.include_bad)
        elapsed = time.time() - t0
        summary = {"mode": "full" if a.full else "incremental",
                   "watermark_before": since, "raw_rows_scanned": seen,
                   "shapeless_rows_dropped": shapeless,
                   "groups": len(agg), "scan_s": round(elapsed, 1)}
        if not a.apply:
            summary["distinct_shapes"] = len({k[:3] for k in agg})
            summary["applied"] = False
            summary["note"] = "dry run: pass --apply to write the index"
            print(json.dumps(summary, indent=1))
            return 0
        if a.full:
            con.execute("DELETE FROM word_fix_index")
            con.commit()
        summary.update(apply(con, agg, newest, seen, elapsed, a.full))
        summary["applied"] = True
        print(json.dumps(summary, indent=1))
        return 0
    finally:
        con.close()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))