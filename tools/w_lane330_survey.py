#!/usr/bin/env python3
"""lane330: survey the m2c-lift + repair residual for units with no compiling lift.

For every lane330 unit with no built lift_try row, lift it, run lift_scaffold.repair,
and record the last "no rule for line N: <msg>" (or other failure) so the dominant
remaining diagnostic shapes can be ranked and answered with new rules.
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


def no_lift_units(conn, lane: str) -> list[str]:
    rows = conn.execute(
        "SELECT l.unit FROM lane_claim l WHERE l.lane=? AND NOT EXISTS "
        "(SELECT 1 FROM lift_try t WHERE t.unit=l.unit AND t.built=1) ORDER BY l.unit",
        (lane,)).fetchall()
    return [r[0] for r in rows]


def survey(unit: str, work: Path) -> dict:
    import match as M
    import lift_scaffold as LS
    from paths import resolve_unit  # noqa: PLC0415
    resolved = resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    out = {"unit": unit, "module": module, "lifted": False, "compiled": False,
           "hits": {}, "residual": ""}
    try:
        from handlers.lanes import resolve_recipe  # noqa: PLC0415
        compiler, flags = resolve_recipe(module, name)
    except Exception:
        compiler, flags = "GC/2.6", ["-O4,p"]
    flags = list(flags)
    lift_path = work / f"{module}__{name}.c"
    try:
        M.lift(module, name, lift_path)
        out["lifted"] = lift_path.is_file()
    except SystemExit:
        out["residual"] = "m2c: no body"
        return out
    except Exception as exc:
        out["residual"] = f"m2c: {type(exc).__name__}: {exc}"[:200]
        return out
    if not lift_path.is_file():
        out["residual"] = "m2c: no body file"
        return out
    text = lift_path.read_text(errors="replace")
    repair_path = work / f"{module}__{name}.repair.c"
    ok, fixed, ctx, log = LS.repair(text, repair_path, compiler, flags)
    out["compiled"] = ok
    out["hits"] = dict(ctx.hits) if ctx else {}
    if not ok:
        lines = (log or "").strip().splitlines()
        out["residual"] = lines[-1][:200] if lines else "repair failed"
        out["notes"] = (ctx.notes[-4:] if ctx else [])
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--lane", default="lane330")
    ap.add_argument("--work", default="scratch/work/w_lane330/survey")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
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
    for i, unit in enumerate(units):
        r = survey(unit, work)
        results.append(r)
        print(json.dumps({"i": i + 1, "of": len(units), **r}))
    Path(work / "survey.json").write_text(json.dumps(results, indent=1) + "\n")
    # rank residual shapes
    from collections import Counter
    shapes = Counter()
    for r in results:
        if r["compiled"]:
            shapes["OK:compiles"] += 1
        else:
            res = r["residual"]
            if res.startswith("no rule for line"):
                # strip the line number to group the shape
                import re
                res = re.sub(r"no rule for line \d+:", "no rule:", res)
                shapes[res[:140]] += 1
            elif res.startswith("m2c:"):
                shapes[res[:140]] += 1
            else:
                shapes[res[:140]] += 1
    print("\n=== residual shape distribution ===")
    for shape, n in shapes.most_common(40):
        print(f"{n:4d}  {shape}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
