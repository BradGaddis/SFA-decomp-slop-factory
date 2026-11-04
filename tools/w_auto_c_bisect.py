#!/usr/bin/env python3
"""Bisect the callee-saved register set of a reconstructed giant function.

The whole residual of a 2,500-instruction switch can be one value kept live too
long: the candidate then saves 13 registers where retail saves 12 and every
register in every body is renumbered. Word percentages are useless for finding
that. This truncates the *bodies* (keeping the case set, hence the dispatch
tree, byte-identical) at a given case index and reports which registers the
prologue actually saves:

    python3 tools/w_auto_c_bisect.py build/scratch/w_auto_c/800B8C50.c --all-blank
    python3 tools/w_auto_c_bisect.py <src> --keep 0-20
    python3 tools/w_auto_c_bisect.py <src> --case 0x36a --blank   # blank one case
    python3 tools/w_auto_c_bisect.py <src> --bisect 20 31
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

CASE = re.compile(r"^            case (0x[0-9a-f]+):$")
BLANK_BODY = "                U8(rec, 0x0d) = 0;\n"


def split(src: str):
    """(head, [(value, body_lines)], tail) around the case labels."""
    lines = src.splitlines(True)
    starts = [i for i, l in enumerate(lines) if CASE.match(l)]
    if not starts:
        raise SystemExit("no case labels at 12-space indent")
    head = "".join(lines[:starts[0]])
    blocks = []
    for k, i in enumerate(starts):
        end = starts[k + 1] if k + 1 < len(starts) else None
        blocks.append([CASE.match(lines[i]).group(1), lines[i], lines[i + 1:end]])
    # the last block runs to the switch's closing brace
    last = blocks[-1][2]
    cut = next(j for j, l in enumerate(last) if l == "            }\n")
    blocks[-1][2] = last[:cut]
    tail = "".join(last[cut:])
    return head, blocks, tail


def render(head, blocks, tail, blank: set[str]) -> str:
    out = [head]
    for val, label, body in blocks:
        out.append(label)
        out.append(BLANK_BODY if val in blank else "".join(body))
    out.append(tail)
    return "".join(out)


def saved_regs(src: str, tag: str) -> tuple[int, list[int], int]:
    work = Path("/var/tmp/w_auto_c/bisect")
    work.mkdir(parents=True, exist_ok=True)
    safe = re.sub(r"[^A-Za-z0-9_.-]", "_", tag)
    cpath = work / f"{safe}.c"
    opath = work / f"{safe}.o"
    cpath.write_text(src)
    ok, log = M.build(cpath, opath, "GC/1.3", ["-Cpp_exceptions", "on"])
    if not ok:
        print(log[-800:])
        raise SystemExit(f"{tag}: does not compile")
    txt = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text",
                 str(opath)]).stdout
    regs: list[int] = []
    for line in txt.splitlines():
        m = re.search(r"\t(stmw|stfd|stb|stw)\s+r(\d+),", line)
        if "\tstmw " in line:
            m = re.search(r"\tstmw\s+r(\d+),", line)
            regs = list(range(int(m.group(1)), 32))
            break
    n = sum(1 for l in txt.splitlines() if re.match(r"\s+[0-9a-f]+:\t", l))
    return len(regs), regs, n


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("--all-blank", action="store_true")
    ap.add_argument("--keep", help="blank every case outside this index range a-b")
    ap.add_argument("--case", action="append", default=[], help="case value to blank")
    ap.add_argument("--blank", action="store_true", help="blank the --case values")
    ap.add_argument("--bisect", nargs=2, type=int, metavar=("LO", "HI"))
    args = ap.parse_args()
    head, blocks, tail = split(Path(args.src).read_text())
    order = [b[0] for b in blocks]
    print(f"{len(blocks)} case blocks: {order[0]} .. {order[-1]}")

    def run(blank: set[str], tag: str):
        n, regs, insns = saved_regs(render(head, blocks, tail, blank), tag)
        lo = regs[0] if regs else None
        print(f"{tag:26s} saved {n:2d} regs r{lo}-r31  {insns} insns")
        return lo

    if args.all_blank:
        run(set(order), "all-blanked")
        return 0
    if args.keep:
        a, b = (int(x) for x in args.keep.split("-"))
        run(set(order[:a]) | set(order[b + 1:]), f"keep[{a}:{b}]")
        return 0
    if args.blank and args.case:
        run(set(args.case), "blank:" + ",".join(args.case))
        return 0
    if args.bisect:
        lo_i, hi_i = args.bisect
        # blank everything after lo_i; if r<retail-first still appears, the live
        # range starts at or before lo_i.
        run(set(order[lo_i + 1:]), f"cut-after[{lo_i}]")
        run(set(order[hi_i + 1:]), f"cut-after[{hi_i}]")
        return 0
    # default: prefix cuts
    for cut in (0, 7, 15, 23, 31, 39, 47, len(order) - 1):
        run(set(order[cut + 1:]), f"cut-after[{cut}]")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
