#!/usr/bin/env python3
"""Materialised resurrection index (B1).

WHY
---
`_stored_sources` in cand_search sees six bodies per unit ordered by positional
pct, and a retention pass already removed 241k store rows.  Size-equal bodies
that the candidate window skipped were measured and then forgotten, so the post
stage and recombine were starved of diversity.

This tool builds `body_corpus`: one row per (unit, sha1) that is size-equal and
on disk, with the measured tuple, from body_measure ⨝ candidate ⨝ disk.  It is
refreshed by watermark.  `cand_search._corpus_bodies` reads it first and falls
back to the live query, so a stale index never hides a body.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """CREATE TABLE IF NOT EXISTS body_corpus (
    unit        TEXT NOT NULL,
    sha1        TEXT NOT NULL,
    path        TEXT NOT NULL DEFAULT '',
    compiler    TEXT NOT NULL DEFAULT '',
    flags       TEXT NOT NULL DEFAULT '',
    post        TEXT NOT NULL DEFAULT '',
    size_equal  INTEGER NOT NULL DEFAULT 0,
    seq         REAL NOT NULL DEFAULT 0,
    folded      REAL NOT NULL DEFAULT 0,
    blocks      INTEGER,
    ts          REAL NOT NULL DEFAULT 0,
    PRIMARY KEY (unit, sha1)
);
CREATE INDEX IF NOT EXISTS body_corpus_unit ON body_corpus(unit, seq DESC);
"""

LEDGER = "body_corpus"


def _connect(readonly: bool = False) -> sqlite3.Connection:
    uri = f"file:{DB}?mode={'ro' if readonly else 'rw'}"
    con = sqlite3.connect(uri, uri=True, timeout=10)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=5000")
    return con


def _watermark(con) -> float:
    try:
        r = con.execute("SELECT watermark FROM ledger_index WHERE name=?", (LEDGER,)).fetchone()
        return float(r["watermark"]) if r else 0.0
    except sqlite3.Error:
        return 0.0


def scan(con, since: float = 0.0, full: bool = False) -> dict:
    cutoff = 0.0 if full else since
    rows = []
    seen_paths: set[str] = set()
    # body_measure carries the tuple; candidate carries sha1->path-ish; disk is checked.
    q = """
    SELECT bm.unit, bm.sha1, bm.compiler, bm.flags, bm.post, bm.size_equal,
           bm.seq_exact, bm.folded_exact, bm.blocks, bm.ts
    FROM body_measure bm
    WHERE bm.ts > ? AND bm.size_equal=1
    """
    for r in con.execute(q, (cutoff,)):
        unit = r["unit"] or ""
        sha1 = r["sha1"] or ""
        if not unit or not sha1:
            continue
        # find an on-disk body for this sha1 via candidate
        path = ""
        try:
            for c in con.execute(
                    "SELECT path, sha1 FROM candidate WHERE unit=? AND sha1=? LIMIT 1",
                    (unit, sha1)):
                path = c["path"] or ""
        except sqlite3.Error:
            path = ""
        if path and not Path(path).is_file():
            # try src tree
            mod, name = unit.split(":", 1) if ":" in unit else ("main", unit)
            cand = ROOT / "src" / "GF7E01" / f"{name}.c"
            path = str(cand) if cand.is_file() else ""
        if not path:
            continue
        if not Path(path).is_file():
            continue
        rows.append((unit, sha1, path, r["compiler"] or "", r["flags"] or "",
                     r["post"] or "", 1, float(r["seq_exact"] or 0.0),
                     float(r["folded_exact"] or 0.0), r["blocks"], float(r["ts"] or 0.0)))
    newest = max((r[10] for r in rows), default=cutoff)
    return {"rows": rows, "newest": newest, "since": cutoff}


def apply(con, agg: dict) -> dict:
    con.executescript(SCHEMA)
    con.executemany(
        "INSERT OR REPLACE INTO body_corpus(unit, sha1, path, compiler, flags, post, "
        "size_equal, seq, folded, blocks, ts) VALUES (?,?,?,?,?,?,?,?,?,?,?)",
        agg["rows"])
    # watermark
    try:
        con.execute(
            "INSERT INTO ledger_index(name, watermark, rows_seen, groups, built_ts, "
            "elapsed_s, detail) VALUES (?,?,?,?,?,?,?) "
            "ON CONFLICT(name) DO UPDATE SET watermark=excluded.watermark, "
            "rows_seen=rows_seen+excluded.rows_seen, groups=excluded.groups, "
            "built_ts=excluded.built_ts, elapsed_s=excluded.elapsed_s, "
            "detail=excluded.detail",
            (LEDGER, agg["newest"], len(agg["rows"]), len(agg["rows"]),
             time.time(), 0.0, "body_corpus refresh"))
    except sqlite3.Error:
        pass
    con.commit()
    return {"body_corpus_rows": len(agg["rows"]), "watermark": agg["newest"]}


def corpus_for(con, unit: str, limit: int = 8) -> list[dict]:
    try:
        rows = con.execute(
            "SELECT * FROM body_corpus WHERE unit=? ORDER BY seq DESC, ts DESC LIMIT ?",
            (unit, limit)).fetchall()
    except sqlite3.Error:
        return []
    return [dict(r) for r in rows]


def _self_test() -> dict:
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.executescript("""
    CREATE TABLE body_measure (unit text, sha1 text, compiler text, flags text, post text,
      size_equal int, seq_exact real, folded_exact real, blocks int, ts real,
      primary key (unit, sha1, compiler, flags, post));
    CREATE TABLE candidate (wave text, unit text, path text, sha1 text);
    """)
    # on-disk body
    import tempfile, os
    fd, p = tempfile.mkstemp(suffix=".c")
    os.write(fd, b"int x;\n"); os.close(fd)
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?,?)",
                ("m:u", "abc", "GC/1.3", "-O4", "", 1, 80.0, 70.0, 3, 5.0))
    con.execute("INSERT INTO candidate VALUES (?,?,?,?)", ("w", "m:u", p, "abc"))
    agg = scan(con, full=True)
    out = apply(con, agg)
    failures = []
    if out["body_corpus_rows"] != 1:
        failures.append(f"rows: {out}")
    got = corpus_for(con, "m:u")
    if not got or got[0]["sha1"] != "abc":
        failures.append(f"corpus_for: {got}")
    con.close()
    import os as _os
    try:
        _os.remove(p)
    except OSError:
        pass
    return {"self_test": "ok" if not failures else "fail", "failures": failures,
            "rows": out["body_corpus_rows"]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--full", action="store_true")
    ap.add_argument("--stats", action="store_true")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        print(__import__("json").dumps(_self_test()))
        return 0
    con = _connect()
    try:
        if a.apply:
            t0 = __import__("time").time()
            since = 0.0 if a.full else _watermark(con)
            agg = scan(con, since=since, full=a.full)
            out = {"scan_s": round(__import__("time").time() - t0, 2),
                   "since": since}
            out.update(apply(con, agg))
            print(__import__("json").dumps(out))
        if a.stats or not a.apply:
            try:
                r = con.execute("SELECT COUNT(*) n FROM body_corpus").fetchone()
                print(__import__("json").dumps(dict(r)))
            except sqlite3.Error as exc:
                print(__import__("json").dumps({"error": str(exc)}))
    finally:
        con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))