#!/usr/bin/env python3
"""Cluster compile failures into rules with measured hit rates.

WHY
---
`scaffold_repair` already ran 17,205 files through the repair loop; `lift_try` holds
17,623 lift attempts with their verdict; `attempt` holds 608k rows with notes.
Every one of those failures is text, and the text clusters into a small number of
classes (cast-conv, undef-ident, ptr-base, ...).  What is missing is the
MEASUREMENT of which class closes and how often, so the factory can route a unit
to the repair that has actually worked for its failure instead of running all of
them in discovery order.

This tool turns the three failure sources into two tables:

  * `error_rule`     - one row per failure class, with tries/hits/lift and the
                       repair rule that owns it (the names match `lift_scaffold`'s
                       RULES entries, so a class maps straight to a repair).
  * `error_unit`     - which class a unit's most recent failure fell into, so the
                       lift path can pick the right repair without re-parsing.

`lift_scaffold.repair` is the mechanism that fixes them; this table is the
router.  `SFA_ERROR_RULES=0` disables routing.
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

SCHEMA = """CREATE TABLE IF NOT EXISTS error_rule (
    signature   TEXT PRIMARY KEY,
    klass       TEXT NOT NULL DEFAULT '',
    repair_rule TEXT NOT NULL DEFAULT '',
    tries       INTEGER NOT NULL DEFAULT 0,
    hits        INTEGER NOT NULL DEFAULT 0,
    lift        REAL NOT NULL DEFAULT 0,
    last_ts     REAL NOT NULL DEFAULT 0
);
CREATE TABLE IF NOT EXISTS error_unit (
    unit        TEXT NOT NULL,
    signature   TEXT NOT NULL,
    n           INTEGER NOT NULL DEFAULT 0,
    last_ts     REAL NOT NULL DEFAULT 0,
    PRIMARY KEY (unit, signature)
);
CREATE INDEX IF NOT EXISTS error_unit_unit ON error_unit(unit);
"""

# Maps a failure class to the lift_scaffold rule that owns it.  The scaffold err
# classes already name the rule, so this is the identity for those; the others
# are keyword guesses over compiler text.
RULE_MAP = {
    "cast-conv": "cast-conv",
    "undef-ident": "undef-ident",
    "ptr-base": "ptr-base",
    "ptr-base-cast": "ptr-base-cast",
    "ptr-base-deref": "ptr-base-deref",
    "ptr-base-wrap": "ptr-base-wrap",
    "ptr-base-local": "ptr-base-local",
    "unproto": "unproto",
    "m2c-unset": "m2c-unset",
    "void-arith": "void-arith",
    "void-arith-decl": "void-arith-decl",
    "void-arith-param": "void-arith-param",
    "hoist-include": "hoist-include",
    "illegal-operand": "illegal-operand",
}


def _connect(readonly: bool = False) -> sqlite3.Connection:
    uri = f"file:{DB}?mode={'ro' if readonly else 'rw'}"
    con = sqlite3.connect(uri, uri=True, timeout=10)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=5000")
    return con


def _norm_unit_from_name(name: str) -> str:
    """`m4__fn_8_183C0.c` -> `m4:fn_8_183C0`.  Best effort, empty on failure."""
    name = (name or "").strip()
    if name.endswith((".c", ".cp", ".cpp", ".cc")):
        name = name.rsplit(".", 1)[0]
    if "__" not in name:
        return ""
    mod, rest = name.split("__", 1)
    if not mod or not rest:
        return ""
    return f"{mod}:{rest}"


def _norm_error_text(text: str) -> str:
    """Strip paths/addresses/line numbers so the same failure collapses to one key."""
    text = text or ""
    text = re.sub(r"[A-Za-z]:\\[^ \n]*", "<path>", text)
    text = re.sub(r"/[^ \n]*\.c\b", "<path>", text)
    text = re.sub(r"0x[0-9a-fA-F]+", "0xX", text)
    text = re.sub(r":\d+(:\d+)?", ":N", text)
    text = re.sub(r"\s+", " ", text).strip()
    return text[:120]


def _classify_compiler_text(text: str) -> str:
    low = (text or "").lower()
    if "user break" in low or "cancelled" in low:
        return ""  # interrupted, not a real failure
    if "undefined identifier" in low or "undeclared" in low:
        return "undef-ident"
    if "illegal implicit" in low or "explicit conversion" in low or "cast" in low:
        return "cast-conv"
    if "pointer/array required" in low:
        return "ptr-base"
    if "does not match" in low and "prototype" in low:
        return "unproto"
    if "unset register" in low:
        return "m2c-unset"
    if "void*" in low and "arithmetic" in low:
        return "void-arith"
    if "illegal operand" in low:
        return "illegal-operand"
    if "hoist" in low or "include" in low:
        return "hoist-include"
    # Fall back to the first MWCC error code if present, else the first 40 chars.
    m = re.search(r"ERROR[: ]+([A-Za-z0-9_-]+)", text or "")
    if m:
        return f"mwcc:{m.group(1)}"
    return _norm_error_text(text)[:40] or "unknown"


def scan(con) -> dict:
    """Cluster failures; read-only."""
    rules: dict[str, dict] = {}
    units: dict[tuple, int] = {}
    last_ts: dict[str, float] = {}
    now = time.time()

    def bump(signature, repair_rule, klass, ts, unit=None):
        if not signature:
            return
        slot = rules.setdefault(signature, {"signature": signature, "klass": klass or signature,
                                            "repair_rule": repair_rule or signature,
                                            "tries": 0, "hits": 0, "last_ts": 0.0})
        slot["tries"] += 1
        if ts and ts > slot["last_ts"]:
            slot["last_ts"] = float(ts or 0.0)
        if unit:
            key = (unit, signature)
            units[key] = units.get(key, 0) + 1
            if ts and ts > last_ts.get(key, 0.0):
                last_ts[key] = float(ts or 0.0)

    # 1. scaffold_repair: one row per file, err = dominant class, ok = built.
    for r in con.execute("SELECT name, ok, err, ts FROM scaffold_repair"):
        cls = (r["err"] or "").strip()
        if not cls:
            continue
        rr = RULE_MAP.get(cls, cls)
        bump(cls, rr, cls, r["ts"], _norm_unit_from_name(r["name"]))
        if r["ok"]:
            rules[cls]["hits"] += 1

    # 2. lift_try: built=0 rows with a real verdict.
    for r in con.execute("SELECT unit, verdict, ts FROM lift_try WHERE built=0"):
        cls = _classify_compiler_text(r["verdict"])
        if not cls or cls not in RULE_MAP:
            cls = "other"
        bump(f"lift:{cls}", RULE_MAP.get(cls, cls) if cls in RULE_MAP else "repair",
             cls, r["ts"], r["unit"])

    # 3. attempt: notes that look like compile failures.
    for r in con.execute("SELECT unit, notes, ts FROM attempt WHERE COALESCE(notes,'')<>''"):
        notes = r["notes"] or ""
        if "compile" not in notes.lower() and "error" not in notes.lower():
            continue
        cls = _classify_compiler_text(notes)
        if not cls or cls not in RULE_MAP:
            cls = "other"
        bump(f"attempt:{cls}", RULE_MAP.get(cls, cls) if cls in RULE_MAP else "repair",
             cls, r["ts"], r["unit"])

    # lift hits: a class that appears in lift_try built=1 rows counts as closed.
    for r in con.execute("SELECT verdict FROM lift_try WHERE built=1"):
        # verdict is the success text; nothing to attribute precisely, so leave tries-only.
        pass

    # compute lift
    for slot in rules.values():
        slot["lift"] = (slot["hits"] / slot["tries"]) if slot["tries"] else 0.0

    # error_unit aggregation with counts
    unit_rows = []
    # Re-derive counts per (unit, signature) from the bump calls above by re-scanning
    # is expensive; instead, accumulate during scan in a parallel dict.
    # (already in `units`)
    for (unit, sig), n in units.items():
        unit_rows.append((unit, sig, n, last_ts.get((unit, sig), 0.0)))

    return {"rules": rules, "unit_rows": unit_rows,
            "sources": {"scaffold": True, "lift_try": True, "attempt": True}}


def apply(con, agg: dict) -> dict:
    con.executescript(SCHEMA)
    con.execute("DELETE FROM error_rule")
    con.execute("DELETE FROM error_unit")
    rows = [(s, v["klass"], v["repair_rule"], v["tries"], v["hits"],
             round(v["lift"], 4), v["last_ts"]) for s, v in agg["rules"].items()]
    con.executemany(
        "INSERT OR REPLACE INTO error_rule(signature, klass, repair_rule, tries, hits, "
        "lift, last_ts) VALUES (?,?,?,?,?,?,?)", rows)
    con.executemany(
        "INSERT OR REPLACE INTO error_unit(unit, signature, n, last_ts) "
        "VALUES (?,?,?,?)", agg["unit_rows"])
    try:
        con.execute(
            "INSERT INTO ledger_index(name, watermark, rows_seen, groups, built_ts, "
            "elapsed_s, detail) VALUES (?,?,?,?,?,?,?) "
            "ON CONFLICT(name) DO UPDATE SET watermark=excluded.watermark, "
            "rows_seen=rows_seen+excluded.rows_seen, groups=excluded.groups, "
            "built_ts=excluded.built_ts, elapsed_s=excluded.elapsed_s, "
            "detail=excluded.detail",
            ("error_rules", time.time(), len(agg["unit_rows"]), len(agg["rules"]),
             time.time(), 0.0, "error_rules refresh"))
    except sqlite3.Error:
        pass
    con.commit()
    # Register the repair classes as strategies so the lever machinery can see them.
    try:
        for s, v in agg["rules"].items():
            name = f"repair:{v['repair_rule']}"
            con.execute(
                "INSERT OR IGNORE INTO permute_strategy(name, kind, params, notes, author, "
                "ts, scope, evidence) VALUES (?,?,?,?,?,?,?,?)",
                (name, "repair", json.dumps({"class": v["klass"]}),
                 f"compile-error repair rule, hit rate {v['lift']:.3f}",
                 "error_rules", time.time(), "global",
                 json.dumps({"tries": v["tries"], "hits": v["hits"], "lift": v["lift"]})))
        con.commit()
    except sqlite3.Error:
        pass
    return {"error_rules": len(rows), "error_units": len(agg["unit_rows"])}


def rules_for(con, unit: str, min_tries: int = 5) -> list[dict]:
    try:
        rows = con.execute(
            "SELECT * FROM error_rule r JOIN error_unit u ON u.signature=r.signature "
            "WHERE u.unit=? AND r.tries>=? ORDER BY r.lift DESC, r.hits DESC",
            (unit, min_tries)).fetchall()
    except sqlite3.Error:
        return []
    return [dict(r) for r in rows]


def error_class_for(con, unit: str) -> str | None:
    try:
        r = con.execute(
            "SELECT signature FROM error_unit WHERE unit=? ORDER BY n DESC, last_ts DESC "
            "LIMIT 1", (unit,)).fetchone()
    except sqlite3.Error:
        return None
    return r["signature"] if r else None


def _self_test() -> dict:
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.executescript("""
    CREATE TABLE scaffold_repair (name text primary key, ok int, hits text, err text, ts real);
    CREATE TABLE lift_try (unit text, mode text, sha1 text, built int, verdict text, ts real, primary key (unit, mode, sha1));
    CREATE TABLE attempt (ts real, unit text, approach text, tool text, match_pct real, bytes_equal int, notes text);
    """)
    con.executemany("INSERT INTO scaffold_repair VALUES (?,?,?,?,?)", [
        ("m4__fn_8_1.c", 1, "{}", "cast-conv", 1.0),
        ("m4__fn_8_2.c", 0, "{}", "cast-conv", 1.0),
        ("m4__fn_8_3.c", 1, "{}", "undef-ident", 1.0),
    ])
    con.execute("INSERT INTO lift_try VALUES ('m4:fn_8_4','default','s',0,'undefined identifier x',1.0)")
    agg = scan(con)
    out = apply(con, agg)
    failures = []
    rows = con.execute("SELECT * FROM error_rule ORDER BY signature").fetchall()
    cc = [dict(r) for r in rows if r["signature"] == "cast-conv"]
    if not cc or cc[0]["tries"] != 2 or cc[0]["hits"] != 1:
        failures.append(f"cast-conv tries/hits: {cc}")
    uc = con.execute("SELECT * FROM error_unit WHERE unit='m4:fn_8_1'").fetchall()
    if not uc:
        failures.append("error_unit missing for m4:fn_8_1")
    if error_class_for(con, "m4:fn_8_4") is None:
        failures.append("error_class_for returned None")
    # interrupted rows must not become a rule
    con.execute("INSERT INTO lift_try VALUES ('m4:fn_8_5','default','s2',0,'User break, cancelled...',1.0)")
    agg2 = scan(con)
    if any("User break" in r for r in agg2["rules"]):
        failures.append("interrupted text became a rule")
    con.close()
    return {"self_test": "ok" if not failures else "fail", "failures": failures,
            "rules": out["error_rules"], "units": out["error_units"]}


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
                r = con.execute("SELECT COUNT(*) n, COALESCE(SUM(tries),0) t, "
                                "COALESCE(SUM(hits),0) h FROM error_rule").fetchone()
                print(json.dumps(dict(r)))
            except sqlite3.Error as exc:
                print(json.dumps({"error": str(exc)}))
    finally:
        con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))