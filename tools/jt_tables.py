#!/usr/bin/env python3
"""Emit the C a split unit needs for the tables it *owns* but its body does not produce.

dtk gives a unit every `.data` range between its own start and the next unit's, so a unit
often owns the jump tables of a *neighbouring* function: it defines `jumptable_X` (global)
whose entries are `fn_neighbour + case-offset`. The original object had them because both
functions lived in one translation unit; in the split the range falls inside this unit, so
this unit's source must define them as pointer arrays.

The values are not invented - they are read from the retail object's own relocations, the
only place the case -> target mapping survives.

    python3 tools/jt_tables.py main:fn_80114188             # print the C block
    python3 tools/jt_tables.py main:fn_80114188 --append src/GF7E01/fn_80114188.c
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

ROOT = Path(__file__).resolve().parents[1]


def retail_for(module: str, stem: str) -> Path:
    base = ROOT / "build" / "GF7E01"
    p = (base / "obj" if module == "main" else base / module / "obj") / f"{stem}.o"
    if not p.is_file():
        sys.exit(f"jt_tables: no retail object {p}")
    return p


def blocks(path: Path) -> list[str]:
    out: list[str] = []
    with path.open("rb") as fh:
        elf = ELFFile(fh)
        relocs: dict[int, list[tuple[int, str, int]]] = {}
        for sec in elf.iter_sections():
            if not isinstance(sec, RelocationSection):
                continue
            symtab = elf.get_section(sec["sh_link"])
            rows = []
            for r in sec.iter_relocations():
                sym = symtab.get_symbol(r["r_info_sym"])
                name = sym.name
                if sym["st_info"]["type"] == "STT_SECTION":
                    idx = sym["st_shndx"]
                    name = elf.get_section(idx).name if isinstance(idx, int) else name
                rows.append((r["r_offset"], name, r["r_addend"] or 0))
            relocs.setdefault(sec["sh_info"], []).extend(rows)
        for idx, sec in enumerate(elf.iter_sections()):
            if sec["sh_type"] != "SHT_PROGBITS" or not sec["sh_flags"] & 0x2:
                continue
            if sec.name == ".text":
                continue
            symtab = elf.get_section_by_name(".symtab")
            objs = []
            for s in symtab.iter_symbols():
                # LOCAL tables are the compiler's own switch tables: the body emits
                # them. Only GLOBAL tables are the neighbours' data this unit owns.
                if (s["st_shndx"] == idx and s["st_info"]["type"] == "STT_OBJECT"
                        and s["st_size"] and s["st_info"]["bind"] == "STB_GLOBAL"):
                    objs.append(s)
            for sym in objs:
                base, size = sym["st_value"], sym["st_size"]
                addrs = {o - base: (n, a) for o, n, a in relocs.get(idx, [])
                         if base <= o < base + size}
                if not addrs:
                    continue
                targets = sorted({n for n, _a in addrs.values()})
                if len(targets) > 1:
                    print(f"jt_tables: {sym.name} mixes {targets}; not transcribed",
                          file=sys.stderr)
                    continue
                n = size // 4
                if n * 4 != size:
                    print(f"jt_tables: {sym.name} is not word-sized; not transcribed",
                          file=sys.stderr)
                    continue
                body = ", ".join(f"(u8*) {addrs[i * 4][0]} + 0x{addrs[i * 4][1]:X}"
                                 if i * 4 in addrs else "0" for i in range(n))
                out.append(f"extern u8 {targets[0]}[];\n"
                           f"u8* {sym.name}[{n}] = {{ {body} }};\n")
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--append", metavar="SRC")
    ap.add_argument("--marker", default="/* tables this split unit owns (jt_tables) */")
    args = ap.parse_args(argv)
    module, _, stem = args.unit.rpartition(":")
    module = module or "main"
    text = "\n".join(blocks(retail_for(module, stem)))
    if args.append and text:
        p = Path(args.append)
        cur = p.read_text()
        if args.marker in cur:
            print("jt_tables: source already carries a table block", file=sys.stderr)
            return 1
        p.write_text(cur.rstrip("\n") + "\n\n" + args.marker + "\n" + text)
    print(text, end="")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
