#!/usr/bin/env python3
"""Recover original symbol and class names and store them in the project database.

WHY THIS EXISTS
---------------
The factory generates C++ bodies, but a `class CUnit { v0..v7 }` is a typing device, not
a reconstruction.  The real names exist in the retail artifacts in three usable forms,
and this tool is the single place that turns them into rows other tools can join:

  map       the imported CodeWarrior map (`map_symbol`).  Only UNIQUE names are
            evidence: a name repeated at many addresses is the map's fill for
            unnamed neighbours, and the retail bytes at those addresses differ
            (91 entries named `cPlayer::PostPhysicsUpdate` hold 90 distinct bodies),
            so a duplicate is not a name for that address.
  reloc     a unit's own relocations.  A unit that calls `cPlayer::PostPhysicsUpdate`
            has cPlayer context even when its own address is not in the map; a data
            unit whose table points at named methods IS a dispatch table for that
            class.  This is how class identity reaches units the map does not cover.
  strings   class names embedded in the binaries and assets (`swg::CCallback`,
            `std::bad_cast`, ...).  These name middleware and runtime classes.

Everything is written to `symbol_name` (address-level evidence) and `class_evidence`
(per-unit class context).  `cpp_gen.class_hint` and `apply_map_names` read them, so a
recovery is done once, stored, and reused instead of re-derived per call.

USAGE
    python3 tools/recover_names.py --populate
    python3 tools/recover_names.py --report
    python3 tools/recover_names.py --unit main:auto_fn_8002731C_text
"""
from __future__ import annotations

import argparse
import bisect
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"
RELOC_SYM = re.compile(r"R_PPC_\w+\s+(\S+?)\+")
CPP_NAME = re.compile(r"^([A-Za-z_]\w*(?:::[A-Za-z_]\w*)+)\s*\((.*)\)\s*$")

SCHEMA = """
CREATE TABLE IF NOT EXISTS symbol_name (
    unit       TEXT NOT NULL DEFAULT '',
    address    INTEGER NOT NULL,
    name       TEXT NOT NULL,
    kind       TEXT NOT NULL DEFAULT 'function',   -- function | method | class
    source     TEXT NOT NULL DEFAULT 'map',        -- map | reloc | strings
    confidence TEXT NOT NULL DEFAULT 'high',       -- high | medium
    evidence   TEXT NOT NULL DEFAULT '',
    ts         REAL NOT NULL,
    PRIMARY KEY (address, name)
);
CREATE INDEX IF NOT EXISTS symbol_name_unit ON symbol_name(unit, kind);
CREATE TABLE IF NOT EXISTS class_evidence (
    unit     TEXT NOT NULL,
    class    TEXT NOT NULL,
    methods  TEXT NOT NULL DEFAULT '[]',
    n_refs   INTEGER NOT NULL DEFAULT 0,
    source   TEXT NOT NULL DEFAULT 'reloc',
    ts       REAL NOT NULL,
    PRIMARY KEY (unit, class)
);
CREATE INDEX IF NOT EXISTS class_evidence_class ON class_evidence(class);
-- The full C++ lexicon the map carries, including names the map repeats.  A repeated
-- name is the map's fill for unnamed neighbours (the bytes at those addresses differ),
-- so it is stored as a lexicon entry with confidence low and NEVER used to attribute a
-- unit; it is still useful for a human or a class-name suggestion.
CREATE TABLE IF NOT EXISTS name_pool (
    name        TEXT PRIMARY KEY,
    class       TEXT NOT NULL DEFAULT '',
    kind        TEXT NOT NULL DEFAULT 'function',
    occurrences INTEGER NOT NULL DEFAULT 1,
    size        INTEGER,
    confidence  TEXT NOT NULL DEFAULT 'high',
    source      TEXT NOT NULL DEFAULT 'map',
    ts          REAL NOT NULL
);
"""


def connect():
    import db  # noqa: PLC0415
    con = db.connect()
    con.executescript(SCHEMA)
    con.commit()
    return con


def unit_ranges() -> list[tuple[int, int, str]]:
    """(start, end, unit name) for every `.text` unit in the split config."""
    cur, out = None, []
    for line in SPLITS.read_text(errors="replace").splitlines():
        m = re.match(r"^(\S+):\s*$", line)
        if m:
            cur = m.group(1)
            continue
        m = re.search(r"\.text\s+start:(0x[0-9A-Fa-f]+)\s+end:(0x[0-9A-Fa-f]+)", line)
        if m and cur:
            out.append((int(m.group(1), 16), int(m.group(2), 16), cur))
    out.sort()
    return out


class Units:
    """Address -> unit, and unit -> module:unit (the split name is module-local)."""

    def __init__(self, con):
        self.ranges = unit_ranges()
        self.starts = [r[0] for r in self.ranges]
        self.rows = [dict(r) for r in con.execute(
            "SELECT module, name, status, text_size FROM unit")]

    def at(self, address: int):
        i = bisect.bisect_right(self.starts, address) - 1
        if i >= 0:
            s, e, name = self.ranges[i]
            if s <= address < e:
                return (s, e, name)
        return None

    def full(self, split_name: str) -> str | None:
        hits = [r for r in self.rows if r["name"] == split_name]
        if not hits:
            return None
        return f"{hits[0]['module']}:{hits[0]['name']}"


def populate_map(con, units: Units) -> dict:
    """Unique map names at real unit addresses.  Duplicates are fill, so they are skipped."""
    rows = [dict(r) for r in con.execute(
        "SELECT address, name, size, is_dup FROM map_symbol WHERE name <> ''")]
    dup = {r["name"] for r in con.execute(
        "SELECT name FROM map_symbol WHERE is_dup=1")}
    now = time.time()
    added = duplicate = outside = 0
    for row in rows:
        confidence = "low" if row["name"] in dup else "high"
        hit = units.at(row["address"])
        if not hit:
            outside += 1
            continue
        start, _end, split = hit
        full = units.full(split) or split
        kind = "method" if "::" in row["name"] else "function"
        con.execute(
            "INSERT OR REPLACE INTO symbol_name(unit, address, name, kind, source, "
            "confidence, evidence, ts) VALUES (?,?,?,?,?,?,?,?)",
            (full, row["address"], row["name"], kind, "map", confidence,
             (f"unique map symbol at {row['address']:#x}" if confidence == "high"
              else f"map repeats this name ({row['name']!r} occurs more than once); "
                   f"treated as fill, not attribution")
             + (" (unit start)" if row["address"] == start else ""), now))
        if confidence == "high":
            added += 1
        else:
            duplicate += 1
    # The lexicon: every distinct map name with its occurrence count and size.
    for name, n, size in con.execute(
            "SELECT name, COUNT(*), MAX(size) FROM map_symbol WHERE name <> '' "
            "GROUP BY name"):
        con.execute(
            "INSERT OR REPLACE INTO name_pool(name, class, kind, occurrences, size, "
            "confidence, source, ts) VALUES (?,?,?,?,?,?,?,?)",
            (name, name.split("::", 1)[0] if "::" in name else "", 
             "method" if "::" in name else "function", n, size,
             "high" if n == 1 else "low", "map", now))
    con.commit()
    return {"source": "map", "stored_high": added, "stored_low": duplicate,
            "outside_any_unit": outside, "distinct_duplicate_names": len(dup),
            "pool": con.execute("SELECT COUNT(*) FROM name_pool").fetchone()[0]}


def populate_refs(con, units: Units) -> dict:
    """Class context from each open unit's own relocations against named addresses."""
    import match as M  # noqa: PLC0415
    # HIGH confidence only: a repeated map name is fill, and using it here is what
    # produced the false cPlayer hints the first loose scan reported.
    named = {r[0]: r[1] for r in con.execute(
        "SELECT address, name FROM symbol_name WHERE kind='method' AND confidence='high'")}
    if not named:
        return {"source": "reloc", "stored": 0, "note": "no method names stored yet"}
    sym2cls = {}
    for addr, name in named.items():
        sym2cls["fn_%08X" % addr] = name.split("::", 1)[0]
    now = time.time()
    stored = units_scanned = 0
    for row in units.rows:
        if row["status"] not in ("asm", "needs-tu"):
            continue
        full = f"{row['module']}:{row['name']}"
        try:
            retail = M.unit_paths(row["module"], row["name"])["retail"]
        except Exception:  # noqa: BLE001
            continue
        units_scanned += 1
        methods: dict[str, set[str]] = {}
        try:
            rel = M.relocations(retail) or {}
        except Exception:  # noqa: BLE001
            continue
        for _site, targets in rel.items():
            for target in targets or []:
                m = RELOC_SYM.search(str(target))
                if not m:
                    continue
                cls = sym2cls.get(m.group(1))
                if cls:
                    methods.setdefault(cls, set()).add(m.group(1))
        for cls, syms in methods.items():
            names = [named[int(s[3:], 16)] for s in syms]
            con.execute(
                "INSERT OR REPLACE INTO class_evidence(unit, class, methods, n_refs, "
                "source, ts) VALUES (?,?,?,?,?,?)",
                (full, cls, json.dumps(sorted(names)), len(names), "reloc", now))
            stored += 1
    con.commit()
    return {"source": "reloc", "units_scanned": units_scanned, "class_rows": stored}


def populate_strings(con, units: Units) -> dict:
    """Class names embedded in the binaries (RTTI / assert text)."""
    # The retail images are already split into objects; scanning them is the same data
    # the DOL/RELs hold, so scan the split objects once and store the names.
    found: dict[str, str] = {}
    pat = re.compile(rb"[A-Za-z_][A-Za-z0-9_]{2,}(?:::[A-Za-z_~][A-Za-z0-9_]*)+")
    for obj in sorted((ROOT / "build" / "GF7E01" / "obj").glob("*.o")):
        try:
            data = obj.read_bytes()
        except OSError:
            continue
        for m in pat.finditer(data):
            name = m.group(0).decode("latin1")
            found.setdefault(name, obj.stem)
    now = time.time()
    stored = 0
    for name, obj in found.items():
        cls = name.split("::", 1)[0]
        con.execute(
            "INSERT OR REPLACE INTO class_evidence(unit, class, methods, n_refs, "
            "source, ts) VALUES (?,?,?,?,?,?)",
            (obj, cls, json.dumps([name]), 1, "strings", now))
        stored += 1
    con.commit()
    return {"source": "strings", "names": len(found), "rows": stored,
            "sample": list(found)[:10]}


def populate_all() -> dict:
    """Run every channel and return what was stored.  Library entry point."""
    con = connect()
    try:
        units = Units(con)
        out = {"map": populate_map(con, units)}
        out["reloc"] = populate_refs(con, units)
        out["strings"] = populate_strings(con, units)
    finally:
        con.close()
    out["report"] = report()
    return out


def report(limit: int = 15) -> dict:
    con = connect()
    try:
        by_kind = [dict(r) for r in con.execute(
            "SELECT source, kind, COUNT(*) n FROM symbol_name GROUP BY source, kind")]
        classes = [dict(r) for r in con.execute(
            "SELECT class, COUNT(DISTINCT unit) units, SUM(n_refs) refs "
            "FROM class_evidence GROUP BY class ORDER BY units DESC, refs DESC LIMIT ?",
            (limit,))]
        pool = [dict(r) for r in con.execute(
            "SELECT confidence, kind, COUNT(*) n FROM name_pool GROUP BY 1,2 "
            "ORDER BY 3 DESC")]
        named_units = con.execute(
            "SELECT COUNT(DISTINCT unit) FROM symbol_name WHERE confidence='high'"
        ).fetchone()[0]
        cpp_units = con.execute(
            "SELECT COUNT(DISTINCT unit) FROM symbol_name WHERE kind='method' "
            "AND confidence='high'").fetchone()[0]
        low_units = con.execute(
            "SELECT COUNT(DISTINCT unit) FROM symbol_name WHERE confidence='low'"
        ).fetchone()[0]
    finally:
        con.close()
    return {"by_source_and_kind": by_kind,
            "units_with_a_high_confidence_name": named_units,
            "units_with_a_low_confidence_name_only": low_units,
            "units_with_a_method_name": cpp_units, "name_pool": pool,
            "top_classes": classes}


def unit_evidence(unit: str) -> dict:
    con = connect()
    try:
        names = [dict(r) for r in con.execute(
            "SELECT address, name, kind, source, confidence, evidence FROM symbol_name "
            "WHERE unit=? ORDER BY address", (unit,))]
        classes = [dict(r) for r in con.execute(
            "SELECT class, methods, n_refs, source FROM class_evidence WHERE unit=? "
            "ORDER BY n_refs DESC", (unit,))]
    finally:
        con.close()
    for c in classes:
        try:
            c["methods"] = json.loads(c["methods"])
        except ValueError:
            pass
    return {"unit": unit, "names": names, "classes": classes}


def self_test() -> int:
    failures = []
    con = connect()
    try:
        cols = {r[1] for r in con.execute("PRAGMA table_info(symbol_name)")}
        if not {"unit", "address", "name", "kind", "confidence"} <= cols:
            failures.append(f"symbol_name missing columns: {sorted(cols)}")
        # A duplicate map name is fill, not evidence: the same address must never carry
        # two different names from the same source.
        dup = con.execute(
            "SELECT address FROM symbol_name GROUP BY address HAVING COUNT(DISTINCT name)>1"
        ).fetchone()
        if dup:
            failures.append(f"address {dup[0]:#x} has more than one name")
        # Every stored unit name must be a real unit row.
        bad = con.execute(
            "SELECT unit FROM symbol_name s WHERE NOT EXISTS ("
            "  SELECT 1 FROM unit u WHERE u.module||':'||u.name = s.unit) LIMIT 1").fetchone()
        if bad:
            failures.append(f"symbol_name names a unit that does not exist: {bad[0]}")
    finally:
        con.close()
    print(json.dumps({"self_test": "fail" if failures else "ok", "failures": failures},
                     indent=1))
    return 1 if failures else 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--populate", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--unit")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        return self_test()
    if a.unit:
        print(json.dumps(unit_evidence(a.unit), indent=1, default=str))
        return 0
    if a.report:
        print(json.dumps(report(), indent=1, default=str))
        return 0
    if not a.populate:
        ap.error("choose --populate, --report, --unit or --self-test")
    print(json.dumps(populate_all(), indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
