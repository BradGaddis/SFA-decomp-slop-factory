#!/usr/bin/env python3
"""Print the store table of a retail body: which value each store writes, in address order.

The table-builder family in this band (`fn_801BA608`, `fn_801DAD94`, `fn_801B8AF8`, ...) is a
few loops of constant stores, and the values are computed at run time with
`li`/`ori`/`neg`/`clrlwi`/`extsh` rather than being literals. Reading 200 instructions to
recover `(offset, value)` by hand is where the time goes, so this walks the instruction stream
with a tiny constant tracker and prints the table the body actually builds.

    python3 tools/w_slice15_storetable.py --unit main:fn_801BA608
    python3 tools/w_slice15_storetable.py --asm build/GF7E01/asm/fn_801BA608.s --json
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

LINE = re.compile(r"^\s*/\* [0-9A-F]{8} [0-9A-F]+ [0-9A-F ]+\*/\s+(.+)$")
OP = re.compile(r"^(\S+)\s*(.*)$")
MEM = re.compile(r"(-?0x[0-9A-Fa-f]+|-?\d+)\((r\d+)\)")


def parse_imm(tok: str) -> int | None:
    tok = tok.strip()
    try:
        return int(tok, 0)
    except ValueError:
        return None


def table(ins: list[str]) -> list[dict]:
    regs: dict[str, int | None] = {}
    out = []
    for insn in ins:
        m = OP.match(insn)
        if not m:
            continue
        op, rest = m.group(1), m.group(2)
        args = [a.strip() for a in rest.split(",")] if rest else []
        if op == "li" and len(args) == 2:
            regs[args[0]] = parse_imm(args[1])
        elif op == "lis" and len(args) == 2:
            v = parse_imm(args[1])
            regs[args[0]] = None if v is None else (v << 16)
        elif op == "ori" and len(args) == 3:
            b, c = (parse_imm(x) for x in args[1:])
            regs[args[0]] = None if None in (regs.get(args[1]), c) else (
                (regs[args[1]] or 0) | (c or 0))
        elif op == "addi" and len(args) == 3:
            d = parse_imm(args[2])
            base = regs.get(args[1])
            regs[args[0]] = None if None in (base, d) else base + d
        elif op in ("neg", "subfic") and len(args) == 2:
            v = regs.get(args[1])
            regs[args[0]] = None if v is None else (-v & 0xFFFFFFFF)
        elif op == "subi" and len(args) == 3:
            d = parse_imm(args[2])
            v = regs.get(args[1])
            regs[args[0]] = None if None in (v, d) else ((v or 0) - (d or 0))
        elif op == "clrlwi" and len(args) == 3:
            n = parse_imm(args[2])
            v = regs.get(args[1])
            regs[args[0]] = None if None in (v, n) else ((v or 0) & ((1 << (32 - (n or 0))) - 1))
        elif op == "extsh" and len(args) == 2:
            v = regs.get(args[1])
            regs[args[0]] = None if v is None else (((v & 0xFFFF) ^ 0x8000) - 0x8000)
        elif op in ("sth", "stb", "stw", "stfs", "sthu", "stbu", "stwu") and len(args) == 2:
            mm = MEM.search(args[1])
            reg = args[0]
            if mm:
                off = parse_imm(mm.group(1))
                base = mm.group(2)
                val = regs.get(reg)
                out.append({"insn": insn, "op": op, "base": base, "off": off,
                            "update": op in ("sthu", "stbu", "stwu"),
                            "reg": reg, "value": None if val is None else f"0x{val & 0xFFFF:04X}",
                            "value32": None if val is None else f"0x{val & 0xFFFFFFFF:08X}"})
        elif op in ("mr", "add", "subf", "and", "or", "slwi", "srwi", "lwz", "lhz", "lbz",
                    "lhzx", "lbzx", "lwzx", "sthx", "stbx", "stwx", "blr", "bl", "bctrl",
                    "mtctr", "cmpwi", "cmplwi", "cmpw", "bge", "ble", "bne", "beq", "blt",
                    "bgt", "b", "bdnz", "stwu", "mflr", "mtlr", "stwux", "rlwimi", "and.", "or.",
                    "srwi.", "mr.", "extsb", "extsb.", "srawi", "rlwinm", "slwi.", "addic.", "srawi."):
            # results of these are tracked as unknown
            if args and op in ("mr", "add", "subf", "and", "or", "slwi", "srwi", "lwz",
                               "lhz", "lbz", "lhzx", "lbzx", "lwzx", "rlwinm", "extsb",
                               "srawi"):
                regs[args[0]] = None
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit")
    ap.add_argument("--asm")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--bases", default="", help="comma list of base registers to keep")
    a = ap.parse_args(argv)
    if a.asm:
        path = Path(a.asm)
    elif a.unit:
        module, _, name = a.unit.rpartition(":")
        path = Path(M.unit_paths(module or "main", name)["asm"])
    else:
        ap.error("need --unit or --asm")
    ins = []
    for line in path.read_text().splitlines():
        m = LINE.match(line)
        if m:
            ins.append(m.group(1))
    rows = table(ins)
    keep = {b.strip() for b in a.bases.split(",") if b.strip()}
    if keep:
        rows = [r for r in rows if r["base"] in keep]
    if a.json:
        print(json.dumps(rows, indent=1))
    else:
        for r in rows:
            print(f'{r["insn"]:40s} -> {r["base"]}+{r["off"]:5} = {r["value"]}')
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
