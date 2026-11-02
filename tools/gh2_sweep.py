#!/usr/bin/env python3
"""Compiler/flag sweep over repaired Ghidra bodies.

Compiler choice is per-region and cheap to test (one mwcc invocation is tens of
milliseconds), so every candidate body is measured against the whole matrix the
project has found useful instead of being judged under one recipe.  The matrix
is the requested one plus the two levers that decided earlier waves:

    GC/1.0  GC/1.2.5n  GC/1.3  GC/2.6  GC/3.0a3
    x  -O4,p  |  -O4,p -opt nocse  |  -O4,p -opt nopeephole
    + -O4,s -use_lmw_stmw off for units whose retail prologue is the
      _savegpr_ family

Results go to `gh2_sweep`; the winning recipe is what a manifest carries.
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import gh2_remedy as R  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
COMPILERS = ["GC/1.0", "GC/1.2.5n", "GC/1.3", "GC/2.6", "GC/3.0a3"]
FLAGS = [["-O4,p"], ["-O4,p", "-opt", "nocse"], ["-O4,p", "-opt", "nopeephole"]]

SCHEMA = """
CREATE TABLE IF NOT EXISTS gh2_sweep (
    module TEXT, unit TEXT, compiler TEXT, flags TEXT,
    pct REAL, ok INTEGER, reloc INTEGER, extra TEXT, err TEXT, ts REAL,
    PRIMARY KEY (module, unit, compiler, flags));
"""


def savepr(unit: str) -> bool:
    """Does the retail unit use the shared-save prologue?"""
    p = ROOT / "build" / "GF7E01" / "asm" / f"{unit}.s"
    if not p.is_file():
        return False
    return "_savegpr_" in p.read_text(errors="replace")


def attempt(module: str, unit: str, src: Path, retail: Path, out: Path,
            compiler: str, flags: list[str]) -> dict:
    obj = out / f"{unit}.{compiler.replace('/', '_')}.{abs(hash(tuple(flags)))}.o"
    ok, log, used = M.build_like_install(src, obj, compiler,
                                         M.with_module_flags(module, flags), retail)
    row = {"module": module, "unit": unit, "compiler": compiler,
           "flags": " ".join(flags), "pct": 0.0, "ok": 0, "reloc": 0,
           "extra": "[]", "err": "", "ts": time.time()}
    if not ok:
        row["err"] = (log.strip().splitlines() or ["?"])[-1][:200]
        return row
    for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
        script = ROOT / "tools" / tool
        if not script.is_file():
            continue
        argv = [sys.executable, str(script), str(obj)]
        if tool != "autopost.py":
            argv.append(str(retail))
        subprocess.run(argv, cwd=ROOT, capture_output=True, check=False)
    sc = M.score(module, unit, obj, retail)
    if not sc.get("reloc_equal"):
        from gh2_atlas import derive_extab_pairs  # noqa: PLC0415
        pairs = derive_extab_pairs(obj, retail) or M.extab_rename_pairs(
            module, unit.split(":")[-1], obj)
        if pairs:
            subprocess.run([sys.executable, str(ROOT / "tools" / "extab_rename.py"),
                            str(obj), *pairs], capture_output=True, check=False)
            sc = M.score(module, unit, obj, retail)
    row.update(pct=float(sc.get("pct") or 0.0), ok=int(bool(sc.get("ok"))),
               reloc=int(bool(sc.get("reloc_equal"))),
               extra=json.dumps(sc.get("extra_sections") or []))
    return row


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--src-dir", default="/var/tmp/w_gh2/atlas/fixed")
    ap.add_argument("--out", default="/var/tmp/w_gh2/sweep")
    ap.add_argument("--min-pct", type=float, default=30.0)
    ap.add_argument("--compilers", default=",".join(COMPILERS))
    ap.add_argument("--quick", action="store_true",
                    help="two recipes per compiler instead of three; for sweeping "
                         "the whole population rather than a shortlist")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--only", default="")
    a = ap.parse_args(argv)
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(out / "tmp"))
    conn = sqlite3.connect(DB, timeout=60)
    conn.execute("PRAGMA busy_timeout=60000")
    conn.executescript(SCHEMA)
    rows = list(conn.execute(
        "SELECT module, unit, src FROM gh2_atlas WHERE built=1 AND gh_pct>=? "
        "ORDER BY gh_pct DESC", (a.min_pct,)))
    if a.only:
        keep = set(a.only.split(","))
        rows = [r for r in rows if r[1] in keep]
    jobs = []
    for module, unit, src in rows:
        src = Path(src)
        retail = M.unit_paths(module, unit)["retail"]
        if not src.is_file() or not retail.is_file():
            continue
        grid = list(FLAGS)
        if a.quick:
            grid = grid[:2]
        if savepr(unit):
            grid = grid + [["-O4,s", "-use_lmw_stmw", "off"]]
        for c in a.compilers.split(","):
            for f in grid:
                jobs.append((module, unit, src, retail, out, c, f))
    print(f"gh2_sweep: {len(rows)} units, {len(jobs)} compiles", flush=True)

    def run(j):
        return attempt(*j)

    t0 = time.time()
    results = []
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for row in pool.map(run, jobs):
            results.append(row)
    conn.executemany(
        "INSERT OR REPLACE INTO gh2_sweep VALUES "
        "(:module,:unit,:compiler,:flags,:pct,:ok,:reloc,:extra,:err,:ts)", results)
    conn.commit()
    best: dict[str, dict] = {}
    for r in results:
        if not r["ok"] and not r["pct"]:
            continue
        cur = best.get(r["unit"])
        if cur is None or (r["pct"], r["reloc"]) > (cur["pct"], cur["reloc"]):
            best[r["unit"]] = r
    hits = [r for r in best.values() if r["ok"] and r["reloc"] and r["extra"] == "[]"]
    print(f"gh2_sweep: {len(results)} compiles in {time.time() - t0:.0f}s, "
          f"{len(hits)} closeable")
    for h in sorted(hits, key=lambda r: -r["pct"]):
        print(f"  HIT {h['unit']}  {h['compiler']} {h['flags']}")
    Path("/var/tmp/w_gh2/sweep_hits.json").write_text(json.dumps(hits, indent=1) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
