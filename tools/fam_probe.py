#!/usr/bin/env python3
"""Compile a directory of candidate bodies in parallel and rank them by word diff.

`score_unit.py` is the right tool for one candidate or a small set, but it builds
serially (wibo needs its own temp dir per process to run concurrently) and it
prints the positional word diff, which hides the *shape* of the damage: one
missing instruction shifts every following word and reads as a hundred
differences. A wave that permutes declarations and register pressure needs the
opposite: many candidates, a short answer, and a ranked list.

So this tool is deliberately thin. It reuses `match.build` exactly (same flag
check, same per-process TMPDIR trick) and `insn_diff` for the measurement, and it
reports the sequence-alignment size (insert + delete + replace) as well as the
positional count, because the alignment is the number that tells you whether a
candidate is one instruction from home or a different function.

    python3 tools/fam_probe.py --unit m4:fn_8_1D68C --dir /var/tmp/w/x --jobs 8
    python3 tools/fam_probe.py --unit m4:fn_8_1D68C --dir /var/tmp/w/x --top 4 --blame

Exit status is 0 when some candidate is byte-exact with equal relocations.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

OUT = ROOT / "build" / "scratch" / "fam"
_ALIGN = re.compile(r"^@@ retail\[(\d+):(\d+)\] candidate\[(\d+):(\d+)\] (\w+)")


def alignment_cost(text: str) -> int:
    """Total words touched by the alignment — the honest distance, not a shift artifact."""
    cost = 0
    for line in text.splitlines():
        m = _ALIGN.match(line)
        if not m:
            continue
        r0, r1, c0, c1, kind = int(m.group(1)), int(m.group(2)), int(m.group(3)), \
            int(m.group(4)), m.group(5)
        if kind == "replace":
            cost += max(r1 - r0, c1 - c0)
        elif kind == "insert":
            cost += c1 - c0
        else:
            cost += r1 - r0
    return cost


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True, help="module:unit (retail reference)")
    ap.add_argument("--dir", help="score every *.cp in this directory")
    ap.add_argument("--source", action="append", default=[])
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append", default=[], help="mwcc flag (repeatable)")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--top", type=int, default=6)
    ap.add_argument("--blame", action="store_true")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    retail = Path(M.unit_paths(module, stem)["retail"])
    if not retail.is_file():
        raise SystemExit(f"no retail object for {args.unit}: {retail}")
    flags = args.flag or ["-O4,p"]

    sources = [Path(p) for p in args.source]
    if args.dir:
        sources += sorted(Path(args.dir).glob("*.cp")) + sorted(Path(args.dir).glob("*.c"))
    sources = sorted({s.resolve() for s in sources})
    if not sources:
        raise SystemExit("need --source or --dir")

    OUT.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(OUT / "tmp"))

    def one(src: Path) -> dict:
        obj = OUT / f"{stem}_{src.stem}_{args.compiler.replace('/', '_')}.o"
        # mwcc silently produces no object for a basename over 63 characters, so a
        # long variant name would read as a compile failure that is not one.
        if len(src.stem) > 60:
            obj = OUT / f"{stem}_{src.stem[:40]}_{abs(hash(str(src))) % 100000}.o"
        ok, log = M.build(src, obj, args.compiler, flags)
        if not ok:
            return {"source": str(src), "stem": src.stem, "compile": False,
                    "error": (log.strip().splitlines() or [""])[-1][:200]}
        d = D.diff(obj, retail, 400)
        cost = alignment_cost(D.align(obj, retail, 1))
        return {"source": str(src), "stem": src.stem, "compile": True, "obj": str(obj),
                "diff": d["difference_count"], "cost": cost,
                "size": d["candidate_bytes"], "retail_size": d["retail_bytes"],
                "reloc": d["relocations_equal"], "reloc_n": len(d["relocation_deltas"]),
                "first": d["first_differences"][:3]}

    with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        results = list(pool.map(one, sources))

    results.sort(key=lambda r: (not r["compile"], r.get("cost", 10**9), r.get("size", 0)))
    for r in results:
        if not r["compile"]:
            print(f"{r['stem']:32s} COMPILE-FAIL  {r['error']}")
            continue
        exact = " EXACT" if r["diff"] == 0 and r["reloc"] else ""
        print(f"{r['stem']:32s} cost={r['cost']:<4} diff={r['diff']:<4} "
              f"size={r['size']}/{r['retail_size']} reloc={'ok' if r['reloc'] else r['reloc_n']}{exact}")
    if args.blame:
        for r in results[:args.top]:
            if not r["compile"]:
                continue
            print(f"\n##### {r['stem']}  cost={r['cost']}")
            print(D.align(Path(r["obj"]), retail, 1))
    if args.json:
        print(json.dumps(results, indent=1))
    return 0 if any(r["compile"] and r["diff"] == 0 and r["reloc"] for r in results) else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
