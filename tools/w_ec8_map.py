#!/usr/bin/env python3
"""Structural map of main:tu_c16 from its dtk asm transcription.

    python3 tools/w_ec8_map.py [--case N] [--list] [--insn]

Parses build/GF7E01/asm/tu_c16.s, resolves the jump table (auto_07_8021CF00_data.s),
and reports each switch arm: address range, calls, global/field stores.
"""
from __future__ import annotations

import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ASM = ROOT / "build" / "GF7E01" / "asm" / "tu_c16.s"
JT = ROOT / "build" / "GF7E01" / "asm" / "auto_07_8021CF00_data.s"
BASE = 0x8000ECC8


def load() -> list[tuple[int, str, str, str]]:
    ins = []
    for line in ASM.read_text().splitlines():
        m = re.match(r"/\* ([0-9A-F]{8}) [0-9A-F]{8}  (.*?) \*/\t(.*)$", line)
        if m:
            text = m.group(3)
            parts = text.split(None, 1)
            op = parts[0]
            args = parts[1] if len(parts) > 1 else ""
            ins.append((int(m.group(1), 16), op, args, m.group(2)))
    return ins


def jumptable() -> list[int]:
    out = []
    on = False
    for line in JT.read_text().splitlines():
        if "jumptable_8021D0DC, global" in line:
            on = True
            continue
        if on:
            if "endobj jumptable_8021D0DC" in line:
                break
            m = re.search(r"\.4byte fn_8000ECC8\+0x([0-9A-Fa-f]+)", line)
            if m:
                out.append(int(m.group(1), 16))
    return out


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--case", type=lambda x: int(x, 0))
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--insn", action="store_true")
    a = ap.parse_args(argv[1:])
    ins = load()
    jt = jumptable()
    addr = {x[0]: i for i, x in enumerate(ins)}
    cases = {k: BASE + off for k, off in enumerate(jt)}
    starts = sorted(set(cases.values()) | {BASE + 0x2280})
    print(f"cases: {len(cases)}  arms: {len(starts)}  insns: {len(ins)}")
    if a.list or a.case is None:
        for i, s in enumerate(starts):
            e = starts[i + 1] if i + 1 < len(starts) else 0x80010F64
            ks = [k for k, v in cases.items() if v == s]
            i0, i1 = addr[s], addr.get(e, len(ins))
            body = ins[i0:i1]
            calls = [f"{op} {arg}".split()[1] for _, op, arg, _ in body if op == "bl"]
            print(f"\n=== arm @0x{s:08X} cases {[hex(k) for k in ks]} "
                  f"size 0x{e - s:X} insns {len(body)} calls {len(calls)}")
            for c in calls:
                print(f"    -> {c}")
            if a.case is not None and a.case in ks and a.insn:
                for ad, op, arg, raw in body:
                    print(f"  {ad:08X} {raw:11} {op} {arg}")
        return 0
    s = cases[a.case]
    e = next((x for x in starts if x > s), 0x80010F64)
    i0, i1 = addr[s], addr.get(e, len(ins))
    for ad, op, arg, raw in ins[i0:i1]:
        print(f"  {ad:08X} {raw:11} {op} {arg}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv))


def arms() -> list[tuple[str, int, int]]:
    """[(name, start_addr, end_addr)] for each switch arm, in address order."""
    ins = load()
    jt = jumptable()
    cases = {k: BASE + off for k, off in enumerate(jt)}
    starts = sorted(set(cases.values()) | {BASE + 0x2280})
    out = []
    for i, s in enumerate(starts):
        e = starts[i + 1] if i + 1 < len(starts) else 0x80010F64
        ks = [k for k, v in cases.items() if v == s]
        out.append((f"case{ks[0]:#x}" if len(ks) == 1 else "ret", s, e))
    return out
