#!/usr/bin/env python3
"""Dump a candidate body's full instruction stream next to retail, with offsets.

`insn_diff.py` shows only the diverging words. When a body is the wrong length the
divergence list is unusable, so the useful view is the whole stream for both sides,
interleaved by offset. This is the w_m8b wave's scratch viewer.

    python3 tools/w_m8b_dump.py --unit m8:fn_11_2AC4 --source /var/tmp/w_m8b/out/x.c
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as ID  # noqa: E402


def build_source(module: str, unit: str, source: Path, compiler: str | None,
                 flags: list[str] | None) -> tuple[Path, str, list[str]]:
    obj = ROOT / "build" / "scratch" / "w_m8b" / f"{module}__{unit}.o"
    mw = compiler
    if mw is None:
        import knowledge
        h = knowledge.hint_get(f"{module}:{unit}") or knowledge.hint_get(unit)
        mw = (h or {}).get("compiler") or "GC/2.6"
    fl = M.with_module_flags(module, flags)
    ok, log = M.build(source, obj, mw_version=mw, extra=fl)
    if not ok:
        raise SystemExit(f"compile failed:\n{log}")
    return obj, mw, fl


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flag", action="append", dest="flags", default=None)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)

    module, unit = a.unit.split(":")
    obj, mw, fl = build_source(module, unit, Path(a.source), a.compiler, a.flags)
    retail = M.unit_paths(module, unit)["retail"]
    cand = ID.instructions(obj)
    ref = ID.instructions(retail)
    rows = []
    for i in range(max(len(cand), len(ref))):
        rows.append({"off": i * 4,
                     "retail": ref[i] if i < len(ref) else "-",
                     "cand": cand[i] if i < len(cand) else "-"})
    if a.json:
        print(json.dumps({"compiler": mw, "flags": fl, "rows": rows}, indent=1))
        return 0
    print(f"{mw} {' '.join(fl)}")
    for r in rows:
        mark = " " if r["retail"] == r["cand"] else "*"
        print(f"{mark} {r['off']:04x}  {r['retail']:<28} | {r['cand']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
