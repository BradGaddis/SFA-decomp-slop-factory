#!/usr/bin/env python3
"""Find compiled objects that are *almost* an unmatched unit: same `.text` length,
a handful of differing words.

The exact object join (`w_main10_objjoin`) only finds objects whose `.text` is
already retail's. The much larger prize is the object that differs by one or two
words, because the source that produced it is usually still on disk: the diff
says exactly which line to change, and the length being equal means the body's
shape is right. That is a directed repair instead of a rewrite.

For every unmatched unit this scans the objects already on disk (the same
inventory the exact join indexed), keeps equal-length candidates and counts
differing 32-bit words. Results are ordered by distance.

    python3 tools/w_main10_nearobj.py --roots /var/tmp --db /var/tmp/w_main10/near.db
    python3 tools/w_main10_nearobj.py --roots /var/tmp --report --max-dist 2
"""
from __future__ import annotations

import argparse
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
create table if not exists near10(
  unit text, module text, text_size int, path text, dist int, nwords int,
  first_diff int, retail_words text, cand_words text,
  primary key(unit, path));
create index if not exists near10_unit on near10(unit);
"""


def text_of(obj: str) -> bytes | None:
    try:
        with open(obj, "rb") as f:
            head = f.read(52)
            if len(head) < 52 or head[:4] != b"\x7fELF" or head[4] != 1 or head[5] != 2:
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


def scan(job: dict) -> list[tuple]:
    """job: paths + {len: [(unit, module, wordtuple, words)]}"""
    out = []
    table = {k: [tuple(v) for v in vs] for k, vs in job["table"].items()}
    for p in job["paths"]:
        t = text_of(p)
        if not t or len(t) not in table:
            continue
        if len(t) % 4:
            continue
        n = len(t) // 4
        cw = struct.unpack(f">{n}I", t)
        for unit, module, rw, rtxt in table[len(t)]:
            dist = 0
            first = -1
            for i in range(n):
                if cw[i] != rw[i]:
                    dist += 1
                    if first < 0:
                        first = i
                    if dist > job["max_dist"]:
                        break
            if dist <= job["max_dist"]:
                lo = max(0, first - 2)
                hi = min(n, first + 3)
                out.append((unit, module, len(t), p, dist, n, first,
                            " ".join(f"{w:08X}" for w in rw[lo:hi]),
                            " ".join(f"{w:08X}" for w in cw[lo:hi])))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--roots", nargs="*", default=["/var/tmp"])
    ap.add_argument("--db", default="/var/tmp/w_main10/near.db")
    ap.add_argument("--module", default="main")
    ap.add_argument("--max-dist", type=int, default=2)
    ap.add_argument("--min-bytes", type=int, default=32)
    ap.add_argument("--depth", type=int, default=12)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--chunk", type=int, default=4000)
    a = ap.parse_args(argv)
    import match as M  # noqa: PLC0415
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    where = ["module=?", "status!='matched'", "text_size>=?"]
    args = [a.module, a.min_bytes]
    rows = conn.execute(f"select name, text_size from unit where {' and '.join(where)}",
                        args).fetchall()
    conn.close()
    table: dict[int, list] = {}
    for name, size in rows:
        b = M.section_bytes(ROOT / "build" / "GF7E01" / "obj" / f"{name}.o").get(".text", b"")
        if not b or len(b) % 4 or len(b) != size:
            continue
        n = len(b) // 4
        table.setdefault(len(b), []).append(
            (f"{a.module}:{name}", a.module, struct.unpack(f">{n}I", b), b))
    print(f"{sum(len(v) for v in table.values())} units over {len(table)} lengths")
    files: list[str] = []
    for root in a.roots:
        base = root.rstrip("/").count("/")
        for dirpath, dirnames, filenames in os.walk(root):
            if dirpath.count("/") - base > a.depth:
                dirnames[:] = []
                continue
            for fn in filenames:
                if fn.endswith(".o"):
                    files.append(os.path.join(dirpath, fn))
    print(f"{len(files)} objects to scan")
    out = sqlite3.connect(a.db)
    out.executescript(SCHEMA)
    chunks = []
    for i in range(0, len(files), a.chunk):
        chunks.append({"paths": files[i:i + a.chunk], "table": table,
                       "max_dist": a.max_dist})
    t0 = time.time()
    n = 0
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for i, res in enumerate(pool.map(scan, chunks, chunksize=1), 1):
            out.executemany("insert or replace into near10 values (?,?,?,?,?,?,?,?,?)", res)
            n += len(res)
            if i % 20 == 0 or i == len(chunks):
                out.commit()
                print(f"  chunk {i}/{len(chunks)} rows={n} {time.time()-t0:.0f}s", flush=True)
    out.commit()
    print(f"{n} near rows -> {a.db}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
