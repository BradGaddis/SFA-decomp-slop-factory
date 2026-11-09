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
  typeinfo  DOL `.data` typeinfo/dtable records: `{base_RTTI,0,0,class_RTTI,0,slot0,
            slot1,...}`.  The name fields are `.sdata` slots pointing at ASCII class
            names and the slots are `.text` pointers IN DECLARATION ORDER, so this is
            the channel that gives both the class identity and the virtual slot order
            (the effect hierarchy CEffectObj -> CPtclManager/CRain/CLightning/...).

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
-- A vtable recovered from a DOL typeinfo/dtable record: class -> slot -> function.
-- This is stronger than a name string because it also gives the DECLARATION ORDER.
CREATE TABLE IF NOT EXISTS class_vtable (
    class      TEXT NOT NULL,
    base       TEXT NOT NULL DEFAULT '',
    slot       INTEGER NOT NULL,
    address    INTEGER NOT NULL,
    unit       TEXT NOT NULL DEFAULT '',
    record     INTEGER NOT NULL,
    source     TEXT NOT NULL DEFAULT 'dol-typeinfo',
    confidence TEXT NOT NULL DEFAULT 'high',
    ts         REAL NOT NULL,
    PRIMARY KEY (class, slot, address)
);
-- The game's own string tables: pilot/stage/mission/vehicle names.  These are not C++
-- symbols, but they are the names the data uses (SELECT_FOX, PILOT(CRYSTAL),
-- STAGE : GREAT FOX, Mission 1, LASER_ARWING) and a data unit that holds several of
-- one family is that table.
CREATE TABLE IF NOT EXISTS string_literal (
    address  INTEGER PRIMARY KEY,
    module   TEXT NOT NULL DEFAULT 'main',
    section  TEXT NOT NULL DEFAULT '',
    text     TEXT NOT NULL,
    family   TEXT NOT NULL DEFAULT 'other',
    ts       REAL NOT NULL
);
CREATE INDEX IF NOT EXISTS string_literal_family ON string_literal(family);
CREATE TABLE IF NOT EXISTS unit_string (
    unit     TEXT NOT NULL,
    address  INTEGER NOT NULL,
    text     TEXT NOT NULL,
    family   TEXT NOT NULL DEFAULT 'other',
    ts       REAL NOT NULL,
    PRIMARY KEY (unit, address, text)
);
-- The complete name store: every name this project can locate, from the split symbol
-- files (canonical fn_/lbl_ plus the real SDK names), the CodeWarrior map (symbols and
-- the human annotations in its module column), and the DOL typeinfo/vtable records.
-- One table so a later pass can ask by name, by address, or by unit.
CREATE TABLE IF NOT EXISTS symbol (
    name       TEXT NOT NULL,
    address    INTEGER,
    size       INTEGER,
    section    TEXT NOT NULL DEFAULT '',
    module     TEXT NOT NULL DEFAULT '',
    unit       TEXT NOT NULL DEFAULT '',
    kind       TEXT NOT NULL DEFAULT 'function',
    source     TEXT NOT NULL DEFAULT '',
    confidence TEXT NOT NULL DEFAULT 'high',
    evidence   TEXT NOT NULL DEFAULT '',
    ts         REAL NOT NULL,
    PRIMARY KEY (name, address, source)
);
CREATE INDEX IF NOT EXISTS symbol_name_idx ON symbol(name);
CREATE INDEX IF NOT EXISTS symbol_addr_idx ON symbol(address);
CREATE INDEX IF NOT EXISTS symbol_unit_idx ON symbol(unit);

-- A data unit that holds several strings of one family IS that table, e.g. the unit
-- whose entries are PILOT(FOX)..PILOT(CRYSTAL) is the pilot-name table.
CREATE TABLE IF NOT EXISTS unit_label (
    unit   TEXT NOT NULL,
    family TEXT NOT NULL,
    label  TEXT NOT NULL,
    n      INTEGER NOT NULL,
    ts     REAL NOT NULL,
    PRIMARY KEY (unit, family)
);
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
        self.by_name: dict[str, str] = {}
        for row in self.rows:
            self.by_name.setdefault(row["name"], f"{row['module']}:{row['name']}")

    def at(self, address: int):
        i = bisect.bisect_right(self.starts, address) - 1
        if i >= 0:
            s, e, name = self.ranges[i]
            if s <= address < e:
                return (s, e, name)
        return None

    def full(self, split_name: str) -> str | None:
        return self.by_name.get(split_name)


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


DOL = ROOT / "orig" / "GF7E01" / "sys" / "main.dol"
# File-offset table from `dtk dol info`.  Kept here so the scan never depends on a
# previous session's notes or on a disassembler for the sections it does not need.
DOL_SECTIONS = (
    (".init", 0x80003100, 0x24E8, 0x100),
    (".text", 0x8000DDA0, 0x1F2D28, 0x2600),
    (".rodata", 0x80200B40, 0x1C3A8, 0x1FDB40),
    (".data", 0x8021CF00, 0x7C018, 0x219F00),
    (".sdata", 0x80385120, 0x9B9, 0x295F20),
    (".sdata2", 0x80386C20, 0x4A60, 0x2968E0),
)
TEXT_LO, TEXT_HI = 0x8000DDA0, 0x8000DDA0 + 0x1F2D28
IDENT_NAME = re.compile(r"[A-Za-z_][A-Za-z0-9_]*(?:::[A-Za-z_][A-Za-z0-9_]*)*"
                        r"(?:<[^>]{1,60}>)?")


class _Dol:
    def __init__(self, path: Path = DOL):
        self.data = path.read_bytes()

    def section(self, address: int):
        for name, base, size, off in DOL_SECTIONS:
            if base <= address < base + size:
                return name, off + (address - base)
        return None, None

    def word(self, address: int):
        _name, off = self.section(address)
        if off is None or off + 4 > len(self.data):
            return None
        return int.from_bytes(self.data[off:off + 4], "big")

    def string(self, address: int, limit: int = 96):
        _name, off = self.section(address)
        if off is None:
            return None
        end = self.data.find(b"\0", off, off + limit)
        if end < 0:
            return None
        try:
            return self.data[off:end].decode("ascii") or None
        except UnicodeDecodeError:
            return None


def _name_of_ptr(dol: _Dol, value: int) -> str | None:
    """A class name from a word: direct string, or one indirection through a slot."""
    if not value:
        return None
    for candidate in (value, dol.word(value) if dol.section(value)[0] else None):
        if not candidate:
            continue
        text = dol.string(candidate)
        if text and IDENT_NAME.fullmatch(text) and len(text) >= 3:
            return text
    return None


def _unit_by_address(con) -> dict[int, str]:
    """retail address -> module:unit, from the unit names that carry their address."""
    pattern = re.compile(r"^(?:auto_fn_|auto_03_|auto_06_|auto_07_|gap_|fn_)"
                         r"([0-9A-Fa-f]{8})(?:_text|_rodata|_data)?$")
    out = {}
    for row in con.execute("SELECT module, name FROM unit WHERE text_size>0"):
        m = pattern.match(row[1])
        if m:
            out.setdefault(int(m.group(1), 16), f"{row[0]}:{row[1]}")
    return out


PILOT_RE = re.compile(r"^(?:SELECT|CANCEL)_(?:FOX|FAL|KRY|SLP|PEP|WLF)$|^PILOT\("
                      r"|^(?:FALCO|SLIPPY|PEPPY|CRYSTAL|WOLF|FOX)$")
STAGE_RE = re.compile(r"^STAGE\s*:")
MISSION_RE = re.compile(r"^Mission\s+\d+:")
VEHICLE_RE = re.compile(r"ARWING|LandMaster|WOLFEN|Wolfen|LANDMASTER")
TEXT_SECTIONS = (".rodata", ".data", ".sdata", ".sdata2")


def _string_family(text: str) -> str:
    if PILOT_RE.search(text):
        return "pilot"
    if MISSION_RE.search(text):
        return "mission"
    if STAGE_RE.search(text):
        return "stage"
    if VEHICLE_RE.search(text):
        return "vehicle"
    return "other"


SYM_LINE = re.compile(r"^([^\s=]+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);\s*//\s*"
                      r"type:(\w+)(?:\s+size:0x([0-9A-Fa-f]+))?")


HEX_UNIT = re.compile(r"^(?:auto_fn_|auto_03_|auto_06_|auto_07_|gap_|fn_)"
                      r"([0-9A-Fa-f]{8})(?:_text|_rodata|_data)?$")


def populate_unit_addresses(con, units: Units) -> dict:
    """Give every unit its retail address, so a name can be matched by address.

    The unit table is keyed by module:name; the address can come from the name itself
    (fn_/auto_/gap_ units), from the split symbol file (a named unit whose symbol is in
    `.text`), or from the split ranges.  Storing it once turns every later join into an
    integer range check instead of a name guess.
    """
    have = {r[1] for r in con.execute("PRAGMA table_info(unit)")}
    if "text_addr" not in have:
        con.execute("ALTER TABLE unit ADD COLUMN text_addr INTEGER")
    by_symbol = {r[0]: r[1] for r in con.execute(
        "SELECT name, address FROM symbol WHERE source='symbols.txt' AND address IS NOT NULL")}
    ranges = {name: start for start, _end, name in units.ranges}
    filled = 0
    rows = list(con.execute("SELECT module, name FROM unit"))
    for attempt in range(12):
        try:
            con.execute("BEGIN IMMEDIATE")
            for module, name in rows:
                addr = None
                m = HEX_UNIT.match(name)
                if m:
                    addr = int(m.group(1), 16)
                elif name in by_symbol:
                    addr = by_symbol[name]
                elif name in ranges:
                    addr = ranges[name]
                con.execute("UPDATE unit SET text_addr=? WHERE module=? AND name=?",
                            (addr, module, name))
                if addr is not None:
                    filled += 1
            con.commit()
            break
        except sqlite3.OperationalError as exc:
            con.rollback()
            if "locked" not in str(exc) or attempt == 11:
                raise
            time.sleep(3 + attempt * 2)
            filled = 0
    return {"source": "unit-address", "units": con.execute(
        "SELECT COUNT(*) FROM unit").fetchone()[0], "with_address": filled}


def populate_symbols(con, units: Units) -> dict:
    """Every name the project can locate, into one table.

    Sources:
      symbols.txt   canonical split symbols (fn_/lbl_ AND the real SDK names such as
                    __check_pad3), per module;
      map           the CodeWarrior map's symbol column, high when unique and low when
                    the map repeats it (fill);
      map-annotation the map's module column, which carries hand-written names like
                    `Vehicle_Arwing_OnRails_RunEveryFrame2`; these are real function
                    descriptions, not symbols, so medium confidence;
      typeinfo      class names and per-slot method names from the DOL records.
    """
    now = time.time()
    stored = 0
    # Address -> unit from the stored text_addr (range by text_size), which covers every
    # unit that has an address rather than only the ones whose name carries the hex.
    spans = [dict(r) for r in con.execute(
        "SELECT module||':'||name AS unit, text_addr, text_size FROM unit "
        "WHERE text_addr IS NOT NULL AND text_size>0 ORDER BY text_addr")]
    starts = [s["text_addr"] for s in spans]
    def unit_for(address):
        if address is None or not spans:
            return ""
        i = bisect.bisect_right(starts, address) - 1
        if i >= 0 and address < spans[i]["text_addr"] + spans[i]["text_size"]:
            return spans[i]["unit"]
        return ""
    # 1. the split symbol files
    files = [(ROOT / "config" / "GF7E01" / "symbols.txt", "main")]
    for path in sorted((ROOT / "config" / "GF7E01").glob("*/symbols.txt")):
        files.append((path, path.parent.name))
    for path, module in files:
        if not path.is_file():
            continue
        for line in path.read_text(errors="replace").splitlines():
            m = SYM_LINE.match(line)
            if not m:
                continue
            name, section, addr, kind, size = m.groups()
            address = int(addr, 16)
            unit = units.full(name) or unit_for(address)
            con.execute(
                "INSERT OR REPLACE INTO symbol(name, address, size, section, module, unit, "
                "kind, source, confidence, evidence, ts) VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                (name, address, int(size, 16) if size else None, section, module, unit,
                 kind, "symbols.txt", "high", f"{path.name} .{section}:{addr}", now))
            stored += 1
    # 2. the map: symbol column and module annotations
    dup = {r[0] for r in con.execute("SELECT name FROM map_symbol WHERE is_dup=1")}
    for row in con.execute("SELECT address, size, name, module_name FROM map_symbol"):
        addr, size, name, modname = row
        if name:
            con.execute(
                "INSERT OR REPLACE INTO symbol(name, address, size, section, module, unit, "
                "kind, source, confidence, evidence, ts) VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                (name, addr, size, ".text", "main", unit_for(addr),
                 "method" if "::" in name else "function",
                 "map", "low" if name in dup else "high",
                 f"CodeWarrior map ({modname})", now))
            stored += 1
        elif modname and modname != "Z_EMU":
            con.execute(
                "INSERT OR REPLACE INTO symbol(name, address, size, section, module, unit, "
                "kind, source, confidence, evidence, ts) VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                (modname, addr, size, ".text", "main", unit_for(addr), "annotation",
                 "map-annotation",
                 "medium", "human annotation in the map's module column", now))
            stored += 1
    # 3. typeinfo classes and slots
    for row in con.execute("SELECT class, base, slot, address, unit FROM class_vtable"):
        cls, base, slot, addr, slot_unit = row
        con.execute(
            "INSERT OR REPLACE INTO symbol(name, address, size, section, module, unit, "
            "kind, source, confidence, evidence, ts) VALUES (?,?,?,?,?,?,?,?,?,?,?)",
            (cls, None, None, "", "main", "", "class", "typeinfo", "high",
             f"RTTI record; base {base}", now))
        con.execute(
            "INSERT OR REPLACE INTO symbol(name, address, size, section, module, unit, "
            "kind, source, confidence, evidence, ts) VALUES (?,?,?,?,?,?,?,?,?,?,?)",
            (f"{cls}::v{slot}", addr, None, ".text", "main", slot_unit or unit_for(addr),
             "method", "typeinfo",
             "medium", f"vtable slot {slot} of {cls}", now))
        stored += 2
    con.commit()
    return {"source": "symbol-store", "stored": stored,
            "by_source": [dict(r) for r in con.execute(
                "SELECT source, kind, COUNT(*) n FROM symbol GROUP BY 1,2 ORDER BY 3 DESC")]}


def populate_string_literals(con, units: Units) -> dict:
    """Index the game's string tables and attribute a literal to the unit that points at it."""
    if not DOL.is_file():
        return {"source": "strings-table", "stored": 0}
    dol = _Dol()
    now = time.time()
    stored = 0
    addresses = []
    for name, base, size, off in DOL_SECTIONS:
        if name not in TEXT_SECTIONS:
            continue
        start = off
        end = off + size
        for m in re.finditer(rb"[\x20-\x7e]{3,}", dol.data[start:end]):
            text = m.group(0).decode("ascii")
            if len(text) > 120:
                continue
            address = base + m.start()
            con.execute(
                "INSERT OR REPLACE INTO string_literal(address, module, section, text, "
                "family, ts) VALUES (?,?,?,?,?,?)",
                (address, "main", name, text, _string_family(text), now))
            addresses.append(address)
            stored += 1
    # One pass over every retail object: which unit points at which string address.
    import match as M  # noqa: PLC0415
    wanted = set(addresses)
    addr2unit = _unit_by_address(con)
    linked = 0
    for obj in sorted((ROOT / "build" / "GF7E01" / "obj").glob("*.o")):
        unit = addr2unit.get(0)  # placeholder, resolved below by name
        try:
            rel = M.relocations(obj) or {}
        except Exception:  # noqa: BLE001
            continue
        for _site, targets in rel.items():
            for target in targets or []:
                m = RELOC_SYM.search(str(target))
                if not m:
                    continue
                hm = re.match(r"^(?:lbl|gap)_([0-9A-Fa-f]{8})$", m.group(1))
                if not hm:
                    continue
                addr = int(hm.group(1), 16)
                if addr not in wanted:
                    continue
                row = con.execute(
                    "SELECT text, family FROM string_literal WHERE address=?",
                    (addr,)).fetchone()
                if not row:
                    continue
                con.execute(
                    "INSERT OR IGNORE INTO unit_string(unit, address, text, family, ts) "
                    "VALUES (?,?,?,?,?)",
                    (units.full(obj.stem) or obj.stem, addr, row[0], row[1], now))
                linked += 1
    labels = 0
    for unit, family, n in con.execute(
            "SELECT unit, family, COUNT(*) FROM unit_string "
            "WHERE family IN ('pilot','mission','stage','vehicle') "
            "GROUP BY unit, family HAVING COUNT(*) >= 2 ORDER BY 3 DESC"):
        con.execute(
            "INSERT OR REPLACE INTO unit_label(unit, family, label, n, ts) "
            "VALUES (?,?,?,?,?)",
            (unit, family, f"{family} names", n, now))
        labels += 1
    con.commit()
    return {"source": "strings-table", "labels": labels,
            "stored": stored, "linked_refs": linked,
            "by_family": [dict(r) for r in con.execute(
                "SELECT family, COUNT(*) n FROM string_literal GROUP BY 1 ORDER BY 2 DESC")]}


def populate_typeinfo(con, units: Units) -> dict:
    """Recover class names and vtable order from DOL typeinfo/dtable records.

    The records live in `.data` as `{base_RTTI, 0, 0, class_RTTI, 0, slot0, slot1, ...}`.
    The name fields are `.sdata` slots that point at ASCII class names, and the slots are
    `.text` function pointers IN DECLARATION ORDER - so this channel gives both the class
    identity and the virtual order the generator needs.
    """
    if not DOL.is_file():
        return {"source": "typeinfo", "stored": 0, "note": "retail DOL not present"}
    dol = _Dol()
    addr2unit = _unit_by_address(con)
    base = DOL_SECTIONS[3]
    start, end = base[1], base[1] + base[2]
    records = []
    for address in range(start, end - 0x18, 4):
        head = [dol.word(address + i * 4) for i in range(6)]
        if head[1] or head[2] or head[4]:
            continue
        base_name = _name_of_ptr(dol, head[0])
        class_name = _name_of_ptr(dol, head[3])
        if not (base_name and class_name):
            continue
        funcs = []
        for i in range(0, 40):
            value = dol.word(address + i * 4)
            if value and TEXT_LO <= value < TEXT_HI:
                funcs.append(value)
            elif funcs:
                break
            # Zero words BEFORE the first slot are the padding in {base,0,0,class,0,...};
            # breaking on them is why the first run reported 19 records and 0 slots.
        records.append({"record": address, "base": base_name, "class": class_name,
                        "funcs": funcs})
    # A function shared by several records is a base-class slot (every derived vtable
    # repeats it); it cannot name one class, so only unique functions are attributed.
    # Unique means one RECORD (not one class): the same class can appear in two records
    # (e.g. nuCTextureImageInfo), and then the same function would get two slot names.
    seen: dict[int, set[tuple[int, int]]] = {}
    for rec in records:
        for slot, fn in enumerate(rec["funcs"]):
            seen.setdefault(fn, set()).add((rec["record"], slot))
    now = time.time()
    vt_rows = attributed = 0
    evidence: dict[tuple[str, str], list[str]] = {}
    for rec in records:
        for slot, fn in enumerate(rec["funcs"]):
            unit = addr2unit.get(fn, "")
            con.execute(
                "INSERT OR REPLACE INTO class_vtable(class, base, slot, address, unit, "
                "record, source, confidence, ts) VALUES (?,?,?,?,?,?,?,?,?)",
                (rec["class"], rec["base"], slot, fn, unit, rec["record"],
                 "dol-typeinfo", "high", now))
            vt_rows += 1
            if not unit or len(seen.get(fn, ())) != 1:
                continue
            method = f"{rec['class']}::v{slot}"
            # A recovered vtable slot supersedes a low-confidence map fill at the same
            # address; keeping both would leave two names for one function.
            con.execute("DELETE FROM symbol_name WHERE address=? AND confidence='low'",
                        (fn,))
            con.execute(
                "INSERT OR REPLACE INTO symbol_name(unit, address, name, kind, source, "
                "confidence, evidence, ts) VALUES (?,?,?,?,?,?,?,?)",
                (unit, fn, method, "method", "typeinfo", "medium",
                 f"vtable slot {slot} of {rec['class']} (base {rec['base']}) "
                 f"from DOL record {rec['record']:#x}", now))
            evidence.setdefault((unit, rec["class"]), []).append(method)
            attributed += 1
    for (unit, cls), methods in evidence.items():
        con.execute(
            "INSERT OR REPLACE INTO class_evidence(unit, class, methods, n_refs, "
            "source, ts) VALUES (?,?,?,?,?,?)",
            (unit, cls, json.dumps(sorted(set(methods))), len(set(methods)),
             "typeinfo", now))
    con.commit()
    return {"source": "typeinfo", "records": len(records), "vtable_rows": vt_rows,
            "attributed_units": len(evidence),
            "classes": sorted({r["class"] for r in records})}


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
        out["typeinfo"] = populate_typeinfo(con, units)
        out["strings_table"] = populate_string_literals(con, units)
        out["unit_addresses"] = populate_unit_addresses(con, units)
        out["symbols"] = populate_symbols(con, units)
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
            "AND confidence IN ('high','medium')").fetchone()[0]
        low_units = con.execute(
            "SELECT COUNT(DISTINCT unit) FROM symbol_name WHERE confidence='low'"
        ).fetchone()[0]
        strings = [dict(r) for r in con.execute(
            "SELECT family, COUNT(*) n FROM string_literal WHERE family<>'other' "
            "GROUP BY 1 ORDER BY 2 DESC")]
        string_units = con.execute(
            "SELECT COUNT(DISTINCT unit) FROM unit_string").fetchone()[0]
        symbol_rows = con.execute("SELECT COUNT(*) FROM symbol").fetchone()[0]
        symbol_units = con.execute(
            "SELECT COUNT(DISTINCT unit) FROM symbol WHERE unit<>''").fetchone()[0]
    finally:
        con.close()
    return {"by_source_and_kind": by_kind, "symbol_rows": symbol_rows,
            "units_with_a_symbol": symbol_units,
            "string_families": strings, "units_with_a_string_label": string_units,
            "units_with_a_high_confidence_name": named_units,
            "units_with_a_low_confidence_name_only": low_units,
            "units_with_a_method_name": cpp_units, "name_pool": pool,
            "top_classes": classes}


def search_symbols(query: str = "", limit: int = 50, kind: str | None = None,
                   unit: str | None = None) -> dict:
    """Ask the name store by name fragment, address, kind or unit.

    `query` may be a hex address (0x...) or a name fragment; the result merges the
    canonical symbols.txt names, the map names, the map annotations and the recovered
    typeinfo methods, with the source and confidence beside each row.
    """
    where, args = [], []
    if unit:
        where.append("unit=?")
        args.append(unit)
    if kind:
        where.append("kind=?")
        args.append(kind)
    if query:
        if re.fullmatch(r"(?:0x)?[0-9A-Fa-f]{6,8}", query):
            where.append("address=?")
            args.append(int(query, 16))
        else:
            where.append("name LIKE ?")
            args.append(f"%{query}%")
    clause = (" WHERE " + " AND ".join(where)) if where else ""
    con = connect()
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT name, address, size, section, module, unit, kind, source, confidence "
            "FROM symbol" + clause + " ORDER BY confidence DESC, kind, name LIMIT ?",
            (*args, max(1, min(int(limit), 500))))]
        total = con.execute("SELECT COUNT(*) FROM symbol" + clause, args).fetchone()[0]
    finally:
        con.close()
    return {"query": query, "unit": unit, "kind": kind, "count": len(rows),
            "total": total, "rows": rows}


def unit_evidence(unit: str) -> dict:
    con = connect()
    try:
        names = [dict(r) for r in con.execute(
            "SELECT address, name, kind, source, confidence, evidence FROM symbol_name "
            "WHERE unit=? ORDER BY address", (unit,))]
        classes = [dict(r) for r in con.execute(
            "SELECT class, methods, n_refs, source FROM class_evidence WHERE unit=? "
            "ORDER BY n_refs DESC", (unit,))]
        symbols = [dict(r) for r in con.execute(
            "SELECT name, address, kind, source, confidence FROM symbol WHERE unit=? "
            "ORDER BY confidence DESC, kind, name", (unit,))]
        strings = [dict(r) for r in con.execute(
            "SELECT address, text, family FROM unit_string WHERE unit=? "
            "ORDER BY address", (unit,))]
        labels = [dict(r) for r in con.execute(
            "SELECT family, label, n FROM unit_label WHERE unit=? ORDER BY n DESC",
            (unit,))]
        vtables = [dict(r) for r in con.execute(
            "SELECT class, base, slot, address, record FROM class_vtable WHERE unit=? "
            "ORDER BY class, slot", (unit,))]
    finally:
        con.close()
    for c in classes:
        try:
            c["methods"] = json.loads(c["methods"])
        except ValueError:
            pass
    return {"unit": unit, "names": names, "symbols": symbols, "classes": classes,
            "vtable_slots": vtables, "strings": strings, "labels": labels}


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
            "SELECT address FROM symbol_name WHERE confidence='high' GROUP BY address "
            "HAVING COUNT(DISTINCT name)>1").fetchone()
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
