#!/usr/bin/env python3
"""Exhaustive source-shape search for one function.

Most remaining failures are not structural: the instruction stream already matches
and only register homes, store order or one type spelling differ. Those are chosen
by mwcc from the *order* of declarations and statements, so the search space is
small and mechanical - a few thousand variants, each a 30 ms compile. This tool
runs that search so a human (or an agent) does not do it by hand.

It permutes, for one function in a TU source:
  * the order of its local declaration block
  * optionally the order of a marked run of statements
and reports every variant that scores better than the input.

    python3 tools/permute.py --unit tu_d09 --src /var/tmp/d09b/tu_d09.c \
        --function fn_8019F850 --mode decls
    python3 tools/permute.py ... --mode statements --from 12 --to 18
"""
from __future__ import annotations

import argparse
import difflib
import itertools
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

TYPE_WORDS = ("u8", "u16", "u32", "s8", "s16", "s32", "f32", "f64", "int", "BOOL",
              "char", "void", "const", "volatile", "struct")


def find_function(text: str, name: str) -> tuple[int, int] | None:
    lines = text.splitlines()
    start = None
    for i, line in enumerate(lines):
        if line.startswith((" ", "\t")):
            continue
        if f"{name}(" in line and ";" not in line:
            start = i
            break
    if start is None:
        return None
    depth = 0
    for j in range(start, len(lines)):
        depth += lines[j].count("{") - lines[j].count("}")
        if "{" in lines[j] and depth == 0:
            return start, j
    return start, len(lines) - 1


def decl_block(lines: list[str], lo: int, hi: int) -> tuple[int, int] | None:
    """The leading run of simple declarations inside the function body."""
    i = lo
    while i <= hi and "{" not in lines[i]:
        i += 1
    start = i + 1
    end = start
    while end <= hi:
        s = lines[end].strip()
        if not s:
            end += 1
            continue
        if s.endswith(";") and not s.startswith(("return", "if", "for", "while", "switch", "else")) \
                and any(w in s.split()[0] for w in TYPE_WORDS):
            end += 1
            continue
        break
    return (start, end - 1) if end > start else None


def words(obj: Path) -> list[int]:
    data = M.section_bytes(obj).get(".text", b"")
    return [int.from_bytes(data[i:i + 4], "big") for i in range(0, len(data) - 3, 4)]


def score(unit: str, src: Path, tag: str, compiler: str) -> float:
    """Similarity of the instruction stream to retail.

    Raw percentage is positional: one inserted word makes every later word count as
    wrong. Sequence similarity (difflib ratio on the word lists) degrades smoothly
    with the number of edits, which is what a search needs to climb.
    """
    out = ROOT / "build" / "scratch" / "permute"
    out.mkdir(parents=True, exist_ok=True)
    obj = out / f"{tag}.o"
    if not M.build(src, obj, compiler, [])[0]:
        return -1.0
    retail = words(M.unit_paths("main", unit)["retail"])
    cand = words(obj)
    if not retail or not cand:
        return -1.0
    return 100.0 * difflib.SequenceMatcher(a=retail, b=cand, autojunk=False).ratio()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--function", required=True)
    ap.add_argument("--mode", choices=["decls"], default="decls")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--limit", type=int, default=8)
    args = ap.parse_args(argv)
    src = Path(args.src)
    text = src.read_text()
    span = find_function(text, args.function)
    if not span:
        print(f"function {args.function} not found")
        return 1
    lo, hi = span
    lines = text.splitlines()
    block = decl_block(lines, lo, hi)
    if not block:
        print("no leading declaration block")
        return 1
    a, b = block
    decls = lines[a:b + 1]
    base = M.score("main", args.unit, M.unit_paths("main", args.unit)["retail"] if False else None) if False else None
    var = ROOT / "build" / "scratch" / "permute"
    var.mkdir(parents=True, exist_ok=True)
    best = score(args.unit, src, "base", args.compiler)
    print(f"baseline similarity {best:.2f}  ({len(decls)} declarations)")
    tag = 0

    def evaluate(order) -> tuple[float, Path]:
        nonlocal tag
        tag += 1
        cand = var / f"v{tag}.c"
        cand.write_text("\n".join(lines[:a] + list(order) + lines[b + 1:]) + "\n")
        return score(args.unit, cand, f"v{tag}", args.compiler), cand

    if len(decls) <= 7 and args.mode == "decls":
        # small enough for the exact answer
        for order in itertools.permutations(decls):
            pct, cand = evaluate(order)
            if pct > best:
                best, best_src = pct, cand
                print(f"{pct:7.2f}  {cand.name}")
    else:
        # hill-climb over swaps and moves: linear in the number of declarations
        order = list(decls)
        improved = True
        while improved:
            improved = False
            for i in range(len(order)):
                for j in range(len(order)):
                    if i == j:
                        continue
                    trial = list(order)
                    item = trial.pop(i)
                    trial.insert(j, item)
                    pct, cand = evaluate(trial)
                    if pct > best + 1e-9:
                        best, order, best_src = pct, trial, cand
                        improved = True
                        print(f"{pct:7.2f}  {cand.name}  (move {i}->{j})")
                        break
                if improved:
                    break
    print(f"best similarity {best:.2f}")
    if 'best_src' in dir() or 'best_src' in locals():
        print(f"source: {best_src}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
