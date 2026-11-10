#!/usr/bin/env python3
"""Exhaustive source-shape search for one function.

Most remaining failures are not structural: the instruction stream already matches
and only register homes, store order or one type spelling differ. Those are chosen
by mwcc from the *order* of declarations and statements, so the search space is
small and mechanical - a few thousand variants, each a 30 ms compile. This tool
runs that search so a human (or an agent) does not do it by hand.

It permutes, for one function in a TU source:
  * the order of its local declaration block
and reports every variant that scores better than the input.

    python3 tools/permute.py --unit tu_d09 --src /var/tmp/d09b/tu_d09.c \
        --function fn_8019F850 --mode decls
    python3 tools/permute.py --unit m4:fn_8_9DD0 --src src/GF7E01/m4/fn_8_9DD0.c ...

A BASELINE OF -1 IS NOT A RESULT. `score()` used to return -1.00 whenever the build
failed or the retail object could not be the one being compared, and main() printed
that sentinel as "baseline similarity" and exited 0. Units in a REL module were the
common case: the module name was hard-coded to "main", so the retail object of every
m4/m8/... unit was `build/GF7E01/obj/<stem>.o` (absent) and every permutation of a
module unit "exhausted" at -1.00. The baseline is now a hard error that names the
reason; a variant that does not compile is counted and skipped, never scored.
"""
from __future__ import annotations

import argparse
import difflib
import itertools
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

TYPE_WORDS = ("u8", "u16", "u32", "s8", "s16", "s32", "f32", "f64", "int", "BOOL",
              "char", "void", "const", "volatile", "struct")


class ScoreError(RuntimeError):
    """The baseline cannot be measured; the search would be meaningless."""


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


def score(module: str, unit: str, src: Path, tag: str, compiler: str) -> float:
    """Similarity of the instruction stream to retail, or raise ScoreError.

    Raw percentage is positional: one inserted word makes every later word count as
    wrong. Sequence similarity (difflib ratio on the word lists) degrades smoothly
    with the number of edits, which is what a search needs to climb.
    """
    out = ROOT / "build" / "scratch" / "permute"
    out.mkdir(parents=True, exist_ok=True)
    obj = out / f"{tag}.o"
    ok, log = M.build(src, obj, compiler, [])
    if not ok:
        raise ScoreError(f"{src.name}: does not compile\n{(log or '')[-800:]}")
    retail_path = M.unit_paths(module, unit)["retail"]
    if not retail_path.is_file():
        raise ScoreError(f"{retail_path}: no retail object for {module}:{unit}")
    retail = words(retail_path)
    cand = words(obj)
    if not retail:
        raise ScoreError(f"{retail_path}: retail object has no .text")
    if not cand:
        raise ScoreError(f"{obj}: candidate object has no .text")
    return 100.0 * difflib.SequenceMatcher(a=retail, b=cand, autojunk=False).ratio()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True, help="unit name, or module:unit")
    ap.add_argument("--module", default=None, help="module name (default: from --unit)")
    ap.add_argument("--src", required=True)
    ap.add_argument("--function", required=True)
    ap.add_argument("--mode", choices=["decls"], default="decls")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--limit", type=int, default=8)
    args = ap.parse_args(argv)
    if args.module:
        module, unit = args.module, args.unit.rpartition(":")[2] or args.unit
    elif ":" in args.unit:
        module, _, unit = args.unit.partition(":")
    else:
        module, unit = "main", args.unit
    src = Path(args.src)
    if not src.is_file():
        print(f"permute: source {src} does not exist", file=sys.stderr)
        return 1
    text = src.read_text()
    span = find_function(text, args.function)
    if not span:
        print(f"function {args.function} not found in {src}")
        return 1
    lo, hi = span
    lines = text.splitlines()
    block = decl_block(lines, lo, hi)
    if not block:
        print("no leading declaration block")
        return 1
    a, b = block
    decls = lines[a:b + 1]
    var = ROOT / "build" / "scratch" / "permute"
    var.mkdir(parents=True, exist_ok=True)
    try:
        best = score(module, unit, src, "base", args.compiler)
    except ScoreError as exc:
        # Never print a sentinel as if it were a measurement: the whole point of the
        # tool is a claim about permutations, which is unsound without a baseline.
        print(f"permute: baseline unavailable for {module}:{unit}: {exc}", file=sys.stderr)
        return 3
    print(f"baseline similarity {best:.2f}  ({len(decls)} declarations)")
    tag = 0
    skipped = 0
    best_src: Path | None = None

    base_suffix = src.suffix or ".c"

    def evaluate(order) -> tuple[float | None, Path]:
        nonlocal tag, skipped
        tag += 1
        # Keep the base body's extension: it selects -lang=c vs c++.
        cand = var / f"v{tag}{base_suffix}"
        cand.write_text("\n".join(lines[:a] + list(order) + lines[b + 1:]) + "\n")
        try:
            return score(module, unit, cand, f"v{tag}", args.compiler), cand
        except ScoreError:
            skipped += 1
            return None, cand

    if len(decls) <= 7 and args.mode == "decls":
        # small enough for the exact answer
        for order in itertools.permutations(decls):
            pct, cand = evaluate(order)
            if pct is not None and pct > best:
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
                    if pct is not None and pct > best + 1e-9:
                        best, order, best_src = pct, trial, cand
                        improved = True
                        print(f"{pct:7.2f}  {cand.name}  (move {i}->{j})")
                        break
                if improved:
                    break
    print(f"best similarity {best:.2f}"
          + (f"  ({skipped} variant(s) did not compile and were skipped)" if skipped else ""))
    if best_src is not None:
        print(f"source: {best_src}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
