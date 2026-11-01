#!/usr/bin/env python3
"""Spelling search for one interpreter case body, in isolation.

A body that is the right size but the wrong *instruction selection* (retail
`slwi.`/`bge` where the candidate emits `rlwinm.`/`beq`, `clrrwi` where it
emits a folded `rlwinm`, ...) is a question about one expression, not about the
whole 4000-word function.  Compiling the whole unit to answer it costs ~40 s and
mixes in register pressure from 85 other bodies; compiling a 20-line fragment
that contains the same expressions costs ~0.1 s and answers only the instruction
question.

    python3 tools/interp_micro.py --unit main:fn_801BE2FC --op 0 --dir v/

Each `*.c` in --dir must define one function.  Every variant is compiled with
the unit's real compiler and flags, and its instruction *shapes* (mnemonics with
registers canonicalised, branch destinations folded) are aligned against the
retail body.  Registers are deliberately ignored here: a fragment cannot
reproduce the function's allocation, and pretending otherwise is how a spelling
search turns into a false positive.  Decisions are made on instruction
selection; the whole-unit probe then decides on registers.
"""
from __future__ import annotations

import argparse
import difflib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import insn_diff as D  # noqa: E402
import interp_cases as IC  # noqa: E402
import match as M  # noqa: E402

BRANCH = {"b", "bc", "blt", "bgt", "beq", "bne", "bge", "ble", "bso", "bns",
          "bdnz", "bdz", "bctrl", "blr", "bf", "bso", "bun"}
REG = re.compile(r"\br\d+\b")


def shape(ins: str) -> str:
    mn, _, ops = ins.partition(" ")
    if mn in BRANCH:
        return mn + " *"
    seen: dict[str, str] = {}

    def sub(m):
        k = m.group(0)
        if k not in seen:
            seen[k] = "r%d" % len(seen)
        return seen[k]

    # objdump and capstone space operands differently (`r0,r0,1` vs `r0, r0, 1`);
    # the shape has to be independent of which disassembler produced the line.
    return mn + " " + REG.sub(sub, ops.replace(" ", ""))


def retail_body(unit: str, op: int) -> tuple[list[str], int]:
    stem = unit.rpartition(":")[2]
    g, words = IC.table(stem, IC.base_addr(stem))
    for t, b in g.items():
        if op in b["ops"]:
            return [x["mn"] + " " + x["ops"] for x in b["ins"]], words[b["ops"][0]]
    raise SystemExit(f"op {op} not in {stem}")


def score(ref: list[str], cand: list[str]) -> tuple[int, list[str]]:
    R = [shape(x) for x in ref]
    C = [shape(x) for x in cand]
    sm = difflib.SequenceMatcher(None, R, C, autojunk=False)
    got = sum(bl.size for bl in sm.get_matching_blocks())
    bad = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        for k in range(max(i2 - i1, j2 - j1)):
            l = ref[i1 + k] if i1 + k < i2 else ""
            r = cand[j1 + k] if j1 + k < j2 else ""
            bad.append("  retail %-38s | %s" % (l, r))
    return got, bad


def prefix_score(ref: list[str], cand: list[str]) -> int:
    """Length of the identical leading run of instruction shapes."""
    n = 0
    for a, b in zip(ref, cand):
        if shape(a) != shape(b):
            break
        n += 1
    return n


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--op", type=int, required=True)
    ap.add_argument("--dir", required=True)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append")
    ap.add_argument("--top", type=int, default=5)
    ap.add_argument("--limit", type=int, default=0,
                    help="compare only the first N retail instructions (the decoder)")
    ap.add_argument("--prefix", action="store_true",
                    help="rank by the length of the identical leading run")
    a = ap.parse_args(argv)

    ref, addr = retail_body(a.unit, a.op)
    if a.limit:
        ref = ref[:a.limit]
    print("retail op %d @ 0x%08X  %d instructions" % (a.op, addr, len(ref)))
    flags = ["-O4,p", "-sdata", "0", "-sdata2", "0"] + (a.flag or [])
    work = Path("/var/tmp/w_interp4/micro") if Path("/var/tmp/w_interp4").is_dir() \
        else ROOT / "build" / "scratch" / "interp_micro"
    work.mkdir(parents=True, exist_ok=True)
    out = []
    for src in sorted(Path(a.dir).glob("*.c")):
        obj = work / (src.stem + ".o")
        ok, log = M.build(src, obj, a.compiler, flags)
        if not ok:
            out.append((-1, src.name, ["  COMPILE-FAIL " + (log.strip().splitlines() or ["?"])[-1][:200]]))
            continue
        got, bad = score(ref, D.instructions(obj))
        if a.prefix:
            got = prefix_score(ref, D.instructions(obj))
        out.append((got, src.name, bad))
        print("%-28s %3d/%3d" % (src.name, got, len(ref)))
    out.sort(key=lambda x: -x[0])
    for got, name, bad in out[:a.top]:
        print("=" * 72)
        print("%s  %d/%d" % (name, got, len(ref)))
        for b in bad:
            print(b)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
