#!/usr/bin/env python3
"""One-shot experiment cell: compile a candidate source, score it against the
retail split object, and print the instruction-level differences.

This is the measurement primitive used by source-shape sweeps (it exists so a
wave stops hand-building object paths and re-deriving per-instruction blame for
every candidate).  Unlike `match.py try` it never edits the tree and never
records an attempt; unlike `insn_diff.py` it reports the score and the section
sizes in the same line, which is what a sweep matrix actually compares.

    python3 tools/fold_lab.py --unit mbg0:fn_19_7E60 --source /var/tmp/w_fold2/a.c
    python3 tools/fold_lab.py --unit mbg0:fn_19_98A0 --source a.c --flags -O4,p -sdata 0
    python3 tools/fold_lab.py --unit m8:fn_11_1E9B0 --source a.c --compiler GC/1.0 --json
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import insn_diff  # noqa: E402
import match as M  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True, help="module:unit")
    ap.add_argument("--source", required=True)
    ap.add_argument("--compiler")
    ap.add_argument("--flags", nargs="*")
    ap.add_argument("--flagline", help="shell-style flag string, e.g. '-O4,p -opt nopropagation'")
    ap.add_argument("--limit", type=int, default=8)
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    paths = M.unit_paths(module, stem)
    conf = ROOT / "config" / "GF7E01"
    mw = json.loads((conf / "unit_mw.json").read_text())
    fl = json.loads((conf / "unit_flags.json").read_text())
    key = f"{module}:{stem}" if module != "main" else stem
    compiler = args.compiler or mw.get(key) or "GC/1.3"
    flags = args.flags if args.flags is not None else (fl.get(key) or ["-O4,p"])
    if args.flagline is not None:
        import shlex
        flags = shlex.split(args.flagline)

    src = Path(args.source)
    obj = M.WORK / f"foldlab__{module}__{stem}.o"
    ok, log = M.build(src, obj, compiler, flags)
    if not ok:
        print(f"COMPILE-FAIL {compiler} {' '.join(flags)}\n{log[-1500:]}", file=sys.stderr)
        return 1
    result = M.score(module, stem, obj)
    out = {
        "unit": key,
        "compiler": compiler,
        "flags": flags,
        "pct": round(result["pct"], 2),
        "ok": result["ok"],
        "cand_bytes": len(M.section_bytes(obj).get(".text", b"")),
        "retail_bytes": len(M.section_bytes(paths["retail"]).get(".text", b"")),
        "reloc_equal": result.get("reloc_equal"),
        "first_diff": result.get("first_diff"),
    }
    if not result["ok"]:
        d = insn_diff.diff(obj, paths["retail"], args.limit)
        out["diff"] = d
    if args.json:
        print(json.dumps(out, indent=1))
    else:
        print(f"{key} {compiler} {' '.join(flags)}: {out['pct']}% "
              f"({out['cand_bytes']}/{out['retail_bytes']} B) "
              f"reloc={'ok' if out['reloc_equal'] else 'DIFF'} "
              f"ok={out['ok']}")
        if not result["ok"]:
            for row in out["diff"].get("first_differences", [])[:args.limit]:
                print(f"  {row['offset']} retail[{row['retail']}] cand[{row['candidate']}]")
    return 0 if result["ok"] else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
