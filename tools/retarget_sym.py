#!/usr/bin/env python3
"""Retarget every private-section symbol of a candidate object at the retail
module symbol of the same relocation slot, then drop the private sections.

tools/pool_sym.py does this for .sdata2/.rodata pool entries, but it refuses
when the symbol lives in .bss (a NOBITS section has no bytes to verify) and it
returns early when no relocation touches the pool, leaving an empty section
behind. Both cases are common in SDK code: `__CARDBlock` is a bss object and
`GXSetZMode` inlines its only constant use.
"""
import struct
import sys
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))
import pool_sym as P


def norm_offsets(rel):
    """MWCC <1.3 records SDA21 at instruction+2; compare at instruction."""
    return [(o & ~3, t, s) for o, t, s in rel]


def main(argv):
    if len(argv) < 2:
        sys.exit("usage: retarget.py <candidate.o> <retail.o>")
    cand_path, retail_path = Path(argv[0]), Path(argv[1])
    cand = P.Elf(cand_path)
    retail = P.Elf(retail_path)
    c_text = next(s for s in cand.sections if s.name == ".text")
    r_text = next(s for s in retail.sections if s.name == ".text")
    if bytes(c_text.data) != bytes(r_text.data):
        sys.exit(f"retarget: {cand_path.name}: .text differs from retail")

    c_rel = norm_offsets(cand.relocs(".text"))
    r_rel = norm_offsets(retail.relocs(".text"))
    if len(c_rel) != len(r_rel):
        sys.exit(f"retarget: {cand_path.name}: {len(c_rel)} relocs vs retail {len(r_rel)}")
    c_syms = cand.symbols()
    c_str = cand.sections[cand.sections[cand.symtab_index()].link].data
    r_syms = retail.symbols()
    r_str = retail.sections[retail.sections[retail.symtab_index()].link].data
    public = {s.name for s in retail.sections}
    private = {i for i, s in enumerate(cand.sections)
               if s.name and s.name not in public
               and s.type in (P.SHT_PROGBITS, P.SHT_NOBITS)
               and s.flags & P.SHF_ALLOC and s.name != ".text"}

    rename = {}
    for (co, ct, cs), (ro, rt, rs) in zip(c_rel, r_rel):
        if (co, ct) != (ro, rt):
            sys.exit(f"retarget: {cand_path.name}: reloc {co:06X}/{ct} vs retail {ro:06X}/{rt}")
        csym, rsym = c_syms[cs], r_syms[rs]
        cname = cand.sym_name(csym, c_str)
        rname = retail.sym_name(rsym, r_str)
        if cname == rname:
            continue
        if csym["shndx"] not in private and csym["shndx"] != P.SHN_UNDEF:
            sys.exit(f"retarget: {cand_path.name}: reloc {co:06X} targets {cname} "
                     f"in {cand.sections[csym['shndx']].name}, retail {rname}")
        rename.setdefault(cs, rname)

    # rewrite the strings in place: rename entries and undefine them
    symtab = cand.sections[cand.symtab_index()]
    strtab_sec = cand.sections[symtab.link]
    strtab = bytearray(strtab_sec.data)

    def add(name):
        nonlocal strtab
        needle = name.encode() + b"\0"
        pos = 0
        while True:
            pos = strtab.find(needle, pos)
            if pos < 0:
                break
            if pos == 0 or strtab[pos - 1] == 0:
                return pos
            pos += 1
        off = len(strtab)
        strtab += needle
        return off

    for idx, rname in rename.items():
        sym = c_syms[idx]
        struct.pack_into(">IIIBBH", symtab.data, sym["off"],
                         add(rname), 0, 0,
                         (sym["info"] & 0x0F) | 0x10, sym["other"], 0)
    strtab_sec.data = bytes(strtab)
    strtab_sec.size = len(strtab)
    symtab.size = len(symtab.data)

    drop = set(private)
    for i, sec in enumerate(cand.sections):
        if sec.type == P.SHT_RELA and sec.info in drop:
            drop.add(i)
    drop.discard(0)
    keep = [i for i in range(len(cand.sections)) if i not in drop]
    remap = {old: new for new, old in enumerate(keep)}
    new_sections = []
    for old in keep:
        sec = cand.sections[old]
        if sec.type == P.SHT_RELA:
            sec.info = remap.get(sec.info, 0)
        if sec.link:
            sec.link = remap.get(sec.link, 0)
        new_sections.append(sec)
    for i, sym in enumerate(c_syms):
        if sym["shndx"] in drop and i not in rename:
            struct.pack_into(">IIIBBH", symtab.data, sym["off"], 0, 0, 0, 0, 0, 0)
    for off in range(0, symtab.size, 16):
        st_name, st_value, st_size, info, other, shndx = struct.unpack(
            ">IIIBBH", symtab.data[off:off + 16])
        if shndx not in (0, 0xFFF1, 0xFFF2):
            if shndx in drop:
                shndx = 0
            else:
                shndx = remap[shndx]
            struct.pack_into(">IIIBBH", symtab.data, off,
                             st_name, st_value if shndx else 0, st_size, info, other, shndx)

    names = [s.name for s in new_sections]
    shstr = bytearray(b"\0")
    offsets = {}
    for i, name in enumerate(names):
        if not name:
            offsets[i] = 0
            continue
        offsets[i] = len(shstr)
        shstr += name.encode() + b"\0"
    shstr_index = cand.e_shstrndx
    new_sections[remap[shstr_index]].data = bytes(shstr)
    new_sections[remap[shstr_index]].size = len(shstr)

    out = bytearray(b"\0" * 52)
    for sec in new_sections:
        if sec.type == P.SHT_NOBITS:
            sec.offset = len(out)
            continue
        align = max(1, sec.align)
        while len(out) % align:
            out += b"\0"
        sec.offset = len(out)
        sec.size = len(sec.data)
        out += sec.data
    while len(out) % 4:
        out += b"\0"
    e_shoff = len(out)
    for i, sec in enumerate(new_sections):
        out += struct.pack(">IIIIIIIIII", offsets[i], sec.type, sec.flags,
                           sec.addr, sec.offset, sec.size, sec.link, sec.info,
                           max(1, sec.align), sec.entsize)
    hdr = struct.pack(">HHIIIIIHHHHHH", cand.e_type, cand.e_machine,
                      cand.e_version, cand.e_entry, cand.e_phoff, e_shoff,
                      cand.e_flags, cand.e_ehsize, cand.e_phentsize,
                      cand.e_phnum, cand.e_shentsize, len(new_sections),
                      remap[shstr_index])
    out[16:52] = hdr
    out[0:16] = cand.raw[0:16]
    cand_path.write_bytes(bytes(out))
    print(f"retarget: {cand_path.name}: {len(rename)} symbol(s) retargeted, "
          f"dropped {sorted(cand.sections[i].name for i in drop if i not in rename)}")


if __name__ == "__main__":
    main(sys.argv[1:])
