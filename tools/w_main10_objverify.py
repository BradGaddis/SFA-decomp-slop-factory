#!/usr/bin/env python3
"""Verify object-level `.text` hits and drop the ones that are just retail copies.

`w_main10_objjoin` finds every object on disk whose `.text` equals an unmatched
unit's retail `.text`. Most of those are copies of the split objects themselves
(carve directories, rebuild audits, asm emitters), so the first job here is to
throw those away: an object whose whole file is byte-identical to
`build/GF7E01/obj/<unit>.o` is not a candidate.

What survives is a compiled object that came from some source. This tool then
finds that source (sibling `.c`, or a source named after the object's stem
anywhere under a given root), compiles it the way an install would, and only
keeps a hit that passes the full acceptance: text equal, relocations equal,
every section equal.

    python3 tools/w_main10_objverify.py --join /var/tmp/w_main10/objjoin.db \
        --db /var/tmp/w_main10/objverify.db --jobs 4
"""
from __future__ import annotations

import argparse
import hashlib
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
create table if not exists verify10(
  unit text, module text, text_size int, obj text, src text,
  retail_copy int, have_src int, built int, pct real, ok int,
  reloc int, secs int, note text, ts real,
  primary key(unit, obj));
"""


def sha(path: str) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(1 << 16), b""):
            h.update(b)
    return h.hexdigest()


def find_src(obj: str) -> str:
    p = Path(obj)
    stem = p.name[:-2]
    # w_main5 / w_repair style: <stem>__<hash>__<hash>.o
    base = stem.split("__")[0]
    cands = [p.with_suffix(".c"), p.parent / f"{stem}.c", p.parent / f"{base}.c",
             p.parent.parent / "src" / f"{base}.c",
             p.parent.parent / "src" / f"{stem}.c",
             p.parent.parent / "work" / f"{base}.c"]
    for c in cands:
        if c.is_file():
            return str(c)
    return ""


def one(job: dict) -> dict:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import match as M  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    module, name = job["unit"].split(":", 1)
    retail = ROOT / "build" / "GF7E01" / "obj" / f"{name}.o"
    rec = {**job, "retail_copy": 0, "have_src": 0, "built": 0, "pct": 0.0,
           "ok": 0, "reloc": 0, "secs": 0, "note": "", "ts": time.time()}
    try:
        if retail.is_file() and sha(str(retail)) == sha(job["obj"]):
            rec["retail_copy"] = 1
            rec["note"] = "identical to retail object"
            return rec
    except OSError:
        pass
    src = find_src(job["obj"])
    rec["src"] = src
    if not src:
        rec["note"] = "no source"
        return rec
    rec["have_src"] = 1
    try:
        out = prepare_candidate(job["unit"], src, None, None, "")
    except Exception as exc:  # noqa: BLE001
        rec["note"] = f"{type(exc).__name__}: {exc}"[:120]
        return rec
    if not out.get("built"):
        rec["note"] = "nobuild " + " ".join(
            (out.get("error") or "").strip().splitlines()[-1:])[:100]
        return rec
    s = out.get("score") or {}
    rec["built"] = 1
    rec["pct"] = s.get("pct") or 0.0
    rec["ok"] = 1 if s.get("ok") else 0
    rec["reloc"] = 1 if s.get("reloc_equal") else 0
    rec["secs"] = 1 if not (s.get("extra_sections") or []) else 0
    rec["note"] = ",".join(s.get("extra_sections") or [])
    return rec


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--join", default="/var/tmp/w_main10/objjoin.db")
    ap.add_argument("--db", default="/var/tmp/w_main10/objverify.db")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_main10/tmp")
    j = sqlite3.connect(f"file:{a.join}?mode=ro", uri=True)
    rows = j.execute("select unit, module, text_size, path from hit").fetchall()
    jobs = [{"unit": u, "module": m, "text_size": t, "obj": p} for u, m, t, p in rows]
    # de-duplicate by (unit, obj)
    seen = set()
    uniq = []
    for r in jobs:
        k = (r["unit"], r["obj"])
        if k in seen:
            continue
        seen.add(k)
        uniq.append(r)
    if a.limit:
        uniq = uniq[:a.limit]
    print(f"{len(uniq)} hit rows to verify")
    conn = sqlite3.connect(a.db)
    conn.executescript(SCHEMA)
    got = []
    t0 = time.time()
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for i, r in enumerate(pool.map(one, uniq, chunksize=4), 1):
            got.append(r)
            if i % 500 == 0:
                print(f"  {i}/{len(uniq)} {time.time()-t0:.0f}s ok={sum(g['ok'] for g in got)}",
                      flush=True)
    conn.executemany(
        "insert or replace into verify10 values (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], r["module"], r["text_size"], r["obj"], r.get("src") or "",
          r["retail_copy"], r["have_src"], r["built"], r["pct"], r["ok"], r["reloc"],
          r["secs"], r["note"], r["ts"]) for r in got])
    conn.commit()
    ok = [g for g in got if g["ok"] and g["secs"]]
    print(f"{len(ok)} exact units with all sections; wrote {a.db}")
    for g in ok:
        print(f"  {g['unit']:48s} {g['text_size']:6d}  {g['src']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
