#!/usr/bin/env python3
"""Print a straight-line call sequence as the constant arguments each call receives.

A whole class of retail functions is a fixed sequence of SDK calls with constant arguments
(scene/render setup). Reconstructing one by reading 200 instructions of `li r4, 0x3c` by hand
is pure transcription: the source is exactly those calls in that order. This resolves each
`bl`'s argument registers back to the literal or symbol that last wrote them, and prints the
stack words that became the overflow arguments, so the C source is a copy of the listing.

    python3 tools/callseq.py --unit main:fn_8016F5D4
    python3 tools/callseq.py --unit main:fn_8016F5D4 --json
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

INSN = re.compile(r"/\* ([0-9A-F]{8}) [0-9A-F]{8}\s+[0-9A-F ]+\*/\s*(\S+)\s*(.*)")
REGS = ["r3", "r4", "r5", "r6", "r7", "r8", "r9", "r10"]
FREGS = ["f1", "f2", "f3", "f4"]


def scan(asm: Path) -> list[dict]:
    """Every `bl` in an asm listing with the arguments the caller set up.

    One entry per call: `{"call", "gpr", "fpr", "stack", "addr"}`. The caller's
    register state is reset at each call, so an argument register counts only
    when the *current* call wrote it - which is what makes the count usable as a
    prototype arity for a callee the context does not describe.
    """
    state: dict[str, str] = {}
    stack: dict[str, str] = {}
    calls: list[dict] = []

    def value(reg: str, suffix: str = "") -> str:
        return state.get(reg, f"<{reg}>") + suffix

    for line in asm.read_text(errors="replace").splitlines():
        m = INSN.search(line)
        if not m:
            continue
        _addr, op, rest = m.groups()
        parts = [p.strip() for p in rest.replace(",", " ").split()]
        if not parts:
            continue
        if op == "bl":
            name = parts[0]
            nreg = 3
            while nreg <= 10 and value(f"r{nreg}") != f"<r{nreg}>":
                nreg += 1
            nreg -= 1
            fcount = 0
            while fcount < 4 and value(f"f{fcount + 1}") not in (f"<f{fcount + 1}>", ""):
                fcount += 1
            args_out = [value(f"r{i}") for i in range(3, max(nreg, 2) + 1)]
            far = [value(f"f{i}") for i in range(1, fcount + 1)]
            extra = [stack[k] for k in sorted(stack, key=lambda s: int(s, 16))]
            calls.append({"call": name, "gpr": args_out, "fpr": far, "stack": extra,
                          "addr": _addr})
            state, stack = {}, {}
            continue
        if op == "stwu" and parts[0] == "r1":
            spoff = 0
            continue
        dst, src = parts[0], parts[1] if len(parts) > 1 else ""
        if op in ("li",):
            state[dst] = src
        elif op in ("lis",):
            state[dst] = f"{src}<<16"
        elif op in ("addi", "subi") and "r0" in parts[-1]:
            state[dst] = f"({
                src} {'+' if op == 'addi' else '-'} {parts[2]})" if len(parts) > 2 else src
        elif op in ("lwz", "lfs", "lha"):
            sym = src.split("@")[0]
            state[dst] = f"*{sym}" if op == "lwz" else sym
        elif op in ("fmr", "mr"):
            state[dst] = state.get(src, f"<{src}>")
        elif op in ("clrlwi", "extsb", "extsh", "slwi", "srwi", "rlwinm"):
            state[dst] = state.get(src, f"<{src}>")
        elif op in ("stw",) and "r1" in parts[-1]:
            off = re.search(r"(-?0x[0-9A-Fa-f]+|-?\d+)\(r1\)", parts[-1])
            if off:
                stack[off.group(1)] = state.get(dst, f"<{dst}>")
        else:
            state.pop(dst, None)

    return calls


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True, help="module:unit")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)
    module, _, stem = args.unit.rpartition(":")
    module = module or "main"
    asm = M.unit_paths(module, stem)["asm"]
    calls = scan(asm)
    if args.json:
        print(json.dumps(calls, indent=1))
        return 0
    for c in calls:
        bits = c["gpr"] + [f"{v}f" for v in c["fpr"]] + [f"stack:{v}" for v in c["stack"]]
        print(f"{c['addr']}  {c['call']}({', '.join(bits)})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
