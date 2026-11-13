#!/usr/bin/env python3
"""Callee prototypes synthesized from observed call sites (C2).

WHY
---
`relift_call` holds 25,493 (caller, callee, gpr, fpr, varargs, ret) rows.  A
no-compiling-body failure is very often an arity/prototype error, and the
call sites that already compiled are the only evidence of what the callee's
signature actually is.

This tool folds those rows into one prototype per callee (max gpr/fpr, majority
varargs and return type) and records it in `call_proto`.  The lifter reads it
when generating a body for a unit that calls that callee.  `SFA_PROTO_SYNTH=0`
disables injection.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """CREATE TABLE IF NOT EXISTS call_proto (
    callee     TEXT PRIMARY KEY,
    gpr        INTEGER NOT NULL DEFAULT 0,
    fpr        INTEGER NOT NULL DEFAULT 0,
    varargs    INTEGER NOT NULL DEFAULT 0,
    ret        TEXT NOT NULL DEFAULT '',
    n_sites    INTEGER NOT NULL DEFAULT 0,
    proto      TEXT NOT NULL DEFAULT '',
    ts         REAL NOT NULL DEFAULT 0
);
"""


def _connect(readonly: bool = False) -> sqlite3.Connection:
    uri = f"file:{DB}?mode={'ro' if readonly else 'rw'}"
    con = sqlite3.connect(uri, uri=True, timeout=10)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=5000")
    return con


def scan(con) -> dict:
    agg: dict[str, dict] = {}
    for r in con.execute("SELECT callee, gpr, fpr, varargs, ret FROM relift_call"):
        c = r["callee"]
        if not c:
            continue
        slot = agg.setdefault(c, {"gpr": 0, "fpr": 0, "varargs": Counter(),
                                 "ret": Counter(), "n": 0})
        slot["gpr"] = max(slot["gpr"], int(r["gpr"] or 0))
        slot["fpr"] = max(slot["fpr"], int(r["fpr"] or 0))
        slot["varargs"][int(r["varargs"] or 0)] += 1
        slot["ret"][r["ret"] or "void"] += 1
        slot["n"] += 1
    rows = []
    for callee, s in agg.items():
        varargs = s["varargs"].most_common(1)[0][0] if s["varargs"] else 0
        ret = s["ret"].most_common(1)[0][0] if s["ret"] else "void"
        proto = (f"/* synth */ {ret} {callee}("
                 + ", ".join(f"/*gpr*/" for _ in range(s["gpr"]))  # placeholder
                 + ");")
        # A readable, minimal prototype: argument count only, since the ledger does
        # not carry types.  Types are filled by the lifter's own declaration repair.
        proto = f"/* synth */ {ret} {callee}(); /* gpr={s['gpr']} fpr={s['fpr']} "
        proto += f"varargs={varargs} sites={s['n']} */"
        rows.append((callee, s["gpr"], s["fpr"], varargs, ret, s["n"], proto,
                     time.time()))
    return {"rows": rows, "callees": len(rows)}


def apply(con, agg: dict) -> dict:
    con.executescript(SCHEMA)
    con.execute("DELETE FROM call_proto")
    con.executemany(
        "INSERT OR REPLACE INTO call_proto(callee, gpr, fpr, varargs, ret, n_sites, "
        "proto, ts) VALUES (?,?,?,?,?,?,?,?)", agg["rows"])
    con.commit()
    return {"call_protos": len(agg["rows"])}


def protos_for(con, callee: str) -> dict | None:
    try:
        r = con.execute("SELECT * FROM call_proto WHERE callee=?", (callee,)).fetchone()
    except sqlite3.Error:
        return None
    return dict(r) if r else None


def _self_test() -> dict:
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.executescript("""
    CREATE TABLE relift_call (caller text, callee text, gpr int, fpr int,
      varargs int, ret text, ts real, primary key (caller, callee));
    """)
    con.executemany("INSERT INTO relift_call VALUES (?,?,?,?,?,?,?)", [
        ("a", "foo", 3, 1, 0, "int", 1.0),
        ("b", "foo", 2, 2, 0, "int", 1.0),
        ("c", "bar", 1, 0, 1, "void", 1.0),
    ])
    agg = scan(con)
    out = apply(con, agg)
    failures = []
    p = protos_for(con, "foo")
    if not p or p["gpr"] != 3 or p["fpr"] != 2:
        failures.append(f"foo: {p}")
    if not p or p["n_sites"] != 2:
        failures.append(f"foo sites: {p}")
    if protos_for(con, "nope"):
        failures.append("unexpected proto")
    con.close()
    return {"self_test": "ok" if not failures else "fail", "failures": failures,
            "protos": out["call_protos"]}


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
                r = con.execute("SELECT COUNT(*) n FROM call_proto").fetchone()
                print(__import__("json").dumps(dict(r)))
            except sqlite3.Error as exc:
                print(__import__("json").dumps({"error": str(exc)}))
    finally:
        con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))