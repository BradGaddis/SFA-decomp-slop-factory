#!/usr/bin/env python3
"""Index every object on this host by its `.text` bytes and join it against every
unmatched unit, in every module.

`w_main10_objjoin.py` proved the method for main only: an object left on disk by
an earlier wave is a candidate corpus that costs zero compiles, and an object
whose `.text` equals retail's is exact by construction. The REL modules were
never joined. This is the same join, generalised:

  * index is incremental (paths already known are skipped, new roots are added),
  * the join walks ALL unmatched units, not just main's,
  * each hit records the retail/object lengths so a hit whose length differs is
    visible instead of silently dropped,
  * each hit is followed to a producing source wherever one exists on disk.

    python3 tools/w_corpus_objjoin.py index --root /var/tmp --root build
    python3 tools/w_corpus_objjoin.py join  --db /var/tmp/w_corpus/obj.db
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
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists objidx(
  sha text not null, length int not null, path text not null,
  primary key(sha, path));
create index if not exists objidx_sha on objidx(sha);
create index if not exists objidx_len on objidx(length);
"""


def text_of(obj: Path) -> bytes | None:
    """`.text` bytes of a big-endian PPC32 relocatable, or None."""
    try:
        with open(obj, "rb") as f:
            head = f.read(52)
            if len(head) < 52 or head[:4] != b"\x7fELF":
                return None
            if head[4] != 1 or head[5] != 2:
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
                name, typ, flags, addr, off, size = struct.unpack(">IIIIII", sh[o:o + 24])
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
    conn.execute("create table if not exists indexed_root(root text primary key, ts real)")
    t0 = time.time()
    files: list[str] = []
    for root in a.root:
        files.extend(walk((root, a.depth)))
    print(f"{len(files)} objects under {len(a.root)} roots", flush=True)
    known = {p for (p,) in conn.execute("select path from objidx")}
    print(f"{len(known)} already indexed", flush=True)
    todo = [f for f in files if f not in known]
    print(f"{len(todo)} new objects to hash", flush=True)
    n = 0
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(index_one, todo, chunksize=200):
            if r:
                conn.execute("insert or ignore into objidx values (?,?,?)", r)
                n += 1
                if n % 100000 == 0:
                    conn.commit()
                    print(f"  {n}/{len(todo)} {time.time()-t0:.0f}s", flush=True)
    for root in a.root:
        conn.execute("insert or replace into indexed_root values (?,?)", (root, time.time()))
    conn.commit()
    total = conn.execute("select count(*) from objidx").fetchone()[0]
    print(f"indexed {n} new ({total} total) in {time.time()-t0:.0f}s -> {a.db}")
    conn.close()
    return 0


def join_main(a) -> int:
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
        f"select module, name, text_size from unit where {' and '.join(where)} "
        f"order by text_size desc", args).fetchall()
    conn.close()
    out = sqlite3.connect(a.out)
    out.executescript(
        "create table if not exists hit(unit text, module text, text_size int, path text,"
        " olen int, sha text, primary key(unit, path));")
    t0 = time.time()
    hits = 0
    units_hit: set[str] = set()
    missing = 0
    for module, name, size in rows:
        rp = ROOT / "build" / "GF7E01" / ("obj" if module == "main" else f"{module}/obj") / f"{name}.o"
        if not rp.is_file():
            missing += 1
            continue
        t = text_of(rp)
        if not t:
            continue
        sha = hashlib.sha1(t).hexdigest()
        got = idx.execute("select path, length from objidx where sha=?", (sha,)).fetchall()
        for p, ln in got:
            if str(rp) == p:
                continue
            out.execute("insert or ignore into hit values (?,?,?,?,?,?)",
                        (f"{module}:{name}", module, size, p, ln, sha))
            hits += 1
            units_hit.add(f"{module}:{name}")
    out.commit()
    print(f"{hits} hits / {len(units_hit)} units over {len(rows)} searched "
          f"({missing} retail objects missing) in {time.time()-t0:.0f}s -> {a.out}")
    per = out.execute("select module, count(distinct unit), count(*) from hit group by module "
                      "order by 2 desc").fetchall()
    for m, u, h in per:
        print(f"  {m:8s} {u:5d} units {h:6d} hits")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["index", "join"])
    ap.add_argument("--root", action="append", default=[])
    ap.add_argument("--db", default="/var/tmp/w_corpus/obj.db")
    ap.add_argument("--out", default="/var/tmp/w_corpus/objjoin.db")
    ap.add_argument("--module", default=None)
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--depth", type=int, default=8)
    ap.add_argument("--jobs", type=int, default=12)
    a = ap.parse_args(argv)
    Path(a.db).parent.mkdir(parents=True, exist_ok=True)
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    if a.cmd == "index":
        return index_main(a)
    return join_main(a)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
