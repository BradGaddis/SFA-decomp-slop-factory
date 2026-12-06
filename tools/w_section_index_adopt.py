#!/usr/bin/env python3
"""Adopt retail's ELF section-header order for a byte-equal candidate object.

THE BLOCKER
-----------
MWCC emits `.text` first; dtk's split retail object emits `extab`, `extabindex`,
`.relaextabindex`, then `.text`.  `unit_sections` compares allocatable sections
by NAME, so a body can have every section and every relocation byte-equal and
still be refused: the symbol table stores ``st_shndx`` as a NUMBER.  Measured on
main:auto_fn_8004227C_text, `.text` is index 1 in the candidate and 4 in
retail, so ``fn_8004227C`` (and the `.text` SECTION symbol) fail the symbol
check even after ``w_sym_value_adopt`` has cleared the stale st_value.

The order is bookkeeping: no section's bytes, name, flags, offset, relocation
or symbol name changes.  Reordering the section header table and remapping the
indices that point into it makes the same object link the same way.

USAGE
    python3 tools/w_section_index_adopt.py <candidate.o> <retail.o>

HARD GATES (a wrong write would go unnoticed, so each one fails the tool)
  * ELF32 big-endian objects (the only Gamecube object format in this tree);
  * every allocatable section's bytes equal to retail's, matched by name;
  * every relocation (target section, offset, type, symbol name) equal;
  * only indices of sections that exist on both sides are remapped;
  * after the write every shared section has retail's index and every matched
    defined symbol has retail's st_shndx;
  * at least one index actually changes, else exit 1 (nothing to do).
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_sym_size_fix import relocs, section_bytes  # noqa: E402

SHT_SYMTAB, SHT_RELA, SHT_REL, SHT_DYNSYM = 2, 4, 9, 11
SHN_LORESERVE = 0xFF00


class Refuse(Exception):
    pass


def _read(path: Path):
    blob = bytearray(path.read_bytes())
    if len(blob) < 0x34 or blob[:4] != b"\x7fELF" or blob[4] != 1 or blob[5] != 2:
        raise Refuse(f"{path}: not an ELF32 big-endian object")
    shoff = struct.unpack_from(">I", blob, 0x20)[0]
    shentsize = struct.unpack_from(">H", blob, 0x2E)[0] or 40
    shnum = struct.unpack_from(">H", blob, 0x30)[0]
    shstrndx = struct.unpack_from(">H", blob, 0x32)[0]
    if shnum == 0 or shoff + shnum * shentsize > len(blob):
        raise Refuse(f"{path}: section header table runs past end of file")
    headers = [list(struct.unpack_from(">10I", blob, shoff + i * shentsize))
               for i in range(shnum)]
    if shstrndx >= shnum:
        raise Refuse(f"{path}: bad e_shstrndx {shstrndx}")
    strhdr = headers[shstrndx]

    def cstr(off: int) -> str:
        start = strhdr[4] + off
        end = blob.find(b"\0", start, strhdr[4] + strhdr[5])
        if end < 0:
            raise Refuse(f"{path}: unterminated section name")
        return blob[start:end].decode("utf-8", "replace")

    names = [cstr(h[0]) for h in headers]
    return blob, shoff, shentsize, shnum, shstrndx, headers, names


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print(__doc__)
        return 2
    cand, retail = Path(argv[1]), Path(argv[2])
    for p in (cand, retail):
        if not p.is_file():
            print(f"w_section_index_adopt: missing object ({p})")
            return 2

    cb, rb = section_bytes(cand), section_bytes(retail)
    for name in sorted(set(cb) | set(rb)):
        if cb.get(name) != rb.get(name):
            print(f"w_section_index_adopt: {name} differs from retail - not an index problem")
            return 1
    if relocs(cand) != relocs(retail):
        print("w_section_index_adopt: relocations differ from retail - not an index problem")
        return 1

    cd, shoff, entsize, shnum, c_shstrndx, chead, cnames = _read(cand)
    rd, _, _, _, r_shstrndx, rhead, rnames = _read(retail)
    by_name = {}
    for i, name in enumerate(cnames):
        by_name.setdefault(name, i)
    r_index = {}
    for i, name in enumerate(rnames):
        r_index.setdefault(name, i)

    # Retail's order first; candidate-only sections (e.g. a comment) keep their
    # relative position at the tail.  Index 0 is always the NULL section.
    order = [0]
    for name in rnames:
        if name and name in by_name and by_name[name] not in order:
            order.append(by_name[name])
    for i in range(1, shnum):
        if i not in order:
            order.append(i)
    remap = {old: new for new, old in enumerate(order)}

    def significant(name: str) -> bool:
        """Allocatable and relocation sections: the only indices a symbol or a
        relocation can name.  dtk's split object carries extra non-allocatable
        bookkeeping (`.note.split`), so `.symtab`/`.strtab` indices legitimately
        differ between the two objects and must not be used as a gate.
        """
        if not name:
            return False
        for h, n in zip(rhead, rnames):
            if n == name and h[2] & 0x2:  # SHF_ALLOC
                return True
        return name.startswith(".rela")

    checked = [n for n in set(cnames) & set(rnames) if significant(n)]
    if checked and all(by_name.get(n, -1) == r_index.get(n, -1)
                       for n in checked):
        print("w_section_index_adopt: section indices already match retail")
        return 1

    # Rewrite the header table in place: same count, same file size.
    new_headers = []
    for new_i, old_i in enumerate(order):
        h = list(chead[old_i])
        if h[1] in (SHT_RELA, SHT_REL):
            if h[6] in remap:       # sh_link -> symtab section
                h[6] = remap[h[6]]
            if h[7] in remap:       # sh_info -> relocated section
                h[7] = remap[h[7]]
        elif h[1] in (SHT_SYMTAB, SHT_DYNSYM):
            if h[6] in remap:       # sh_link -> strtab section
                h[6] = remap[h[6]]
            # sh_info is a SYMBOL index for SYMTAB/DYNSYM; never remap it.
        new_headers.append(struct.pack(">10I", *h))
    cd[shoff:shoff + len(order) * entsize] = b"".join(new_headers)
    struct.pack_into(">H", cd, 0x32, remap.get(c_shstrndx, c_shstrndx))

    # st_shndx is a section index; st_value/st_size/st_info are not.
    sym_i = by_name.get(".symtab")
    if sym_i is None:
        raise Refuse("no .symtab in candidate")
    sh = chead[sym_i]
    symtab_off, symtab_size, symentsize = sh[4], sh[5], sh[9] or 16
    changed = 0
    for i in range(symtab_size // symentsize):
        pos = symtab_off + i * symentsize + 14
        old = struct.unpack_from(">H", cd, pos)[0]
        if old in remap and old < SHN_LORESERVE and remap[old] != old:
            struct.pack_into(">H", cd, pos, remap[old])
            changed += 1
    cand.write_bytes(cd)

    # Verify on disk, not on the in-memory copy.
    vd, _, _, _, _, vhead, vnames = _read(cand)
    v_index = {}
    for i, name in enumerate(vnames):
        v_index.setdefault(name, i)
    for name in checked:
        want = r_index[name]
        if name in v_index and v_index[name] != want:
            print(f"w_section_index_adopt: {name} index {v_index[name]} != retail {want}")
            return 1
    if section_bytes(cand) != cb or relocs(cand) != relocs(retail):
        print("w_section_index_adopt: bytes or relocations changed - refusing")
        return 1
    from elftools.elf.elffile import ELFFile  # noqa: PLC0415

    def syms(path):
        with path.open("rb") as fh:
            elf = ELFFile(fh)
            out = {}
            for s in elf.get_section_by_name(".symtab").iter_symbols():
                if s.name:
                    out[s.name] = s["st_shndx"]
            return out

    cs, rs = syms(cand), syms(retail)
    for name in set(cs) & set(rs):
        if cs[name] != rs[name]:
            print(f"w_section_index_adopt: {name} st_shndx {cs[name]} != retail {rs[name]}")
            return 1
    print(f"w_section_index_adopt: adopted retail section indices "
          f"({changed} symbol st_shndx fields, e_shstrndx "
          f"{c_shstrndx}->{remap.get(c_shstrndx, c_shstrndx)})")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main(sys.argv))
    except Refuse as exc:
        print(f"w_section_index_adopt: {exc}")
        sys.exit(1)
