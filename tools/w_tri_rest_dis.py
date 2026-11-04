#!/usr/bin/env python3
"""w_tri_rest_dis.py - one searchable database of the retail listings this wave works on.

The project forbids .txt ledgers, so the disassembly, the relocation list and the pool
displacements every mbg unit uses live in one SQLite file that can be queried per unit.

    python3 tools/w_tri_rest_dis.py --build mbg0:fn_19_8580 mbg0:fn_19_7CA0 ...
    python3 tools/w_tri_rest_dis.py --show mbg0:fn_19_8580
    python3 tools/w_tri_rest_dis.py --pool mbg0:fn_19_8580      # E8 displacements used
    python3 tools/w_tri_rest_dis.py --sql "select ..."

DB: /var/tmp/w_tri_rest/dis.db  (tables insn, unit, reloc, pool)
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = Path("/var/tmp/w_tri_rest/dis.db")
LINE = re.compile(r"^/\* [0-9A-F]+ [0-9A-F]+ +[0-9A-F ]+ \*/\s+(\S+)\s*(.*)$")
LABEL = re.compile(r"^(\.L_[0-9A-Fa-f]+|\.L_\w+):$")


def schema(con: sqlite3.Connection) -> None:
    con.executescript("""
    CREATE TABLE IF NOT EXISTS unit (unit TEXT PRIMARY KEY, words INTEGER, bytes INTEGER);
    CREATE TABLE IF NOT EXISTS insn (unit TEXT, idx INTEGER, label TEXT, mnemonic TEXT,
                                    operands TEXT, PRIMARY KEY (unit, idx));
    CREATE TABLE IF NOT EXISTS reloc (unit TEXT, section TEXT, offset TEXT, type TEXT,
                                      symbol TEXT);
    CREATE TABLE IF NOT EXISTS pool (unit TEXT, symbol TEXT, disp TEXT, count INTEGER,
                                     PRIMARY KEY (unit, symbol, disp));
    """)


def build(units: list[str]) -> int:
    con = sqlite3.connect(DB)
    schema(con)
    for unit in units:
        module, _, name = unit.partition(":")
        paths = M.unit_paths(module, name)
        asm = paths["asm"]
        if not asm.is_file():
            print(f"{unit}: no listing")
            continue
        con.execute("DELETE FROM insn WHERE unit=?", (unit,))
        con.execute("DELETE FROM reloc WHERE unit=?", (unit,))
        con.execute("DELETE FROM pool WHERE unit=?", (unit,))
        con.execute("DELETE FROM unit WHERE unit=?", (unit,))
        items = []
        for raw in asm.read_text(errors="replace").splitlines():
            s = raw.strip()
            m = LABEL.match(s)
            if m:
                items.append(("label", m.group(1), ""))
                continue
            m = LINE.match(s)
            if m:
                items.append(("insn", m.group(1), m.group(2).strip()))
        index = {}
        n = 0
        for kind, x, _ in items:
            if kind == "label":
                index[x] = n
            else:
                n += 1
        rows = []
        label = None
        i = 0
        disp = {}
        for kind, x, ops in items:
            if kind == "label":
                label = x
                continue
            m = re.match(r"^(b\w*|bdnz\w*|bdz\w*)\s+(\.L_[0-9A-Fa-f]+)$", ops)
            show = f"-> {index[m.group(2)]}" if m and m.group(2) in index else ops
            if m and m.group(2) not in index:
                show = ops
            rows.append((unit, i, label, x, show))
            i += 1
            label = None
            mm = re.search(r"(\S+)@[hl][a]?", ops)
            if mm:
                # displacement next to an @l(rB) style operand, e.g. lbl@l(r4) -> 0
                pass
            for dm in re.finditer(r"(0x[0-9a-fA-F]+|-?\d+)\(r\d+\)", ops):
                pass
        con.executemany("INSERT OR REPLACE INTO insn VALUES (?,?,?,?,?)", rows)
        # base symbols: lis rX, sym@ha ... addi rX, rX, sym@l
        base = {}
        for unit_, i2, _lab, mn, ops in rows:
            if mn == "lis":
                m2 = re.match(r"(r\d+),\s*(\S+?)@ha", ops)
                if m2:
                    base[m2.group(1)] = m2.group(2)
            elif mn == "addi":
                m2 = re.match(r"(r\d+),\s*(r\d+),\s*(\S+?)@l", ops)
                if m2 and base.get(m2.group(2)) == m2.group(3):
                    base[m2.group(1)] = m2.group(3)
        for _u, _i, _lab, mn, ops in rows:
            if mn in ("lfs", "lfd", "lwz", "lbz", "lha", "lhzu", "lbzu", "lwzu"):
                m2 = re.match(r"f?\d+,\s*(0x[0-9a-fA-F]+|-?\d+)\((r\d+)\)", ops)
                if not m2:
                    continue
                b = base.get(m2.group(2))
                if b is None:
                    continue
                d = int(m2.group(1), 0)
                disp[(b, d)] = disp.get((b, d), 0) + 1
        con.executemany("INSERT OR REPLACE INTO pool VALUES (?,?,?,?)",
                        [(unit, b, f"{d:#x}", c) for (b, d), c in disp.items()])
        rel = M.reloc_list(paths["retail"])
        con.executemany("INSERT INTO reloc VALUES (?,?,?,?,?)",
                        [(unit, s, f"{int(o, 16) if isinstance(o, str) else o:#x}", t, sym)
                         for s, o, t, sym in rel])
        words = len(M.section_bytes(paths["retail"]).get(".text", b"")) // 4
        con.execute("INSERT INTO unit VALUES (?,?,?)", (unit, words, words * 4))
    con.commit()
    print(f"{len(units)} units -> {DB}")
    return 0


def show(unit: str) -> int:
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    for idx, label, mn, ops in con.execute(
            "SELECT idx,label,mnemonic,operands FROM insn WHERE unit=? ORDER BY idx", (unit,)):
        pre = f"      {label}:" if label else ""
        if pre:
            print(pre)
        print(f"{idx:5d}  {mn:10s} {ops}")
    for sec, off, ty, sym in con.execute(
            "SELECT section,offset,type,symbol FROM reloc WHERE unit=? ORDER BY offset", (unit,)):
        print(f"  reloc {sec}+{off} {ty} {sym}")
    return 0


def pool(unit: str) -> int:
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    for sym, disp, count in con.execute(
            "SELECT symbol,disp,count FROM pool WHERE unit=? ORDER BY symbol,disp", (unit,)):
        print(f"{sym}+{disp} x{count}")
    return 0


def wall(units: list[str]) -> int:
    """Screen for retail's 'materialised interior base' shape.

    A module symbol base is loaded once (`lis rD,sym@ha` / `addi rD,rD,sym@l`) and then a
    *second* addi with a small constant comes off it (`addi rD,rBase,K`, 0 < K < 0x1000).
    Retail keeps that materialisation; every mwcc 1.0-3.0 folds the constant into the
    consumer's displacement, which is the one wall that no source spelling moves.  The
    screen reproduces the documented wall list exactly (7E60 +0x154, 98A0 +0x20/+0xc80,
    8D00/9340 +0x358, 9560 +0x60), so a clean unit is worth a body and a hit is not.
    """
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    listed = units or [u for (u,) in con.execute("SELECT unit FROM unit ORDER BY unit")]
    for unit in listed:
        bases = {}
        hits = []
        for idx, mn, ops in con.execute(
                "SELECT idx,mnemonic,operands FROM insn WHERE unit=? ORDER BY idx", (unit,)):
            m = re.match(r"(r\d+),\s*(\S+?)@ha", ops)
            if mn == "lis" and m:
                bases[m.group(1)] = m.group(2)
            m = re.match(r"(r\d+),\s*(r\d+),\s*(\S+?)@l", ops)
            if mn == "addi" and m and bases.get(m.group(2)) == m.group(3):
                bases[m.group(1)] = m.group(3)
            m = re.match(r"(r\d+),\s*(r\d+),\s*(0x[0-9a-f]+|\d+)$", ops)
            if mn == "addi" and m and m.group(2) in bases \
                    and bases[m.group(2)].startswith("lbl_"):
                k = int(m.group(3), 0)
                if 0 < k < 0x1000:
                    hits.append((idx, bases[m.group(2)], k))
        seen = ", ".join(f"{i}:{s}+{k:#x}" for i, s, k in hits[:3])
        print(f"{unit:20s} {'WALL' if hits else 'ok  '}  {seen}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--build", nargs="*", default=[])
    ap.add_argument("--show")
    ap.add_argument("--pool")
    ap.add_argument("--sql")
    ap.add_argument("--wall", nargs="*", default=None)
    a = ap.parse_args(argv)
    if a.wall is not None:
        return wall(a.wall)
    if a.build:
        return build(a.build)
    if a.show:
        return show(a.show)
    if a.pool:
        return pool(a.pool)
    if a.sql:
        con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
        for row in con.execute(a.sql):
            print(row)
        return 0
    ap.print_help()
    return 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
