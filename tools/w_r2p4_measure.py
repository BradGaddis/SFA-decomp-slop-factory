#!/usr/bin/env python3
"""Measure a plan of candidates through the install chain and store one row each.

A plan is a JSON list of {"unit","src","compiler","flags","tag"}. `flags` is a list.
Every candidate is judged by the install contract, not by `object_equivalent`:

  * every section present in either object has equal bytes (see unit_sections.compare)
  * .text pct is 100
  * relocations equal
  * defined text symbols equal retail's

    python3 tools/w_r2p4_measure.py --plan /var/tmp/w_r2p4/plan.json --jobs 3

Rows land in `w_r2p4_score` (unit, src, compiler, flags, pct, sections_ok, reloc_ok,
defined_ok, section_diff, bytes, cand_bytes, tag, ts). SFA_NO_RECORD=1 is forced so
workers never take the sqlite write lock.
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
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists w_r2p4_score (
  unit text, src text, compiler text, flags text,
  pct real, sections_ok int, reloc_ok int, defined_ok int,
  section_diff text, retail_bytes int, cand_bytes int, tag text, ts real,
  primary key (unit, src, compiler, flags, tag))
"""


def _defined_text(path: Path) -> list[str]:
    nm = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
    import subprocess
    if not nm.is_file() or not Path(path).is_file():
        return []
    out = subprocess.run([str(nm), "--defined-only", str(path)],
                         capture_output=True, text=True).stdout
    return sorted(line.split()[2] for line in out.splitlines()
                  if len(line.split()) >= 3 and line.split()[1] in ("T", "W"))


def measure(job: dict) -> dict:
    os.environ["SFA_NO_RECORD"] = "1"
    import match as M
    from handlers.lanes import prepare_candidate
    unit = job["unit"]
    src = job["src"]
    comp = job.get("compiler")
    flags = job.get("flags") or None
    out = {"unit": unit, "src": src, "compiler": comp,
           "flags": json.dumps(flags), "tag": job.get("tag", ""),
           "pct": 0.0, "sections_ok": 0, "reloc_ok": 0, "defined_ok": 0,
           "section_diff": "", "retail_bytes": 0, "cand_bytes": 0}
    try:
        res = prepare_candidate(unit, src, comp, flags)
    except Exception as exc:  # noqa: BLE001
        out["section_diff"] = f"error: {exc}"
        return out
    if not res.get("built"):
        out["section_diff"] = "nocompile: " + (res.get("error") or "")[-400:]
        return out
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = M.unit_paths(module, stem)["retail"]
    cand = Path(res["obj"])
    score = res.get("score") or {}
    out["pct"] = score.get("pct") or 0.0
    a = M.section_bytes(cand)
    b = M.section_bytes(retail)
    diffs = []
    for key in sorted(set(a) | set(b)):
        if a.get(key) != b.get(key):
            diffs.append(f"{key}:{len(a.get(key) or b'')}/{len(b.get(key) or b'')}")
    out["sections_ok"] = 0 if diffs else 1
    out["section_diff"] = "; ".join(diffs)
    out["reloc_ok"] = int(bool(score.get("reloc_equal")))
    want = _defined_text(retail)
    got = _defined_text(cand)
    out["defined_ok"] = int(not want or got == want)
    if not out["defined_ok"]:
        diffs.append(f"syms {got}!={want}")
        out["section_diff"] = "; ".join(diffs)
    tb = b.get(".text") or b""
    cb = a.get(".text") or b""
    out["retail_bytes"] = len(tb)
    out["cand_bytes"] = len(cb)
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--plan", required=True)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--only-unit", default="")
    a = ap.parse_args(argv)
    plan = json.loads(Path(a.plan).read_text())
    if a.only_unit:
        plan = [p for p in plan if p["unit"] == a.only_unit]
    t0 = time.time()
    rows = []
    conn = sqlite3.connect(DB, timeout=180)
    conn.execute(SCHEMA)

    def store(batch):
        ts = time.time()
        conn.executemany(
            "insert or replace into w_r2p4_score values (?,?,?,?,?,?,?,?,?,?,?,?,?)",
            [(r["unit"], r["src"], r["compiler"], r["flags"], r["pct"], r["sections_ok"],
              r["reloc_ok"], r["defined_ok"], r["section_diff"], r["retail_bytes"],
              r["cand_bytes"], r["tag"], ts) for r in batch])
        conn.commit()

    if a.jobs <= 1:
        for job in plan:
            rows.append(measure(job))
    else:
        # Commit as the pool drains. A 5000-compile run that loses its rows to a lock at
        # the end costs the whole sweep; a periodic commit costs one transaction per 100.
        with mp.Pool(a.jobs) as pool:
            for i, row in enumerate(pool.imap_unordered(measure, plan, chunksize=1), 1):
                rows.append(row)
                if i % 100 == 0:
                    store(rows[-100:])
                    print(f"  {i}/{len(plan)} {time.time()-t0:.0f}s", flush=True)
    store(rows[-(len(rows) % 100 or 100):] if rows else [])
    conn.close()
    ok = [r for r in rows if r["sections_ok"] and r["reloc_ok"] and r["defined_ok"]
          and r["pct"] >= 99.999]
    print(f"measured {len(rows)} in {time.time()-t0:.0f}s; exact {len(ok)}")
    for r in ok:
        print(f"  EXACT {r['unit']} {r['compiler']} {r['flags']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
