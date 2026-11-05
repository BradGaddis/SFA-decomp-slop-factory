#!/usr/bin/env python3
"""Clone scan: group unmatched functions by their *instruction shape*, not their bytes.

`dup_scan.py` finds exact duplicates (identical words apart from relocations) and it found
only 112 units / 100 KB.  But the waves keep discovering *near* duplicates by hand - six
units that are each "lazy-init flag + 17-word table copy", four that are "lazy-init flag +
matrix copy" - and those are invisible to an exact hash because the immediates and the
symbols differ.

This hashes each function's **opcode sequence**: one byte per instruction, primary opcode
plus the extended opcode when the primary is 31/19/59/63, with registers, immediates,
branch targets and offsets all discarded.  Two functions with the same opcode sequence are
the same source shape compiled with different constants - the clone families.

Output `scratch/data/clone_scan.db`:

    family(shape, insns, open_units, open_bytes, modules, members)
        members is JSON: [{unit, sym, size, whole, insns}]

Families are ranked by `open_bytes`, which is what one written body would install.

Usage:
    python3 tools/clone_scan.py                # rescan, print the top families
    python3 tools/clone_scan.py --min-open 2   # families with >= 2 open units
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
OUT = ROOT / "scratch" / "data" / "clone_scan.db"

SHT_NOBITS = 8
STT_FUNC = 2
# Instructions whose extended opcode (bits 1..10) changes the operation, not just operands.
XTENDED = {31, 19, 59, 63}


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


def shape(words: list[int]) -> bytes:
    """One byte per instruction: opcode, plus ext-opcode for the forms that need it."""
    out = bytearray()
    for w in words:
        op = w >> 26
        if op in XTENDED:
            ext = (w >> 1) & 0x3FF
            # Fold the ext opcode into one byte; collisions between unrelated ext opcodes
            # only merge families, and a merged family is checked by the scorer anyway.
            out.append(op ^ (ext & 0xFF))
        else:
            out.append(op)
    return bytes(out)


def functions(path: Path) -> list[tuple[int, int, str, bytes]]:
    data = path.read_bytes()
    shs = elf_sections(data)
    text = next((s for s in shs if s["name"] == ".text" and s["type"] != SHT_NOBITS), None)
    if text is None or text["size"] < 8:
        return []
    buf = data[text["off"]:text["off"] + text["size"]]
    # st_shndx is the section *index*: NULL is 0, so .text at list position 1 is shndx 1.
    text_index = shs.index(text)
    syms = []
    symtab = next((s for s in shs if s["type"] == 2), None)
    if symtab is None:
        return [(0, len(buf), path.stem, shape([
            struct.unpack_from(">I", buf, i)[0] for i in range(0, len(buf) - 3, 4)]))]
    strtab = shs[symtab["link"]]
    for i in range(symtab["size"] // symtab["entsize"]):
        base = symtab["off"] + i * symtab["entsize"]
        name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", data, base)
        if info & 0xF != STT_FUNC or size < 8 or shndx != text_index:
            continue
        nm = data[strtab["off"] + name:data.index(b"\x00", strtab["off"] + name)]
        words = [struct.unpack_from(">I", buf, off)[0]
                 for off in range(value, min(value + size, len(buf)) - 3, 4)]
        if words:
            syms.append((value, size, nm.decode("latin-1"), shape(words)))
    return syms


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--top", type=int, default=30)
    ap.add_argument("--min-open", type=int, default=2)
    args = ap.parse_args(argv)

    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    rows = list(con.execute("select module, name, text_size, status from unit where text_size > 0"))
    matched = {(m, n): s == "matched" for m, n, _, s in rows}
    usize = {(m, n): t for m, n, t, _ in rows}

    fam: dict[bytes, list[dict]] = defaultdict(list)
    missing = 0
    for module, name, _size, _st in rows:
        obj = retail_obj(module, name)
        if not obj.is_file():
            missing += 1
            continue
        try:
            fns = functions(obj)
        except Exception:
            missing += 1
            continue
        if not fns:
            missing += 1
            continue
        whole = all(size == usize.get((module, name), size) for _, size, _, _ in fns)
        for value, size, sym, shp in fns:
            if len(shp) < 8:  # too short to be a shape; a 4-word stub matches anything
                continue
            fam[shp].append({"unit": f"{module}:{name}", "sym": sym, "size": size,
                             "whole": whole, "insns": len(shp),
                             "matched": matched[(module, name)]})

    OUT.parent.mkdir(parents=True, exist_ok=True)
    db = sqlite3.connect(OUT)
    db.execute("drop table if exists family")
    db.execute("create table family(shape text primary key, insns int, open_units int, "
               "open_bytes int, modules text, members text)")
    out = []
    for shp, group in fam.items():
        openu = [g for g in group if not g["matched"]]
        if len(openu) < args.min_open:
            continue
        seen, uniq = set(), []
        for g in openu:
            if g["unit"] in seen:
                continue
            seen.add(g["unit"])
            uniq.append(g)
        if len(uniq) < args.min_open:
            continue
        openb = sum(min(g["size"], usize.get(tuple(g["unit"].split(":", 1)), g["size"]))
                    for g in uniq)
        h = hashlib.sha1(shp).hexdigest()[:16]
        mods = sorted({g["unit"].split(":", 1)[0] for g in uniq})
        db.execute("insert into family values(?,?,?,?,?,?)",
                   (h, len(shp), len(uniq), openb, ",".join(mods), json.dumps(uniq)))
        out.append((openb, len(uniq), len(shp), h, uniq, mods))
    db.commit()

    out.sort(key=lambda x: (-x[0], -x[1]))
    print(f"objects read: {len(rows) - missing} of {len(rows)} ({missing} without a retail object)")
    print(f"clone families with >= {args.min_open} open units: {len(out)}; "
          f"open units {sum(x[1] for x in out):,}; open bytes {sum(x[0] for x in out):,}")
    print()
    for openb, n, insns, h, uniq, mods in out[:args.top]:
        who = ", ".join(f"{g['unit']}({g['size']}B)" for g in uniq[:4])
        print(f"  {openb:6d} B  x{n:<2d} {insns:4d} insn  {'+'.join(mods)[:20]:20s} {h}  {who}"
              f"{' ...' if len(uniq) > 4 else ''}")
    print(f"\nwrote {OUT}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
