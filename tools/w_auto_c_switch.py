#!/usr/bin/env python3
"""Recover a sparse switch's case->body map from MWCC's dispatch tree.

MWCC compiles a large sparse `switch` into a binary search tree of
`cmpwi rX,imm` + `beq/bge/blt/ble` branch pairs. Every leaf is a case body, and
a body reached from a `bge` covers a whole interval of consecutive values (two
or more `case` labels sharing one body). Enumerating the tree for every value in
range gives the case set exactly, before a single line of the body is written.

    python3 tools/w_auto_c_switch.py auto_fn_800B8C50_text 0x800B8D10 0x3b5
"""
from __future__ import annotations

import argparse

from w_auto_c_cfg import parse

COND = {"beq", "bne", "bge", "blt", "ble", "bgt"}


def recover(unit: str, start: str, top: int, end: str | None = None):
    rows = parse(unit)
    at = {addr: i for i, (_, addr, _, _) in enumerate(rows)}
    insn = {addr: (mn, op) for _, addr, mn, op in rows}
    order = [addr for _, addr, _, _ in rows]

    def target_of(op: str) -> str:
        return op.split()[-1]

    def step(value: int) -> str:
        pc = f"{int(start, 16):08X}"
        imm = 0
        for _ in range(200):
            mn, op = insn[pc]
            if mn == "cmpwi" or mn == "cmplwi" or mn == "cmpw":
                imm = int(op.split(",")[1].strip(), 0)
                pc = order[at[pc] + 1]
                continue
            if mn in COND:
                taken = {"beq": value == imm, "bne": value != imm, "bge": value >= imm,
                         "blt": value < imm, "ble": value <= imm, "bgt": value > imm}[mn]
                tgt = target_of(op)
                if taken:
                    tgt_addr = tgt.replace(".L_", "")
                    in_tree = (end is None or int(tgt_addr, 16) < int(end, 16))
                    if in_tree and at.get(tgt_addr) is not None and rows[at[tgt_addr]][2] in (
                            "cmpwi", "cmplwi", "lhz"):
                        pc = tgt_addr
                        continue
                    return tgt
                pc = order[at[pc] + 1]
                continue
            if mn == "b":
                return target_of(op)
            if mn in ("lhz", "li"):
                pc = order[at[pc] + 1]
                continue
            raise SystemExit(f"unexpected {mn} {op} at 0x{pc}")
        raise SystemExit("tree too deep")

    bind: dict[str, list[int]] = {}
    for v in range(top + 1):
        bind.setdefault(step(v), []).append(v)

    for name, vals in sorted(bind.items(), key=lambda kv: kv[1][0]):
        runs, lo, prev = [], vals[0], vals[0]
        for v in vals[1:]:
            if v != prev + 1:
                runs.append((lo, prev))
                lo = v
            prev = v
        runs.append((lo, prev))
        fmt = ", ".join(f"0x{a:x}" if a == b else f"0x{a:x}-0x{b:x}" for a, b in runs)
        print(f"{name:14s} <- {fmt}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("start")
    ap.add_argument("top", nargs="?", default="0x100", type=lambda s: int(s, 0))
    ap.add_argument("--end", help="first case-body address; tree is [start,end)")
    args = ap.parse_args()
    return recover(args.unit, args.start, args.top, args.end)


if __name__ == "__main__":
    raise SystemExit(main())
