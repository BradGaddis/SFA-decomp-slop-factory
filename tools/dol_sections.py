#!/usr/bin/env python3
"""Print a DOL's section table, or diff two DOLs' section tables.

A DOL header is seven 0x10-byte text entries then eleven data entries, each
(file_offset, load_address, size), then the BSS address/size, entry point and
seven debug fields. A one-unit regression almost always shows up here as a size
or offset that moved in exactly one section, which is far cheaper to read than a
`cmp -l` byte count.

    python3 tools/dol_sections.py orig/GF7E01/sys/main.dol
    python3 tools/dol_sections.py orig/GF7E01/sys/main.dol build/GF7E01/main.dol
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

NTEXT, NDATA = 7, 11


def parse(path: Path) -> dict:
    d = path.read_bytes()[:0x100]
    # DOL header: 7 text + 11 data file offsets, then the same count of load
    # addresses, then the same count of sizes, then bss/entry/debug.
    offs = struct.unpack_from(">7I", d, 0x00)
    doffs = struct.unpack_from(">11I", d, 0x1C)
    addrs = struct.unpack_from(">7I", d, 0x48)
    daddrs = struct.unpack_from(">11I", d, 0x64)
    sizes = struct.unpack_from(">7I", d, 0x90)
    dsizes = struct.unpack_from(">11I", d, 0xAC)
    bss_addr, bss_size, entry = struct.unpack_from(">3I", d, 0xD8)
    text = [{"i": i, "off": offs[i], "addr": addrs[i], "size": sizes[i]}
            for i in range(NTEXT)]
    data = [{"i": i, "off": doffs[i], "addr": daddrs[i], "size": dsizes[i]}
            for i in range(NDATA)]
    return {"text": text, "data": data, "bss_addr": bss_addr, "bss_size": bss_size,
            "entry": entry, "bytes": path.stat().st_size}


def rows(dol: dict) -> list[tuple]:
    out = []
    for kind in ("text", "data"):
        for s in dol[kind]:
            out.append((kind, s["i"], s["off"], s["addr"], s["size"]))
    out.append(("bss", 0, 0, dol["bss_addr"], dol["bss_size"]))
    return out


def main(argv: list[str]) -> int:
    if not argv:
        print(__doc__, file=sys.stderr)
        return 2
    a = parse(Path(argv[0]))
    if len(argv) == 1:
        print(f"{argv[0]}: {a['bytes']} bytes, entry 0x{a['entry']:08X}")
        for kind, i, off, addr, size in rows(a):
            print(f"  {kind}[{i}] file 0x{off:06X} addr 0x{addr:08X} size {size:#08x}")
        return 0
    b = parse(Path(argv[1]))
    print(f"{argv[0]}: {a['bytes']} bytes   {argv[1]}: {b['bytes']} bytes"
          f"   delta {b['bytes'] - a['bytes']:+d}")
    ra, rb = rows(a), rows(b)
    for x, y in zip(ra, rb):
        flag = "" if x == y else "   <-- DIFF"
        print(f"  {x[0]}[{x[1]}] a(off=0x{x[2]:06X} addr=0x{x[3]:08X} size={x[4]:#08x})"
              f"  b(off=0x{y[2]:06X} addr=0x{y[3]:08X} size={y[4]:#08x}){flag}")
    if a["entry"] != b["entry"]:
        print(f"  entry a=0x{a['entry']:08X} b=0x{b['entry']:08X}")
    return 0 if a == b else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
