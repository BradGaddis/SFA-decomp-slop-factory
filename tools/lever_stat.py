#!/usr/bin/env python3
"""Per-lever yield + auto-retire (cross-cutting).

WHY
---
Every lever writes a unique strategy tag, but nothing prices them.  This tool
aggregates `candidate_try` by (stage, strategy) into `factory_lever_stat` and
marks a lever retired when it has >= MIN_TRIALS trials, zero installs, and an
installs-per-1000s below one tenth of the best stage's rate.  `wall_levers`
skips retired strategies unless `SFA_RETIRED=1`.

Ringelmann applied deliberately: the factory keeps what pays and stops asking a
human to notice.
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

SCHEMA = """CREATE TABLE IF NOT EXISTS factory_lever_stat (
    stage      TEXT NOT NULL,
    strategy   TEXT NOT NULL,
    trials     INTEGER NOT NULL DEFAULT 0,
    installs   INTEGER NOT NULL DEFAULT 0,
    cost_s     REAL NOT NULL DEFAULT 0,
    installs_per_1000s REAL NOT NULL DEFAULT 0,
    retired    INTEGER NOT NULL DEFAULT 0,
    reason     TEXT NOT NULL DEFAULT '',
    ts         REAL NOT NULL DEFAULT 0,
    PRIMARY KEY (stage, strategy)
);
CREATE TABLE IF NOT EXISTS lever_retire (
    strategy TEXT PRIMARY KEY,
    reason   TEXT NOT NULL DEFAULT '',
    ts       REAL NOT NULL DEFAULT 0
);
"""

MIN_TRIALS = 50


def _connect(readonly: bool = False) -> sqlite3.Connection:
    uri = f"file:{DB}?mode={'ro' if readonly else 'rw'}"
    con = sqlite3.connect(uri, uri=True, timeout=10)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=5000")
    return con


def scan(con) -> dict:
    rows = con.execute(
        "SELECT stage, strategy, COUNT(*) trials, "
        "SUM(installable) installs, COALESCE(SUM(cost_s),0) cost_s "
        "FROM candidate_try GROUP BY stage, strategy").fetchall()
    stats = []
    for r in rows:
        trials = int(r["trials"] or 0)
        installs = int(r["installs"] or 0)
        cost = float(r["cost_s"] or 0.0)
        rate = (installs / cost * 1000.0) if cost > 0 else (float("inf") if installs else 0.0)
        stats.append({"stage": r["stage"], "strategy": r["strategy"],
                      "trials": trials, "installs": installs, "cost_s": cost,
                      "rate": rate})
    best_rate = max((s["rate"] for s in stats if s["rate"] != float("inf")), default=1.0)
    if best_rate <= 0:
        best_rate = 1.0
    retired = []
    for s in stats:
        is_retired = (s["trials"] >= MIN_TRIALS and s["installs"] == 0
                      and s["rate"] < best_rate * 0.1)
        s["retired"] = 1 if is_retired else 0
        s["reason"] = ("zero installs in %d trials, below 10%% of best stage rate" % s["trials"]
                       if is_retired else "")
        if is_retired:
            retired.append(s["strategy"])
    return {"stats": stats, "retired": retired, "best_rate": best_rate}


def apply(con, agg: dict) -> dict:
    con.executescript(SCHEMA)
    con.execute("DELETE FROM factory_lever_stat")
    con.execute("DELETE FROM lever_retire")
    ts = time.time()
    for s in agg["stats"]:
        con.execute(
            "INSERT OR REPLACE INTO factory_lever_stat(stage, strategy, trials, installs, "
            "cost_s, installs_per_1000s, retired, reason, ts) VALUES (?,?,?,?,?,?,?,?,?)",
            (s["stage"], s["strategy"], s["trials"], s["installs"], round(s["cost_s"], 2),
             round(s["rate"], 4), s["retired"], s["reason"], ts))
    for name in agg["retired"]:
        con.execute("INSERT OR REPLACE INTO lever_retire(strategy, reason, ts) VALUES (?,?,?)",
                    (name, "auto-retired by lever_stat", ts))
    con.commit()
    return {"levers": len(agg["stats"]), "retired": len(agg["retired"])}


def retired_set(con) -> set[str]:
    try:
        return {r[0] for r in con.execute("SELECT strategy FROM lever_retire")}
    except sqlite3.Error:
        return set()


def _self_test() -> dict:
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.executescript("""
    CREATE TABLE candidate_try (wave text, unit text, stage text, strategy text,
      src_sha1 text, built int, objective text, improved int, installable int,
      cost_s real, verdict text, ts real, epoch text,
      primary key (wave,unit,stage,strategy,src_sha1));
    """)
    # good lever: 10 installs
    for i in range(10):
        con.execute("INSERT INTO candidate_try VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    ("w", f"u{i}", "shape", "good", f"s{i}", 1, "[]", 1, 1, 1.0, "", 1.0, ""))
    # bad lever: 60 trials, 0 installs, 60s cost
    for i in range(60):
        con.execute("INSERT INTO candidate_try VALUES (?,?,?,?,?,?,?,?,?,?,?,?,'')",
                    ("w", f"u{i}", "shape", "bad", f"b{i}", 1, "[]", 0, 0, 1.0, "", 1.0))
    agg = scan(con)
    out = apply(con, agg)
    failures = []
    if "bad" not in agg["retired"]:
        failures.append(f"bad not retired: {agg['retired']}")
    if "good" in agg["retired"]:
        failures.append("good retired")
    if retired_set(con) != {"bad"}:
        failures.append(f"retired_set: {retired_set(con)}")
    con.close()
    return {"self_test": "ok" if not failures else "fail", "failures": failures,
            "retired": out["retired"]}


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
                r = con.execute("SELECT COUNT(*) n, COALESCE(SUM(retired),0) r FROM factory_lever_stat").fetchone()
                print(__import__("json").dumps(dict(r)))
            except sqlite3.Error as exc:
                print(__import__("json").dumps({"error": str(exc)}))
    finally:
        con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))