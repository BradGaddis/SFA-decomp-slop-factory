#!/usr/bin/env python3
"""w_m89b: the wave worklist, in the database, with the queue and prior-score joins.

One row per unmatched m8/m9 unit. `state` is the wave's own ledger: todo / exact / drop.
`queued` marks units another wave already has in the pending queue; those are not ours
unless our source is byte-exact. `prior_pct`/`prior_src` are the best body any earlier
wave measured, so a unit is never started from nothing when a 90% draft exists.

    python3 tools/w_m89b_work.py --rebuild
    python3 tools/w_m89b_work.py --report
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
QUEUE = ROOT / "build" / "scratch" / "queue"


def queued_units() -> set[tuple[str, str]]:
    out = set()
    for path in QUEUE.glob("pending/*.json"):
        try:
            entries = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        for e in entries:
            unit = e.get("unit", "")
            module, _, name = unit.rpartition(":")
            if not name:
                module, name = e.get("module", "main"), unit
            out.add((module or "main", name))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--rebuild", action="store_true")
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    if a.rebuild:
        q = queued_units()
        conn.execute("""CREATE TABLE IF NOT EXISTS w_m89b_work(
            module text, unit text, size int, kind text, branches int, calls int,
            first_callee text, queued int, prior_pct real, prior_src text,
            prior_compiler text, prior_flags text, state text default 'todo',
            attempts int default 0, primary key(module, unit))""")
        conn.execute("DELETE FROM w_m89b_work")
        shape = {(m, u): (s, k, b, c, f) for m, u, s, k, b, c, f in conn.execute(
            "SELECT module, unit, size, kind, branches, calls, first_callee FROM w_m89b_shape")}
        prior = {}
        for m, u, p, src, comp, fl in conn.execute(
                "SELECT module, unit, pct, src, compiler, flags FROM w_m89_measure"):
            if p is None:
                continue
            if u not in prior or p > prior[u][0]:
                prior[u] = (p, src, comp, fl)
        for (m, u), (s, k, b, c, f) in shape.items():
            p = prior.get(u, (None, None, None, None))
            conn.execute("INSERT INTO w_m89b_work VALUES(?,?,?,?,?,?,?,?,?,?,?,?,'todo',0)",
                         (m, u, s, k, b, c, f, 1 if (m, u) in q else 0,
                          p[0], p[1], p[2], p[3]))
        conn.commit()
    rows = conn.execute("SELECT module, unit, size, kind, branches, calls, first_callee,"
                        " queued, prior_pct, state FROM w_m89b_work ORDER BY size").fetchall()
    todo = [r for r in rows if r[9] == "todo" and not r[7]]
    exact = [r for r in rows if r[9] == "exact"]
    print(f"work rows {len(rows)}  todo {len(todo)} ({sum(r[2] for r in todo)} B)"
          f"  queued-elsewhere {sum(1 for r in rows if r[7])}"
          f"  exact {len(exact)} ({sum(r[2] for r in exact)} B)")
    if a.report:
        for r in todo:
            print(f"{r[0]}:{r[1]:16s} {r[2]:5d} B br={r[4]:3d} calls={r[5]:3d} "
                  f"{r[6] or '-':20s} prior={r[8] if r[8] is None else round(r[8], 1)}")
    conn.close()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
