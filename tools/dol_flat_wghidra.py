#!/usr/bin/env python3
"""Flatten a GameCube DOL into its load-memory image so Ghidra can import it by address.

Ghidra has no DOL loader. Importing main.dol as a raw BinaryLoader blob at 0x80003100 is
wrong, and wrong in a way that silently ruins every address-matched result: a DOL stores
its text sections first and its data sections after them in the file, while in memory the
data sections sit *between* `.init` and the main text block. For GF7E01:

    file 0x000100 -> 0x80003100  text0 (.init)      0x2500
    file 0x001f5340 -> 0x80005600 data0            0x3680
    file 0x001f89c0 -> 0x80008c80 data1            0x5120
    file 0x00002600 -> 0x8000dda0 text1           0x1f2d40
    ...

so a blob import puts text1 at 0x80005700 instead of 0x8000dda0 — off by 0x87a0 — and every
function past `.init` is matched to the wrong unit.

This writes the memory image (load address 0x80003100 forward, holes zero-filled) plus a
`blocks` sidecar listing the real section extents, so an importer can validate instead of
trusting the base address.

    python3 tools/dol_flat_wghidra.py --out /var/tmp/w_ghidra/main_flat.bin
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE = 0x80003100


def parse_dol(data: bytes) -> list[dict]:
    """-> [{kind, index, file_off, addr, size}] for every non-empty section."""
    secs: list[dict] = []
    for i in range(7):
        off, addr, size = (struct.unpack(">I", data[i * 4:i * 4 + 4])[0],
                           struct.unpack(">I", data[0x48 + i * 4:0x4c + i * 4])[0],
                           struct.unpack(">I", data[0x90 + i * 4:0x94 + i * 4])[0])
        if size:
            secs.append(dict(kind="text", index=i, file_off=off, addr=addr, size=size))
    for i in range(11):
        off, addr, size = (struct.unpack(">I", data[0x1c + i * 4:0x20 + i * 4])[0],
                           struct.unpack(">I", data[0x64 + i * 4:0x68 + i * 4])[0],
                           struct.unpack(">I", data[0xac + i * 4:0xb0 + i * 4])[0])
        if size:
            secs.append(dict(kind="data", index=i, file_off=off, addr=addr, size=size))
    secs.sort(key=lambda s: s["addr"])
    return secs


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--dol", default=str(ROOT / "orig" / "GF7E01" / "sys" / "main.dol"))
    ap.add_argument("--out", required=True, help="flat memory image, load addr 0x80003100")
    ap.add_argument("--blocks", default="", help="JSON sidecar of real section extents")
    ap.add_argument("--base", type=lambda x: int(x, 0), default=BASE)
    a = ap.parse_args(argv)
    data = Path(a.dol).read_bytes()
    secs = parse_dol(data)
    if not secs:
        print("dol_flat: no sections", file=sys.stderr)
        return 2
    # Refuse to build an image that silently overwrites itself: overlapping sections mean
    # the header is not what we think it is, and every address downstream would be a guess.
    for prev, cur in zip(secs, secs[1:]):
        if prev["addr"] + prev["size"] > cur["addr"]:
            print(f"dol_flat: {prev['kind']}{prev['index']} overlaps "
                  f"{cur['kind']}{cur['index']}", file=sys.stderr)
            return 2
    top = max(s["addr"] + s["size"] for s in secs)
    img = bytearray(top - a.base)
    for s in secs:
        start = s["addr"] - a.base
        img[start:start + s["size"]] = data[s["file_off"]:s["file_off"] + s["size"]]
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(bytes(img))
    blocks = [dict(name=f"{s['kind']}{s['index']}", start=hex(s["addr"]),
                   end=hex(s["addr"] + s["size"]), size=s["size"]) for s in secs]
    side = Path(a.blocks) if a.blocks else out.with_suffix(".blocks.json")
    side.write_text(json.dumps(dict(base=hex(a.base), image=str(out), size=len(img),
                                    blocks=blocks), indent=1))
    text = sum(s["size"] for s in secs if s["kind"] == "text")
    print(f"dol_flat: {len(img)} bytes at {a.base:#x} ({text:#x} of text, "
          f"{len(secs)} sections) -> {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
