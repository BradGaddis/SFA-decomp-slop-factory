#!/usr/bin/env python3
"""Filter object-join hits to real compiled candidates and find the source behind each.

The join is on `.text` bytes, which is necessary but not sufficient. Two kinds of
object pass it and must not be confused:

  * a copy of a *retail split* object (waves snapshot `build/GF7E01/obj` into
    their own trees). Its source is the dtk `.s` file, so it can never be
    installed as C. dtk marks those with a `.note.split` section; a compiled
    object has none. This is a hard discriminator, not a heuristic.
  * an object compiled from a real source. Only these are candidates, and only
    if the source still exists on disk.

Also filters `.text` length: a hit with a different length is not the unit.

    python3 tools/w_corpus_objscan.py --hits /var/tmp/w_corpus/objjoin.db \
        --out /var/tmp/w_corpus/cand.db
"""
from __future__ import annotations

import argparse
import hashlib
import os
import sqlite3
import struct
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

SRC_EXT = (".c", ".cp", ".cpp", ".cc")
SCHEMA = """
create table if not exists cand(
  unit text, module text, text_size int, obj text, sha text, compiled int,
  src text, stem text, primary key(unit, obj));
create index if not exists cand_unit on cand(unit);
create table if not exists srcidx(stem text, path text, primary key(stem, path));
create index if not exists srcidx_stem on srcidx(stem);
"""


def sections(obj: Path) -> dict[str, tuple[int, int]]:
    """name -> (offset, size) for every section."""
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


def classify(args: tuple[str, int]) -> tuple[str, bool, int]:
    """(sha, is_compiled, textlen) for one object path."""
    path, _ = args
    secs = sections(Path(path))
    off, size = secs.get(".text", (0, 0))
    try:
        with open(path, "rb") as f:
            f.seek(off)
            t = f.read(size)
    except OSError:
        return "", False, 0
    return hashlib.sha1(t).hexdigest(), ".note.split" not in secs, size


def walk_sources(root: str) -> list[tuple[str, str]]:
    out = []
    for dirpath, _dn, filenames in os.walk(root):
        for fn in filenames:
            if fn.endswith(SRC_EXT):
                stem = fn.rsplit(".", 1)[0]
                out.append((stem, os.path.join(dirpath, fn)))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--hits", default="/var/tmp/w_corpus/objjoin.db")
    ap.add_argument("--out", default="/var/tmp/w_corpus/cand.db")
    ap.add_argument("--src-root", action="append", default=[])
    ap.add_argument("--jobs", type=int, default=12)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(a.out)
    conn.executescript(SCHEMA)
    hits = sqlite3.connect(a.hits).execute(
        "select unit, module, text_size, path from hit").fetchall()
    print(f"{len(hits)} raw hits", flush=True)
    paths = sorted({p for _u, _m, _s, p in hits})
    info: dict[str, tuple[str, bool, int]] = {}
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for p, r in zip(paths, pool.map(classify, [(p, 0) for p in paths], chunksize=200)):
            info[p] = r
    n = 0
    units: set[str] = set()
    for unit, module, size, p in hits:
        sha, compiled, tl = info.get(p, ("", False, 0))
        if not compiled or tl != size:
            continue
        conn.execute("insert or ignore into cand values (?,?,?,?,?,?,?,?)",
                     (unit, module, size, p, sha, int(compiled), None, Path(p).stem))
        n += 1
        units.add(unit)
    conn.commit()
    print(f"{n} hits from compiled objects, {len(units)} units", flush=True)
    srcs: list[tuple[str, str]] = []
    for root in a.src_root:
        srcs.extend(walk_sources(root))
    print(f"{len(srcs)} sources walked", flush=True)
    for stem, path in srcs:
        conn.execute("insert or ignore into srcidx values (?,?)", (stem, path))
    conn.commit()
    # attach a source: same stem in the object's own directory first, then a global
    # stem match, then the same stem with a content-hash suffix stripped.
    for unit, obj, stem in conn.execute(
            "select unit, obj, stem from cand where src is null").fetchall():
        odir = os.path.dirname(obj)
        base = stem
        # wave object names carry a source-content hash: `<stem>__<hex>.o`
        if "__" in stem:
            base = stem.split("__", 1)[0]
        got = conn.execute("select path from srcidx where stem=? ", (base,)).fetchall()
        best = None
        for (s,) in got:
            if os.path.dirname(s) == odir:
                best = s
                break
        if best is None:
            for (s,) in got:
                if odir.split("/var/tmp/")[-1].split("/")[0] in s:
                    best = s
                    break
        if best is None and len(got) == 1:
            best = got[0][0]
        if best:
            conn.execute("update cand set src=? where unit=? and obj=?", (best, unit, obj))
    conn.commit()
    have = conn.execute("select count(distinct unit) from cand where src is not null").fetchone()[0]
    print(f"{have} units have a source")
    conn.close()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
