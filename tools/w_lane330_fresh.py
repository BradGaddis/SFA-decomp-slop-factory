#!/usr/bin/env python3
"""lane330: lift+repair+measure every unit with no built lift, rank the fresh bodies.

The three lift_scaffold/lift_frame repairs landed in this lane unlock ~48 of the 109
no-lift units.  This script lifts and repairs each, then measures the compiling bodies
through the install path so the lane can hand the best ones to the drain.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(p) not in sys.path:
        sys.path.insert(0, str(p))

DB = ROOT / "scratch" / "data" / "project.db"


def no_lift_units(conn, lane):
    return [r[0] for r in conn.execute(
        "SELECT l.unit FROM lane_claim l WHERE l.lane=? AND NOT EXISTS "
        "(SELECT 1 FROM lift_try t WHERE t.unit=l.unit AND t.built=1) ORDER BY l.unit",
        (lane,)).fetchall()]


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--lane", default="lane330")
    ap.add_argument("--work", default="scratch/work/w_lane330/fresh")
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)

    import match as M
    import lift_scaffold as LS
    from handlers.lanes import resolve_recipe
    from paths import resolve_unit
    import body_sweep as BS

    conn = sqlite3.connect(DB)
    try:
        units = no_lift_units(conn, a.lane)
    finally:
        conn.close()
    if a.limit:
        units = units[:a.limit]

    work = ROOT / a.work
    work.mkdir(parents=True, exist_ok=True)
    results = []
    for unit in units:
        module, name = unit.split(":", 1)
        try:
            comp, fl = resolve_recipe(module, name)
        except Exception:
            comp, fl = "GC/2.6", ["-O4,p"]
        fl = list(fl)
        liftp = work / f"{module}__{name}.c"
        try:
            M.lift(module, name, liftp)
        except Exception as exc:
            results.append({"unit": unit, "built": False, "verdict": f"lift {exc}"[:120]})
            continue
        if not liftp.is_file():
            results.append({"unit": unit, "built": False, "verdict": "no body"})
            continue
        text = liftp.read_text(errors="replace")
        repairp = work / f"{module}__{name}.repair.c"
        ok, fixed, ctx, log = LS.repair(text, repairp, comp, fl)
        if not ok:
            results.append({"unit": unit, "built": False,
                            "verdict": (log or "").strip().splitlines()[-1][:120]})
            continue
        repairp.write_text(fixed)
        try:
            m = BS.one((unit, str(repairp), comp, fl, "", True))
        except Exception as exc:
            m = {"built": False, "verdict": f"measure {exc}"[:120]}
        m["unit"] = unit
        m["compiler"] = comp
        m["flags"] = fl
        m["src"] = str(repairp.relative_to(ROOT))
        results.append(m)

    # rank by the progress tuple
    def key(r):
        return (1 if r.get("size_equal") else 0,
                r.get("seq_exact") if r.get("seq_exact") is not None else -1,
                r.get("folded_exact") if r.get("folded_exact") is not None else -1)
    results.sort(key=key, reverse=True)
    (work / "fresh.json").write_text(json.dumps(results, indent=1) + "\n")
    n_built = sum(1 for r in results if r.get("built"))
    print(f"{len(results)} units lifted; {n_built} compile")
    for r in results[:40]:
        if r.get("built"):
            print(f"  {r['unit']:30s} size={'=' if r.get('size_equal') else '~'} "
                  f"seq={r.get('seq_exact'):6.2f} folded={r.get('folded_exact'):6.2f} "
                  f"delta={r.get('size',{}).get('delta','?')}")
        else:
            print(f"  {r['unit']:30s} BROKEN  {r.get('verdict','')[:60]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
