#!/usr/bin/env python3
"""Map a whole-TU candidate's local data symbols to the retail split's names.

`data_extern.py` turns a unit's own `.data/.sdata/.sdata2` definitions into references
to the retail symbols, so the unit stops contributing bytes it does not own.  It needs
the mapping `local name -> retail name`, and the mapping is already in the two objects:
at any `.text` offset where the candidate relocates against local symbol L, the retail
object relocates against symbol R, and L and R are the same object in the link.

    python3 tools/w_extern_map.py build/GF7E01/obj/fn_801320D4.o <candidate.o>

Prints `--sym L=R` arguments plus the `--section` arguments, ready to paste into
`config/GF7E01/unit_post.json`.  Anything it cannot map is listed separately: an
unmapped local means the candidate references data the retail unit does not.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHT_SYMTAB = 2
SHT_RELA = 4
SHT_REL = 9


def sections(data: bytes) -> list[dict]:
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    out = []
    for i in range(shnum):
        base = shoff + i * shentsize
        (name, typ, flags, addr, off, size, link, info, align,
         entsize) = struct.unpack_from(">IIIIIIIIII", data, base)
        out.append({"i": i, "name_off": name, "type": typ, "off": off, "size": size,
                    "link": link, "info": info, "entsize": entsize})
    strtab = out[shstrndx]
    for sh in out:
        o = strtab["off"] + sh["name_off"]
        sh["name"] = data[o:data.index(b"\x00", o)].decode("latin-1")
    return out


def symtab(data: bytes, shs: list[dict]) -> tuple[list[dict], bytes]:
    st = next(s for s in shs if s["type"] == SHT_SYMTAB)
    strtab = data[shs[st["link"]]["off"]:shs[st["link"]]["off"] + shs[st["link"]]["size"]]
    out = []
    for i in range(st["size"] // st["entsize"]):
        base = st["off"] + i * st["entsize"]
        name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", data, base)
        nm = strtab[name:strtab.index(b"\x00", name)].decode("latin-1") if name else ""
        out.append({"name": nm, "value": value, "size": size, "shndx": shndx,
                    "bind": info >> 4, "type": info & 0xF})
    return out, strtab


def relocs(data: bytes, shs: list[dict], syms: list[dict]) -> dict[int, str]:
    """offset -> symbol name for the relocations of `.text`."""
    out = {}
    for sh in shs:
        if sh["type"] not in (SHT_RELA, SHT_REL):
            continue
        if shs[sh["info"]]["name"] != ".text":
            continue
        entsize = 12 if sh["type"] == SHT_RELA else 8
        for k in range(sh["size"] // entsize):
            base = sh["off"] + k * entsize
            off, info = struct.unpack_from(">II", data, base)
            out[off] = syms[info >> 8]["name"]
    return out


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print(__doc__)
        return 2
    retail_p, cand_p = Path(argv[0]), Path(argv[1])
    rd, cd = retail_p.read_bytes(), cand_p.read_bytes()
    rs, cs = sections(rd), sections(cd)
    rsym, _ = symtab(rd, rs)
    csym, _ = symtab(cd, cs)
    rrel, crel = relocs(rd, rs, rsym), relocs(cd, cs, csym)

    local = {s["name"]: s for s in csym if s["shndx"] not in (0,)}
    mapping: dict[str, str] = {}
    conflicts = []
    for off, cname in crel.items():
        rname = rrel.get(off)
        if rname is None:
            continue
        if cname not in local:
            continue
        prev = mapping.get(cname)
        if prev is not None and prev != rname:
            conflicts.append((cname, prev, rname))
            continue
        mapping[cname] = rname

    unmapped = sorted(n for n in local
                      if n not in mapping and local[n]["shndx"] != 0)
    print(f"retail {retail_p.name}: {len(rrel)} text relocs; "
          f"candidate {cand_p.name}: {len(crel)} text relocs")
    print(f"mapped {len(mapping)} local name(s):")
    for c, r in sorted(mapping.items()):
        print(f"  {c} = {r}")
    if conflicts:
        print("conflicts (same local used for two retail symbols):")
        for c, a, b in conflicts[:8]:
            print(f"  {c}: {a} vs {b}")
    if unmapped:
        print("unmapped candidate symbols (candidate references data retail does not):")
        for n in unmapped[:12]:
            print(f"  {n}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
