#!/usr/bin/env python3
"""w_part2_grid: measure a batch of candidates over the recipe grid in one pass.

The last mile of a unit is usually a compiler or an `-opt` arm, not the body.
This tool takes (unit, source) pairs and tries the unit's own flags plus each
flag arm across the compiler matrix, printing the best cell per unit and the
cells that were section-exact.

    python3 tools/w_part2_grid.py --pairs main:fn_8_28ACC=/tmp/a.c main:x=/tmp/b.c
    python3 tools/w_part2_grid.py --pairs-file /var/tmp/w_part2/pairs.json --jobs 3
"""
from __future__ import annotations

import argparse
import itertools
import json
import os
import shutil
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
sys.path.insert(0, str(ROOT / "tools" / "mcp" / "handlers"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"

COMPILERS = ["GC/2.6", "GC/1.3.2", "GC/1.3", "GC/1.2.5n", "GC/2.0"]
ARMS = [[], ["-opt", "nopropagation"], ["-opt", "nocse"], ["-O4,s"], ["-O3,p"],
        ["-Cpp_exceptions", "off"], ["-Cpp_exceptions", "on"]]
PASS = Path("/var/tmp/w_part2/pass")


def one(unit: str, src: Path) -> tuple[str, list, list]:
    from lanes import prepare_candidate  # noqa: PLC0415
    from w_part2_try import recipe  # noqa: PLC0415
    from w_part2_try import is_reconstruction  # noqa: PLC0415
    if not is_reconstruction(src):
        return unit, [], ["transcription"]
    mw, base = recipe(unit)
    module, _, stem = unit.rpartition(":")
    rows = []
    for comp, arm in itertools.product(COMPILERS, ARMS):
        flags = list(base) + list(arm)
        try:
            out = prepare_candidate(unit, str(src), comp, flags)
        except Exception:
            continue
        if not out.get("built"):
            continue
        sc = out.get("score") or {}
        pct = float(sc.get("pct") or 0.0)
        # The gate that installs is section + relocation + defined-symbol equality,
        # not the whole local symbol table: a ctor unit legitimately carries a local
        # `ctor_<addr>` symbol that retail's split does not name. Judging a cell by
        # object_equivalent here hid an exact body (`-opt nocse`, .ctors unit).
        ok = (pct >= 100.0 and sc.get("ok")
              and sc.get("reloc_equal") and sc.get("reloc_types_equal", True))
        problems = [] if ok else [f"pct {pct:.2f}"]
        rows.append((pct, comp, tuple(flags), ok, out["obj"]))
        if ok:
            PASS.mkdir(parents=True, exist_ok=True)
            dst = PASS / f"{module}__{stem}{src.suffix}"
            shutil.copyfile(src, dst)
            break
    rows.sort(reverse=True)
    if rows and rows[0][3]:
        import sqlite3  # noqa: PLC0415, I001
        import time  # noqa: PLC0415
        conn = sqlite3.connect(DB, timeout=120)
        conn.execute(
            "CREATE TABLE IF NOT EXISTS w_part2_score (unit TEXT, module TEXT,"
            " stem TEXT, src TEXT, compiler TEXT, flags TEXT, pct REAL, ok INTEGER,"
            " text_size INTEGER, problems TEXT, obj TEXT, ts REAL,"
            " PRIMARY KEY (unit, src, compiler, flags))")
        conn.execute(
            "INSERT OR REPLACE INTO w_part2_score VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
            (unit, module, stem, str(src), rows[0][1], " ".join(rows[0][2]),
             100.0, 1, 0, "", rows[0][4], time.time()))
        conn.commit()
        conn.close()
    return unit, rows, []


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--pairs", nargs="*", default=[])
    ap.add_argument("--pairs-file")
    ap.add_argument("--jobs", type=int, default=3)
    args = ap.parse_args(argv)
    pairs = list(args.pairs)
    if args.pairs_file:
        pairs += json.loads(Path(args.pairs_file).read_text())
    jobs = []
    for p in pairs:
        unit, _, src = p.partition("=")
        unit = unit if ":" in unit else f"main:{unit}"
        jobs.append((unit, Path(src)))
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_part2/tmp")
    os.environ["SFA_NO_RECORD"] = "1"
    with ThreadPoolExecutor(args.jobs) as ex:
        for unit, rows, _ in ex.map(lambda ab: one(*ab), jobs):
            if not rows:
                print(f"{unit}: no cell compiled")
                continue
            pct, comp, flags, ok, obj = rows[0]
            mark = " EXACT" if ok else ""
            print(f"{unit}: best {pct:6.2f}% [{comp} {' '.join(flags)}]{mark}", flush=True)
            if not ok:
                for r in rows[:3]:
                    print(f"    {r[0]:6.2f}% [{r[1]} {' '.join(r[2])}]")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
