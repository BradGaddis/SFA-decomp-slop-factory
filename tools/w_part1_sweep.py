#!/usr/bin/env python3
"""Re-measure a big batch of (unit, source) pairs across compilers and record every result.

    python3 tools/w_part1_sweep.py --jobs w_part1 --limit 0

Input is a JSON list of {"unit": "module:unit", "src": "/path.c"} either given with
--list or read from the w_part1_sweep table's `todo` rows.  Every (unit, src,
compiler, flags) measurement lands in build/scratch/w_part1.db so a later pass can
pick the winners without recompiling.
"""
from __future__ import annotations

import argparse
import json
import multiprocessing as mp
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "build" / "scratch" / "w_part1.db"
OUT = Path("/var/tmp/w_part1/obj")

COMPILERS = ["GC/1.0", "GC/1.1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.0",
             "GC/2.5", "GC/2.6"]


def init_db() -> sqlite3.Connection:
    DB.parent.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(DB)
    conn.execute("""CREATE TABLE IF NOT EXISTS score(
        unit TEXT, src TEXT, compiler TEXT, flags TEXT, pct REAL, reloc INT,
        sections_ok INT, ts REAL, PRIMARY KEY(unit, src, compiler, flags))""")
    conn.execute("""CREATE TABLE IF NOT EXISTS todo(
        unit TEXT PRIMARY KEY, src TEXT, note TEXT)""")
    conn.commit()
    return conn


def resolve_flags(module: str, flags: list[str]) -> list[str]:
    out = list(flags)
    if module != "main" and not any(f.startswith("-sdata") for f in out):
        out += ["-sdata", "0", "-sdata2", "0"]
    if module in ("mbg0", "mbg1", "mbg2") and "-use_lmw_stmw" not in out:
        out += ["-use_lmw_stmw", "off"]
    return out


def one(job: tuple) -> tuple:
    unit, src, compiler, flags = job
    module, name = unit.split(":", 1)
    import match as M  # noqa: PLC0415
    retail = M.unit_paths(module, name)["retail"]
    if not retail.is_file():
        return (unit, src, compiler, ",".join(flags), -1.0, 0, 0)
    tag = f"{module}__{name}__{compiler.replace('/', '_')}__{abs(hash(tuple(flags))) & 0xffff:x}"
    obj = OUT / f"{tag}.o"
    ok, log, used = M.build_like_install(Path(src), obj, compiler, resolve_flags(module, flags), retail)
    if not ok:
        return (unit, src, compiler, ",".join(flags), -1.0, 0, 0)
    res = M.score(module, name, obj)
    pct = res.get("pct", 0.0)
    return (unit, src, compiler, ",".join(used), pct,
            1 if res.get("reloc_equal") else 0, 1 if pct == 100.0 else 0)


def worker_init(tmp: str) -> None:
    os.environ["MWCC_TMP"] = tmp


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--list", default="")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--compilers", default="")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--recipe", action="store_true",
                    help="also try the recipe registered in unit_mw/unit_flags")
    ap.add_argument("--phase1", action="store_true",
                    help="one measurement per unit: its registered recipe, else GC/2.6 -O4,p")
    ap.add_argument("--record", action="store_true")
    a = ap.parse_args(argv)
    conn = init_db()
    if a.list:
        pairs = json.loads(Path(a.list).read_text())
    else:
        pairs = [{"unit": u, "src": s} for u, s in
                 conn.execute("select unit, src from todo")]
    if a.limit:
        pairs = pairs[:a.limit]
    comps = [c for c in a.compilers.split(",") if c] or COMPILERS
    flag_sets = [a.flags]
    mw = json.loads((ROOT / "config/GF7E01/unit_mw.json").read_text())
    fl = json.loads((ROOT / "config/GF7E01/unit_flags.json").read_text())
    jobs = []
    for p in pairs:
        unit = p["unit"]
        name = unit.split(":", 1)[1]
        if a.phase1:
            reg = mw.get(unit) or mw.get(name) or "GC/2.6"
            regf = fl.get(unit) or fl.get(name) or ["-O4,p"]
            jobs.append((unit, p["src"], reg, regf))
        elif a.recipe:
            reg = mw.get(unit) or mw.get(name)
            regf = fl.get(unit) or fl.get(name)
            if reg:
                comps2 = [reg] + [c for c in comps if c != reg]
            else:
                comps2 = comps
            for c in comps2:
                for fs in ([regf] if regf else flag_sets):
                    jobs.append((unit, p["src"], c, fs))
        else:
            for c in comps:
                for fs in flag_sets:
                    jobs.append((unit, p["src"], c, [f for f in fs.split(",") if f]))
    print(f"{len(pairs)} pairs -> {len(jobs)} measurements", flush=True)
    done = 0
    t0 = time.time()
    with mp.get_context("spawn").Pool(a.jobs, initializer=worker_init,
                                     initargs=("/var/tmp/w_part1/tmp",)) as pool:
        for res in pool.imap_unordered(one, jobs, chunksize=1):
            conn.execute("insert or replace into score values(?,?,?,?,?,?,?,?)",
                         res + (time.time(),))
            done += 1
            if done % 25 == 0:
                conn.commit()
                print(f"  {done}/{len(jobs)} {time.time()-t0:.0f}s", flush=True)
    conn.commit()
    print("tables: score", conn.execute("select count(*) from score").fetchone()[0])
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
