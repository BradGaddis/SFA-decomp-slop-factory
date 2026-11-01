#!/usr/bin/env python3
"""Transcribe a straight-line retail body into C: a store forest becomes assignments.

A large share of the unmatched mid-size main units are *initialisers*: one basic block
that writes 100-200 constants into fields of one or two structs. `fn_801DAD94` (912 B)
is 194 stores and 2 branches. Reading those by hand is transcription, not
decompilation, and hand transcription is where offsets and constants go silently
wrong.

This tool reads the project's split assembly for one unit, solves the register file
symbolically, and emits candidate C: every `stb/sth/stw/stfs` of a known value becomes
`*(TYPE *)(base + off) = value;` in the retail *emitted* order, with register-to-
register moves, memory copies and symbol addresses carried through. The result is not
a faithful source - the retail loops are flattened - but it is a compilable body whose
diff isolates the parts a human still has to decide (where the loops are, what the
record stride is) instead of hiding them behind 200 hand-typed offsets.

    python3 tools/store_body.py --unit main:fn_801DAD94 --out cand.c

What it reports instead of guessing: an unknown register value, a store through a
computed address, a float literal, or a control-flow instruction. Saying so beats
emitting a body that scores 40% for the wrong reason.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

INS = re.compile(r"^\s*/\*.*?\*/\t(.*)$", re.M)
STORE = {"stb": ("u8", 1), "sth": ("u16", 2), "stw": ("u32", 4), "stfs": ("f32", 4)}
BRANCH = ("b", "beq", "bne", "bge", "blt", "bgt", "ble", "blr", "bl", "bdnz")
NOISE = ("mflr", "mtlr", "stwu", "nop", "cmpwi", "cmplwi", "cmpw", "cmplw", "and",
         "or", "srwi", "slwi", "extsb", "neg", "subf", "add", "addc", "adde", "rlwimi")


def ops_of(unit: str) -> list[str]:
    asm = M.BUILD / "asm" / f"{unit.split(':')[-1]}.s"
    if not asm.is_file():
        raise SystemExit(f"no split assembly for {unit}: {asm}")
    return INS.findall(asm.read_text())


def value_of(op: str, regs: dict[str, str]) -> tuple[bool, str | None]:
    """(handled, value) for a register-defining instruction."""
    t = op.split()
    if not t:
        return False, None
    m, args = t[0], [a.strip() for a in " ".join(t[1:]).split(",")] if len(t) > 1 else []
    try:
        if m in ("li",) and len(args) == 2:
            return True, str(int(args[1], 0))
        if m == "lis" and len(args) == 2:
            if "@" in args[1]:
                return True, "SYM:" + args[1].split("@")[0]
            return True, str(int(args[1], 0) << 16)
        if m == "subi" and len(args) == 2:
            return True, str(-int(args[1], 0))
        if m == "mr" and len(args) == 2:
            return True, regs.get(args[1])
        if m == "addi" and len(args) == 3:
            a, b = regs.get(args[1]), args[2]
            if a is None:
                return True, None
            if "@" in b and a.startswith("SYM:"):
                return True, a
            return True, f"(({a}) + {int(b, 0)})"
        if m == "subi" and len(args) == 3:
            a, b = regs.get(args[1]), args[2]
            if a is None:
                return True, None
            return True, f"(({a}) - {int(b, 0)})"
        if m in ("lwz", "lhz", "lbz") and len(args) == 2:
            mo = re.match(r"(-?\w+)\((r\d+)\)", args[1])
            if mo and mo.group(2) in BASES:
                return True, f"MEM:{BASES[mo.group(2)]}:{int(mo.group(1), 0):#x}"
    except ValueError:
        return True, None
    return False, None


BASES: dict[str, str] = {}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--name", default=None, help="emitted function name (default: unit stem)")
    args = ap.parse_args(argv[1:])
    unit = args.unit
    name = args.name or unit.split(":")[-1]
    ops = ops_of(unit)

    regs: dict[str, str] = {}
    stores: list[str] = []
    unknown: list[str] = []
    for op in ops:
        t = op.split()
        if not t:
            continue
        m = t[0]
        if m in STORE:
            mm = re.match(r"(\w+) (r\d+|f\d+), (-?\w+)\((r\d+)\)", op)
            if not mm:
                unknown.append(op)
                continue
            dst, off_s, b = mm.group(2), mm.group(3), mm.group(4)
            if b not in BASES:
                BASES[b] = "p" if not BASES else f"p{len(BASES)}"
            off = int(off_s, 0)
            val = regs.get(dst)
            if val is None:
                unknown.append(op)
                continue
            ty = STORE[m][0]
            if val.startswith("MEM:"):
                _, mb, moff = val.split(":")
                expr = f"*({ty} *)({mb} + {moff})"
            elif val.startswith("SYM:"):
                expr = f"({ty})(u32){val[4:]}"
            elif ty == "f32":
                expr = f"{val}" if re.match(r"^-?\d", val) else f"({ty})({val})"
            else:
                n = int(val) if re.fullmatch(r"-?\d+", val) else None
                expr = f"0x{n & 0xFFFFFFFF:X}" if n is not None and n < 0 else val
            stores.append(f"    *({ty} *)({BASES[b]} + {off:#x}) = {expr};")
            continue
        if m in ("stfs",):
            unknown.append(op)
            continue
        if m in BRANCH:
            unknown.append(op + "   (control flow)")
            continue
        if m == "lfs":
            unknown.append(op + "   (float literal)")
            continue
        if m in NOISE:
            if len(t) > 1 and re.fullmatch(r"r\d+,", t[1]) and m in ("and", "or", "srwi", "slwi"):
                regs.pop(t[1].rstrip(","), None)
            continue
        target = t[1].rstrip(",") if len(t) > 1 else None
        if target and re.fullmatch(r"r\d+", target):
            handled, v = value_of(op, regs)
            if not handled:
                unknown.append(op)
                regs.pop(target, None)
            elif v is None:
                unknown.append(op)
                regs.pop(target, None)
            else:
                regs[target] = v
        else:
            unknown.append(op)

    params = ", ".join(f"u8 *{n}" for n in BASES.values()) or "void"
    out = ["typedef unsigned char u8;", "typedef unsigned short u16;",
           "typedef unsigned int u32;", "typedef float f32;", ""]
    for sym in sorted({s[4:] for s in regs.values() if s.startswith("SYM:")} |
                      {v[4:] for v in regs.values() if v.startswith("SYM:")}):
        out.append(f"extern void {sym}(void);")
    out.append(f"void {name}({params}) {{")
    out.extend(stores)
    out.append("}")
    Path(args.out).write_text("\n".join(out) + "\n")
    print(f"{unit}: {len(stores)} stores -> {args.out}")
    if unknown:
        print(f"{len(unknown)} instruction(s) not transcribed:", file=sys.stderr)
        for u in unknown[:24]:
            print(f"  {u}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
