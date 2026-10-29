#!/usr/bin/env python3
"""Recover a switch table's case -> target mapping from the shipped DOL.

mwcc lowers a dense `switch` to a table of absolute code addresses in `.data`.
dtk's split objects store zeros there, so the mapping is only visible in the
shipped image. This reads it straight out of `orig/GF7E01/sys/main.dol` and
prints, for every case index, the body address and the constants that body
writes, which is everything needed to author the switch faithfully.

    python3 tools/jumptable.py jumptable_80223A28
    python3 tools/jumptable.py --unit auto_03_80020288_text
"""
from __future__ import annotations

import argparse
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DOL = ROOT / "orig" / "GF7E01" / "sys" / "main.dol"
OBJ = ROOT / "build" / "GF7E01" / "obj"
READELF = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"


def sections() -> list[tuple[str, int, int, int]]:
    out = subprocess.run([str(ROOT / "build" / "tools" / "bin" / "dtk"), "dol", "info", str(DOL)],
                         capture_output=True, text=True).stdout
    rows: list[tuple[str, int, int, int]] = []
    for line in out.splitlines():
        m = re.match(r"\s+(\S+)\s*\|\s*0x([0-9A-Fa-f]+)\s*\|\s*0x([0-9A-Fa-f]+)\s*\|\s*0x([0-9A-Fa-f]+)\s*$", line)
        if m:
            rows.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16)))
    return rows


class Dol:
    def __init__(self) -> None:
        self.data = DOL.read_bytes()
        self.secs = sections()

    def read(self, addr: int, size: int) -> bytes | None:
        for _name, start, length, off in self.secs:
            if start <= addr < start + length and length:
                base = off + (addr - start)
                return self.data[base:base + size]
        return None

    def words(self, addr: int, count: int) -> list[int]:
        raw = self.read(addr, count * 4)
        return list(struct.unpack(f">{count}I", raw)) if raw and len(raw) == count * 4 else []


def symbols(path: Path) -> dict[str, tuple[str, int, int]]:
    out: dict[str, tuple[str, int, int]] = {}
    pat = re.compile(r"^(\S+)\s*=\s*(\S+):0x([0-9A-Fa-f]+);\s*//\s*type:(\w+)\s+size:0x([0-9A-Fa-f]+)")
    for line in path.read_text().splitlines():
        m = pat.match(line)
        if m:
            out[m.group(1)] = (m.group(2), int(m.group(3), 16), int(m.group(5), 16))
    return out


def body_stores(dol: Dol, target: int, limit: int = 8) -> list[str]:
    code = dol.read(target, limit * 4)
    if not code:
        return []
    out = []
    for i in range(0, len(code), 4):
        w = struct.unpack(">I", code[i:i + 4])[0]
        op = w >> 26
        if op == 14:  # addi rD, rA, imm -> li when rA == 0
            rd, ra, imm = (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
            if imm & 0x8000:
                imm -= 0x10000
            out.append(f"li r{rd},{imm}" if ra == 0 else f"addi r{rd},r{ra},{imm}")
        elif op == 38:  # stb
            rs, ra, d = (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
            out.append(f"stb r{rs},{d}(r{ra})")
        elif op == 36:  # stw
            rs, ra, d = (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
            out.append(f"stw r{rs},{d}(r{ra})")
        elif w == 0x4E800020:
            out.append("blr")
            break
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("symbol", nargs="*")
    ap.add_argument("--unit")
    args = ap.parse_args(argv)
    syms = symbols(ROOT / "config" / "GF7E01" / "symbols.txt")
    names = list(args.symbol)
    if args.unit:
        obj = OBJ / f"{args.unit}.o"
        rel = subprocess.run([str(READELF), "-rW", str(obj)], capture_output=True, text=True).stdout
        for line in rel.splitlines():
            parts = line.split()
            if len(parts) >= 5 and parts[4].startswith("jumptable_"):
                names.append(parts[4])
    if not names:
        print("no jump table referenced by this unit")
        return 0
    dol = Dol()
    for name in dict.fromkeys(names):
        if name not in syms:
            print(f"{name}: not in symbols.txt")
            continue
        sec, addr, size = syms[name]
        entries = dol.words(addr, size // 4)
        print(f"{name} {sec} 0x{addr:08X} entries={len(entries)}")
        for i, target in enumerate(entries):
            print(f"  case {i:2d} -> 0x{target:08X}  {' '.join(body_stores(dol, target))}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
