#!/usr/bin/env python3
"""Phase 2b: repair near-miss objects with a compiler/flag ladder.

`w_corpus_nearjoin.py` finds objects whose `.text` is within a few words of a
unit's retail text. Those objects were compiled from a source that is usually
still sitting beside them (a wave's `v00073.c`, or a `<unit>.c`), and the only
thing standing between that source and exactness is a recipe the wave never
tried: `-Cpp_exceptions off`, `-func_align 8`, `-opt noloop`, `-O4,s`, or a
different compiler from the same build family.

This runs the ladder on the located source and keeps only units that pass the
installability bar (100 % text, equal relocations, no extra section).

    python3 tools/w_corpus_repair.py --near /var/tmp/w_corpus/near.db --jobs 4
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists repair(
  unit text, module text, src text, srcsha text, compiler text, flags text, pct real,
  reloc_equal int, extra_sections text, ok int, error text, ts real,
  primary key(unit, srcsha, compiler, flags));
create table if not exists tried2(unit text, srcsha text, primary key(unit, srcsha));
"""

LADDER = [
    (None, None),                                    # registered recipe / hint
    (None, ["-O4,p", "-Cpp_exceptions", "off"]),
    (None, ["-O4,p", "-opt", "noloop"]),
    (None, ["-O4,p", "-func_align", "8"]),
    ("GC/1.3", ["-O4,p"]),
    ("GC/1.3", ["-O4,p", "-func_align", "8"]),
    ("GC/1.2.5n", ["-O4,p"]),
    (None, ["-O4,s"]),
    ("GC/1.3", ["-O4,p", "-sdata", "0"]),
]


def _worker(job):
    unit, module, src, sha, comp, flags = job
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    key = (unit, module, src, sha, comp or "", ",".join(flags or []))
    try:
        out = prepare_candidate(unit, src, comp, flags)
    except Exception as exc:  # noqa: BLE001
        return key + (None, None, None, 0, f"{type(exc).__name__}: {exc}"[:300], time.time())
    if not out.get("built"):
        return key + (None, None, None, 0, (out.get("error") or "")[-400:], time.time())
    sc = out.get("score") or {}
    return key + (sc.get("pct"), int(bool(sc.get("reloc_equal"))),
                  json.dumps(sc.get("extra_sections")), 1 if sc.get("ok") else 0,
                  "", time.time())


def locate(p: str) -> str | None:
    d = os.path.dirname(p)
    stem = os.path.basename(p).rsplit(".", 1)[0]
    for cand in (stem, stem.split("__", 1)[0], stem.rsplit("_", 1)[0]):
        for ext in (".c", ".cp", ".cpp"):
            f = os.path.join(d, cand + ext)
            if os.path.isfile(f):
                return f
    return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--near", default="/var/tmp/w_corpus/near.db")
    ap.add_argument("--out", default="/var/tmp/w_corpus/repair.db")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--max-obj", type=int, default=2)
    ap.add_argument("--max-diff", type=int, default=6)
    ap.add_argument("--unit", action="append", default=[])
    a = ap.parse_args(argv)
    near = sqlite3.connect(a.near)
    conn = sqlite3.connect(a.out)
    conn.executescript(SCHEMA)
    done = {(u, s) for u, s in conn.execute("select unit, srcsha from tried2")}
    q = ("select unit, module, text_size, path, diff from near where diff<=? "
         "order by diff, text_size desc")
    rows = near.execute(q, (a.max_diff,)).fetchall()
    picked: dict[str, list[tuple[int, str, str]]] = {}
    for unit, module, sz, path, diff in rows:
        if a.unit and unit not in a.unit:
            continue
        lst = picked.setdefault(unit, [])
        if len(lst) >= a.max_obj:
            continue
        src = locate(path)
        if not src:
            continue
        lst.append((diff, path, src))
    print(f"{len(picked)} units with a located source", flush=True)
    jobs = []
    seen: set[tuple[str, str]] = set()
    for unit, lst in picked.items():
        for diff, path, src in lst:
            try:
                b = Path(src).read_bytes()
            except OSError:
                continue
            sha = hashlib.sha1(b).hexdigest()[:12]
            if (unit, sha) in done or (unit, sha) in seen:
                continue
            seen.add((unit, sha))
            module = unit.split(":", 1)[0]
            for comp, flags in LADDER:
                jobs.append((unit, module, src, sha, comp, flags))
    print(f"{len(jobs)} measurements to run", flush=True)
    t0 = time.time()
    n = 0
    hits: set[str] = set()
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(_worker, jobs, chunksize=1):
            conn.execute("insert or replace into repair values (?,?,?,?,?,?,?,?,?,?,?,?)", r)
            if r[9]:
                hits.add(r[0])
                print(f"  HIT {r[0]} {r[4]} {r[5]} ({r[2]})", flush=True)
            conn.execute("insert or ignore into tried2 values (?,?)", (r[0], r[3]))
            n += 1
            if n % 50 == 0:
                conn.commit()
                print(f"  {n}/{len(jobs)} {time.time()-t0:.0f}s hits={len(hits)}", flush=True)
    conn.commit()
    print(f"done {n} in {time.time()-t0:.0f}s, {len(hits)} exact units")
    conn.close()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
