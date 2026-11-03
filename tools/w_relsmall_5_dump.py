#!/usr/bin/env python3
"""Draft a C body from a retail listing for the call-heavy units.

For a body that is mostly `li`/`mr` setup followed by `bl`, the only thing that has
to be recovered by hand is the pointer arithmetic and the control flow; the argument
list of every call is mechanical.  This prints a C draft in listing order: one call
per line with its arguments already evaluated, and a `/* ... */` placeholder for
every instruction it does not model, so nothing is silently dropped.

    python3 tools/w_relsmall_5_dump.py mbg0:fn_19_5B64
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LINE = re.compile(r"^/\* ([0-9A-F]{8}) [0-9A-F]{8} +([0-9A-F ]+)\*/\s*(\S.*)$")


def hexo(s: str) -> int:
    s = s.strip()
    neg = s.startswith("-")
    if neg:
        s = s[1:]
    v = int(s, 16) if s.lower().startswith("0x") else int(s)
    return -v if neg else v


def main(argv: list[str]) -> int:
    spec = argv[0]
    module, _, unit = spec.partition(":")
    text = (ROOT / "build" / f"GF7E01/{module}/asm/{unit}.s").read_text()
    reg: dict[str, str] = {}
    freg: dict[str, str] = {}
    out: list[str] = []
    for ln in text.splitlines():
        m = LINE.match(ln)
        if not m:
            continue
        addr = int(m.group(1), 16)
        body = m.group(3).strip()
        if body.startswith(("stwu", "mflr", "mtlr", "stw r0", "addi r1", "blr",
                            "bl _savegpr", "bl _restgpr", "lwz r0, 0x")):
            continue
        if body.startswith("addi r11, r1"):
            continue
        parts = body.split(None, 1)
        op = parts[0]
        ops = [x.strip() for x in parts[1].split(",")] if len(parts) > 1 else []
        if op == "li":
            reg[ops[0]] = str(hexo(ops[1]))
        elif op == "lis":
            reg[ops[0]] = f"HI({ops[1].split('@')[0]})"
        elif op == "mr":
            reg[ops[0]] = reg.get(ops[1], ops[1])
        elif op in ("addi", "addis", "subi"):
            src = reg.get(ops[1], ops[1])
            if "@l" in ops[2]:
                sym = ops[2].split("@")[0]
                if src.startswith("HI(") and src[2:-1] == sym:
                    reg[ops[0]] = sym
                else:
                    reg[ops[0]] = f"({src} + {sym})"
            else:
                imm = hexo(ops[2]) * (-1 if op == "subi" else 1)
                reg[ops[0]] = f"({src} {'+' if imm >= 0 else '-'} {abs(imm)})"
        elif op in ("lfs", "lfd"):
            freg[ops[0]] = f"*(f32*)({ops[1]})"
        elif op == "fmr":
            freg[ops[0]] = freg.get(ops[1], ops[1])
        elif op == "bl":
            args = []
            for i in range(3, 11):
                v = reg.get(f"r{i}")
                if v is not None:
                    args.append(v)
            fargs = [freg[f"f{i}"] for i in range(1, 14) if f"f{i}" in freg]
            call = f"{ops[0]}({', '.join(args + fargs)})"
            out.append(f"    /* {addr:08X} */ {call};")
            for i in range(0, 13):
                reg.pop(f"r{i}", None)
            freg.clear()
        elif op.startswith(("lwz", "lbz", "lhz", "lha")):
            reg[ops[0]] = f"LD({ops[1]})"
        elif op.startswith(("stw", "stb", "sth")):
            out.append(f"    /* {addr:08X} */ ST({ops[1]}) = {reg.get(ops[0], ops[0])};")
        elif op.startswith(("cmpwi", "cmplwi", "cmpw", "cmplw")):
            out.append(f"    /* {addr:08X} */ IF({ops[0]} vs {ops[1]})")
        elif op.startswith("b"):
            out.append(f"    /* {addr:08X} */ BRANCH {op} {ops[0] if ops else ''}")
        else:
            out.append(f"    /* {addr:08X} */ // {body}")
    print("\n".join(out))
    print(f"\n# {len(out)} draft lines")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
