#!/usr/bin/env python3
"""Score a list of candidate bodies against one unit's retail `.text`, cheaply.

`shape_mutate.py` searches; this tool *measures*.  When a wave is hand-editing a
body it needs one line per variant, not a rendered report, so this compiles each
source with the unit's real recipe (the same `prepare_candidate` path the MCP
lane uses) and prints

    name  insns  seq%  shape%  bag%  ops N  [diff op] ...

A number printed here is the number `tools/insn_seq.py` reports, so it is the
number the install bar will see; it does not restate the four section facts --
run `tools/unit_sections.py` for a verdict.

Usage:
    python3 tools/seq_probe.py mbg0:fn_19_1A0 a.c b.c --compiler GC/1.3 \
        --flags "-O4,p -sdata 0 -sdata2 0 -use_lmw_stmw off"
    python3 tools/seq_probe.py mbg0:fn_19_1A0 --dir scratch/work/w_mbg/v1
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import insn_seq  # noqa: E402
import match as M  # noqa: E402
from handlers.lanes import prepare_candidate  # noqa: E402
from unit_sections import parse_flags  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("sources", nargs="*")
    ap.add_argument("--dir", default=None, help="score every *.c in this directory")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p -sdata 0 -sdata2 0")
    ap.add_argument("--post", default="")
    ap.add_argument("--ops", type=int, default=3, help="diff ops to print (0 = none)")
    ap.add_argument("--limit", type=int, default=4000)
    args = ap.parse_args(argv)

    flags = parse_flags(args.flags) or None
    files = [Path(p) for p in args.sources]
    if args.dir:
        files += sorted(Path(args.dir).glob("*.c"))
    if not files:
        print("no sources", file=sys.stderr)
        return 2

    module, _, stem = args.unit.rpartition(":")
    retail = M.unit_paths(module, stem)["retail"]

    for src in files:
        out = prepare_candidate(args.unit, str(src), args.compiler, flags, args.post)
        if not out.get("built"):
            err = (out.get("error") or "did not compile").strip().splitlines()
            print(f"{src.name:28s} FAIL {err[-1][:160] if err else ''}")
            continue
        res = insn_seq.compare(Path(out["obj"]), retail, args.limit)
        ops = ""
        if args.ops:
            parts = []
            for o in res["ops"][:args.ops]:
                r = " ".join(o["retail"]) or "-"
                c = " ".join(o["candidate"]) or "-"
                parts.append(f"[{o['kind']}@c{o['candidate_index']} R:{r} C:{c}]")
            ops = " " + " ".join(parts)
        print(f"{src.name:28s} {res['candidate_instructions']:5d} "
              f"seq {res['seq_ratio']:6.2f} shape {res['shape_ratio']:6.2f} "
              f"bag {res['bag_ratio']:6.2f} ops {len(res['ops'])}{ops}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
