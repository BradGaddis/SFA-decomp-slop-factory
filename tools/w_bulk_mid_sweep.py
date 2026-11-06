#!/usr/bin/env python3
"""Bulk recipe sweep: every stored body of the 257-512 B slice through the MWCC matrix.

The band's bodies were scored at whatever recipe the lane that produced them happened to
use - usually `GC/2.6` at `-O4,p`. But a body is exact or not *for a recipe*, and the
shipped unit_flags show 4706 units carry per-unit flags. A stored body that measures 40 %
under -O4 can be byte-exact under -O1 (w_foldwall: `off = i` is `mr` at -O1 and `li` at
-O4). No wave has run the full lattice over this band: w_smallband ran 160 cells on five
units, not 32 cells on 746.

For each unit the best stored body (from `w_cand_src`, then the wave's own `--src-dir`) is
compiled for every cell and scored with `match.score` after the module's real addressing
mode (`with_module_flags`). A cell that is exact is saved immediately - body, compiler and
flags - to `sweep_hit`, so a later phase installs it instead of re-deriving it.

    python3 tools/w_bulk_mid_sweep.py --jobs 12
    python3 tools/w_bulk_mid_sweep.py --report
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WDB = ROOT / "scratch" / "work" / "w_bulk_mid" / "slice.db"
WORK = ROOT / "scratch" / "work" / "w_bulk_mid" / "sweep"
TMP = WORK / "tmp"

COMPILERS = ["GC/1.0", "GC/1.1", "GC/1.1p1", "GC/1.2.5", "GC/1.2.5n", "GC/1.3",
             "GC/1.3.2", "GC/1.3.2r", "GC/2.0", "GC/2.0p1", "GC/2.5", "GC/2.6",
             "GC/2.7", "GC/3.0a3", "GC/3.0a5"]
OPTS = ["-O4,p", "-O3,p", "-O2,p", "-O1,p"]


def cells() -> list[tuple[str, list[str]]]:
    out = []
    for c in COMPILERS:
        for o in OPTS:
            for exc in ("on", "off"):
                out.append((c, [o, "-Cpp_exceptions", exc]))
    return out


SCHEMA = """
create table if not exists sweep_cell(
  unit text, compiler text, flags text, pct real, ok int, extra text, ts real,
  primary key(unit, compiler, flags));
create table if not exists sweep_hit(
  unit text, module text, src text, compiler text, flags text, pct real, ts real,
  primary key(unit));
create table if not exists sweep_state(unit text primary key, cells int, best real,
  best_compiler text, best_flags text, note text, ts real);
"""


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.execute("pragma journal_mode=wal")
    return c


def load_bodies(c: sqlite3.Connection, uid: str, src_dir: Path | None):
    out = []
    for src, comp, flags in c.execute(
            "select src, compiler, flags from w_cand_src where unit=? "
            "order by pct desc, ts desc limit 2", (uid,)):
        out.append((src, comp, flags))
    if src_dir and src_dir.is_dir():
        stem = uid.split(":")[-1]
        for p in sorted(src_dir.glob(f"{stem}*.c*")):
            out.append((p.read_text(errors="replace"), "", ""))
    return out[:2]


def score_one(unit: str, module: str, text: str, suffix: str,
              compiler: str, flags: list[str]) -> dict:
    d = TMP / f"{abs(hash((unit, compiler, tuple(flags)))) % 10**12}"
    d.mkdir(parents=True, exist_ok=True)
    cpath = d / f"u{suffix}"
    cpath.write_text(text)
    obj = d / "u.o"
    full = M.with_module_flags(module, flags)
    ok, log = M.build(cpath, obj, compiler, full)
    if not ok:
        return {"ok": False, "pct": 0.0, "why": log[-300:], "flags": " ".join(full)}
    r = M.score(module, unit.split(":")[-1], obj)
    r["compiler"] = compiler
    r["flags"] = " ".join(full)
    return r


def work(row, cands):
    module, unit, _ = row
    uid = f"{module}:{unit}"
    if not cands:
        return uid, 0, None, []
    results = []
    best = None
    n = 0
    for text, _comp, _flags in cands[:1]:
        suffix = ".cp" if 'extern "C"' in text else ".c"
        for compiler, flags in cells():
            n += 1
            r = score_one(uid, module, text, suffix, compiler, flags)
            pct = r.get("pct", 0.0)
            results.append((uid, compiler, r.get("flags", " ".join(flags)), pct,
                            1 if r.get("ok") else 0,
                            json.dumps({"diff": r.get("sections", {})})[:200]))
            if r.get("ok"):
                return uid, n, (compiler, r.get("flags", ""), pct), results
            if best is None or pct > best[2]:
                best = (compiler, r.get("flags", ""), pct)
    return uid, n, best, results


def run(args) -> int:
    c = conn()
    c.executescript(SCHEMA)
    c.commit()
    s = sqlite3.connect(WDB)
    rows = s.execute("select module, unit, bytes from slice order by bytes").fetchall()
    if args.unit:
        rows = [r for r in rows if r[0] + ":" + r[1] == args.unit]
    if args.offset:
        rows = rows[args.offset:]
    if args.limit:
        rows = rows[:args.limit]
    src_dir = Path(args.src_dir) if args.src_dir else None
    pre = {r[0] + ":" + r[1]: load_bodies(c, r[0] + ":" + r[1], src_dir) for r in rows}
    print(f"{len(rows)} units x {len(cells())} cells", flush=True)
    TMP.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(TMP / "wibo"))
    hits = done = 0
    t0 = time.time()
    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        futs = {ex.submit(work, r, pre[r[0] + ":" + r[1]]): r for r in rows}
        for f in as_completed(futs):
            row = futs[f]
            uid = row[0] + ":" + row[1]
            try:
                uid, n, best, results = f.result()
            except Exception as e:
                print("ERR", row, e, flush=True)
                continue
            done += 1
            for r in results:
                if r[3] < 50 and not r[4]:
                    continue
                c.execute("insert or replace into sweep_cell values(?,?,?,?,?,?,?)",
                          (*r, time.time()))
            if best and best[2] >= 99.9:
                hits += 1
                text = pre[uid][0][0] if pre[uid] else ""
                c.execute("insert or replace into sweep_hit values(?,?,?,?,?,?,?)",
                          (uid, row[0], text, best[0], best[1], best[2], time.time()))
                print(f"HIT {uid} {best[0]} {best[1]}", flush=True)
            c.execute("insert or replace into sweep_state values(?,?,?,?,?,?,?)",
                      (uid, n, best[2] if best else 0, best[0] if best else "",
                       (best[1] or "") if best else "", "", time.time()))
            c.commit()
            if done % 25 == 0:
                print(f"  {done}/{len(rows)} {time.time()-t0:.0f}s hits={hits}", flush=True)
    print(f"done {done} units hits={hits} in {time.time()-t0:.0f}s", flush=True)
    return 0


def report() -> int:
    c = conn()
    print("cells", c.execute("select count(*) from sweep_cell").fetchone()[0])
    print("hits ", c.execute("select count(*) from sweep_hit").fetchone()[0])
    for r in c.execute("select case when best>=99.9 then 'exact' when best>=95 then '95-99' "
                       "when best>=75 then '75-95' when best>0 then '0-75' else '0' end k, "
                       "count(*) from sweep_state group by k order by 2 desc"):
        print(r)
    for r in c.execute("select unit, best, best_compiler, best_flags from sweep_state "
                       "order by best desc limit 25"):
        print(r)
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--offset", type=int, default=0)
    ap.add_argument("--unit")
    ap.add_argument("--src-dir")
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args()
    if a.report:
        return report()
    return run(a)


if __name__ == "__main__":
    raise SystemExit(main())
