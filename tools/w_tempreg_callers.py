#!/usr/bin/env python3
"""Who calls a retail function? Recover a callee's true signature from its call sites.

A body that reserves a register nothing in the emitted stream reads ('invisible live value')
usually means the reconstructed signature is short: retail had a parameter whose home
register the allocator kept busy. The only place that parameter is visible is the caller -
so read main.dol's call sites and report, for every `bl <target>`, the instructions that
set r3..r10 immediately before it.

    python3 tools/w_tempreg_callers.py 0x801E5F60
    python3 tools/w_tempreg_callers.py 0x801E5F60 --window 12
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DOL = ROOT / "orig" / "GF7E01" / "sys" / "main.dol"


def dol_sections(path: Path) -> list[tuple[int, int, int]]:
    raw = path.read_bytes()
    def u32(at: int) -> int:
        return struct.unpack_from(">I", raw, at)[0]
    out = []
    for i in range(7):                       # 7 text sections
        off, addr, size = u32(i * 4), u32(0x48 + i * 4), u32(0x90 + i * 4)
        if size and off:
            out.append((addr, off, size))
    for i in range(11):                      # 11 data sections
        off, addr, size = u32(0x1C + i * 4), u32(0x64 + i * 4), u32(0xAC + i * 4)
        if size and off:
            out.append((addr, off, size))
    return out


def disasm_words(base: int, code: bytes) -> list[str]:
    try:
        from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs
    except Exception:  # pragma: no cover
        raise SystemExit("capstone required")
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    md.detail = False
    md.skipdata = True
    return [f"{i.address:08X}  {i.mnemonic} {i.op_str}" for i in md.disasm(code, base)]


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("target", help="virtual address, e.g. 0x801E5F60")
    ap.add_argument("--window", type=int, default=10)
    ap.add_argument("--limit", type=int, default=20)
    a = ap.parse_args(argv)
    target = int(a.target, 16)
    raw = DOL.read_bytes()
    hits = 0
    for addr, off, size in dol_sections(DOL):
        code = raw[off:off + size]
        for k in range(0, len(code) - 3, 4):
            w = struct.unpack_from(">I", code, k)[0]
            if (w & 0xFC000003) != 0x48000001:
                continue
            delta = w & 0x03FFFFFC
            if delta & 0x02000000:
                delta -= 0x04000000
            where = addr + k
            if where + delta != target:
                continue
            hits += 1
            lo = max(0, k - a.window * 4)
            for row in disasm_words(addr + lo, code[lo:k + 4]):
                print(row)
            print("---")
            if hits >= a.limit:
                return 0
    print(f"{hits} call site(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
