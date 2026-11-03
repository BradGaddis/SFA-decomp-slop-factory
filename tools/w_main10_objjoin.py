#!/usr/bin/env python3
"""Join unmatched units' retail `.text` against every object already on disk.

A wave leaves its compiled objects behind (1.4 M of them under /var/tmp on this
host), and those objects are the cheapest possible candidate corpus: no compiler
runs, and an object whose `.text` equals retail's is a candidate for that unit
whatever source produced it. The previous harvests all re-*compiled* a source
corpus, so anything whose object survived but whose source was renamed, moved or
deleted was invisible.

The join is on the exact `.text` byte string plus its length: relocatable `.text`
has zeros where the relocations point, so two objects built from the same written
routine agree here even when they reference different symbols. A hit is then
verified the full way (`prepare_candidate` + section comparison) before it can be
submitted, because text equality alone is not installability.

    python3 tools/w_main10_objjoin.py --index /var/tmp /var/home/.../build/scratch
    python3 tools/w_main10_objjoin.py --join --module main --db out.db
"""
from __future__ import annotations

import argparse
import hashlib
import os
import sqlite3
import struct
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists objidx(
  sha text not null, length int not null, path text not null,
  primary key(sha, path));
create index if not exists objidx_sha on objidx(sha);
"""


def text_of(obj: Path) -> bytes | None:
    """`.text` bytes of a big-endian PPC32 relocatable, or None."""
    try:
        with open(obj, "rb") as f:
            head = f.read(52)
            if len(head) < 52 or head[:4] != b"\x7fELF":
                return None
            if head[4] != 1 or head[5] != 2:      # 32-bit, big-endian
                return None
            e_shoff, = struct.unpack(">I", head[32:36])
            e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", head[46:52])
            if not e_shoff or not e_shnum:
                return None
            f.seek(e_shoff)
            sh = f.read(e_shentsize * e_shnum)
            if len(sh) < e_shentsize * e_shnum:
                return None
            secs = []
            for i in range(e_shnum):
                o = i * e_shentsize
                name, typ, flags, addr, off, size = struct.unpack(">IIIIII", sh[o:o+24])
                secs.append((name, typ, off, size))
            strtab_off, strtab_size = secs[e_shstrndx][2], secs[e_shstrndx][3]
            f.seek(strtab_off)
            names = f.read(strtab_size)
            for name, typ, off, size in secs:
                end = names.find(b"\0", name)
                if names[name:end] == b".text":
                    f.seek(off)
                    return f.read(size)
    except (OSError, struct.error, IndexError):
        return None
    return None


def index_one(path: str) -> tuple[str, int, str] | None:
    t = text_of(Path(path))
    if not t:
        return None
    return hashlib.sha1(t).hexdigest(), len(t), path


def walk(args: tuple[str, int]) -> list[str]:
    root, depth = args
    out = []
    base = root.rstrip("/").count("/")
    for dirpath, dirnames, filenames in os.walk(root):
        if dirpath.count("/") - base > depth:
            dirnames[:] = []
            continue
        for fn in filenames:
            if fn.endswith(".o"):
                out.append(os.path.join(dirpath, fn))
    return out


def index_main(a) -> int:
    conn = sqlite3.connect(a.db)
    conn.executescript(SCHEMA)
    t0 = time.time()
    files: list[str] = []
    for root in a.index:
        files.extend(walk((root, a.depth)))
    print(f"{len(files)} objects under {len(a.index)} roots", flush=True)
    n = 0
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(index_one, files, chunksize=200):
            if r:
                conn.execute("insert or ignore into objidx values (?,?,?)", r)
                n += 1
                if n % 50000 == 0:
                    conn.commit()
                    print(f"  {n}/{len(files)} {time.time()-t0:.0f}s", flush=True)
    conn.commit()
    print(f"indexed {n} in {time.time()-t0:.0f}s -> {a.db}")
    conn.close()
    return 0


def join_main(a) -> int:
    import match as M  # noqa: PLC0415
    idx = sqlite3.connect(a.db)
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    where = ["status!='matched'"]
    args: list = []
    if a.module:
        where.append("module=?")
        args.append(a.module)
    if a.min_bytes:
        where.append("text_size>=?")
        args.append(a.min_bytes)
    rows = conn.execute(
        f"select module, name, text_size from unit where {' and '.join(where)}", args).fetchall()
    conn.close()
    out = sqlite3.connect(a.out)
    out.executescript(
        "create table if not exists hit(unit text, module text, text_size int, path text,"
        " sha text, ts real, primary key(unit, path));")
    t0 = time.time()
    hits = 0
    for module, name, size in rows:
        rp = ROOT / "build" / "GF7E01" / "obj" / f"{name}.o"
        if not rp.is_file():
            continue
        t = text_of(rp)
        if not t:
            continue
        sha = hashlib.sha1(t).hexdigest()
        got = idx.execute("select path from objidx where sha=?", (sha,)).fetchall()
        for (p,) in got:
            if str(rp) == p:
                continue
            out.execute("insert or ignore into hit values (?,?,?,?,?,?)",
                        (f"{module}:{name}", module, size, p, sha, time.time()))
            hits += 1
    out.commit()
    print(f"{hits} object-level hits over {len(rows)} units in {time.time()-t0:.0f}s -> {a.out}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--index", nargs="*", default=[])
    ap.add_argument("--join", action="store_true")
    ap.add_argument("--db", default="/var/tmp/w_main10/obj.db")
    ap.add_argument("--out", default="/var/tmp/w_main10/objjoin.db")
    ap.add_argument("--module", default="main")
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--depth", type=int, default=6)
    ap.add_argument("--jobs", type=int, default=8)
    a = ap.parse_args(argv)
    if a.index:
        index_main(a)
    if a.join:
        join_main(a)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
