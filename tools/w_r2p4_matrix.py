#!/usr/bin/env python3
"""Second-stage recipe sweep: a source against many compilers and flag sets, best of.

The first stage is the mandated ladder (registered -> GC/2.6 -> GC/1.2.5n -> GC/1.3 ->
GC/1.3.2). This stage exists for sources that came within a few words there: it widens the
compiler set and the flag axes that are known to move codegen (propagation, cse, scheduling,
the -O level, extab).

    python3 tools/w_r2p4_matrix.py --plan /var/tmp/w_r2p4/near.json --jobs 3 --tag matrix

A plan row is {"unit","src"}. Rows land in `w_r2p4_score` under the given tag, and only
combinations not already stored are compiled, so re-running a plan is free.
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
sys.path.insert(0, str(ROOT / "tools" / "mcp" / "handlers"))

DB = ROOT / "scratch" / "data" / "project.db"

COMPILERS = ["GC/1.0", "GC/1.1", "GC/1.2.5", "GC/1.2.5n", "GC/1.3", "GC/1.3.2",
             "GC/2.0", "GC/2.5", "GC/2.6", "GC/2.7", "GC/3.0a3", "GC/3.0a5.2"]

FLAGSETS = [
    ["-O4,p"],
    ["-O3,p"],
    ["-O2,p"],
    ["-O4,p", "-opt", "nopropagation"],
    ["-O4,p", "-opt", "nocse"],
    ["-O4,p", "-opt", "noloop"],
    ["-O4,p", "-schedule", "off"],
    ["-Os"],
    ["-O4,p", "-Cpp_exceptions", "on"],
    ["-O3,p", "-Cpp_exceptions", "on"],
]


def _defined_text(path: Path) -> list[str]:
    import subprocess
    nm = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
    if not nm.is_file() or not Path(path).is_file():
        return []
    out = subprocess.run([str(nm), "--defined-only", str(path)],
                         capture_output=True, text=True).stdout
    return sorted(line.split()[2] for line in out.splitlines()
                  if len(line.split()) >= 3 and line.split()[1] in ("T", "W"))


def measure(job: dict) -> dict:
    os.environ["SFA_NO_RECORD"] = "1"
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import match as M
    from handlers.lanes import prepare_candidate
    unit, src = job["unit"], job["src"]
    out = {"unit": unit, "src": src, "compiler": job["compiler"],
           "flags": json.dumps(job["flags"]), "tag": job["tag"],
           "pct": 0.0, "sections_ok": 0, "reloc_ok": 0, "defined_ok": 0,
           "section_diff": "", "retail_bytes": 0, "cand_bytes": 0}
    try:
        res = prepare_candidate(unit, src, job["compiler"], job["flags"])
    except Exception as exc:  # noqa: BLE001
        out["section_diff"] = f"error: {exc}"
        return out
    if not res.get("built"):
        out["section_diff"] = "nocompile"
        return out
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = M.unit_paths(module, stem)["retail"]
    cand = Path(res["obj"])
    sc = res.get("score") or {}
    out["pct"] = sc.get("pct") or 0.0
    a, b = M.section_bytes(cand), M.section_bytes(retail)
    diffs = [f"{k}:{len(a.get(k) or b'')}/{len(b.get(k) or b'')}"
             for k in sorted(set(a) | set(b)) if a.get(k) != b.get(k)]
    out["sections_ok"] = 0 if diffs else 1
    out["reloc_ok"] = int(bool(sc.get("reloc_equal")))
    want = _defined_text(retail)
    out["defined_ok"] = int(not want or _defined_text(cand) == want)
    out["section_diff"] = "; ".join(diffs)
    out["retail_bytes"] = len(b.get(".text") or b"")
    out["cand_bytes"] = len(a.get(".text") or b"")
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--plan", required=True)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--tag", default="matrix")
    ap.add_argument("--compilers", default="")
    a = ap.parse_args(argv)
    comps = a.compilers.split(",") if a.compilers else COMPILERS
    plan = json.loads(Path(a.plan).read_text())
    conn = sqlite3.connect(DB, timeout=180)
    conn.execute("""create table if not exists w_r2p4_score (
      unit text, src text, compiler text, flags text,
      pct real, sections_ok int, reloc_ok int, defined_ok int,
      section_diff text, retail_bytes int, cand_bytes int, tag text, ts real,
      primary key (unit, src, compiler, flags, tag))""")
    seen = {(u, s, c, f) for u, s, c, f in conn.execute(
        "select unit,src,compiler,flags from w_r2p4_score where tag=?", (a.tag,))}
    jobs = []
    for row in plan:
        for c in comps:
            for f in FLAGSETS:
                k = (row["unit"], row["src"], c, json.dumps(f))
                if k in seen:
                    continue
                jobs.append({"unit": row["unit"], "src": row["src"], "compiler": c,
                             "flags": f, "tag": a.tag})
    print(f"{len(jobs)} compiles over {len(plan)} units", flush=True)
    t0 = time.time()
    n = 0
    best: dict[str, float] = {}
    with mp.Pool(a.jobs) as pool:
        for r in pool.imap_unordered(measure, jobs, chunksize=1):
            n += 1
            conn.execute(
                "insert or replace into w_r2p4_score values (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                (r["unit"], r["src"], r["compiler"], r["flags"], r["pct"], r["sections_ok"],
                 r["reloc_ok"], r["defined_ok"], r["section_diff"], r["retail_bytes"],
                 r["cand_bytes"], r["tag"], time.time()))
            best[r["unit"]] = max(best.get(r["unit"], 0.0), r["pct"])
            if n % 50 == 0:
                conn.commit()
                print(f"  {n}/{len(jobs)} {time.time()-t0:.0f}s", flush=True)
    conn.commit()
    print(f"done {n} in {time.time()-t0:.0f}s")
    print(f"units at 100 pct: {sum(1 for v in best.values() if v >= 99.999)}")
    for u, v in sorted(best.items(), key=lambda kv: -kv[1])[:40]:
        print(f"  {v:6.2f} {u}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
