#!/usr/bin/env python3
"""Instruction-window donor index (C1).

WHY
---
`insn_corpus` holds 827,668 retail instructions.  Shape hashes only share 52
units, so shape files are a weak lever; clone detection on the retail binary is
the real one.  This tool builds 6-instruction shingles over retail units and, for
every open unit, records the retail units whose shingle overlap is highest.

The result is a donor list, not a body: `clone_convert.apply_renames` turns a
donor's C into the target's.  `SFA_DONOR=0` disables the stage.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """CREATE TABLE IF NOT EXISTS donor_shingle (
    shingle TEXT NOT NULL,
    unit    TEXT NOT NULL,
    PRIMARY KEY (shingle, unit)
);
CREATE INDEX IF NOT EXISTS donor_shingle_s ON donor_shingle(shingle);
CREATE TABLE IF NOT EXISTS donor_unit (
    unit    TEXT NOT NULL,
    donor   TEXT NOT NULL,
    overlap INTEGER NOT NULL DEFAULT 0,
    ts      REAL NOT NULL DEFAULT 0,
    PRIMARY KEY (unit, donor)
);
CREATE INDEX IF NOT EXISTS donor_unit_u ON donor_unit(unit, overlap DESC);
"""


def _connect(readonly: bool = False) -> sqlite3.Connection:
    uri = f"file:{DB}?mode={'ro' if readonly else 'rw'}"
    con = sqlite3.connect(uri, uri=True, timeout=10)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=5000")
    return con


def _norm_insn(text: str) -> str:
    text = (text or "").strip().lower()
    text = re.sub(r"\br\d+\b", "rN", text)
    text = re.sub(r"\bf\d+\b", "fN", text)
    text = re.sub(r"\b-?\d+\b", "#", text)
    text = re.sub(r"0x[0-9a-f]+", "#", text)
    return re.sub(r"\s+", " ", text)


def scan(con, k: int = 6, min_overlap: int = 8) -> dict:
    # Build retail shingles.
    by_unit: dict[str, list[str]] = {}
    for r in con.execute(
            "SELECT unit, text FROM insn_corpus WHERE scope='retail' ORDER BY unit, off"):
        by_unit.setdefault(r["unit"], []).append(_norm_insn(r["text"]))
    shingle_to_units: dict[str, set[str]] = {}
    unit_shingles: dict[str, set[str]] = {}
    for unit, insns in by_unit.items():
        sh = set()
        for i in range(len(insns) - k + 1):
            w = " | ".join(insns[i:i + k])
            h = hashlib.sha1(w.encode()).hexdigest()[:16]
            sh.add(h)
            shingle_to_units.setdefault(h, set()).add(unit)
        unit_shingles[unit] = sh

    # Open units: those whose status is not matched.
    status = {}
    try:
        for r in con.execute("SELECT module, name, status FROM unit"):
            status[f"{r['module']}:{r['name']}"] = r["status"] or ""
    except sqlite3.Error:
        pass
    open_units = [u for u, s in status.items() if s != "matched"]
    # An open unit's own retail instructions are in insn_corpus too (scope retail covers all).
    proofs: list[tuple] = []
    for u in open_units:
        sh = unit_shingles.get(u)
        if not sh:
            continue
        counts: dict[str, int] = {}
        for h in sh:
            for d in shingle_to_units.get(h, ()):
                if d != u:
                    counts[d] = counts.get(d, 0) + 1
        for donor, ov in sorted(counts.items(), key=lambda kv: -kv[1])[:5]:
            if ov >= min_overlap:
                proofs.append((u, donor, ov, time.time()))
    # shingle rows for the table
    shingle_rows = [(h, u) for h, us in shingle_to_units.items() for u in us]
    return {"shingles": shingle_rows, "proofs": proofs,
            "retail_units": len(by_unit), "open_units": len(open_units)}


def apply(con, agg: dict) -> dict:
    con.executescript(SCHEMA)
    con.execute("DELETE FROM donor_shingle")
    con.execute("DELETE FROM donor_unit")
    con.executemany("INSERT OR IGNORE INTO donor_shingle(shingle, unit) VALUES (?,?)",
                    agg["shingles"])
    con.executemany(
        "INSERT OR REPLACE INTO donor_unit(unit, donor, overlap, ts) VALUES (?,?,?,?)",
        agg["proofs"])
    try:
        con.execute(
            "INSERT INTO ledger_index(name, watermark, rows_seen, groups, built_ts, "
            "elapsed_s, detail) VALUES (?,?,?,?,?,?,?) "
            "ON CONFLICT(name) DO UPDATE SET watermark=excluded.watermark, "
            "rows_seen=rows_seen+excluded.rows_seen, groups=excluded.groups, "
            "built_ts=excluded.built_ts, elapsed_s=excluded.elapsed_s, "
            "detail=excluded.detail",
            ("donor_index", time.time(), len(agg["proofs"]), len(agg["proofs"]),
             time.time(), 0.0, "donor_index refresh"))
    except sqlite3.Error:
        pass
    con.commit()
    return {"shingles": len(agg["shingles"]), "donor_pairs": len(agg["proofs"])}


def donors_for(con, unit: str, limit: int = 5) -> list[tuple[str, int]]:
    try:
        rows = con.execute(
            "SELECT donor, overlap FROM donor_unit WHERE unit=? "
            "ORDER BY overlap DESC LIMIT ?", (unit, limit)).fetchall()
    except sqlite3.Error:
        return []
    return [(r["donor"], int(r["overlap"])) for r in rows]


def _self_test() -> dict:
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.executescript("""
    CREATE TABLE insn_corpus (scope text, unit text, module text, sha1 text, off int,
      mnemonic text, operands text, text text, ts real, name text);
    CREATE TABLE unit (module text, name text, status text);
    """)
    # retail donor with a repeated 6-insn window
    insns = ["mov r1, r2", "add r3, r1, r4", "cmp r3, #0", "beq L1",
             "ldr r5, [r3]", "str r5, [r6]", "mov r7, r8", "add r9, r7, r10"]
    for i, t in enumerate(insns):
        con.execute("INSERT INTO insn_corpus VALUES (?,?,?,?,?,?,?,?,?,?)",
                    ("retail", "m:donor", "m", "s", i, t.split()[0], "", t, 1.0, ""))
    # open unit shares 8 shingles worth (same window)
    for i, t in enumerate(insns):
        con.execute("INSERT INTO insn_corpus VALUES (?,?,?,?,?,?,?,?,?,?)",
                    ("retail", "m:open", "m", "s2", i, t.split()[0], "", t, 1.0, ""))
    con.execute("INSERT INTO unit VALUES ('m','donor','matched')")
    con.execute("INSERT INTO unit VALUES ('m','open','asm')")
    agg = scan(con, k=3, min_overlap=2)
    out = apply(con, agg)
    failures = []
    got = donors_for(con, "m:open")
    if not got or got[0][0] != "m:donor":
        failures.append(f"donors: {got}")
    con.close()
    return {"self_test": "ok" if not failures else "fail", "failures": failures,
            "pairs": out["donor_pairs"]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--apply", action="store_true")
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
            agg = scan(con)
            out = {"scan_s": round(__import__("time").time() - t0, 2),
                   "retail_units": agg["retail_units"],
                   "open_units": agg["open_units"]}
            out.update(apply(con, agg))
            print(__import__("json").dumps(out))
        if a.stats or not a.apply:
            try:
                r = con.execute("SELECT COUNT(*) n FROM donor_unit").fetchone()
                print(__import__("json").dumps(dict(r)))
            except sqlite3.Error as exc:
                print(__import__("json").dumps({"error": str(exc)}))
    finally:
        con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))