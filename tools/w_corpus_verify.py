#!/usr/bin/env python3
"""Compile every (unit, source) pair from an object-join, score it, record the class.

The join says "an object with this exact `.text` was compiled from *some* source".
This step finds the source whose compilation reproduces it under this project's
flags, and records why the ones that do not fail: text words, relocations, or a
non-text allocatable section.

    python3 tools/w_corpus_verify.py --cand /var/tmp/w_corpus/cand.db \
        --out /var/tmp/w_corpus/verify.db --jobs 4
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

SCHEMA = """
create table if not exists result(
  unit text, module text, src text, srcsha text, compiler text, flags text,
  pct real, reloc_equal int, extra_sections text, sections text, ok int,
  error text, ts real, primary key(unit, srcsha));
create index if not exists result_ok on result(ok);
create table if not exists tried(unit text, srcsha text, primary key(unit, srcsha));
"""


def _worker(args):
    unit, module, src, srcsha = args
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    try:
        out = prepare_candidate(unit, src, None, None)
    except Exception as exc:  # noqa: BLE001 - a broken candidate is a result, not a crash
        return (unit, module, src, srcsha, None, None, None, None, None, None, 0,
                f"{type(exc).__name__}: {exc}"[:600], time.time())
    if not out.get("built"):
        return (unit, module, src, srcsha, out.get("compiler"), None, None, None, None,
                None, 0, (out.get("error") or "")[-600:], time.time())
    sc = out.get("score") or {}
    return (unit, module, src, srcsha, out.get("compiler"),
            ",".join(out.get("flags") or []), sc.get("pct"),
            int(bool(sc.get("reloc_equal"))), json.dumps(sc.get("extra_sections")),
            json.dumps(sc.get("sections")), 1 if sc.get("ok") else 0,
            "", time.time())


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--cand", default="/var/tmp/w_corpus/cand.db")
    ap.add_argument("--out", default="/var/tmp/w_corpus/verify.db")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--max-per-unit", type=int, default=6)
    a = ap.parse_args(argv)
    cand = sqlite3.connect(a.cand)
    rows = cand.execute(
        "select distinct unit, module, src from cand where src is not null "
        "order by text_size desc").fetchall()
    if a.unit:
        rows = [r for r in rows if r[0] in set(a.unit)]
    conn = sqlite3.connect(a.out)
    conn.executescript(SCHEMA)
    done = {(u, s) for u, s in conn.execute("select unit, srcsha from tried")}
    # dedupe identical source bytes; a wave copies the same file into ten directories
    todo = []
    per_unit: dict[str, int] = {}
    for unit, module, src in rows:
        p = Path(src)
        try:
            sha = hashlib.sha1(p.read_bytes()).hexdigest()[:12]
        except OSError:
            continue
        key = (unit, sha)
        if key in done:
            continue
        if per_unit.get(unit, 0) >= a.max_per_unit:
            continue
        per_unit[unit] = per_unit.get(unit, 0) + 1
        todo.append((unit, module, src, sha))
    print(f"{len(todo)} (unit, source) pairs to compile over {len(per_unit)} units", flush=True)
    t0 = time.time()
    n = 0
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(_worker, todo, chunksize=1):
            conn.execute("insert or replace into result values (?,?,?,?,?,?,?,?,?,?,?,?,?)", r)
            conn.execute("insert or ignore into tried values (?,?)", (r[0], r[3]))
            n += 1
            if n % 25 == 0:
                conn.commit()
                ok = conn.execute("select count(*) from result where ok=1").fetchone()[0]
                print(f"  {n}/{len(todo)} {time.time()-t0:.0f}s ok={ok}", flush=True)
    conn.commit()
    ok = conn.execute("select count(distinct unit), count(*) from result where ok=1").fetchone()
    print(f"done in {time.time()-t0:.0f}s: {ok[1]} exact rows / {ok[0]} units")
    for r in conn.execute("select unit, module, pct, reloc_equal, error from result "
                          "where ok=0 order by pct desc limit 15"):
        print("  miss", r)
    conn.close()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
