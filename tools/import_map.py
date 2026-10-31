#!/usr/bin/env python3
"""Import a linker map into the project database and measure how much of it we can use.

A map file gives the real symbol names of the original image, which is exactly what a
faithful decompilation wants: our split calls the unnamed ones `fn_80123456`. Importing the
map into `scratch/data/project.db` keeps the record inside the project (no external file is
referenced afterwards) and lets every later pass ask "what is this address called".

    python3 tools/import_map.py --map /home/brad/GF7E01.map
    python3 tools/import_map.py --report
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
FIELD = re.compile(r"^([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s+\d+\s+(.*)$")
IDENT = re.compile(r"^[A-Za-z_]\w*$")


def init(conn: sqlite3.Connection) -> None:
    # The table gained columns when the duplicate-name detection was added; recreate it rather
    # than trying to migrate, because the map is re-imported wholesale from the source file.
    have = {r[1] for r in conn.execute("PRAGMA table_info(map_symbol)")}
    if have and not {"is_dup", "valid_ident", "reviewed"} <= have:
        conn.execute("DROP TABLE map_symbol")
    conn.execute(
        "CREATE TABLE IF NOT EXISTS map_symbol ("
        " address INTEGER PRIMARY KEY, size INTEGER, section TEXT, name TEXT,"
        " module_name TEXT, archive TEXT, object TEXT,"
        " is_dup INTEGER DEFAULT 0, valid_ident INTEGER DEFAULT 0, reviewed INTEGER DEFAULT 0)")
    conn.execute(
        "CREATE TABLE IF NOT EXISTS map_meta (key TEXT PRIMARY KEY, value TEXT)")


def import_map(conn: sqlite3.Connection, path: Path) -> tuple[int, int]:
    """Parse a CodeWarrior map: '<addr> <size> <vaddr> <tag> <mod>:<name> [<TAB> <lib.a> <obj.o>]'.

    The name field may itself contain spaces and punctuation (`glxCopyMatrix(float (&)[3][4],
    nlMatrix4 &)`), so it is taken as "everything after the tag up to the tab", and the tab
    separates the archive/object provenance that CodeWarrior appends for library members.
    """
    init(conn)
    conn.execute("DELETE FROM map_symbol")
    section = ""
    rows = 0
    for line in path.read_text(errors="replace").splitlines():
        if line.strip().endswith("section layout"):
            section = line.split()[0]
            continue
        m = FIELD.match(line.rstrip())
        if not m:
            continue
        addr, size, _vaddr, rest = m.groups()
        head, _tab, tail = rest.partition("\t")
        tag, _colon, name = head.partition(":")
        archive, _, obj = tail.strip().partition(" ")
        conn.execute(
            "INSERT OR REPLACE INTO map_symbol(address,size,section,name,module_name,archive,object)"
            " VALUES(?,?,?,?,?,?,?)",
            (int(addr, 16), int(size, 16), section, name.strip(), tag, archive, obj.strip()))
        rows += 1
    # A map produced from a partially-symbolised image reuses the last known name for every
    # unnamed symbol, so a name that occurs many times is unreliable evidence about any one of
    # its addresses. Mark them instead of trusting them.
    dup = {r[0] for r in conn.execute(
        "SELECT name FROM map_symbol GROUP BY name HAVING COUNT(*) > 1")}
    for name in dup:
        conn.execute("UPDATE map_symbol SET is_dup=1 WHERE name=?", (name,))
    for (addr, name) in conn.execute("SELECT address, name FROM map_symbol").fetchall():
        conn.execute("UPDATE map_symbol SET valid_ident=? WHERE address=?",
                     (1 if IDENT.match(name) else 0, addr))
    conn.commit()
    return rows, len({r[0] for r in conn.execute("SELECT section FROM map_symbol")})


def report(conn: sqlite3.Connection) -> None:
    init(conn)
    total, dup, ident = conn.execute(
        "SELECT COUNT(*), SUM(is_dup), SUM(valid_ident) FROM map_symbol").fetchone()
    print(f"map symbols: {total}  duplicated-name rows: {dup}  plain C identifiers: {ident}")
    libs = conn.execute("SELECT COUNT(*) FROM map_symbol WHERE archive != ''").fetchone()[0]
    print(f"with archive/object provenance: {libs}")
    # How many of the project's .text symbols sit at a map address with a usable real name?
    hits = {addr: (name, d) for addr, name, d in conn.execute(
        "SELECT address, name, is_dup FROM map_symbol WHERE is_dup=0 AND valid_ident=1")}
    syms = []
    for line in (ROOT / "config" / "GF7E01" / "symbols.txt").read_text().splitlines():
        m = re.match(r"(\S+)\s*=\s*\.text:0x([0-9A-Fa-f]+)", line)
        if m:
            syms.append((m.group(1), int(m.group(2), 16)))
    generic = [(s, a, hits[a][0]) for s, a in syms if a in hits and s.startswith(("fn_", "auto_fn_"))]
    print(f"project .text symbols: {len(syms)}; at a uniquely named map address: {len(generic)}")
    for sym, addr, name in generic[:20]:
        print(f"  {sym} @ 0x{addr:08X} = {name}")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--map")
    ap.add_argument("--report", action="store_true")
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    if args.map:
        rows, sections = import_map(conn, Path(args.map))
        print(f"imported {rows} symbols from {sections} section(s)")
    if args.report or not args.map:
        report(conn)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
