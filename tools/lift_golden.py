#!/usr/bin/env python3
"""Golden tests for the lift path.

WHY THIS EXISTS
---------------
The lift path was wrong for weeks: m2c flattened switches into if-chains (dropping the
`b default` that retail keeps), the alloca frame base was off by the array offset, and the
`-opt nocse` flag that stops the hoisted `&sp_frame` was not even a candidate. Every unit in
that time started ~7 points lower than it should have, and one lane (near37) found the whole
set by hand.

Three units with recorded expectations are enough to catch a regression on any of those
three mechanisms. This runs the lift exactly as the pipeline does and compares.

    python3 tools/lift_golden.py [--json]
"""
from __future__ import annotations

import argparse
import json
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

# (module, unit, minimum positional pct, what it guards, mode)
# mode="compile": the lift must compile AND score >= floor (the pipeline's promise).
# mode="produces": the lift must produce a body at all (this unit needs typed repairs, so a
# compile check would fail for a reason that is not a lift-path regression).
GOLDEN = [
    ("m8", "fn_11_13240", 7.0, "GC/1.3",
     ["-O4,p", "-sdata", "0", "-sdata2", "0", "-opt", "nocse"],
     "alloca frame base + --no-switches on a 3,024-word body", "compile"),
    # The m2 lifts produce a body but need typed repairs before they compile (near43
    # measured 7.8766% on the repaired body). Guarding "the lift no longer refuses" is the
    # regression this entry exists for; a compile floor here would fail for an unrelated
    # reason and cry wolf.
    ("m2", "fn_6_153D8", 0.0, "GC/1.3",
     ["-O4,p", "-sdata", "0", "-sdata2", "0", "-opt", "nocse"],
     "frame rewrite on a second module (m2) still produces a body", "produces"),
    ("m2", "fn_6_6918", 0.0, "GC/1.3", ["-O4,p"],
     "liftability of a unit that once refused (unliftable:r0 / unliftable:f1)", "produces"),
]


def run() -> dict:
    results = []
    for module, unit, floor, comp, flags, guards, mode in GOLDEN:
        row = {"module": module, "unit": unit, "floor": floor, "guards": guards,
               "mode": mode}
        try:
            with tempfile.TemporaryDirectory(prefix="lift-golden-") as tmp:
                src = Path(tmp) / f"{unit}.c"
                M.lift(module, unit, out=src)
                if not src.is_file():
                    row.update(ok=False, pct=0.0, why="lift produced no source")
                    results.append(row)
                    continue
                if mode == "produces":
                    row.update(ok=src.stat().st_size > 0, pct=None,
                               why="" if src.stat().st_size else "empty body")
                    results.append(row)
                    continue
                obj = Path(tmp) / f"{unit}.o"
                ok, log = M.build(src, obj, comp, M.with_module_flags(module, flags))
                if not ok:
                    row.update(ok=False, pct=0.0,
                               why=f"lift body does not compile: {log.strip()[-200:]}")
                    results.append(row)
                    continue
                score = M.score(module, unit, obj)
                pct = score.get("pct") or 0.0
                row.update(ok=pct >= floor, pct=round(pct, 2),
                           why="" if pct >= floor else f"below floor {floor}")
        except Exception as exc:  # noqa: BLE001 - a crash is a failure, reported not raised
            row.update(ok=False, pct=0.0, why=f"{type(exc).__name__}: {exc}")
        results.append(row)
    return {"ok": all(r["ok"] for r in results), "results": results}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    r = run()
    if a.json:
        print(json.dumps(r, indent=1))
    else:
        print(f"lift_golden: {'OK' if r['ok'] else 'REGRESSION'}")
        for g in r["results"]:
            pct = "  n/a" if g.get("pct") is None else f"{g['pct']:>5.2f}"
            print(f"  {'ok ' if g['ok'] else 'FAIL'} {g['module']}:{g['unit']:<14} "
                  f"{pct}%  (floor {g['floor']}%, {g['mode']})  {g['guards']}"
                  + (f"  [{g['why']}]" if g["why"] else ""))
    return 0 if r["ok"] else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
