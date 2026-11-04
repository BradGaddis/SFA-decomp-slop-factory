#!/usr/bin/env python3
"""Rename a candidate's defined symbols to the names the retail split object requires.

Whole-TU sources are lifted with identifiers C cannot spell: `lbl_80269FC0_impl` for a
symbol the split calls `lbl_80269FC0`, `resetFuncRegistered_145_803868B4` for
`resetFuncRegistered$145_803868B4`, `__267_8038AA4C_` for `@267_8038AA4C`.  The body is
byte-exact, the sections match, and the unit still cannot be installed because the split
expects the original name - the installer reports it as "replaces its split object but does
not define @267_8038AA4C".

Two independent sources of truth are used, in order:

  1. **relocation offsets**: at every `.text` offset where the candidate relocates against a
     symbol it defines, the retail object relocates against the name that symbol must have.
     That is exact and needs no guess about how a name was sanitised.
  2. **name sanitisation**: for any remaining symbol, undo the transformations this project's
     lifters used (`X_impl` -> `X`, `_N_` -> `$N_`, `__N_x_` -> `@N_x`) and accept the
     candidate only if the result is a symbol the retail object defines.

    python3 tools/post_rename_syms.py build/GF7E01/src/fn_801551DC.o build/GF7E01/obj/fn_801551DC.o
"""
from __future__ import annotations

import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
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
    stroff = strtab["off"]
    for sh in out:
        o = stroff + sh["name_off"]
        sh["name"] = data[o:data.index(b"\x00", o)].decode("latin-1")
    return out


def syms(data: bytes, shs: list[dict]) -> list[dict]:
    st = next(s for s in shs if s["type"] == SHT_SYMTAB)
    stab = data[shs[st["link"]]["off"]:shs[st["link"]]["off"] + shs[st["link"]]["size"]]
    out = []
    for i in range(st["size"] // st["entsize"]):
        base = st["off"] + i * st["entsize"]
        name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", data, base)
        nm = stab[name:stab.index(b"\x00", name)].decode("latin-1") if name else ""
        out.append({"name": nm, "value": value, "size": size, "shndx": shndx,
                    "bind": info >> 4, "type": info & 0xF})
    return out


def text_relocs(data: bytes, shs: list[dict], table: list[dict]) -> dict[int, int]:
    out = {}
    for sh in shs:
        if sh["type"] not in (SHT_RELA, SHT_REL):
            continue
        if shs[sh["info"]]["name"] != ".text":
            continue
        entsize = 12 if sh["type"] == SHT_RELA else 8
        for k in range(sh["size"] // entsize):
            off, info = struct.unpack_from(">II", data, sh["off"] + k * entsize)
            out[off] = info >> 8
    return out


def desanitise(n: str) -> list[str]:
    """Spellings this project's lifters produced for one retail identifier."""
    out = []
    if n.endswith("_impl"):
        out.append(n[:-5])
    out.append(re.sub(r"_(\d+)_", r"$\1_", n))
    out.append(re.sub(r"^__(\d+)_", r"@\1_", n))
    out.append(re.sub(r"^__(\d+)_", r"@\1", n))
    return out


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print(__doc__)
        return 2
    cand, retail = Path(argv[0]), Path(argv[1])
    cd, rd = cand.read_bytes(), retail.read_bytes()
    cs, rs = sections(cd), sections(rd)
    ct, rt = syms(cd, cs), syms(rd, rs)
    defined = {s["name"] for s in rt if s["shndx"] != 0}
    have = {s["name"] for s in ct if s["shndx"] != 0}
    crel, rrel = text_relocs(cd, cs, ct), text_relocs(rd, rs, rt)

    mapping: dict[str, str] = {}
    for off, si in crel.items():
        if si >= len(ct) or off not in rrel:
            continue
        cname = ct[si]["name"]
        if cname not in have or cname in defined:
            continue
        ri = rrel[off]
        if ri < len(rt):
            rname = rt[ri]["name"]
            if rname in defined:
                mapping.setdefault(cname, rname)
    for n in sorted(have - defined):
        if n in mapping:
            continue
        for alt in desanitise(n):
            if alt in defined:
                mapping[n] = alt
                break

    if not mapping:
        print(f"{cand.name}: no symbol to rename (defined {sorted(have)[:4]} ...)")
        return 0
    cmd = [str(OBJCOPY)]
    for old, new in sorted(mapping.items()):
        cmd += ["--redefine-sym", f"{old}={new}"]
    tmp = cand.with_suffix(cand.suffix + ".rename")
    cmd += [str(cand), str(tmp)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        print(f"{cand.name}: objcopy failed: {(r.stderr or r.stdout).strip()[:300]}")
        return 1
    tmp.replace(cand)
    print(f"{cand.name}: renamed {len(mapping)} symbol(s): "
          + ", ".join(f"{a}->{b}" for a, b in sorted(mapping.items())[:6]))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
