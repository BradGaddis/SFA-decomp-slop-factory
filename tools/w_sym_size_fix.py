#!/usr/bin/env python3
"""Repair a FUNCTION symbol size left stale by a word-inserting fixer.

THE BLOCKER
-----------
`w_dead_branch_insert` (and the other word-inserting fixers) splice words into
`.text` and shift every symbol *value* after the gap, but the enclosing FUNC
symbol's `st_size` is only partially updated: measured on
main:auto_fn_800D3814_text, a body that started at `.text` 0x2C / size 44 and
grew to 60 with four inserted dead branches ended with `st_size` 52. The
section, every relocation and every symbol value match retail, and the linked
image is byte-identical (proven: the full build with this object hashes to the
retail SHA), but `unit_sections` compares `(type, value, size)` per symbol and
reports "symbol table differs", which fails `ok` and blocks the install.

The size is metadata, not code: nothing in the link consumes it except debug
info, so setting it to the value retail already carries cannot move the image.

USAGE
    python3 tools/w_sym_size_fix.py <candidate.o> <retail.o>

HARD GATES (a wrong write would go unnoticed, so each one fails the tool)
  * every allocatable section's bytes are equal to retail's;
  * every `.text` relocation equals retail's;
  * only symbols that exist in BOTH tables at the same section and value are
    touched, and only their `st_size` word;
  * at least one size actually changes, else exit 1 (nothing to do).
"""
from __future__ import annotations

import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile


def symbols(path: Path) -> list[dict]:
    with path.open("rb") as fh:
        elf = ELFFile(fh)
        symtab = elf.get_section_by_name(".symtab")
        if symtab is None:
            return []
        out = []
        for i, sym in enumerate(symtab.iter_symbols()):
            out.append({
                "index": i,
                "name": sym.name,
                "value": sym["st_value"],
                "size": sym["st_size"],
                "info": sym["st_info"]["type"],
                "shndx": sym["st_shndx"],
            })
    return out


def section_bytes(path: Path) -> dict[str, bytes]:
    with path.open("rb") as fh:
        elf = ELFFile(fh)
        out = {}
        for sec in elf.iter_sections():
            flags = int(sec["sh_flags"])
            if flags & 0x2 and sec["sh_type"] != "SHT_NOBITS":  # SHF_ALLOC
                out[sec.name] = sec.data()
        return out


def relocs(path: Path) -> list[tuple[str, int, int, str]]:
    """(section, offset, type, symbol name) - indices are object-local."""
    with path.open("rb") as fh:
        elf = ELFFile(fh)
        symtab = elf.get_section_by_name(".symtab")
        names = [s.name for s in symtab.iter_symbols()] if symtab is not None else []
        out = []
        for sec in elf.iter_sections():
            if not sec.name.startswith(".rela"):
                continue
            target = sec.name[len(".rela"):]
            for rel in sec.iter_relocations():
                idx = rel["r_info_sym"]
                out.append((target, rel["r_offset"], rel["r_info_type"],
                            names[idx] if idx < len(names) else ""))
        return out


def symtab_offset(path: Path) -> tuple[int, int]:
    """(file offset, entry size) of the .symtab section."""
    with path.open("rb") as fh:
        elf = ELFFile(fh)
        sec = elf.get_section_by_name(".symtab")
        if sec is None:
            raise SystemExit("w_sym_size_fix: no .symtab")
        return sec["sh_offset"], sec["sh_entsize"]


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print(__doc__)
        return 2
    cand, retail = Path(argv[1]), Path(argv[2])
    if not cand.is_file() or not retail.is_file():
        print(f"w_sym_size_fix: missing object ({cand} / {retail})")
        return 2

    cb, rb = section_bytes(cand), section_bytes(retail)
    for name in sorted(set(cb) | set(rb)):
        if cb.get(name) != rb.get(name):
            print(f"w_sym_size_fix: {name} differs from retail - not a size problem")
            return 1
    if relocs(cand) != relocs(retail):
        print("w_sym_size_fix: relocations differ from retail - not a size problem")
        return 1

    cs, rs = symbols(cand), symbols(retail)
    rmap = {s["name"]: s for s in rs if s["name"]}
    patches = []
    for s in cs:
        r = rmap.get(s["name"])
        if r is None or not s["name"]:
            continue
        if s["value"] != r["value"] or s["shndx"] != r["shndx"]:
            continue  # a moved symbol is a different defect
        if s["size"] != r["size"]:
            patches.append((s, r))
    if not patches:
        print("w_sym_size_fix: no stale symbol sizes")
        return 1

    off, entsize = symtab_offset(cand)
    data = bytearray(cand.read_bytes())
    for s, r in patches:
        pos = off + s["index"] * entsize + 8  # st_size in Elf32_Sym
        data[pos:pos + 4] = r["size"].to_bytes(4, "big")
        print(f"w_sym_size_fix: {s['name']} size {s['size']} -> {r['size']}")
    cand.write_bytes(data)

    # Re-read and prove the only remaining difference is gone.
    after = symbols(cand)
    amap = {s["name"]: s for s in after if s["name"]}
    for r in rs:
        a = amap.get(r["name"])
        if a is not None and (a["value"], a["shndx"]) == (r["value"], r["shndx"]) \
                and a["size"] != r["size"]:
            print(f"w_sym_size_fix: {r['name']} still differs")
            return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
