#!/usr/bin/env python3
"""Read constants straight out of the retail DOL by virtual address.

A reconstruction needs the *value* behind every `lbl_80387Bxx@sda21(r0)`: the
symbol table says the address and size, the retail object only owns the entries
its own unit defines, and the linked ELF is the decomp's output, not retail's.
The original DOL is authoritative.

    python3 tools/w_auto_c_dol.py f32 0x80387AF8 0x80387AFC 0x80385B08
    python3 tools/w_auto_c_dol.py hex 0x80227EB0 --count 32
"""
from __future__ import annotations

import argparse
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DOL = ROOT / "orig" / "GF7E01" / "sys" / "main.dol"


def sections(blob: bytes):
    """[(file_off, vaddr, size)] for every loadable DOL text/data section.

    The DOL header is three parallel tables, not interleaved triples: text file
    offsets [0,0x1C), data file offsets [0x1C,0x48), addresses [0x48,0x90),
    sizes [0x90,0xD8). Reading it as 18 triples lands every constant 1 MB away.
    """
    text_off = struct.unpack_from(">7I", blob, 0)
    data_off = struct.unpack_from(">11I", blob, 0x1C)
    addr = struct.unpack_from(">18I", blob, 0x48)
    size = struct.unpack_from(">18I", blob, 0x90)
    out = []
    for i, off in enumerate(list(text_off) + list(data_off)):
        if size[i]:
            out.append((off, addr[i], size[i]))
    return out


def locate(blob: bytes, addr: int) -> int:
    for off, vaddr, size in sections(blob):
        if vaddr <= addr < vaddr + size:
            return off + (addr - vaddr)
    raise SystemExit(f"0x{addr:08X} is not inside a DOL section")


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("mode", choices=["f32", "u32", "hex"])
    ap.add_argument("addr", nargs="+")
    ap.add_argument("--count", type=int, default=8)
    args = ap.parse_args()
    blob = DOL.read_bytes()
    for a in args.addr:
        v = int(a, 0)
        off = locate(blob, v)
        if args.mode == "f32":
            vals = struct.unpack_from(f">{args.count}f", blob, off)
            print(f"0x{v:08X} = " + " ".join(f"{x:.9g}" for x in vals))
        elif args.mode == "u32":
            vals = struct.unpack_from(f">{args.count}I", blob, off)
            print(f"0x{v:08X} = " + " ".join(f"0x{x:08X}" for x in vals))
        else:
            print(f"0x{v:08X} = " + blob[off:off + args.count].hex())
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
