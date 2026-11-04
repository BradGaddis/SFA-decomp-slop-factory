#!/usr/bin/env python3
"""w_rea_try: score one candidate body across the recipe space of its module.

A unit's compiler and flags are unknown until it is registered, and hand-testing them one at a
time is what makes authoring slow.  This tries the module's plausible recipes in parallel and
prints one line per recipe: percentage, whether every section matches, and the first differing
word, which is the information the next edit needs.

    python3 tools/w_rea_try.py main:fn_801BA460 /var/tmp/w_rea/src/fn_801BA460.c
    python3 tools/w_rea_try.py mbg0:fn_19_7E60 src.c --group     # also its exact twins
    python3 tools/w_rea_try.py mbg0:fn_19_7E60 src.c --group --best
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJ = Path(os.environ.get("W_REA_DIR", "/var/tmp/w_rea"))
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

COMPILERS = ["GC/1.3", "GC/1.3.2", "GC/1.2.5n", "GC/2.6", "GC/2.0", "GC/1.0", "GC/3.0a3"]
MAIN_FLAGS = [
    ["-O4,p"],
    ["-O4,p", "-opt", "noloop"],
    ["-O4,s"],
]
REL_FLAGS = [
    ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    ["-O4,s", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"],
    ["-O4,p", "-sdata", "0"],
    ["-O4,s", "-sdata", "0", "-sdata2", "0"],
]


def paths_for(unit: str) -> tuple[str, str]:
    module, _, name = unit.partition(":")
    if not name:
        module, name = "main", unit
    return module, name


def recipes(module: str, extra: list[str]) -> list[tuple[str, list[str]]]:
    flags = MAIN_FLAGS if module == "main" else REL_FLAGS
    out = [(c, f) for c in COMPILERS[:4] for f in flags]
    for e in extra:
        comp, _, fl = e.partition("|")
        out.insert(0, (comp, fl.split()))
    return out


def run_one(job: tuple[str, str, str, list[str]]) -> tuple:
    unit, source, compiler, flags = job
    try:
        from handlers.lanes import prepare_candidate  # noqa: PLC0415
        from unit_sections import compare  # noqa: PLC0415
        import match as M  # noqa: PLC0415
        out = prepare_candidate(unit, source, compiler, flags, "")
    except Exception as exc:  # noqa: BLE001
        return (unit, compiler, " ".join(flags), 0.0, 0, f"error: {str(exc)[:120]}", "")
    if not out.get("built"):
        log = (out.get("error") or "").strip().splitlines()
        return (unit, compiler, " ".join(flags), 0.0, 0,
                "no-compile: " + (log[-1][:110] if log else ""), "")
    score = out.get("score") or {}
    module, name = paths_for(unit)
    pct = float(score.get("pct") or 0)
    note = ""
    try:
        retail = M.unit_paths(module, name)["retail"]
        diff = compare(module, name, Path(out["obj"]), retail)
        ok = not diff
        if diff:
            note = "; ".join(diff[:2])
    except Exception as exc:  # noqa: BLE001
        ok = bool(score.get("ok"))
        note = f"compare-error {str(exc)[:80]}"
    if not note:
        note = _first_diff(Path(out["obj"]), M.unit_paths(module, name)["retail"])
    return (unit, compiler, " ".join(flags), pct, int(ok), note, out.get("obj", ""))


def _first_diff(cand: Path, retail: Path) -> str:
    try:
        a = cand.read_bytes()
        b = retail.read_bytes()
    except OSError:
        return ""
    if a == b:
        return ""
    n = min(len(a), len(b))
    for i in range(0, n - 3, 4):
        if a[i:i + 4] != b[i:i + 4]:
            return f"obj word @{i:#x}: {b[i:i+4].hex()} != {a[i:i+4].hex()}"
    return f"obj length {len(a)} != {len(b)}"


def group_members(unit: str) -> list[str]:
    import sqlite3
    db = PROJ / "w_rea.db"
    module, name = paths_for(unit)
    conn = sqlite3.connect(f"file:{db}?mode=ro", uri=True)
    rows = conn.execute("SELECT members FROM xmod WHERE members LIKE ?", (f'%"{name}"%',)).fetchall()
    conn.close()
    for (members,) in rows:
        mem = json.loads(members)
        if any(m == module and u == name for m, u, _b in mem):
            return [f"{m}:{u}" for m, u, _b in mem]
    return [unit]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--group", action="store_true")
    ap.add_argument("--best", action="store_true")
    ap.add_argument("--recipe", action="append", default=[],
                    help='extra recipe as "COMPILER|-flag -flag", tried first')
    a = ap.parse_args(argv)
    module, _name = paths_for(a.unit)
    units = group_members(a.unit) if a.group else [a.unit]
    rec = recipes(module, a.recipe)
    jobs = [(u, a.source, c, f) for u in units for c, f in rec]
    results = []
    with ProcessPoolExecutor(max_workers=3) as pool:
        for r in pool.map(run_one, jobs):
            results.append(r)
            if not a.best:
                print(f"{r[0]:34s} {r[1]:10s} {r[3]:7.2f}% ok={r[4]} {r[5][:100]}")
    best = max(results, key=lambda r: (r[4], r[3]))
    print(f"BEST {best[0]} {best[1]} {best[3]:.2f}% ok={best[4]} [{best[2]}] {best[5][:100]}")
    if best[6] and Path(best[6]).is_file():
        out = PROJ / "obj" / (best[0].replace(":", "__") + ".o")
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_bytes(Path(best[6]).read_bytes())
        print(f"obj {out}")
    return 0 if best[4] else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
