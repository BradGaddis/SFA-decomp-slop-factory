#!/usr/bin/env python3
"""Cross-module twin proof from sib_body.

WHY
---
`sib_body` already identifies identical functions across modules (19,002 clusters,
14,486 redundant windows).  When one member of a cluster is installed, the
twin's body is proven at the same time - the bytes are the same, so the proof
travels with the cluster, not with the unit.

This tool records, for every open unit that shares a cluster with a matched
member, a `twin_proof` row naming the donor.  `candidate_factory` reads it so a
twin's body is tried first and attributed correctly.  It never bypasses the
install predicate: the twin still has to pass unit_sections.verdict on its own
object.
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

SCHEMA = """CREATE TABLE IF NOT EXISTS twin_proof (
    unit    TEXT NOT NULL,
    donor   TEXT NOT NULL,
    cluster TEXT NOT NULL DEFAULT '',
    evidence TEXT NOT NULL DEFAULT '',
    ts      REAL NOT NULL DEFAULT 0,
    PRIMARY KEY (unit, donor)
);
CREATE INDEX IF NOT EXISTS twin_proof_unit ON twin_proof(unit);
"""


def _connect(readonly: bool = False) -> sqlite3.Connection:
    uri = f"file:{DB}?mode={'ro' if readonly else 'rw'}"
    con = sqlite3.connect(uri, uri=True, timeout=10)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=5000")
    return con


def scan(con) -> dict:
    status = {}
    try:
        for r in con.execute("SELECT module, name, status FROM unit"):
            status[f"{r['module']}:{r['name']}"] = r["status"] or ""
    except sqlite3.Error:
        pass
    proofs: list[tuple] = []
    seen: set[tuple] = set()
    clusters = 0
    for r in con.execute("SELECT DISTINCT cluster, units FROM sib_body"):
        clusters += 1
        try:
            members = json.loads(r["units"] or "[]")
        except (json.JSONDecodeError, TypeError):
            continue
        donors = [m for m in members if status.get(m) in ("matched",)]
        opens = [m for m in members if status.get(m) not in ("matched",) and status.get(m) is not None]
        if not donors or not opens:
            continue
        for op in opens:
            for dn in donors:
                key = (op, dn)
                if key in seen:
                    continue
                seen.add(key)
                proofs.append((op, dn, r["cluster"], "sib_body cluster", time.time()))
    return {"proofs": proofs, "clusters": clusters, "donors": len({p[1] for p in proofs})}


def apply(con, agg: dict) -> dict:
    con.executescript(SCHEMA)
    con.execute("DELETE FROM twin_proof")
    con.executemany(
        "INSERT OR REPLACE INTO twin_proof(unit, donor, cluster, evidence, ts) "
        "VALUES (?,?,?,?,?)", agg["proofs"])
    try:
        con.execute(
            "INSERT INTO ledger_index(name, watermark, rows_seen, groups, built_ts, "
            "elapsed_s, detail) VALUES (?,?,?,?,?,?,?) "
            "ON CONFLICT(name) DO UPDATE SET watermark=excluded.watermark, "
            "rows_seen=rows_seen+excluded.rows_seen, groups=excluded.groups, "
            "built_ts=excluded.built_ts, elapsed_s=excluded.elapsed_s, "
            "detail=excluded.detail",
            ("twin_proof", time.time(), len(agg["proofs"]), agg["clusters"],
             time.time(), 0.0, "twin_proof refresh"))
    except sqlite3.Error:
        pass
    con.commit()
    return {"twin_proofs": len(agg["proofs"]), "clusters": agg["clusters"]}


def donors_for(con, unit: str) -> list[str]:
    try:
        rows = con.execute(
            "SELECT donor FROM twin_proof WHERE unit=? ORDER BY donor", (unit,)).fetchall()
    except sqlite3.Error:
        return []
    return [r["donor"] for r in rows]


def _self_test() -> dict:
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.executescript("""
    CREATE TABLE sib_body (cluster text, module text, k int, window text, n_units int,
      n_copies int, redundant_bytes int, units text, primary key (cluster, window));
    CREATE TABLE unit (module text, name text, status text);
    """)
    con.execute("INSERT INTO sib_body VALUES ('d','m',1,'w',2,2,4,'[\"m:d\",\"m:t\"]')")
    con.executemany("INSERT INTO unit VALUES (?,?,?)", [("m", "d", "matched"), ("m", "t", "asm")])
    agg = scan(con)
    out = apply(con, agg)
    failures = []
    if out["twin_proofs"] != 1:
        failures.append(f"proofs: {out}")
    if donors_for(con, "m:t") != ["m:d"]:
        failures.append(f"donors: {donors_for(con, 'm:t')}")
    con.close()
    return {"self_test": "ok" if not failures else "fail", "failures": failures,
            "proofs": out["twin_proofs"]}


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
            out = {"scan_s": round(__import__("time").time() - t0, 2)}
            out.update(apply(con, agg))
            print(__import__("json").dumps(out))
        if a.stats or not a.apply:
            try:
                r = con.execute("SELECT COUNT(*) n FROM twin_proof").fetchone()
                print(__import__("json").dumps(dict(r)))
            except sqlite3.Error as exc:
                print(__import__("json").dumps({"error": str(exc)}))
    finally:
        con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))