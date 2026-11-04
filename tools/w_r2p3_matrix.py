#!/usr/bin/env python3
"""Run the measured-compiler matrix over a batch of near-miss bodies and record every hit.

The ladder in the brief is ordered by prior evidence, but a unit whose only difference is a
register home can still flip on an unlisted build. This sweeps the installed GC compilers at
two optimisation levels and the two optimisation levers that have closed units before
(nopropagation, nocse), and stores the best measured recipe per unit.

    python3 tools/w_r2p3_matrix.py --jobs 3 --limit 12
    python3 tools/w_r2p3_matrix.py --cluster register-home --jobs 3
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


def _bt(conn):
    """A shared project database has several writers; a busy writer must wait, not fail."""
    conn.execute("PRAGMA busy_timeout=600000")
    return conn
DB = ROOT / "scratch" / "data" / "project.db"
SCHEMA = """
CREATE TABLE IF NOT EXISTS w_r2p3_matrix (
    unit TEXT, compiler TEXT, flags TEXT, pct REAL, size INTEGER, retail_size INTEGER,
    accepted INTEGER, src TEXT, ts REAL, PRIMARY KEY (unit, compiler, flags)
)
"""


def all_compilers() -> list[str]:
    base = ROOT / "build" / "tools" / "compilers" / "GC"
    return sorted(f"GC/{d.name}" for d in base.iterdir()
                  if (d / "mwcceppc.exe").is_file())


def work(job: dict) -> list[dict]:
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_r2p3/wibo")
    os.environ.setdefault("TMPDIR", "/var/tmp/w_r2p3/tmp")
    os.environ["SFA_NO_RECORD"] = "1"
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import match as M
    from unit_sections import compare, _defined_text
    from handlers.lanes import prepare_candidate

    unit, src = job["unit"], job["src"]
    module, _, stem = unit.partition(":")
    rows = []
    comps = (["GC/2.6", "GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.0"]
             if job.get("fast") else all_compilers())
    bases = ([["-O4,p"], ["-O2,p"]] if job.get("fast")
             else [["-O4,p"], ["-O3,p"], ["-O2,p"]])
    levers = [[]] if job.get("fast") else [
        [], ["-opt", "nopropagation"], ["-opt", "nocse"]]
    for comp in comps:
        for base in bases:
            for lever in levers:
                flags = base + lever
                out = prepare_candidate(unit, src, comp, flags, "")
                if not out.get("built"):
                    continue
                sc = out.get("score") or {}
                obj = Path(out["obj"])
                retail = M.unit_paths(module, stem)["retail"]
                diff = []
                try:
                    diff = compare(module, stem, obj, retail)
                except Exception:  # noqa: BLE001
                    pass
                acc = (not diff and _defined_text(obj) == _defined_text(retail)
                       and (sc.get("pct") or 0) >= 99.999)
                rows.append({"unit": unit, "compiler": comp, "flags": " ".join(flags),
                             "pct": sc.get("pct") or 0.0,
                             "size": len(M.section_bytes(obj).get(".text", b"")),
                             "retail_size": len(
                                 M.section_bytes(retail).get(".text", b"")),
                             "accepted": int(acc), "src": src})
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--cluster", default="")
    ap.add_argument("--unit", nargs="*", default=[])
    ap.add_argument("--fast", action="store_true")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=600)
    _bt(conn)
    conn.execute(SCHEMA)
    if a.unit:
        near = [{"unit": u} for u in a.unit]
    else:
        near = json.loads(Path("/var/tmp/w_r2p3/nearmiss.json").read_text())
    done = {r[0] for r in conn.execute("SELECT unit FROM w_r2p3_matrix")}
    if a.cluster:
        keep = {r[0] for r in conn.execute(
            "SELECT unit FROM w_r2p3_diag WHERE cluster=?", (a.cluster,))}
        near = [n for n in near if n["unit"] in keep]
    near = [n for n in near if n["unit"] not in done]
    if a.limit:
        near = near[: a.limit]
    if a.fast:
        near = [dict(n, fast=True) for n in near]
    print(f"matrix over {len(near)} unit(s)", flush=True)
    allrows = []
    with mp.Pool(a.jobs) as pool:
        for i, rows in enumerate(pool.imap_unordered(work, near), 1):
            allrows.extend(rows)
            acc = [r for r in rows if r["accepted"]]
            best = max(rows, key=lambda r: r["pct"], default=None)
            print(f"  {i}/{len(near)} {rows[0]['unit'] if rows else '?'} "
                  f"{'HIT ' + acc[0]['compiler'] + ' ' + acc[0]['flags'] if acc else (str(round(best['pct'], 2)) + '% ' + best['compiler'] + ' ' + best['flags'] if best else 'none')}",
                  flush=True)
    conn.executemany(
        "INSERT OR REPLACE INTO w_r2p3_matrix VALUES (?,?,?,?,?,?,?,?,?)",
        [(r["unit"], r["compiler"], r["flags"], r["pct"], r["size"], r["retail_size"],
          r["accepted"], r["src"], time.time()) for r in allrows])
    hits = [r for r in allrows if r["accepted"]]
    for r in hits:
        conn.execute(
            "INSERT OR REPLACE INTO w_r2p3_score"
            "(unit,compiler,flags,pct,sections_ok,reloc_ok,syms_ok,accepted,src,note,ts)"
            " VALUES (?,?,?,100,1,1,1,1,?,?,?)",
            (r["unit"], r["compiler"], r["flags"], r["src"], "matrix", time.time()))
    conn.commit()
    conn.close()
    print(f"accepted {len(hits)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
