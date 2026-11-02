#!/usr/bin/env python3
"""Sweep compilers and optimisation levers over bodies that already compile.

Every authoring wave this project has run spends most of its time on the same question: the body
matches except for N words, and the answer is a flag rather than a source shape - a different
compiler revision or `-opt nocse` / `-opt nopeephole` / `-opt nopropagation` has been the *sole*
closing recipe for several units. Doing that by hand costs minutes per cell and an hour per unit.

This sweeps it instead. For each unit with a body on disk it compiles the same source under a grid
of (compiler, optimisation levers, exceptions) and reports every cell that reaches the install bar
(text 100 %, relocations equal, no extra sections). A hit is written as a manifest entry, so a
closed unit becomes an install rather than a note.

    python3 tools/recipe_sweep.py --units-query "..."      # SQL returning module, unit, src
    python3 tools/recipe_sweep.py --limit 40 --jobs 4
    python3 tools/recipe_sweep.py --from-atlas-near --max-words 3

The default slice is the atlas's near-misses: unmatched units whose recorded body is within
`--max-words` of exact. Those are the cells where a flag is most likely to be the whole gap.
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"

COMPILERS = ["GC/1.0", "GC/1.2.5n", "GC/1.3", "GC/2.0", "GC/2.6", "GC/3.0a3"]
LEVERS = [
    [],                       # registered flags only
    ["-opt", "nocse"],
    ["-opt", "nopeephole"],
    ["-opt", "nopropagation"],
    ["-opt", "nocse", "-opt", "nopeephole"],
]
EXCEPTIONS = [[], ["-Cpp_exceptions", "on"]]


def connect() -> sqlite3.Connection:
    conn = sqlite3.connect(DB)
    conn.row_factory = sqlite3.Row
    return conn


def near_misses(conn, max_words: int, limit: int) -> list[dict]:
    rows = conn.execute(
        """select a.module, a.unit, a.bytes, a.best_src, a.best_compiler, a.best_flags,
                  a.words_off
             from wall_atlas_unit a join unit u on u.module=a.module and u.name=a.unit
            where u.status!='matched' and a.best_src is not null
              and a.words_off is not null and a.words_off <= ?
            order by a.words_off, a.bytes desc limit ?""",
        (max_words, limit)).fetchall()
    return [dict(r) for r in rows]


def registered(conn, module: str, unit: str) -> tuple[str, list[str]]:
    """The recipe the build uses, so a sweep cell can be compared against it."""
    def load(name: str) -> dict:
        p = ROOT / "config" / "GF7E01" / name
        if not p.is_file():
            return {}
        try:
            return json.loads(p.read_text())
        except json.JSONDecodeError:
            return {}
    mw, fl = load("unit_mw.json"), load("unit_flags.json")
    key = unit if module in ("main", "") else f"{module}:{unit}"
    comp = mw.get(key) or mw.get(unit) or "GC/1.3"
    flags = fl.get(key) or fl.get(unit) or ["-O4,p"]
    return comp, list(flags)


def score_cell(module: str, unit: str, src: Path, compiler: str, flags: list[str],
               retail: Path) -> dict:
    obj = Path(tempfile.mkdtemp(prefix="rsweep-")) / f"{unit}.o"
    try:
        ok, _log, used = M.build_like_install(src, obj, compiler, flags, retail)
    except Exception as exc:  # noqa: BLE001
        return {"ok": False, "why": f"build error: {exc}"[:160]}
    if not ok or not obj.is_file():
        return {"ok": False, "why": "compile failed"}
    sc = M.score(module, unit, obj=obj)
    return {"ok": bool(sc.get("ok")), "pct": sc.get("pct"),
            "reloc": sc.get("reloc_equal"), "extra": sc.get("extra_sections"),
            "recipe": f"{compiler} {' '.join(used)}"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--max-words", type=int, default=3)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--manifest", default="", help="write exact hits here as a manifest")
    ap.add_argument("--wave", default="sweep")
    ap.add_argument("--out", default="/var/tmp/recipe_sweep.json")
    args = ap.parse_args(argv)

    conn = connect()
    rows = near_misses(conn, args.max_words, args.limit)
    if not rows:
        print("no near-miss rows with a body")
        return 0
    print(f"{len(rows)} unit(s), <= {args.max_words} word(s) off, "
          f"{len(COMPILERS) * len(LEVERS) * len(EXCEPTIONS)} cells each", flush=True)

    hits: list[dict] = []
    for row in rows:
        module, unit = row["module"], row["unit"]
        src = Path(row["best_src"])
        if not src.is_file():
            continue
        retail = M.unit_paths(module, unit)["retail"]
        if not retail.is_file():
            continue
        base_comp, base_flags = registered(conn, module, unit)
        cells = []
        for comp in COMPILERS:
            for lever in LEVERS:
                for exc in EXCEPTIONS:
                    flags = list(base_flags) + lever + exc
                    if any("-Cpp_exceptions" in f for f in base_flags) and exc:
                        continue
                    cells.append((comp, flags))
        found = None
        with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
            futures = {pool.submit(score_cell, module, unit, src, c, f, retail): (c, f)
                       for c, f in cells}
            for fut in as_completed(futures):
                res = fut.result()
                if res.get("ok"):
                    found = res
                    for other in futures:
                        other.cancel()
                    break
        if found:
            print(f"  HIT {module}:{unit}  {row['bytes']}B  {found['recipe']}", flush=True)
            comp, rest = found["recipe"].split(" ", 1)
            hits.append({"module": module, "unit": unit, "src": str(src),
                         "compiler": comp, "flags": rest.split()})
        else:
            print(f"  -   {module}:{unit}  {row['bytes']}B  no cell reached the bar", flush=True)

    Path(args.out).write_text(json.dumps(hits, indent=1) + "\n")
    total = 0
    c2 = connect()
    for h in hits:
        r = c2.execute("select text_size from unit where module=? and name=?",
                       (h["module"], h["unit"])).fetchone()
        total += r[0] if r else 0
    print(f"\n{len(hits)} exact hit(s), {total:,} B -> {args.out}")
    if hits and args.manifest:
        Path(args.manifest).write_text(json.dumps(hits, indent=1) + "\n")
        print(f"manifest written: {args.manifest} (submit with "
              f"integrate.py --submit <file> --wave {args.wave})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
