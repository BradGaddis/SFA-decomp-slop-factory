#!/usr/bin/env python3
"""Per-case-body diff for a giant switch function.

A whole-unit percentage is useless for a 2,500-instruction switch: one body that
gains four instructions shifts every following branch target, so the word diff
is noise. Bodies are paired by the constants they pass to calls (`li r3,K; bl`),
which are unique per case, and compared with branch displacements normalised.

    python3 tools/w_auto_c_bodies.py main:auto_fn_800B8C50_text <cand.o>
    python3 tools/w_auto_c_bodies.py main:auto_fn_800B8C50_text <cand.o> --body 0x36a
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs  # noqa: E402

BR = re.compile(r"\b0x[0-9a-f]+\b")


def disasm(code: bytes):
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    md.detail = False
    md.skipdata = True
    return [(i.address, i.mnemonic, i.op_str) for i in md.disasm(code, 0)]


def bodies(ins):
    tree_k = None
    for k, (off, mn, op) in enumerate(ins):
        if mn == "lhz" and ", 4(r" in op and k + 1 < len(ins) and ins[k + 1][1] == "cmpwi":
            tree_k = k
            break
    if tree_k is None:
        raise SystemExit("no dispatch tree")
    allowed = {"cmpwi", "cmplwi", "beq", "bne", "bge", "blt", "ble", "bgt", "b", "li", "lhz"}
    k = tree_k
    while k < len(ins) and ins[k][1] in allowed:
        k += 1
    tree_start, tree_end = ins[tree_k][0], ins[k][0]
    targets = {int(op, 16) for off, mn, op in ins
               if tree_start <= off < tree_end
               and mn in ("beq", "bge", "blt", "ble", "bgt", "bne", "b") and op.startswith("0x")}
    starts = sorted(t for t in targets if t >= tree_end)
    starts.append(ins[-1][0] + 4)
    return [(starts[i], starts[i + 1]) for i in range(len(starts) - 1)]


def norm(ins, lo, hi):
    return [f"{mn} {BR.sub('T', op)}" for o, mn, op in ins if lo <= o < hi]


def keys(ins, lo, hi):
    """Constants passed to calls inside the span, in order."""
    out = []
    body = [x for x in ins if lo <= x[0] < hi]
    for i, (o, mn, op) in enumerate(body):
        if mn == "bl" and i and body[i - 1][1] == "li" and body[i - 1][2].startswith("r3,"):
            out.append(body[i - 1][2].split(",")[1].strip())
    return tuple(out)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("cand")
    ap.add_argument("--body", type=lambda s: int(s, 0))
    ap.add_argument("--limit", type=int, default=10)
    args = ap.parse_args()
    module, _, stem = args.unit.rpartition(":")
    retail = M.unit_paths(module, stem)["retail"]
    r_ins = disasm(M.section_bytes(retail)[".text"])
    c_ins = disasm(M.section_bytes(Path(args.cand))[".text"])
    rs, cs = bodies(r_ins), bodies(c_ins)
    rl = [norm(r_ins, *s) for s in rs]
    cl = [norm(c_ins, *s) for s in cs]
    rk = [keys(r_ins, *s) for s in rs]
    ck = [keys(c_ins, *s) for s in cs]
    pairs, used = [], set()
    for i, k in enumerate(rk):
        for j, k2 in enumerate(ck):
            if j in used or k != k2 or not k:
                continue
            pairs.append((i, j))
            used.add(j)
            break
    print(f"retail bodies {len(rs)}, candidate {len(cs)}, paired {len(pairs)}")
    bad = []
    for i, j in pairs:
        if rl[i] == cl[j]:
            continue
        bad.append((i, j))
    print(f"identical {len(pairs) - len(bad)}, differing {len(bad)}")
    show = bad
    if args.body is not None:
        show = [(i, j) for i, j in bad if any(
            f"{args.body:#x}" in t for t in rl[i])]
    for i, j in show[:args.limit]:
        ra, ca = rl[i], cl[j]
        fd = next((k for k in range(min(len(ra), len(ca))) if ra[k] != ca[k]), 0)
        print(f"\nbody {i} calls={rk[i]} retail 0x{rs[i][0]:x} {len(ra)} insns"
              f" | cand {len(ca)} insns, first diff at {fd}")
        for k in range(max(0, fd - 1), min(fd + 5, max(len(ra), len(ca)))):
            a = ra[k] if k < len(ra) else "-"
            b = ca[k] if k < len(ca) else "-"
            print(f" {' ' if a == b else '*'} {a:34s} | {b}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
