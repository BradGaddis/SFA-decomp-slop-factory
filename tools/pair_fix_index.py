#!/usr/bin/env python3
"""Cross-unit pair routing from permute_pair's two-word evidence.

WHY
---
`permute_pair` holds 10.4M rows: every (unit, off_a, off_b) that was ever fixed
together (cofix) or moved in opposite directions (conflict).  The single-word
router (`word_fix_index`) cannot fire on a residual that is two words moving
together, which is exactly the reorder/swap class.

`permute_pair` is keyed by unit and offset, so it cannot route a NEW unit.  The
cross-unit form keys by the NORMALISED retail word pair (rN / #), the same
normalisation `word_fix_index` uses, so a pair seen in one unit routes another
unit whose residual has the same two instruction forms.

`pair_unit_index` (unit, offset pair) is left in `permute_pair` + `permute_try`;
this table is the portable part.  `SFA_PAIR_FIX=0` disables routing.
"""
from __future__ import annotations

import argparse
import itertools
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
sys.path[:0] = [str(ROOT / "tools")]
import word_fix_index as WFI  # noqa: PLC0415

SCHEMA = """CREATE TABLE IF NOT EXISTS pair_word_index (
    retail_a   TEXT NOT NULL DEFAULT '',
    retail_b   TEXT NOT NULL DEFAULT '',
    kind       TEXT NOT NULL DEFAULT '',
    strategy   TEXT NOT NULL DEFAULT '',
    n          INTEGER NOT NULL DEFAULT 0,
    last_ts    REAL NOT NULL DEFAULT 0,
    PRIMARY KEY (retail_a, retail_b, kind, strategy)
);
CREATE INDEX IF NOT EXISTS pair_word_index_ab ON pair_word_index(retail_a, retail_b, kind, n DESC);
"""

KINDS = ("cofix", "conflict")


def _connect(readonly: bool = False) -> sqlite3.Connection:
    uri = f"file:{DB}?mode={'ro' if readonly else 'rw'}"
    con = sqlite3.connect(uri, uri=True, timeout=10)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=5000")
    return con


def scan(con) -> dict:
    """Aggregate permute_word fixed/broke rows into retail-word pairs."""
    # try_hash -> strategy, unit
    meta: dict[str, tuple[str, str]] = {}
    for r in con.execute("SELECT try_hash, unit, strategy FROM permute_try"):
        meta[r["try_hash"]] = (r["unit"] or "", r["strategy"] or "")

    # try_hash -> {off: (retail, state)} for the words that moved.
    groups: dict[str, dict[int, tuple[str, str]]] = {}
    for r in con.execute(
            "SELECT try_hash, off, retail, state FROM permute_word "
            "WHERE state IN ('fixed','broke')"):
        g = groups.setdefault(r["try_hash"], {})
        g[int(r["off"])] = (r["retail"] or "", r["state"] or "")

    agg: dict[tuple, dict] = {}
    registered = {r[0] for r in con.execute("SELECT name FROM permute_strategy")}
    tries = 0
    for th, g in groups.items():
        unit, strategy = meta.get(th, ("", ""))
        if not unit or not strategy or strategy not in registered:
            continue
        fixed = [off for off, (_, st) in g.items() if st == "fixed"]
        broke = [off for off, (_, st) in g.items() if st == "broke"]
        if not fixed:
            continue
        tries += 1
        now = time.time()
        # cofix: two words that moved together in the same direction
        for a, b in itertools.combinations(sorted(fixed), 2):
            ra = WFI.normalize(g[a][0])
            rb = WFI.normalize(g[b][0])
            if not ra or not rb:
                continue
            lo, hi = sorted((ra, rb))
            key = (lo, hi, "cofix")
            slot = agg.setdefault(key, {"n": 0, "strategies": {}})
            slot["n"] += 1
            slot["strategies"][strategy] = slot["strategies"].get(strategy, 0) + 1
        # conflict: one fixed, one broke
        for a in fixed:
            for b in broke:
                ra = WFI.normalize(g[a][0])
                rb = WFI.normalize(g[b][0])
                if not ra or not rb:
                    continue
                lo, hi = sorted((ra, rb))
                key = (lo, hi, "conflict")
                slot = agg.setdefault(key, {"n": 0, "strategies": {}})
                slot["n"] += 1
                slot["strategies"][strategy] = slot["strategies"].get(strategy, 0) + 1

    rows = []
    for (ra, rb, kind), v in agg.items():
        # keep the dominant strategy per word pair; the runner-up is rarely worth a row
        best = max(v["strategies"].items(), key=lambda kv: (kv[1], kv[0]))[0]
        rows.append((ra, rb, kind, best, v["n"], time.time()))
    return {"rows": rows, "tries": tries, "pairs": len(agg)}


def apply(con, agg: dict) -> dict:
    con.executescript(SCHEMA)
    con.execute("DELETE FROM pair_word_index")
    con.executemany(
        "INSERT OR REPLACE INTO pair_word_index(retail_a, retail_b, kind, strategy, n, "
        "last_ts) VALUES (?,?,?,?,?,?)", agg["rows"])
    con.commit()
    return {"pair_rows": len(agg["rows"]), "tries": agg["tries"]}


def pairs_for(con, retail_a: str, retail_b: str, kind: str | None = None,
              limit: int = 6, min_n: int = 1) -> list[dict]:
    """Cross-unit routing: which strategies fixed this retail-word pair before."""
    ra = WFI.normalize(retail_a)
    rb = WFI.normalize(retail_b)
    if not ra or not rb:
        return []
    lo, hi = sorted((ra, rb))
    try:
        if kind:
            rows = con.execute(
                "SELECT strategy, n, last_ts FROM pair_word_index "
                "WHERE retail_a=? AND retail_b=? AND kind=? AND n>=? "
                "ORDER BY n DESC, last_ts DESC LIMIT ?",
                (lo, hi, kind, min_n, limit)).fetchall()
        else:
            rows = con.execute(
                "SELECT strategy, n, last_ts, kind FROM pair_word_index "
                "WHERE retail_a=? AND retail_b=? AND n>=? "
                "ORDER BY n DESC, last_ts DESC LIMIT ?",
                (lo, hi, min_n, limit)).fetchall()
    except sqlite3.Error:
        return []
    return [dict(r) for r in rows]


def _self_test() -> dict:
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.executescript("""
    CREATE TABLE permute_try (try_hash text primary key, unit text, strategy text);
    CREATE TABLE permute_word (try_hash text, unit text, off int, retail text, cand text,
      klass text, state text, axes text, ts real, strategy text);
    CREATE TABLE permute_strategy (name text primary key);
    """)
    con.execute("INSERT INTO permute_strategy VALUES ('stratA')")
    con.execute("INSERT INTO permute_try VALUES ('h1','u1','stratA')")
    con.executemany("INSERT INTO permute_word VALUES (?,?,?,?,?,?,?,?,?,?)", [
        ("h1", "u1", 10, "stw r0, 0(r1)", "", "k", "fixed", "", 1.0, "stratA"),
        ("h1", "u1", 20, "lwz r3, 0(r1)", "", "k", "fixed", "", 1.0, "stratA"),
        ("h1", "u1", 30, "addi r4, r3, 1", "", "k", "broke", "", 1.0, "stratA"),
    ])
    agg = scan(con)
    out = apply(con, agg)
    failures = []
    if out["pair_rows"] < 1:
        failures.append("no pair rows")
    got = pairs_for(con, "stw r0, 0(r1)", "lwz r3, 0(r1)")
    if not got or got[0]["strategy"] != "stratA":
        failures.append(f"pairs_for: {got}")
    # conflict pair
    got2 = pairs_for(con, "stw r0, 0(r1)", "addi r4, r3, 1")
    if not got2:
        failures.append("conflict pair missing")
    con.close()
    return {"self_test": "ok" if not failures else "fail", "failures": failures,
            "rows": out["pair_rows"]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--stats", action="store_true")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        print(json.dumps(_self_test()))
        return 0
    con = _connect()
    try:
        if a.apply:
            t0 = time.time()
            agg = scan(con)
            out = {"scan_s": round(time.time() - t0, 2)}
            out.update(apply(con, agg))
            print(json.dumps(out))
        if a.stats or not a.apply:
            try:
                r = con.execute("SELECT COUNT(*) n, COALESCE(SUM(n),0) tries FROM pair_word_index").fetchone()
                print(json.dumps(dict(r)))
            except sqlite3.Error as exc:
                print(json.dumps({"error": str(exc)}))
    finally:
        con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))