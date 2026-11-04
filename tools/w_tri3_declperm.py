#!/usr/bin/env python3
"""w_tri3_declperm.py - permute a function's leading declaration block, rank by exact words.

    python3 tools/w_tri3_declperm.py <unit> <src.c> [--jobs 6] [--max 720]

Scores every permutation of the longest leading declaration run inside the first
function body with the exact flags the unit needs, and reports the number of .text
words that differ from retail (lower is better).  Writes the best source next to
the input as <stem>.best.c.
"""
from __future__ import annotations

import argparse
import itertools
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from w_tri3_score import score  # noqa: E402

DECL = re.compile(r"^(?P<indent>\s+)(?P<body>(?:const\s+|static\s+|volatile\s+)*"
                  r"(?:u8|u16|u32|u64|s8|s16|s32|s64|f32|f64|int|unsigned|float|double|char|"
                  r"\w+)\s*\**\s*\w+\s*(?:\[[^\]]*\])?\s*(?:=[^;]*)?;)\s*$")


def decl_block(text: str):
    lines = text.splitlines()
    start = next((i for i, l in enumerate(lines)
                  if re.match(r"^[\w\s\*]+\w+\s*\([^;]*\)\s*\{\s*$", l)), None)
    if start is None:
        return None
    i = start + 1
    best = None
    while i < len(lines):
        if DECL.match(lines[i]):
            j = i
            while j < len(lines) and DECL.match(lines[j]):
                j += 1
            if best is None or (j - i) > (best[1] - best[0]):
                best = (i, j)
            i = j
        else:
            i += 1
    return (lines, best[0], best[1]) if best else None


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--max", type=int, default=720)
    a = ap.parse_args()
    text = Path(a.source).read_text()
    found = decl_block(text)
    if not found:
        print("no declaration block found")
        return 1
    lines, s, e = found
    decls = [l.strip() for l in lines[s:e]]
    print(f"{len(decls)} declarations -> {len(list(itertools.permutations(decls)))} orders")
    head, tail = lines[:s], lines[e:]
    variants = [("\n".join(head + list(p) + tail) + "\n", p)
                for p in itertools.permutations(decls)][: a.max]

    def run(job):
        txt, perm = job
        r = score(a.unit, txt)
        if "err" in r:
            return (9999, 0, 9999, perm, txt)
        return (r["rwords"] - r["eq"], r["eq"], r["medits"], perm, txt)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(run, variants))
    res.sort(key=lambda r: (r[0], r[2]))
    for diff, eq, med, perm, _ in res[:10]:
        print(f"  diff={diff:3d} eq={eq:3d} medits={med} {perm}")
    best = res[0]
    out = Path(a.source).with_suffix(".best.c")
    out.write_text(best[4])
    print(f"best -> {out} ({best[0]} differing words)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
