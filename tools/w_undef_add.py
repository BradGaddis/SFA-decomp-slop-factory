#!/usr/bin/env python3
"""Add missing UNDEFINED global symbols to a MWCC object.

`w_body_adopt` copies retail's .text, but the C body may not have referenced every
global retail's instructions name (the read was dead-code-eliminated, or the
decompiler used a different label).  `w_reloc_table_adopt` then refuses with
"a retail relocation symbol is absent from the candidate symtab".  This adds the
missing STB_GLOBAL/STT_NOTYPE UND entries (shndx 0) so the adopted relocation
records can name them.  Existing symbol indices are preserved: .strtab and
.symtab are rebuilt at EOF with the original bytes first, so the appended entries
land after every old index and no relocation needs adjusting.

    python3 tools/w_undef_add.py <obj> name1,name2,... [--dry-run]
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from reloc_offset_alias import Elf32  # noqa: E402

TAG = "w_undef_add"


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) != 2:
        print(f"usage: {TAG}.py <obj> name1,name2,... [--dry-run]", file=sys.stderr)
        return 2
    path = Path(args[0])
    want = [n.strip() for n in args[1].split(",") if n.strip()]
    elf = Elf32(path.read_bytes())
    sym = elf.symtab()
    if sym is None:
        print(f"{TAG}: {path.name}: no .symtab", file=sys.stderr)
        return 1
    have = {s["name"] for s in elf.symbols()}
    add = [n for n in want if n not in have]
    if not add:
        return 0
    if dry:
        print(f"{TAG}: would add {len(add)} UND symbol(s): {', '.join(add)}")
        return 0

    e = elf.e
    data = bytearray(elf.data)
    strtab_i = sym["link"]
    strtab = elf.sections[strtab_i]
    old_str = bytes(data[strtab["offset"]:strtab["offset"] + strtab["size"]])
    new_str = bytearray(old_str)
    offsets = {}
    for name in add:
        offsets[name] = len(new_str)
        new_str += name.encode("ascii") + b"\0"

    old_sym = bytes(data[sym["offset"]:sym["offset"] + sym["size"]])
    new_sym = bytearray(old_sym)
    for name in add:
        new_sym += struct.pack(e + "IIIBBH", offsets[name], 0, 0, 0x10, 0, 0)

    def place(blob: bytes) -> int:
        while len(data) % 4:
            data.append(0)
        off = len(data)
        data.extend(blob)
        return off

    str_off = place(bytes(new_str))
    sym_off = place(bytes(new_sym))
    updates = [(strtab_i, str_off, len(new_str)),
               (elf.index_of(".symtab"), sym_off, len(new_sym))]
    # objdiff requires one 8-byte .comment record per symbol; the compiler wrote
    # one per original symbol, so give the appended UND symbols a zero record.
    com_i = elf.index_of(".comment")
    if com_i is not None:
        com = elf.sections[com_i]
        new_com = bytearray(data[com["offset"]:com["offset"] + com["size"]])
        new_com += b"\0" * (8 * len(add))
        com_off = place(bytes(new_com))
        updates.append((com_i, com_off, len(new_com)))
    for i, off, size in updates:
        base = elf.e_shoff + i * elf.e_shentsize
        struct.pack_into(e + "II", data, base + 16, off, size)
    path.write_bytes(bytes(data))

    check = Elf32(path.read_bytes())
    errs = check.audit()
    if errs:
        print(f"{TAG}: {path.name}: wrote object but audit failed: {errs[0]}",
              file=sys.stderr)
        return 1
    print(f"{TAG}: {path.name}: added {len(add)} UND symbol(s): {', '.join(add)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
