#!/usr/bin/env python3
"""Phase 2: near-object join. Find objects with the unit's `.text` length that differ
in a handful of words, then recover the source that produced them.

The exact join only keeps objects whose `.text` is already equal. A wave that
scored 99 % leaves an object that differs in one or two words, and that object is
the cheapest repair target there is: the source is next to it, the body is right,
and only a flag/declaration difference remains.

    python3 tools/w_corpus_nearjoin.py --max-diff 6 --jobs 12
"""
from __future__ import annotations

import argparse
import hashlib
import os
import sqlite3
import struct
import sys
import time
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"


def sections(obj: str) -> dict[str, tuple[int, int]]:
    out: dict[str, tuple[int, int]] = {}
    try:
        with open(obj, "rb") as f:
            head = f.read(52)
            if len(head) < 52 or head[:4] != b"\x7fELF" or head[5] != 2:
                return out
            e_shoff, = struct.unpack(">I", head[32:36])
            e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", head[46:52])
            if not e_shoff or not e_shnum:
                return out
            f.seek(e_shoff)
            sh = f.read(e_shentsize * e_shnum)
            secs = []
            for i in range(e_shnum):
                o = i * e_shentsize
                name, typ, flags, addr, off, size = struct.unpack(">IIIIII", sh[o:o + 24])
                secs.append((name, off, size))
            strtab_off, strtab_size = secs[e_shstrndx][1], secs[e_shstrndx][2]
            f.seek(strtab_off)
            names = f.read(strtab_size)
            for name, off, size in secs:
                end = names.find(b"\0", name)
                out[names[name:end].decode("latin-1")] = (off, size)
    except (OSError, struct.error, IndexError, UnicodeDecodeError):
        pass
    return out


def load(args: tuple[str, int]) -> tuple[str, bytes, bool] | None:
    path, _ = args
    secs = sections(path)
    if ".note.split" in secs:
        return None
    off, size = secs.get(".text", (0, 0))
    try:
        with open(path, "rb") as f:
            f.seek(off)
            return path, f.read(size), True
    except OSError:
        return None


def worddiff(a: bytes, b: bytes) -> int:
    n = 0
    for i in range(0, min(len(a), len(b)), 4):
        if a[i:i + 4] != b[i:i + 4]:
            n += 1
            if n > 4:
                break
    return n


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--objdb", default="/var/tmp/w_corpus/obj.db")
    ap.add_argument("--out", default="/var/tmp/w_corpus/near.db")
    ap.add_argument("--max-diff", type=int, default=6)
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--module", action="append", default=[])
    a = ap.parse_args(argv)
    from w_corpus_objjoin import text_of  # noqa: PLC0415
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    where = ["status!='matched'"]
    args: list = []
    if a.module:
        where.append(f"module in ({','.join('?' * len(a.module))})")
        args.extend(a.module)
    units = conn.execute(f"select module, name, text_size from unit where "
                         f"{' and '.join(where)}", args).fetchall()
    retail: dict[tuple[str, str], bytes] = {}
    lengths: dict[int, list[tuple[str, str]]] = defaultdict(list)
    for m, n, sz in units:
        t = text_of(ROOT / "build" / "GF7E01" /
                    ("obj" if m == "main" else f"{m}/obj") / f"{n}.o")
        if t is None:
            continue
        retail[(m, n)] = t
        lengths[len(t)].append((m, n))
    print(f"{len(retail)} units over {len(lengths)} distinct lengths", flush=True)
    idx = sqlite3.connect(a.objdb)
    # candidates: one path per (length, sha)
    seen: set[tuple[int, str]] = set()
    want: list[tuple[str, int]] = []
    for ln in lengths:
        for sha, p in idx.execute("select sha, path from objidx where length=?", (ln,)):
            if (ln, sha) in seen:
                continue
            seen.add((ln, sha))
            want.append((p, ln))
    print(f"{len(want)} distinct candidate objects to load", flush=True)
    t0 = time.time()
    by_len: dict[int, list[tuple[str, bytes]]] = defaultdict(list)
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(load, want, chunksize=200):
            if r:
                p, t, _ = r
                by_len[len(t)].append((p, t))
    print(f"loaded in {time.time()-t0:.0f}s", flush=True)
    out = sqlite3.connect(a.out)
    out.executescript(
        "create table if not exists near(unit text, module text, text_size int, path text,"
        " diff int, first_off int, primary key(unit, path));")
    n = 0
    units_hit = set()
    for (m, name), t in retail.items():
        for p, c in by_len.get(len(t), []):
            if c == t:
                continue
            d = worddiff(t, c)
            if d > a.max_diff:
                continue
            off = next((i * 4 for i in range(len(t) // 4)
                        if t[i * 4:i * 4 + 4] != c[i * 4:i * 4 + 4]), None)
            out.execute("insert or ignore into near values (?,?,?,?,?,?)",
                        (f"{m}:{name}", m, len(t), p, d, off))
            n += 1
            units_hit.add(f"{m}:{name}")
    out.commit()
    print(f"{n} near hits over {len(units_hit)} units -> {a.out}")
    for r in out.execute("select module,count(distinct unit),count(*) from near group by module "
                         "order by 2 desc"):
        print("  ", r)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
