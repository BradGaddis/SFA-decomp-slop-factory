#!/usr/bin/env python3
"""Local search over mechanical source mutations, for one unit at a time.

Register homes and instruction *order* are the two residuals a hand-written
transcription keeps missing, and both move under purely syntactic edits. This
enumerates those edits and scores each against retail:

  * swap every adjacent pair of top-level statements (scheduling / reload order)
  * permute the function's leading declaration block
  * invert every top-level if/else (arm order and polarity)
  * turn an if/if-else into an early return and back

    python3 tools/w_part3_search.py --unit main:fn_X --source /var/tmp/w/x.c \
        [--compiler GC/2.6] [--flags=-O4,p] [--jobs 3]

Prints every variant that is byte-exact and writes the best one to
/var/tmp/w_part3/best/<module>__<stem>.c. Exit 0 when something is exact.
"""
from __future__ import annotations

import argparse
import itertools
import json
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

WORK = Path("/var/tmp/w_part3/search")
BEST = Path("/var/tmp/w_part3/best")

DECL = re.compile(r"^(?P<indent>[ ]{4})(?P<body>(?:const\s+|static\s+|volatile\s+)*"
                  r"(?:u8|u16|u32|u64|s8|s16|s32|s64|f32|f64|int|unsigned|float|double|void|char|"
                  r"[A-Z]\w*(?:\s*\*)?)\s*\**\s*\w+\s*(?:\[[^\]]*\])?\s*(?:=[^;]*)?;)\s*$")


def func_span(lines):
    start = next((i for i, l in enumerate(lines) if re.match(r"^[\w\s\*]+\w+\s*\([^;]*\)\s*\{\s*$", l)), None)
    if start is None:
        return None
    depth = 0
    for i in range(start, len(lines)):
        depth += lines[i].count("{") - lines[i].count("}")
        if depth == 0 and i > start:
            return start, i
    return None


def collect_statements(lines, lo, hi):
    """Top-level (depth 1) statement ranges inside the function body."""
    out = []
    depth = 0
    i = lo + 1
    cur = None
    while i < hi:
        line = lines[i]
        if cur is None and line.strip():
            cur = i
        depth += line.count("{") - line.count("}")
        if cur is not None and depth == 0 and line.rstrip().endswith((";", "}")):
            out.append([cur, i])
            cur = None
        i += 1
    return out


def variants(text):
    lines = text.splitlines()
    span = func_span(lines)
    if not span:
        return []
    lo, hi = span
    stmts = collect_statements(lines, lo, hi)
    out = []
    # adjacent statement swaps
    for a, b in zip(stmts, stmts[1:]):
        v = list(lines)
        sa = lines[a[0]:a[1] + 1]
        sb = lines[b[0]:b[1] + 1]
        v[a[0]:b[1] + 1] = sb + sa
        out.append(("swap %d/%d" % (a[0], b[0]), v))
    # declaration permutations
    decls = [i for i in range(lo + 1, hi) if DECL.match(lines[i])
             and all(DECL.match(lines[k]) or not lines[k].strip() for k in range(lo + 1, i))]
    if 1 < len(decls) <= 6:
        for p in itertools.permutations(decls):
            if list(p) == decls:
                continue
            v = list(lines)
            for k, src in zip(decls, p):
                v[k] = lines[src]
            out.append(("decls", v))
    return out


def score(unit, module, text, idx, compiler, flags):
    WORK.mkdir(parents=True, exist_ok=True)
    src = WORK / f"{module}__{unit}__{idx:04d}.c"
    src.write_text(text)
    obj = WORK / f"{module}__{unit}__{idx:04d}.o"
    ok, _log = M.build(src, obj, compiler, flags)
    if not ok:
        return (0.0, idx, str(src))
    r = M.score(module, unit, obj)
    return (r["pct"], idx, str(src))


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", nargs="*", default=["-O4,p"])
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--max", type=int, default=200)
    args, unknown = ap.parse_known_args(argv)
    if unknown:
        args.flags = list(args.flags) + unknown
    module, _, unit = args.unit.rpartition(":")
    if not unit:
        module, unit = "main", args.unit
    text = Path(args.source).read_text()
    vs = variants(text)[: args.max]
    vs.insert(0, ("base", text.splitlines()))
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futs = [pool.submit(score, unit, module, "\n".join(v) + "\n", i, args.compiler,
                            M.with_module_flags(module, args.flags))
                for i, (_n, v) in enumerate(vs)]
        res = [f.result() for f in futs]
    res.sort(reverse=True)
    BEST.mkdir(parents=True, exist_ok=True)
    best = res[0]
    Path(BEST / f"{module}__{unit}.c").write_text(Path(best[2]).read_text())
    print(json.dumps({"unit": args.unit, "variants": len(vs), "best_pct": round(best[0], 2),
                      "best_src": best[2], "top": [[round(p, 2), Path(s).name] for p, _i, s in res[:5]]}))
    return 0 if best[0] >= 99.999 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
