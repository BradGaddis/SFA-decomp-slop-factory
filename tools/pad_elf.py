#!/usr/bin/env python3
"""Pad a linked ELF's sections with the retail alignment tail before elf2dol.

dtk derives each DOL section's size from the linked ELF section's size, and mwld records
only the *content* size: the alignment padding that follows the last object of a section
(in the retail image it is part of the section) is left out. The link therefore produces a
DOL whose section sizes are a few bytes short (0x18 for .text, 4 for .ctors, ...), every
following section moves down by that much, and the hash gate fails even though every unit's
own bytes are exact.

The retail DOL is the reference for both the sizes and the fill: the missing bytes are
copied from it, so the padding is retail's own bytes, not an assumed zero.

    python3 tools/pad_elf.py build/GF7E01/main.elf
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONF = ROOT / "config" / "GF7E01" / "config.yml"


def reference_dol() -> Path:
    base, obj = "orig", "sys/main.dol"
    for line in CONF.read_text().splitlines():
        key, _, value = line.partition(":")
        if key.strip() == "object_base":
            base = value.strip()
        elif key.strip() == "object":
            obj = value.strip()
    return ROOT / base / obj


def dol_sections(path: Path) -> dict[str, tuple[int, int]]:
    """section name -> (file offset, size).

    The DOL header lists two text sections (.init then .text) and eleven data sections, of
    which the main DOL uses extab, extabindex, .ctors, .dtors, .rodata, .data, .sdata and
    .sdata2. The order is fixed by the linker script, so it identifies the section where an
    address does not (a short section shifts every later address).
    """
    head = path.read_bytes()[:0x100]
    toff = struct.unpack(">7I", head[0x00:0x1C])
    doff = struct.unpack(">11I", head[0x1C:0x48])
    tsize = struct.unpack(">7I", head[0x90:0xAC])
    dsize = struct.unpack(">11I", head[0xAC:0xD8])
    names = ["extab", "extabindex", ".ctors", ".dtors", ".rodata", ".data",
             ".sdata", ".sdata2"]
    out: dict[str, tuple[int, int]] = {}
    for i, name in ((0, ".init"), (1, ".text")):
        if tsize[i]:
            out[name] = (toff[i], tsize[i])
    for i, name in enumerate(names):
        if dsize[i]:
            out[name] = (doff[i], dsize[i])
    return out


def main(argv: list[str]) -> int:
    if len(argv) != 1:
        sys.exit("usage: pad_elf.py <elf>")
    elf = Path(argv[0])
    if not elf.is_file():
        return 0
    ref = reference_dol()
    if not ref.is_file():
        print(f"pad_elf: no reference DOL at {ref}")
        return 0
    dol = dol_sections(ref)
    ref_bytes = ref.read_bytes()
    raw = bytearray(elf.read_bytes())
    if raw[:4] != b"\x7fELF" or raw[4] != 1 or raw[5] != 2:
        sys.exit(f"pad_elf: {elf} is not ELF32 big-endian")
    shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    phoff, = struct.unpack(">I", raw[0x1C:0x20])
    phentsize, phnum, shentsize, shnum, shstrndx = struct.unpack(">HHHHH", raw[0x2A:0x34])
    secs = []
    for i in range(shnum):
        base = shoff + i * shentsize
        f = list(struct.unpack(">IIIIIIIIII", raw[base:base + 40]))
        secs.append({"hdr": base, "name_off": f[0], "type": f[1], "addr": f[3],
                     "off": f[4], "size": f[5]})
    shstr = secs[shstrndx]
    for s in secs:
        end = raw.index(b"\0", shstr["off"] + s["name_off"])
        s["name"] = raw[shstr["off"] + s["name_off"]:end].decode()

    # Pad from the highest file offset down, so an insertion never invalidates a
    # lower section's stored offset.
    todo = []
    for s in secs:
        if s["type"] == 8 or not s["off"]:  # NOBITS has no file image
            continue
        ref_range = dol.get(s["name"])
        if ref_range is None:
            continue
        ref_off, ref_size = ref_range
        if s["size"] > ref_size:
            print(f"pad_elf: {s['name']} is {s['size']:#x}, retail {ref_size:#x} - longer "
                  f"than retail; refusing to pad")
            return 1
        if s["size"] < ref_size:
            todo.append((s, ref_off, ref_size))
    if not todo:
        return 0

    for s, ref_off, ref_size in sorted(todo, key=lambda t: t[0]["off"], reverse=True):
        pad = ref_size - s["size"]
        at = s["off"] + s["size"]
        fill = ref_bytes[ref_off + s["size"]:ref_off + ref_size]
        raw[at:at] = fill
        # everything that lives after the insertion point moves by `pad`
        struct.pack_into(">I", raw, s["hdr"] + 20, ref_size)
        for other in secs:
            if other["off"] >= at and other is not s:
                other["off"] += pad
                struct.pack_into(">I", raw, other["hdr"] + 16, other["off"])
        for i in range(phnum):
            base = phoff + i * phentsize
            p_off, = struct.unpack(">I", raw[base + 4:base + 8])
            if p_off >= at:
                struct.pack_into(">I", raw, base + 4, p_off + pad)
        shoff += pad
        print(f"pad_elf: {s['name']}: {s['size']:#x} -> {ref_size:#x}")
    struct.pack_into(">I", raw, 0x20, shoff)
    elf.write_bytes(raw)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
