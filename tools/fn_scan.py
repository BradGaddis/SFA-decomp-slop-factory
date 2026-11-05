#!/usr/bin/env python3
"""Function-level duplicate scan: the unit-level scan misses code that lives inside a
multi-function translation unit.

`dup_scan.py` hashes each unit's whole `.text`.  A unit is usually one function, but a
handful of units hold five or six (`auto_03_..._text`, `tu_c##`).  So an unmatched unit
whose code already exists *inside* an already-matched unit is invisible to the unit-level
hash - and that is exactly the case where the body is already written and only the symbol
names differ.

This walks every retail object's symbol table, hashes each function's word range with the
bytes covered by relocations masked out, and reports:

  * unmatched units whose whole `.text` matches a function in a **matched** unit
    (free body: copy the sibling's source, rename the relocations),
  * unmatched units whose `.text` matches a function in **another unmatched** unit
    (write once, install two),
  * the same two cases where the function is a proper sub-range of the unit
    (a unit that is one function out of a bigger TU - the `tu_join` case).

Output: `scratch/data/fn_scan.db`, table `hit`.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import struct
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build" / "GF7E01"
DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "scratch" / "data" / "fn_scan.db"

SHT_NOBITS = 8
STT_FUNC = 2


def retail_obj(module: str, name: str) -> Path:
    """Retail split object for one unit. main's objects live at build/GF7E01/obj, not
    build/GF7E01/main/obj - using the latter silently skips every main unit."""
    base = BUILD if module == "main" else BUILD / module
    return base / "obj" / f"{name}.o"


def elf_sections(data: bytes) -> list[dict]:
    if data[:4] != b"\x7fELF":
        raise ValueError("not an ELF")
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    out = []
    for i in range(shnum):
        base = shoff + i * shentsize
        (name, typ, flags, addr, off, size, link, info, align,
         entsize) = struct.unpack_from(">IIIIIIIIII", data, base)
        out.append({"name_off": name, "type": typ, "off": off, "size": size,
                    "link": link, "entsize": entsize})
    strtab = out[shstrndx]
    for sh in out:
        o = strtab["off"] + sh["name_off"]
        sh["name"] = data[o:data.index(b"\x00", o)].decode("latin-1")
    return out


def analyze(path: Path) -> tuple[bytes, list[tuple[int, int, str]]] | None:
    """(.text bytes, [(start, size, symbol)]) for every function symbol in .text."""
    data = path.read_bytes()
    shs = elf_sections(data)
    text = next((s for s in shs if s["name"] == ".text" and s["type"] != SHT_NOBITS), None)
    if text is None or text["size"] == 0:
        return None
    buf = bytearray(data[text["off"]:text["off"] + text["size"]])
    rela = next((s for s in shs if s["name"] in (".rela.text", ".rel.text")), None)
    if rela is not None:
        entsize = 12 if rela["name"].startswith(".rela") else 8
        for k in range(rela["size"] // entsize):
            off, = struct.unpack_from(">I", data, rela["off"] + k * entsize)
            for j in range(off, min(off + 4, len(buf))):
                buf[j] = 0
    syms = []
    symtab = next((s for s in shs if s["type"] == 2), None)  # SHT_SYMTAB
    if symtab is not None:
        strtab = shs[symtab["link"]]
        for i in range(symtab["size"] // symtab["entsize"]):
            base = symtab["off"] + i * symtab["entsize"]
            name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", data, base)
            if info & 0xF != STT_FUNC or size == 0:
                continue
            if shndx != shs.index(text) + 1 and shs[shndx - 1]["name"] != ".text":
                continue
            nm = data[strtab["off"] + name:data.index(b"\x00", strtab["off"] + name)]
            syms.append((value, size, nm.decode("latin-1")))
    if not syms:
        syms = [(0, len(buf), path.stem)]
    return bytes(buf), syms


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--top", type=int, default=40)
    args = ap.parse_args(argv)

    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    rows = list(con.execute("select module, name, text_size, status from unit where text_size > 0"))
    is_matched = {(m, n): s == "matched" for m, n, _, s in rows}
    usize = {(m, n): t for m, n, t, _ in rows}

    by_hash: dict[str, list[dict]] = defaultdict(list)
    missing = 0
    for module, name, _size, _st in rows:
        obj = retail_obj(module, name)
        if not obj.is_file():
            missing += 1
            continue
        try:
            got = analyze(obj)
        except Exception:
            missing += 1
            continue
        if got is None:
            missing += 1
            continue
        buf, syms = got
        seen = set()
        for start, size, sym in syms:
            key = (start, size)
            if key in seen:
                continue
            seen.add(key)
            h = hashlib.sha1(buf[start:start + size]).hexdigest()[:16]
            by_hash[h].append({"unit": f"{module}:{name}", "module": module,
                               "sym": sym, "size": size,
                               "whole": size == len(buf),
                               "matched": is_matched[(module, name)]})

    OUT.parent.mkdir(parents=True, exist_ok=True)
    db = sqlite3.connect(OUT)
    db.execute("drop table if exists hit")
    db.execute("create table hit(hash text, body_bytes int, class text, "
               "open_units int, open_bytes int, members text)")
    hits = []
    for h, group in by_hash.items():
        if len(group) < 2:
            continue
        # Collapse repeats of the same code inside one unit (a loop body emitted twice).
        uniq = {}
        for g in group:
            uniq.setdefault((g["unit"], g["size"], g["whole"]), g)
        gs = list(uniq.values())
        if len(gs) < 2:
            continue
        openu = [g for g in gs if not g["matched"]]
        if not openu:
            continue
        matched_sib = [g for g in gs if g["matched"] and g["unit"] not in
                       {o["unit"] for o in openu}]
        cls = "free-body" if matched_sib else "write-once"
        openb = sum(min(g["size"], usize.get(tuple(g["unit"].split(":", 1)), g["size"]))
                    for g in openu)
        db.execute("insert into hit values(?,?,?,?,?,?)",
                   (h, openu[0]["size"], cls, len(openu), openb, json.dumps(gs)))
        hits.append((openb, len(openu), openu[0]["size"], cls, openu, matched_sib))
    db.commit()

    hits.sort(key=lambda x: (x[0], x[1]))
    free = [x for x in hits if x[3] == "free-body"]
    once = [x for x in hits if x[3] == "write-once"]
    print(f"objects read: {len(rows) - missing} of {len(rows)} ({missing} without a retail object)")
    print(f"free-body hits (body already written in a matched unit): {len(free)}"
          f"  open units {sum(x[1] for x in free)}  bytes {sum(x[0] for x in free):,}")
    print(f"write-once hits (identical code in 2+ unmatched units):  {len(once)}"
          f"  open units {sum(x[1] for x in once)}  bytes {sum(x[0] for x in once):,}")
    print()
    for openb, n, size, cls, openu, msib in hits[:args.top]:
        who = ", ".join(f"{g['unit']}#{g['sym']}{'*' if g['whole'] else ''}" for g in openu[:3])
        src = f"  <- {msib[0]['unit']}#{msib[0]['sym']}" if msib else ""
        print(f"  {openb:6d} B x{n} fn {size:5d} B {cls:11s} {who}{src}")
    print(f"\nwrote {OUT}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
