#!/usr/bin/env python3
"""w_m4b_insert.py - decompose the m4 "make a command and insert it" family.

43 unmatched m4 units carry `bl fn_8_4131C` (the map insert).  They share one
skeleton: build a RefPtr from the map's value slot, fn_8_39790, allocate a node,
write a chain of base vtables into it, store the payload, wrap it (fn_8_7634),
build an iterator and insert.  The per-unit data is everything this prints, so a
candidate can be written from the table instead of from a full disassembly read.

    python3 tools/w_m4b_insert.py                 # one line per unit
    python3 tools/w_m4b_insert.py --json          # full record per unit
    python3 tools/w_m4b_insert.py fn_8_1CA14 ...  # named units only
"""
from __future__ import annotations

import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
INS = re.compile(r"/\* [0-9A-F]{8} [0-9A-F]{8}  ([0-9A-F ]+) \*/\t(.*)")


def words(unit: str) -> list[str]:
    p = ROOT / "build" / "GF7E01" / "m4" / "asm" / f"{unit}.s"
    out = []
    for line in p.read_text().splitlines():
        m = INS.match(line)
        if m:
            out.append(m.group(2).strip())
    return out


def sig(t: str) -> str:
    """Instruction without register numbers, for shape matching."""
    return re.sub(r"\br\d+\b", "R", re.sub(r"\bf\d+\b", "F", t))


def describe(unit: str, size: int = 0) -> dict:
    ins = words(unit)
    n = len(ins)
    d = {"unit": unit, "bytes": size, "words": n, "alloc": None, "vt": [],
         "payload": [], "inserts": 0, "calls": [], "vcall_slots": [],
         "has_39790": any("bl fn_8_39790" in t for t in ins),
         "has_7634": any("bl fn_8_7634" in t for t in ins),
         "blobs": sum(1 for t in ins if t.startswith("stwx")),
         "tail": [t for t in ins[-6:]]}
    # allocation
    for i, t in enumerate(ins):
        m = re.match(r"li r3, 0x([0-9a-f]+)$", t)
        if m and any(ins[k].startswith("bl fn_8_4AB4") for k in range(i + 1, min(i + 4, n))):
            d["alloc"] = int(m.group(1), 16)
            alloc_at = i
            break
    else:
        alloc_at = None
    # vtable stores: addi rX, rY, lbl_8_data_XXXX@l followed by stw rX, 0(rN)
    for i, t in enumerate(ins):
        m = re.search(r"lbl_8_data_([0-9A-F]+)@l", t)
        if m:
            d["vt"].append(m.group(1))
    d["vt"] = d["vt"][:4]
    # payload stores into the fresh node (r3 = node) before fn_8_7634
    if alloc_at is not None:
        try:
            j = next(i for i in range(alloc_at, n) if "bl fn_8_7634" in ins[i])
        except StopIteration:
            j = n
        for i in range(alloc_at, j):
            m = re.match(r"(stw|stb|stfd|stfs) (r\d+|f\d+), 0x([0-9a-f]+)\(r3\)$", ins[i])
            if m:
                d["payload"].append({"store": m.group(1), "reg": m.group(2),
                                     "off": int(m.group(3), 16)})
    d["inserts"] = sum(1 for t in ins if "bl fn_8_4131C" in t)
    d["calls"] = [re.sub(r"^bl ", "", t) for t in ins if t.startswith("bl ")]
    # virtual call slots in order
    for i, t in enumerate(ins):
        m = re.match(r"lwz r12, 0x([0-9a-f]+)\(r12\)$", t)
        if m:
            d["vcall_slots"].append(int(m.group(1), 16))
    return d


def main() -> int:
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    status = dict(conn.execute("select name,status from unit where module='m4'"))
    sizes = dict(conn.execute("select name,text_size from unit where module='m4'"))
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if args:
        units = args
    else:
        ast = ROOT / "build" / "GF7E01" / "m4" / "asm"
        units = [f.stem for f in sorted(ast.glob("fn_8_*.s"))
                 if status.get(f.stem) != "matched" and "bl fn_8_4131C" in f.read_text()]
    rows = [describe(u, sizes.get(u, 0)) for u in units]
    if "--json" in sys.argv:
        print(json.dumps(rows, indent=1))
        return 0
    tot = sum(r["bytes"] for r in rows)
    print(f"{len(rows)} units, {tot} B")
    for d in rows:
        vt = ",".join(d["vt"][:3])
        pl = ";".join(f'{p["store"]}+{p["off"]:x}' for p in d["payload"]) or "-"
        vc = ",".join(f"{s:x}" for s in d["vcall_slots"]) or "-"
        print(f'{d["unit"]:14s} {d["bytes"]:5d}B alloc {str(d["alloc"]):>4s} '
              f'vt {vt:18s} pay {pl:22s} ins {d["inserts"]} vc {vc:10s} '
              f'r39790 {"y" if d["has_39790"] else "n"}')
    return 0


if __name__ == "__main__":
    sys.exit(main())
