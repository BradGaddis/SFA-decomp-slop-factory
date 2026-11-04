#!/usr/bin/env python3
"""Re-measure the w_near90 pool through the install chain and store the truth.

A near-miss record in `wall_atlas_unit` was measured by whichever wave produced it, under
whatever flags that wave believed in. This re-measures every pooled unit under (a) the
minimal recipe `-O4,p` the installer will actually be given and (b) the record's own flag
list, and stores both, plus the section diff, so the work list is fresh and comparable.

    MWCC_TMP=/var/tmp/w_near90/tmp python3 tools/w_near90_probe.py --band a --jobs 3
"""
from __future__ import annotations

import argparse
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
OUT = Path("/var/tmp/w_near90/work/w_near90.db")

SCHEMA = """
create table if not exists probe (
  module text, unit text, src text, compiler text, flags text,
  built int, pct real, reloc_equal int, extra_sections text,
  section_diff text, text_len int, retail_len int, err text, ts real,
  primary key (module, unit, compiler, flags, src)
);
"""


def db():
    c = sqlite3.connect(OUT, timeout=120)
    c.execute("pragma journal_mode=wal")
    c.execute("pragma busy_timeout=120000")
    c.executescript(SCHEMA)
    return c


def _sections(module: str, stem: str, obj: Path, retail: Path) -> str:
    import match as M
    a, b = M.section_bytes(obj), M.section_bytes(retail)
    diffs = []
    for key in sorted(set(a) | set(b)):
        if a.get(key) != b.get(key):
            diffs.append(f"{key}:{len(a.get(key) or b'')}B/{len(b.get(key) or b'')}B")
    return ",".join(diffs)


def one(args) -> dict:
    module, unit, src, compiler, flags = args
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    t0 = time.time()
    rec = {"module": module, "unit": unit, "src": src, "compiler": compiler,
           "flags": " ".join(flags), "built": 0, "pct": None, "reloc_equal": None,
           "extra_sections": "", "section_diff": "", "text_len": 0, "retail_len": 0,
           "err": "", "ts": t0}
    try:
        out = prepare_candidate(f"{module}:{unit}", src, compiler, flags)
    except Exception as exc:  # noqa: BLE001 - a probe failure is data, not a crash
        rec["err"] = f"{type(exc).__name__}: {exc}"[-400:]
        return rec
    if not out.get("built"):
        rec["err"] = (out.get("error") or "no compile")[-400:]
        return rec
    rec["built"] = 1
    keep = Path("/var/tmp/w_near90/work/obj")
    keep.mkdir(parents=True, exist_ok=True)
    tag = "-".join(flags).replace("/", "_").replace(",", "_")
    try:
        (keep / f"{module}__{unit}__{compiler.replace('/', '_')}__{tag}.o").write_bytes(
            Path(out["obj"]).read_bytes())
    except OSError:
        pass
    sc = out.get("score") or {}
    rec["pct"] = sc.get("pct")
    rec["reloc_equal"] = 1 if sc.get("reloc_equal") else 0
    rec["extra_sections"] = json.dumps(sc.get("extra_sections"))
    rec["text_len"] = sc.get("cand_text") or 0
    rec["retail_len"] = sc.get("retail_text") or 0
    try:
        rec["section_diff"] = _sections(module, unit, Path(out["obj"]), Path(out["retail"]))
    except Exception as exc:  # noqa: BLE001
        rec["section_diff"] = f"ERR:{exc}"[-200:]
    return rec


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--band", default="a")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--unit", default="")
    ap.add_argument("--min-pct", type=float, default=0.0)
    a = ap.parse_args(argv)
    c = db()
    q = ("select module, unit, best_pct, best_src, best_flags, best_compiler from pool"
         " where band=? and src_exists=1")
    args = [a.band]
    if a.unit:
        q += " and unit=?"
        args.append(a.unit)
    if a.min_pct:
        q += " and best_pct>=?"
        args.append(a.min_pct)
    q += " order by best_pct desc, bytes"
    rows = list(c.execute(q, args))
    if a.limit:
        rows = rows[:a.limit]
    jobs = []
    for module, unit, pct, src, fl, cc in rows:
        comp = cc or "GC/1.3"
        variants = [["-O4,p"]]
        if fl and fl.strip() and fl.strip() != "-O4,p":
            variants.append(fl.split())
        for v in variants:
            jobs.append((module, unit, src, comp, v))
    print(f"{len(rows)} units, {len(jobs)} builds", flush=True)
    done = 0
    with ProcessPoolExecutor(max_workers=a.jobs) as ex:
        for rec in ex.map(one, jobs, chunksize=1):
            c.execute("insert or replace into probe values (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                      (rec["module"], rec["unit"], rec["src"], rec["compiler"],
                       rec["flags"], rec["built"], rec["pct"], rec["reloc_equal"],
                       rec["extra_sections"], rec["section_diff"], rec["text_len"],
                       rec["retail_len"], rec["err"], rec["ts"]))
            done += 1
            if done % 10 == 0:
                c.commit()
                print(f"  {done}/{len(jobs)}", flush=True)
    c.commit()
    best = list(c.execute(
        "select module, unit, max(pct) from probe where module||':'||unit in"
        " (select module||':'||unit from pool where band=?) group by module, unit"
        " order by 3 desc", (a.band,)))
    exact = [r for r in best if r[2] == 100.0]
    print(f"measured {len(best)} units; {len(exact)} at 100.00% text")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
