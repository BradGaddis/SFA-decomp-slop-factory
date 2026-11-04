#!/usr/bin/env python3
"""Reorder a reconstructed switch's case labels into retail's emission order.

MWCC emits case bodies in source order, while the dispatch tree depends only on
the case-value set. A reconstruction written in ascending numeric order therefore
emits the same tree but a different body layout, and every branch target differs.
Retail's source order is recoverable: the bodies sit at increasing addresses in
emission order, so sorting the case values by their body address reproduces it.

    python3 tools/w_auto_c_order.py auto_fn_800B8C50_text <src.c> -o <out.c>
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import w_auto_c_bisect as BIS  # noqa: E402
from w_auto_c_cfg import parse  # noqa: E402

COND = {"beq", "bne", "bge", "blt", "ble", "bgt"}


def value_body_map(unit: str):
    rows = parse(unit)
    at = {addr: i for i, (_, addr, _, _) in enumerate(rows)}
    order = [addr for _, addr, _, _ in rows]
    insn = {addr: (mn, op) for _, addr, mn, op in rows}
    k = next(i for i, (_, _, mn, op) in enumerate(rows)
             if mn == "lhz" and ", 0x4(r" in op and i + 1 < len(rows)
             and rows[i + 1][2] == "cmpwi")
    allowed = {"cmpwi", "cmplwi", "beq", "bne", "bge", "blt", "ble", "bgt", "b", "li", "lhz"}
    j = k
    while j < len(rows) and rows[j][2] in allowed:
        j += 1
    tree_lo, tree_hi = rows[k][1], rows[j][1]

    def step(v):
        pc = rows[k][1]
        imm = 0
        for _ in range(400):
            mn, op = insn[pc]
            if mn in ("cmpwi", "cmplwi"):
                imm = int(op.split(",")[1].strip(), 0)
                pc = order[at[pc] + 1]
                continue
            if mn in COND:
                taken = {"beq": v == imm, "bne": v != imm, "bge": v >= imm,
                         "blt": v < imm, "ble": v <= imm, "bgt": v > imm}[mn]
                t = op.split()[-1].replace(".L_", "")
                if taken:
                    inside = tree_lo <= t < tree_hi
                    if inside and insn[t][0] in ("cmpwi", "cmplwi", "lhz", "li"):
                        pc = t
                        continue
                    return t
                pc = order[at[pc] + 1]
                continue
            if mn == "b":
                return op.split()[-1].replace(".L_", "")
            pc = order[at[pc] + 1]
        raise SystemExit("deep")

    m = {}
    for v in range(0x400):
        t = step(v)
        m.setdefault(t, []).append(v)
    return {v: int(t, 16) for t, vs in m.items() for v in vs}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("-o", "--out")
    args = ap.parse_args()
    vmap = value_body_map(args.unit)
    src = Path(args.src).read_text()
    head, blocks, tail = BIS.split(src)
    have = {b[0]: b for b in blocks}
    ordered = sorted(vmap, key=lambda v: vmap[v])
    missing = [hex(v) for v in ordered if f"0x{v:x}" not in have]
    if missing:
        print("values in retail with no case block here:", missing)
    new = [have[f"0x{v:x}"] for v in ordered if f"0x{v:x}" in have]
    extra = [b[0] for b in blocks if b[0] not in {f"0x{v:x}" for v in vmap}]
    if extra:
        print("case blocks absent from retail's map:", extra)
    out = [head] + [lbl + "".join(body) for _, lbl, body in new] + [tail]
    text = "".join(out)
    dest = Path(args.out or args.src)
    dest.write_text(text)
    print(f"wrote {dest} with {len(new)} cases in retail emission order:")
    print(" ".join(hex(v) for v in ordered if f"0x{v:x}" in have))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
