#!/usr/bin/env python3
"""Object join that ignores `nop` padding.

The exact join hashes `.text` bytes, so a donor object differs from retail if the
two were built with different function alignment: `-func_align 8` inserts a `nop`
where retail has none (measured on this project: mbg0:fn_19_9720 68 % with the
default alignment, 100 % with `-func_align 8`). REL modules are full of that.
Stripping `0x60000000` words from both sides makes those donors visible, and the
recipe that reproduces them is known, so a hit here is one compile from exact.

    python3 tools/w_corpus_nopjoin.py index --db /var/tmp/w_corpus/objnop.db
    python3 tools/w_corpus_nopjoin.py join  --db /var/tmp/w_corpus/objnop.db
"""
from __future__ import annotations

import argparse
import hashlib
import sqlite3
import struct
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
NOP = b"\x60\x00\x00\x00"

SCHEMA = """
create table if not exists nopidx(sha text not null, length int not null, path text not null,
  primary key(sha, length, path));
create index if not exists nopidx_sha on nopidx(sha);
"""


def stripped_text(obj: str) -> tuple[str, int] | None:
    try:
        with open(obj, "rb") as f:
            head = f.read(52)
            if len(head) < 52 or head[:4] != b"\x7fELF" or head[5] != 2:
                return None
            e_shoff, = struct.unpack(">I", head[32:36])
            e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", head[46:52])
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
                if names[name:end] == b".text":
                    f.seek(off)
                    t = f.read(size)
                    parts = [t[i:i + 4] for i in range(0, len(t), 4)]
                    kept = b"".join(p for p in parts if p != NOP)
                    return hashlib.sha1(kept).hexdigest(), len(kept)
    except (OSError, struct.error, IndexError):
        return None
    return None


def index(a) -> int:
    conn = sqlite3.connect(a.db)
    conn.executescript(SCHEMA)
    idx = sqlite3.connect(a.objdb)
    paths = [p for (p,) in idx.execute("select path from objidx")]
    known = {p for (p,) in conn.execute("select path from nopidx")}
    todo = [p for p in paths if p not in known]
    print(f"{len(paths)} objects, {len(todo)} new", flush=True)
    t0 = time.time()
    n = 0
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for p, r in zip(todo, pool.map(stripped_text, todo, chunksize=200)):
            if r:
                conn.execute("insert or ignore into nopidx values (?,?,?)", (r[0], r[1], p))
                n += 1
                if n % 100000 == 0:
                    conn.commit()
                    print(f"  {n}/{len(todo)} {time.time()-t0:.0f}s", flush=True)
    conn.commit()
    print(f"indexed {n} in {time.time()-t0:.0f}s")
    return 0


def join(a) -> int:
    from w_corpus_objjoin import text_of  # noqa: PLC0415
    idx = sqlite3.connect(a.db)
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    where = ["status!='matched'"]
    args: list = []
    if a.module:
        where.append(f"module in ({','.join('?' * len(a.module))})")
        args.extend(a.module)
    units = conn.execute(f"select module,name,text_size from unit where {' and '.join(where)}",
                         args).fetchall()
    conn.close()
    out = sqlite3.connect(a.out)
    out.executescript(
        "create table if not exists nophit(unit text, module text, text_size int, path text,"
        " nlen int, primary key(unit, path));")
    n = 0
    units_hit: set[str] = set()
    for module, name, sz in units:
        rp = ROOT / "build" / "GF7E01" / ("obj" if module == "main" else f"{module}/obj") / f"{name}.o"
        if not rp.is_file():
            continue
        r = stripped_text(str(rp))
        if not r:
            continue
        sha, nlen = r
        for (p,) in idx.execute("select path from nopidx where sha=? and length=?", (sha, nlen)):
            if p == str(rp):
                continue
            out.execute("insert or ignore into nophit values (?,?,?,?,?)",
                        (f"{module}:{name}", module, sz, p, nlen))
            n += 1
            units_hit.add(f"{module}:{name}")
    out.commit()
    print(f"{n} nop-insensitive hits over {len(units_hit)} units")
    for r in out.execute("select module,count(distinct unit),count(*) from nophit group by module "
                         "order by 2 desc"):
        print("  ", r)
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["index", "join"])
    ap.add_argument("--db", default="/var/tmp/w_corpus/objnop.db")
    ap.add_argument("--objdb", default="/var/tmp/w_corpus/obj.db")
    ap.add_argument("--out", default="/var/tmp/w_corpus/nopjoin.db")
    ap.add_argument("--module", action="append", default=[])
    ap.add_argument("--jobs", type=int, default=12)
    a = ap.parse_args(argv)
    return index(a) if a.cmd == "index" else join(a)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
