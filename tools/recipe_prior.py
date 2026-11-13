#!/usr/bin/env python3
"""Per-unit recipe and approach priors from the ledgers that already measured them.

WHY
---
`cand_search.run_unit` builds its compiler ladder from peers, the retail `.comment`
stamp and a generic ladder, in that order.  It never asks the two tables that have
actually tried this unit before:

  * `wide_score` holds 290,217 length-equal scorings with the compiler and flags that
    produced them.  Its `src` paths point at a dead scratch directory, so it cannot be
    used as a body source - but it is exactly a record of which recipe got closest.
  * `attempt` holds 608,366 rows naming the approach and tool that produced each
    attempt, with match_pct and bytes_equal.

So on a unit with history the ladder starts from a generalisation and the evidence
that could shorten it sits one join away.  This tool materialises that evidence once
per wave into `unit_prior`, and `cand_search` reads one row with one indexed lookup.

The prior is ADVISORY: it names the recipe to try FIRST, never a body to trust.  A
wrong prior costs one compile, which is why the scanner keeps only length-equal cells
for wide_score (a short candidate scoring 90% is not a close body) and records the
observation count behind each choice.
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

SCHEMA = """CREATE TABLE IF NOT EXISTS unit_prior (
    unit       TEXT PRIMARY KEY,
    compiler   TEXT NOT NULL DEFAULT '',
    flags      TEXT NOT NULL DEFAULT '',
    pct        REAL NOT NULL DEFAULT 0,
    length_equal INTEGER NOT NULL DEFAULT 1,
    approach   TEXT NOT NULL DEFAULT '',
    tool       TEXT NOT NULL DEFAULT '',
    bytes_equal INTEGER NOT NULL DEFAULT 0,
    source     TEXT NOT NULL DEFAULT '',
    tries      INTEGER NOT NULL DEFAULT 0,
    ts         REAL NOT NULL DEFAULT 0
);
CREATE INDEX IF NOT EXISTS unit_prior_pct ON unit_prior(pct DESC);
"""

# A recipe that never got a body near retail tells the ladder nothing.  50 leaves the
# flag ladder and the body editors to do the work on a body that is already half-closed.
MIN_PCT = 50.0


def _connect(readonly: bool = False) -> sqlite3.Connection:
    uri = f"file:{DB}?mode={'ro' if readonly else 'rw'}"
    con = sqlite3.connect(uri, uri=True, timeout=10)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=5000")
    return con


def _norm(unit: str, module: str = "", alias: dict | None = None) -> str:
    """One unit key.  `wide_score`/`attempt` write both bare and qualified names.

    A bare name with no module cannot be joined to the qualified key the factory uses,
    so the `unit` table's name -> module mapping is consulted.  A name that appears in
    more than one module is left alone rather than guessed: attaching one module's
    recipe to another module's unit would be worse than having no prior at all.
    """
    unit = (unit or "").strip()
    if not unit:
        return ""
    if ":" in unit:
        return unit
    if module:
        return f"{module}:{unit}"
    return (alias or {}).get(unit) or unit


def _aliases(con) -> dict:
    """Unique bare-name -> qualified-unit map, best effort (absent before a build)."""
    try:
        rows = con.execute(
            "SELECT name, MIN(module), COUNT(DISTINCT module) n FROM unit "
            "WHERE module<>'' GROUP BY name").fetchall()
    except sqlite3.Error:
        return {}
    return {r[0]: f"{r[1]}:{r[0]}" for r in rows if int(r[2] or 0) == 1}


def scan(con) -> dict:
    """Fold wide_score + attempt into one prior per unit.  Read-only."""
    priors: dict[str, dict] = {}
    alias = _aliases(con)
    wide_rows = 0
    for r in con.execute(
            "SELECT unit, module, compiler, flags, pct, rt_len, cand_len FROM wide_score "
            "WHERE COALESCE(compiler,'')<>'' AND cand_len>0 AND cand_len=rt_len"):
        unit = _norm(r["unit"], r["module"] or "", alias)
        if not unit:
            continue
        wide_rows += 1
        pct = float(r["pct"] or 0.0)
        slot = priors.setdefault(unit, {"unit": unit, "compiler": "", "flags": "",
                                        "pct": -1.0, "approach": "", "tool": "",
                                        "bytes_equal": 0, "tries": 0})
        slot["tries"] += 1
        if pct > slot["pct"]:
            slot.update({"compiler": r["compiler"] or "", "flags": r["flags"] or "",
                         "pct": pct})
    attempt_rows = 0
    for r in con.execute(
            "SELECT unit, approach, tool, match_pct, bytes_equal FROM attempt"):
        unit = _norm(r["unit"], "", alias)
        if not unit:
            continue
        attempt_rows += 1
        slot = priors.setdefault(unit, {"unit": unit, "compiler": "", "flags": "",
                                        "pct": -1.0, "approach": "", "tool": "",
                                        "bytes_equal": 0, "tries": 0})
        slot["tries"] += 1
        # bytes_equal outranks match_pct: an approach that once produced an exact body
        # for this unit is the strongest available evidence about the unit's shape.
        key = (int(r["bytes_equal"] or 0), float(r["match_pct"] or 0.0))
        old = (slot["bytes_equal"], float(slot.get("_apct", -1.0)))
        if key > old:
            slot["approach"] = r["approach"] or ""
            slot["tool"] = r["tool"] or ""
            slot["bytes_equal"] = int(r["bytes_equal"] or 0)
            slot["_apct"] = float(r["match_pct"] or 0.0)
    for slot in priors.values():
        slot.pop("_apct", None)
    return {"priors": priors, "wide_rows": wide_rows, "attempt_rows": attempt_rows}


def apply(con, agg: dict) -> dict:
    """Upsert the prior table.  Delete-then-insert keeps a vanished unit from lingering."""
    con.executescript(SCHEMA)
    con.execute("DELETE FROM unit_prior")
    now = time.time()
    rows = []
    for slot in agg["priors"].values():
        src = ("wide+attempt" if slot["compiler"] and slot["approach"] else
               "wide_score" if slot["compiler"] else "attempt" if slot["approach"] else "")
        if not src:
            continue
        rows.append((slot["unit"], slot["compiler"], slot["flags"],
                     round(max(0.0, slot["pct"]), 3), 1, slot["approach"], slot["tool"],
                     slot["bytes_equal"], src, slot["tries"], now))
    con.executemany(
        "INSERT OR REPLACE INTO unit_prior(unit, compiler, flags, pct, length_equal, "
        "approach, tool, bytes_equal, source, tries, ts) "
        "VALUES (?,?,?,?,?,?,?,?,?,?,?)", rows)
    try:
        con.execute(
            "INSERT INTO ledger_index(name, watermark, rows_seen, groups, built_ts, "
            "elapsed_s, detail) VALUES (?,?,?,?,?,?,?) "
            "ON CONFLICT(name) DO UPDATE SET watermark=excluded.watermark, "
            "rows_seen=rows_seen+excluded.rows_seen, groups=excluded.groups, "
            "built_ts=excluded.built_ts, elapsed_s=excluded.elapsed_s, "
            "detail=excluded.detail",
            ("recipe_prior", time.time(), len(rows), len(rows), time.time(), 0.0,
             "recipe_prior refresh"))
    except sqlite3.Error:
        pass
    con.commit()
    return {"unit_prior": len(rows),
            "with_recipe": sum(1 for r in rows if r[1]),
            "with_approach": sum(1 for r in rows if r[5])}


def prior_for(con, unit: str, min_pct: float = MIN_PCT) -> dict | None:
    """The unit's prior, or None when the measured recipe is not worth trying first.

    `flags` is returned as the raw string the ledger recorded; `cand_search` splits it,
    and a string that is one flag ("-O4,p,-Cpp_exceptions off") is a recorded fact even
    if the split is imperfect - the ladder re-measures every cell it tries.
    """
    try:
        r = con.execute("SELECT * FROM unit_prior WHERE unit=?", (unit,)).fetchone()
    except sqlite3.Error:
        return None
    if r is None:
        return None
    row = dict(r)
    if row.get("compiler") and float(row.get("pct") or 0.0) < min_pct:
        row["compiler"] = ""
        row["flags"] = ""
    if not row.get("compiler") and not row.get("approach"):
        return None
    return row


def stats(con) -> dict:
    try:
        r = con.execute(
            "SELECT COUNT(*) n, SUM(compiler<>'') recipes, SUM(approach<>'') approaches "
            "FROM unit_prior").fetchone()
    except sqlite3.Error as exc:
        return {"error": str(exc)}
    return dict(r)


def _self_test() -> dict:
    """Fixture-driven: the expectation is computed, not copied from a live run."""
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.executescript("""
    CREATE TABLE wide_score (unit text, module text, src text, sha text, compiler text,
      flags text, pct real, rt_len int, cand_len int, ts real,
      primary key (unit, sha, compiler, flags));
    CREATE TABLE attempt (ts real, unit text, approach text, tool text,
      match_pct real, bytes_equal int, notes text);
    CREATE TABLE unit (module text, name text, status text);
    INSERT INTO unit VALUES ('main','fn_A','asm'), ('main','fn_B','asm');
    """)
    con.executemany("INSERT INTO wide_score VALUES (?,?,?,?,?,?,?,?,?,?)", [
        ("fn_A", "main", "/gone/a.c", "s1", "GC/1.3", "-O4,p", 61.0, 100, 100, 1.0),
        ("fn_A", "main", "/gone/b.c", "s2", "GC/2.6", "-O4,s", 88.0, 100, 100, 1.0),
        # short candidate: must NOT win even at 99%
        ("fn_A", "main", "/gone/c.c", "s3", "GC/2.0", "-O2", 99.0, 100, 40, 1.0),
        # bare name, no module: still folded
        ("fn_B", "", "/gone/d.c", "s4", "GC/1.2.5n", "-O4,p", 70.0, 50, 50, 1.0),
    ])
    con.executemany("INSERT INTO attempt VALUES (?,?,?,?,?,?,?)", [
        (1.0, "fn_A", "m2c", "lift", 40.0, 0, ""),
        (2.0, "fn_A", "hand", "lane", 55.0, 1, ""),
        (3.0, "fn_B", "m2c", "lift", 30.0, 0, ""),
    ])
    agg = scan(con)
    out = apply(con, agg)
    failures = []
    a = prior_for(con, "main:fn_A")
    if not a or a["compiler"] != "GC/2.6":
        failures.append(f"main:fn_A recipe: {a and a['compiler']}")
    if not a or a["approach"] != "hand":
        failures.append(f"main:fn_A approach: {a and a['approach']}")
    if not a or a["pct"] != 88.0:
        failures.append(f"main:fn_A pct: {a and a['pct']}")
    # A bare name is folded onto the one module that owns it.
    b = prior_for(con, "main:fn_B")
    if not b or b["compiler"] != "GC/1.2.5n":
        failures.append(f"main:fn_B recipe: {b and b['compiler']}")
    if not b or b["approach"] != "m2c":
        failures.append(f"main:fn_B approach: {b and b['approach']}")
    # A low-scoring recipe must not be handed to the ladder as a first try.
    con.execute("UPDATE unit_prior SET pct=10 WHERE unit='main:fn_A'")
    if prior_for(con, "main:fn_A")["compiler"]:
        failures.append("low-pct recipe was returned")
    con.close()
    return {"self_test": "ok" if not failures else "fail", "failures": failures,
            "rows": out["unit_prior"]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--apply", action="store_true", help="rebuild unit_prior")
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
            out = {"wide_rows": agg["wide_rows"], "attempt_rows": agg["attempt_rows"],
                   "scan_s": round(time.time() - t0, 2)}
            out.update(apply(con, agg))
            print(json.dumps(out))
        if a.stats or not a.apply:
            print(json.dumps(stats(con)))
    finally:
        con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))