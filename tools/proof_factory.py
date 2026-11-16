#!/usr/bin/env python3
"""Aggregate every baseline snapshot into one answer: how many UNITS the ladder moved.

`proof_wave.py` answers the question for one wave against one fixed set. The question an
orchestrator actually has to answer - "can the factory improve or close N more units?" - is
a property of the union: a unit counts once, whichever wave improved it, and a unit that
went on to install counts as closed even if a later wave rewrote its tuple.

    python3 tools/proof_factory.py                       # every scratch/manifests/proof*_baseline.json
    python3 tools/proof_factory.py --files a.json b.json --json

A unit is IMPROVED when its current best `body_measure` row is better than the snapshot the
wave started from on the project tuple

    (size_equal, multiset_equal, seq_exact, folded_exact)

compared lexicographically, with a missing value ranked below a measured zero. A unit is
CLOSED when its `unit.status` is `matched`, whatever its tuple says - that is the only
outcome that moves the scoreboard.

Exit 0 when at least one unit improved or closed; 1 otherwise, so a shell chain can gate.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
MANIFESTS = ROOT / "scratch" / "manifests"


def _n(v) -> float:
    return -1.0 if v is None else float(v)


def best_row(con: sqlite3.Connection, unit: str, ts: float | None = None):
    sql = ("SELECT size_equal, multiset_equal, seq_exact, folded_exact FROM body_measure "
           "WHERE unit=?")
    params: list = [unit]
    if ts is not None:
        sql += " AND ts<=?"
        params.append(ts)
    sql += (" ORDER BY size_equal DESC, COALESCE(multiset_equal,-1) DESC, "
            "COALESCE(seq_exact,-1) DESC, COALESCE(folded_exact,-1) DESC, ts DESC LIMIT 1")
    return con.execute(sql, params).fetchone()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--files", nargs="*", default=[])
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--record", action="store_true",
                    help="upsert the per-wave rows into the factory_proof table")
    a = ap.parse_args(argv)
    files = [Path(p) for p in a.files] or sorted(MANIFESTS.glob("proof*_baseline.json"))
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    improved: dict[str, dict] = {}
    closed: dict[str, int] = {}
    per_wave = []
    seen_sets: dict[tuple, str] = {}
    for path in files:
        try:
            snap = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        units = snap.get("units") or []
        wave = path.name.replace("_baseline.json", "")
        # Two waves over the SAME set (a re-run after a tool fix) share one snapshot, so
        # comparing against the current state reports the set's total gain twice. One row per
        # distinct set; the union below is the number that answers the question.
        key = tuple(sorted(units))
        if key in seen_sets:
            continue
        seen_sets[key] = wave
        imp, matched = 0, 0
        for u in units:
            st = con.execute("SELECT status, text_size FROM unit WHERE module||':'||name=?",
                             (u,)).fetchone()
            if st is None:
                continue
            if st["status"] == "matched":
                if u not in closed:
                    closed[u] = st["text_size"] or 0
                matched += 1
            before = (snap.get("baseline") or {}).get(u) or {}
            b = (_n(before.get("size_equal")), _n(before.get("seq")), _n(before.get("folded")))
            now = best_row(con, u)
            after = (_n(None if now is None else now["size_equal"]),
                     _n(None if now is None else now["seq_exact"]),
                     _n(None if now is None else now["folded_exact"]))
            if now is not None and after > b:
                imp += 1
                improved.setdefault(u, {"wave": wave, "before": b, "after": after})
        per_wave.append({"wave": wave, "units": len(units), "improved": imp, "closed": matched})
    con.close()
    moved = set(improved) | set(closed)
    out = {
        "waves": per_wave,
        "units_sampled": sum(w["units"] for w in per_wave),
        "closed": len(closed),
        "closed_bytes": sum(closed.values()),
        "improved": len(improved),
        "improved_and_closed": len(set(improved) & set(closed)),
        "units_moved": len(moved),
        "examples": [{"unit": u, **v} for u, v in list(improved.items())[:10]],
    }
    if a.record:
        # The proof is a measurement, so it belongs in the database, not in a document:
        # one row per wave with the set it sampled, and the running union.
        import time
        con = sqlite3.connect(DB)
        con.execute("""CREATE TABLE IF NOT EXISTS factory_proof (
            wave TEXT PRIMARY KEY, ts REAL NOT NULL, units INTEGER NOT NULL,
            improved INTEGER NOT NULL, closed INTEGER NOT NULL,
            union_moved INTEGER NOT NULL, closed_bytes INTEGER NOT NULL)""")
        now_t = time.time()
        for w in per_wave:
            con.execute("INSERT OR REPLACE INTO factory_proof"
                        "(wave,ts,units,improved,closed,union_moved,closed_bytes)"
                        " VALUES(?,?,?,?,?,?,?)",
                        (w["wave"], now_t, w["units"], w["improved"], w["closed"],
                         len(moved), out["closed_bytes"]))
        con.commit()
        con.close()
    if a.json:
        print(json.dumps(out, indent=1))
    else:
        for w in per_wave:
            print(f"  {w['wave']:22s} units {w['units']:5d}  improved {w['improved']:3d}  "
                  f"closed {w['closed']:3d}")
        print(f"union: {out['units_moved']} unit(s) moved "
              f"({out['improved']} improved, {out['closed']} closed, "
              f"{out['closed_bytes']} B installed)")
    return 0 if moved else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
