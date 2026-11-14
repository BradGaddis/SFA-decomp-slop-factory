#!/usr/bin/env python3
"""Authoritative per-unit .text size, read from the retail split object.

Why this exists
---------------
`db.sync` used to compute `unit.text_size` by summing the sizes of the unit's
functions as parsed from the module symbol table. That is a *derived* number and
it is wrong wherever the symbol table and the split disagree: after a drain
installed twelve units, every one of them landed in `unit` with `text_size = 0`,
and 61 further units carried a size that did not match their object
(`main:SetExiInterruptMask` 4,996 vs 5,612; the `mbg*:fn_*_7BE0` triple 100 vs
128). Net effect: the scoreboard reported 662,248 matched bytes / 20.08% while
the build reported 20.14% for the same 4,489 units.

The retail split object is the thing the build actually compares against, so its
`.text` size is the authority. This module reads that size straight out of the
ELF section headers - no objcopy, no subprocess, no full section payload - and
caches it per unit so a sync costs one `stat` per object instead of a parse.

    python3 tools/unit_size.py --check     # DB text_size vs retail object
    python3 tools/unit_size.py --fill      # rewrite unit.text_size from objects
"""
from __future__ import annotations

import argparse
import sqlite3
import struct
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB_PATH = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
CREATE TABLE IF NOT EXISTS unit_text_size (
    module       TEXT NOT NULL,
    unit         TEXT NOT NULL,
    obj          TEXT NOT NULL,
    obj_mtime_ns INTEGER NOT NULL,
    obj_size     INTEGER NOT NULL,
    text_size    INTEGER NOT NULL,
    ts           REAL NOT NULL,
    PRIMARY KEY (module, unit)
)
"""

#: ELF32 section header field offsets. The retail split objects are 32-bit PowerPC.
_SH = {"name": 0, "type": 4, "flags": 8, "addr": 12, "offset": 16,
       "size": 20, "link": 24, "info": 28, "align": 32, "entsize": 36}
_SH_SIZE = 40


#: Code sections a unit can own. `.init` matters: main:__init_registers is a `.init` unit whose
#: DB row had text_size 0, so a factory sweep with `WHERE text_size > 0` could never see it
#: (defect #1057).
_CODE_SECTIONS = (".text", ".init")


def text_size_from_elf(blob: bytes) -> int | None:
    """Total CODE size (`.text` + `.init`) for an ELF32 object, or None when it owns neither.

    Parses only the headers. Raises ValueError for something that is not ELF32 -
    a caller that cannot tell "no .text" from "not an object" will silently turn
    a broken split into a zero-sized unit, which is the bug this module fixes.
    """
    if len(blob) < 0x34 or blob[:4] != b"\x7fELF":
        raise ValueError("not an ELF object")
    if blob[4] != 1:
        raise ValueError(f"ELF class {blob[4]} is not 32-bit")
    endian = "<" if blob[5] == 1 else ">" if blob[5] == 2 else None
    if endian is None:
        raise ValueError(f"bad ELF data encoding {blob[5]}")
    e_shoff, = struct.unpack_from(endian + "I", blob, 0x20)
    e_shentsize, = struct.unpack_from(endian + "H", blob, 0x2E)
    e_shnum, = struct.unpack_from(endian + "H", blob, 0x30)
    e_shstrndx, = struct.unpack_from(endian + "H", blob, 0x32)
    if not e_shoff or not e_shnum:
        return None
    entsize = e_shentsize or _SH_SIZE

    def header(i: int) -> tuple[int, int, int]:
        base = e_shoff + i * entsize
        if base + _SH_SIZE > len(blob):
            raise ValueError(f"section header {i} runs past the file")
        name, = struct.unpack_from(endian + "I", blob, base + _SH["name"])
        off, = struct.unpack_from(endian + "I", blob, base + _SH["offset"])
        size, = struct.unpack_from(endian + "I", blob, base + _SH["size"])
        return name, off, size

    if e_shstrndx >= e_shnum:  # SHN_XINDEX is not used by these objects
        return None
    _n, str_off, str_size = header(e_shstrndx)
    table = blob[str_off:str_off + str_size]
    total = 0
    found = False
    for i in range(e_shnum):
        name_off, _off, size = header(i)
        end = table.find(b"\0", name_off)
        name = table[name_off:end if end >= 0 else len(table)]
        if name.decode("latin-1") in _CODE_SECTIONS:
            total += size
            found = True
    return total if found else None


def _retail_obj(module: str, unit: str) -> Path:
    from match import retail_obj  # local import: match is a heavy module

    return retail_obj(unit, module)


def sizes(conn: sqlite3.Connection, pairs: list[tuple[str, str]]) -> dict[tuple[str, str], int]:
    """(module, unit) -> retail `.text` size. Missing or unreadable objects are absent.

    Cached on (obj path, mtime, size), so an unchanged object costs one `stat`.
    """
    conn.execute(SCHEMA)
    conn.commit()
    cached = {
        (r[0], r[1]): (r[2], r[3], r[4], r[5])
        for r in conn.execute(
            "SELECT module, unit, obj, obj_mtime_ns, obj_size, text_size FROM unit_text_size")
    }
    out: dict[tuple[str, str], int] = {}
    now = time.time()
    for module, unit in pairs:
        try:
            obj = _retail_obj(module, unit)
            st = obj.stat()
        except Exception:
            continue
        hit = cached.get((module, unit))
        if hit and hit[0] == str(obj) and hit[1] == st.st_mtime_ns and hit[2] == st.st_size:
            out[(module, unit)] = hit[3]
            continue
        try:
            size = text_size_from_elf(obj.read_bytes())
        except (OSError, ValueError):
            continue
        if size is None:
            continue
        out[(module, unit)] = size
        conn.execute(
            "INSERT INTO unit_text_size(module, unit, obj, obj_mtime_ns, obj_size, text_size, ts)"
            " VALUES(?,?,?,?,?,?,?) ON CONFLICT(module, unit) DO UPDATE SET"
            " obj=excluded.obj, obj_mtime_ns=excluded.obj_mtime_ns,"
            " obj_size=excluded.obj_size, text_size=excluded.text_size, ts=excluded.ts",
            (module, unit, str(obj), st.st_mtime_ns, st.st_size, size, now),
        )
    conn.commit()
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--fill", action="store_true", help="rewrite unit.text_size from retail objects")
    ap.add_argument("--check", action="store_true", help="report mismatches against the DB")
    args = ap.parse_args(argv[1:])
    conn = sqlite3.connect(DB_PATH)
    pairs = [(m, n) for m, n in conn.execute("SELECT module, name FROM unit")]
    got = sizes(conn, pairs)
    if args.fill:
        n = 0
        for (module, unit), size in got.items():
            cur = conn.execute("SELECT text_size FROM unit WHERE module=? AND name=?",
                               (module, unit)).fetchone()
            if cur and cur[0] != size:
                conn.execute("UPDATE unit SET text_size=? WHERE module=? AND name=?",
                             (size, module, unit))
                n += 1
        conn.commit()
        print(f"unit_size: {n} unit(s) resized from retail objects")
    if args.check or not args.fill:
        mism = []
        for (module, unit), size in got.items():
            row = conn.execute("SELECT text_size, status FROM unit WHERE module=? AND name=?",
                               (module, unit)).fetchone()
            if row and row[0] != size:
                mism.append((module, unit, row[0], size, row[1]))
        db_total, db_matched = conn.execute(
            "SELECT COALESCE(SUM(text_size),0),"
            " COALESCE(SUM(CASE WHEN status='matched' THEN text_size END),0) FROM unit"
        ).fetchone()
        obj_total = sum(got.values())
        obj_matched = conn.execute(
            "SELECT COALESCE(SUM(1),0) FROM unit WHERE status='matched'"
        ).fetchone()[0]
        print(f"unit_size: {len(got)} objects read, {len(mism)} size mismatch(es)")
        print(f"  db  total {db_total:,} B, matched {db_matched:,} B")
        print(f"  obj total {obj_total:,} B, {obj_matched} matched unit(s)")
        for module, unit, db, obj, status in sorted(mism, key=lambda x: -abs(x[3] - x[2]))[:10]:
            print(f"    {module}:{unit}  db {db:,}  obj {obj:,}  ({status})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
