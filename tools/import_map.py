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
LINE = re.compile(r"^([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s+\d+\s+(\S+?):(.+?)(?:\s+(\S+\.a)\s+(\S+\.o))?\s*$")


def init(conn: sqlite3.Connection) -> None:
    conn.execute(
        "CREATE TABLE IF NOT EXISTS map_symbol ("
        " address INTEGER PRIMARY KEY, size INTEGER, section TEXT, name TEXT,"
        " module_name TEXT, archive TEXT, object TEXT)")
    conn.execute(
        "CREATE TABLE IF NOT EXISTS map_meta (key TEXT PRIMARY KEY, value TEXT)")


def import_map(conn: sqlite3.Connection, path: Path) -> tuple[int, int]:
    init(conn)
    conn.execute("DELETE FROM map_symbol")
    section = ""
    rows = 0
    for line in path.read_text(errors="replace").splitlines():
        if line.strip().endswith("section layout"):
            section = line.split()[0]
            continue
        m = LINE.match(line)
        if not m:
            continue
        addr, size, _vaddr, _tag, name, archive, obj = m.groups()
        name = name.strip()
        conn.execute(
            "INSERT OR REPLACE INTO map_symbol(address,size,section,name,module_name,archive,object)"
            " VALUES(?,?,?,?,?,?,?)",
            (int(addr, 16), int(size, 16), section, name, _tag, archive or "", obj or ""))
        rows += 1
    conn.commit()
    return rows, len({r[0] for r in conn.execute("SELECT section FROM map_symbol")})


def report(conn: sqlite3.Connection) -> None:
    init(conn)
    total = conn.execute("SELECT COUNT(*) FROM map_symbol").fetchone()[0]
    named = conn.execute("SELECT COUNT(*) FROM map_symbol WHERE name NOT LIKE 'fn_%'").fetchone()[0]
    print(f"map symbols: {total}, non-fn names: {named}")
    # How many of the project's symbols sit at a map address with a real name?
    syms = []
    for line in (ROOT / "config" / "GF7E01" / "symbols.txt").read_text().splitlines():
        m = re.match(r"(\S+)\s*=\s*\.text:0x([0-9A-Fa-f]+)", line)
        if m:
            syms.append((m.group(1), int(m.group(2), 16)))
    hits = {addr: name for addr, name in conn.execute(
        "SELECT address, name FROM map_symbol WHERE name NOT LIKE 'fn_%'")}
    overlap = [(s, a, hits[a]) for s, a in syms if a in hits]
    generic = [(s, a, hits[a]) for s, a, n in overlap if s.startswith("fn_")]
    print(f"project .text symbols: {len(syms)}, at a named map address: {len(overlap)},"
          f" of those still fn_*: {len(generic)}")
    for s, a, n in generic[:15]:
        print(f"  {s} @ 0x{a:08X} = {n}")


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
