#!/usr/bin/env python3
"""w_rea_dis: side-by-side retail/candidate listing for one unit.

The scoring number says a body is wrong; only the instruction pairing says *why*.  This prints
the two bodies as aligned rows, marks the first row where they diverge, and annotates each
retail operand that names a relocation target so a mistyped field offset is visible.

    python3 tools/w_rea_dis.py main:fn_801BA460                      # retail only
    python3 tools/w_rea_dis.py main:fn_801BA460 --obj /path/cand.o   # both, aligned
    python3 tools/w_rea_dis.py main:fn_801BA460 --obj x.o --from 40  # window
"""
from __future__ import annotations

import argparse
import os
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import capstone  # noqa: E402
import match as M  # noqa: E402


def text_of(obj: Path) -> bytes:
    data = obj.read_bytes()
    if data[:4] != b"\x7fELF":
        return b""
    e_shoff = struct.unpack(">I", data[0x20:0x24])[0]
    e_shentsize = struct.unpack(">H", data[0x2E:0x30])[0]
    e_shnum = struct.unpack(">H", data[0x30:0x32])[0]
    e_shstrndx = struct.unpack(">H", data[0x32:0x34])[0]
    secs = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        name, typ, _f, _a, sh_off, size = struct.unpack(">IIIIII", data[off:off + 24])
        secs.append((name, typ, sh_off, size))
    strtab = secs[e_shstrndx]
    names = data[strtab[2]:strtab[2] + strtab[3]]
    for name, _typ, sh_off, size in secs:
        if names[name:].split(b"\0")[0] == b".text":
            return data[sh_off:sh_off + size]
    return b""


def dis(text: bytes) -> list[str]:
    md = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 | capstone.CS_MODE_BIG_ENDIAN)
    md.detail = True
    out = []
    for insn in md.disasm(text, 0):
        ops = insn.op_str
        out.append(f"{insn.address:04x}  {insn.bytes.hex():8s}  {insn.mnemonic:8s} {ops}")
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--obj")
    ap.add_argument("--from", dest="start", type=int, default=0)
    ap.add_argument("--count", type=int, default=400)
    a = ap.parse_args(argv)
    module, _, name = a.unit.partition(":")
    if not name:
        module, name = "main", a.unit
    retail = M.unit_paths(module, name)["retail"]
    r = dis(text_of(retail))
    c = dis(text_of(Path(a.obj))) if a.obj else []
    if not a.obj:
        for line in r[a.start:a.start + a.count]:
            print(line)
        return 0
    n = max(len(r), len(c))
    first = None
    for i in range(n):
        rl = r[i] if i < len(r) else ""
        cl = c[i] if i < len(c) else ""
        same = rl.split("  ")[-1] == cl.split("  ")[-1] and bool(rl) and bool(cl)
        if not same and first is None:
            first = i
        if i < a.start or i >= a.start + a.count:
            continue
        mark = " " if same else ">"
        print(f"{mark} {rl:46s} | {cl}")
    print(f"first divergence at row {first} of {n}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
