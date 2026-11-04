#!/usr/bin/env python3
"""w_rea_recipe: infer a module's real compiler/flags from units it already matched.

Matching a fresh body fails mostly on the recipe, not on the body: mwcc's register colour and
scheduling move one word between GC/1.3 and GC/1.3.2.  The units this project has already
matched are a labelled sample - recompile them under each candidate recipe and keep the recipes
that reproduce them byte for byte.  The intersection is the module's recipe, and every fresh
body in that module can then be authored against one target instead of eight.

    python3 tools/w_rea_recipe.py mbg0 --sample 12
    python3 tools/w_rea_recipe.py main --sample 25 --jobs 3
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

RECIPES = [
    ("GC/1.3", ["-O4,p"]),
    ("GC/1.3", ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
    ("GC/1.3", ["-O4,s", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"]),
    ("GC/1.3.2", ["-O4,p"]),
    ("GC/1.3.2", ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
    ("GC/1.3.2", ["-O4,s", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"]),
    ("GC/1.2.5n", ["-O4,p"]),
    ("GC/1.2.5n", ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
    ("GC/2.6", ["-O4,p"]),
    ("GC/2.6", ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
    ("GC/1.0", ["-O4,p"]),
]


def one(job):
    unit, src, compiler, flags = job
    try:
        from handlers.lanes import prepare_candidate  # noqa: PLC0415
        from unit_sections import compare  # noqa: PLC0415
        import match as M  # noqa: PLC0415
        out = prepare_candidate(unit, src, compiler, flags, "")
    except Exception:  # noqa: BLE001
        return (unit, compiler, " ".join(flags), 0.0)
    if not out.get("built"):
        return (unit, compiler, " ".join(flags), 0.0)
    score = out.get("score") or {}
    module, _, name = unit.partition(":")
    if not name:
        module, name = "main", unit
    try:
        diff = compare(module, name, Path(out["obj"]), M.unit_paths(module, name)["retail"])
        pct = 100.0 if not diff else float(score.get("pct") or 0)
    except Exception:  # noqa: BLE001
        pct = float(score.get("pct") or 0)
    return (unit, compiler, " ".join(flags), pct)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("module")
    ap.add_argument("--sample", type=int, default=10)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--recipe", action="append", default=[])
    a = ap.parse_args(argv)
    import sqlite3
    conn = sqlite3.connect(f"file:{ROOT / 'scratch'/'data'/'project.db'}?mode=ro", uri=True)
    rows = conn.execute(
        """SELECT name, c_path FROM unit WHERE module=? AND status='matched'
           AND kind='code' AND c_path IS NOT NULL AND text_size BETWEEN 64 AND 900
           ORDER BY text_size DESC LIMIT ?""", (a.module, a.sample)).fetchall()
    conn.close()
    recipes = list(RECIPES)
    for r in a.recipe:
        c, _, f = r.partition("|")
        recipes.insert(0, (c, f.split()))
    units = []
    for name, cpath in rows:
        p = Path(cpath)
        if not p.is_file():
            p = ROOT / cpath
        if not p.is_file():
            continue
        unit = name if a.module == "main" else f"{a.module}:{name}"
        units.append((unit, str(p)))
    jobs = [(u, s, c, f) for u, s in units for c, f in recipes]
    print(f"{len(units)} matched units x {len(recipes)} recipes")
    results = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(one, jobs):
            results.append(r)
    tally: dict[tuple[str, str], list[float]] = {}
    for unit, comp, flags, pct in results:
        tally.setdefault((comp, flags), []).append(pct)
    for (comp, flags), pcts in sorted(tally.items(), key=lambda kv: -sum(kv[1])):
        exact = sum(1 for p in pcts if p >= 99.999)
        print(f"{comp:12s} {' '.join(flags):60s} exact {exact}/{len(pcts)} "
              f"mean {sum(pcts)/len(pcts):.1f}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
