#!/usr/bin/env python3
"""Function-level byte join: how much of an unmatched blob is code that already
exists, byte for byte, inside a matched unit?

`fn_801BE2FC` is 17.5 KB and is a whole translation unit; a 17.5 KB function is
not something anyone writes from scratch in a wave, but a TU is normally made of
several functions, and a decomp project rebuilds the same helper bodies over and
over (the same `Vec`/list/string helper appears in dozens of TUs). If the bytes of
an unmatched unit's functions can be tiled from functions whose bytes already
appear in *matched* units, then the body is known: it is a copy of code that is
already written in `src/`, and the job is assembly, not authorship.

This measures that coverage. It does not write sources.

    python3 tools/w_corpus_tile.py --jobs 12
"""
from __future__ import annotations

import argparse
import hashlib
import sqlite3
import subprocess
import sys
import struct
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
DB = ROOT / "scratch" / "data" / "project.db"
BIN = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"


def obj_functions(obj: Path) -> list[tuple[int, int, str]]:
    """[(offset_in_text, size, name)] for FUNC symbols in .text, plus .text bytes."""
    try:
        raw = obj.read_bytes()
    except OSError:
        return []
    texts = {}
    try:
        head = raw[:52]
        if head[:4] != b"\x7fELF":
            return []
        e_shoff, = struct.unpack(">I", head[32:36])
        e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", head[46:52])
        secs = []
        for i in range(e_shnum):
            o = e_shoff + i * e_shentsize
            name, typ, flags, addr, off, size = struct.unpack(">IIIIII", raw[o:o + 24])
            secs.append((name, off, size))
        stroff, strsz = secs[e_shstrndx][1], secs[e_shstrndx][2]
        names = raw[stroff:stroff + strsz]
        for name, off, size in secs:
            end = names.find(b"\0", name)
            texts[names[name:end].decode("latin-1")] = (off, size)
    except (struct.error, IndexError):
        return []
    toff, tsize = texts.get(".text", (0, 0))
    text = raw[toff:toff + tsize]
    symoff, symsize = texts.get(".symtab", (0, 0))
    out = []
    if not symoff:
        return []
    n = symsize // 16
    for i in range(n):
        o = symoff + i * 16
        nm, val, sz, info, other, shndx = struct.unpack(">IIIBBH", raw[o:o + 16])
        typ = info & 0xF
        if typ != 2 or not sz:          # STT_FUNC with a size
            continue
        if val + sz > len(text):
            continue
        out.append((val, sz, nm))
    return out, text


def work(args: tuple[str, str, str]) -> tuple[str, list[tuple[str, int]]]:
    module, unit, status = args
    p = ROOT / "build" / "GF7E01" / ("obj" if module == "main" else f"{module}/obj") / f"{unit}.o"
    r = obj_functions(p)
    if not r:
        return (f"{module}:{unit}", [])
    funcs, text = r
    # a function smaller than 8 bytes is a thunk; no reconstruction value
    out = []
    for off, sz, nm in funcs:
        if sz < 8:
            continue
        out.append((hashlib.sha1(text[off:off + sz]).hexdigest(), sz))
    return (f"{module}:{unit}", out)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--out", default="/var/tmp/w_corpus/tile.db")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    rows = conn.execute("select module, name, status from unit").fetchall()
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        res = list(pool.map(work, rows, chunksize=20))
    known: dict[str, str] = {}
    unknown: dict[str, list[tuple[str, int, list[tuple[int, int]]]]] = {}
    for unit, funcs in res:
        module, name = unit.split(":", 1)
        st = dict(((m + ":" + n), s) for m, n, s in rows)[unit]
        if st == "matched":
            for h, sz in funcs:
                known.setdefault(h, unit)
        else:
            unknown[unit] = funcs
    print(f"{len(known)} distinct function bodies in matched units")
    out = sqlite3.connect(a.out)
    out.executescript(
        "create table if not exists tile(unit text, module text, text_size int, funcs int,"
        " known_funcs int, known_bytes int, total_bytes int, primary key(unit));")
    size = {f"{m}:{n}": sz for m, n, sz, _s in
            [(m, n, sz, s) for m, n, sz, s in
             conn.execute("select module,name,text_size,status from unit")]}
    rows2 = []
    for unit, funcs in unknown.items():
        kb = sum(sz for h, sz in funcs if h in known)
        tb = sum(sz for _h, sz in funcs)
        rows2.append((unit, unit.split(":", 1)[0], size.get(unit, 0), len(funcs),
                      sum(1 for h, _ in funcs if h in known), kb, tb))
    out.executemany("insert or replace into tile values (?,?,?,?,?,?,?)", rows2)
    out.commit()
    tot = sum(r[5] for r in rows2)
    grand = sum(r[6] for r in rows2)
    full = [r for r in rows2 if r[6] and r[5] == r[6]]
    print(f"unmatched units: {len(rows2)}; function bytes {grand}; "
          f"covered by a matched-unit body {tot} ({100.0*tot/max(grand,1):.1f}%)")
    print(f"fully tiled units: {len(full)} ({sum(r[2] for r in full)} B)")
    rows2.sort(key=lambda r: -r[5])
    for r in rows2[:15]:
        print(f"  {r[0]:28s} {r[2]:6d}B funcs={r[3]:3d} known={r[4]:3d} {r[5]}/{r[6]}B")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
