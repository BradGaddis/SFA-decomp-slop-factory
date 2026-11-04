#!/usr/bin/env python3
"""w_rea_flagsweep: re-score near-miss bodies under the addressing-mode recipes.

`main`'s default memory model is small-data, but a large part of this image addresses its
globals absolutely (`lis`/`addi` in the retail listing, not `@sda21`).  A body that is otherwise
right then differs in every global reference, which reads as a body error and is not: it is one
missing `-sdata 0`.  The sweep also covers `-sdata2 0` (constants), `-func_align 8` (REL
alignment) and the two compilers that share this image's code generation.

    python3 tools/w_rea_flagsweep.py --from-best /var/tmp/w_rea/b128.json
    python3 tools/w_rea_flagsweep.py --unit main:fn_801AD520 --src s.c
"""
from __future__ import annotations

import argparse
import json
import time
import os
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJ = Path(os.environ.get("W_REA_DIR", "/var/tmp/w_rea"))
DB = PROJ / "w_rea.db"
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

COMPILERS = ["GC/1.3", "GC/1.3.2"]
VARIATIONS = [
    [],
    ["-sdata", "0"],
    ["-sdata2", "0"],
    ["-sdata", "0", "-sdata2", "0"],
    ["-func_align", "8"],
    ["-sdata", "0", "-func_align", "8"],
    ["-sdata", "0", "-sdata2", "0", "-func_align", "8"],
    ["-sdata", "0", "-opt", "nocse"],
]
BASES = [["-O4,p"], ["-O4,s"], ["-O3,p"], ["-O2,p"]]

SCHEMA = """
CREATE TABLE IF NOT EXISTS flagsweep (
    unit TEXT, src TEXT, compiler TEXT, flags TEXT, pct REAL, ok INTEGER, note TEXT
);
"""


def recipes() -> list[tuple[str, list[str]]]:
    out = []
    for comp in COMPILERS:
        for base in BASES:
            for var in VARIATIONS:
                out.append((comp, base + var))
    return out


def one(job):
    unit, src, compiler, flags = job
    import time
    for attempt in range(4):
        try:
            from handlers.lanes import prepare_candidate  # noqa: PLC0415
            from unit_sections import compare  # noqa: PLC0415
            import match as M  # noqa: PLC0415
            out = prepare_candidate(unit, src, compiler, flags, "")
            break
        except Exception as exc:  # noqa: BLE001
            if "locked" in str(exc) or "busy" in str(exc):
                time.sleep(1.5 + attempt * 2)
                continue
            return (unit, src, compiler, " ".join(flags), 0.0, 0, str(exc)[:80])
    else:
        return (unit, src, compiler, " ".join(flags), 0.0, 0, "locked")
    if not out.get("built"):
        return (unit, src, compiler, " ".join(flags), 0.0, 0, "no-compile")
    module, _, name = unit.partition(":")
    if not name:
        module, name = "main", unit
    diff = compare(module, name, Path(out["obj"]), M.unit_paths(module, name)["retail"])
    pct = 100.0 if not diff else float((out.get("score") or {}).get("pct") or 0)
    return (unit, src, compiler, " ".join(flags), pct, 0 if diff else 1,
            "; ".join(diff[:2])[:120])


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--from-best")
    ap.add_argument("--unit")
    ap.add_argument("--src")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--max-pct", type=float, default=100.0)
    a = ap.parse_args(argv)
    pairs: list[tuple[str, str]] = []
    if a.unit and a.src:
        pairs.append((a.unit, a.src))
    if a.from_best:
        data = json.loads(Path(a.from_best).read_text())
        rows = data if isinstance(data, list) else data.get("near") or data.get("best") or []
        for r in rows:
            if isinstance(r, dict) and r.get("src"):
                unit = r.get("unit")
                if unit and ":" not in unit:
                    unit = f"main:{unit}"
                if r.get("pct", 0) < a.max_pct:
                    pairs.append((unit, r["src"]))
    if not pairs:
        # fall back to the best body per open queue unit from the reharvest table
        conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
        pairs = conn.execute(
            """SELECT r.unit, r.src FROM rescore r JOIN cand c ON c.unit=r.unit AND c.src=r.src
               WHERE r.ok=0 ORDER BY r.pct DESC LIMIT 120""").fetchall()
    rec = recipes()
    jobs = [(u, s, c, f) for u, s in pairs for c, f in rec]
    print(f"{len(pairs)} bodies x {len(rec)} recipes = {len(jobs)} compiles")
    conn = sqlite3.connect(DB, timeout=60)
    conn.executescript(SCHEMA)
    hits = {}
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(one, jobs, chunksize=4):
            for _try in range(6):
                try:
                    conn.execute("INSERT INTO flagsweep VALUES (?,?,?,?,?,?,?)", r)
                    break
                except sqlite3.OperationalError:
                    time.sleep(2)
            if r[5]:
                hits[r[0]] = r
                print(f"EXACT {r[0]} {r[2]} [{r[3]}]")
    conn.commit()
    print(f"exact units: {len(hits)}")
    for u, r in hits.items():
        print(f"  {u}: {r[1]} {r[2]} [{r[3]}]")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
