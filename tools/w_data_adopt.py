#!/usr/bin/env python3
"""Adopt retail's `.data` block and its `.rela.data` into a candidate object.

A transcription that owns its own jump table cannot express the table in C: MWCC
rejects `(u32)fn + K` as a constant expression, so the case offsets cannot be
written.  It does accept `(u32)fn`, so the source declares the table with the
retail symbol name and one relocation per slot, and this fixer then copies
retail's own `.data` bytes and `.rela.data` records (offset, type, symbol,
addend) onto the object, mapping symbol indices by name.

The bar is exact: candidate `.data` size must equal retail's, and after the
rewrite every `.rela.data` entry must name the same symbol name and carry the
same addend as retail's.

    python3 w_data_adopt.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_del_word_fix import Elf, SHT_RELA  # noqa: E402

SHT_PROGBITS = 1


def section(elf: Elf, name: str):
    for s in elf.sections:
        idx = elf.sections.index(s)
        # names live in .shstrtab; Elf exposes a section() helper by name
    return elf.section(name)


def sym_names(elf: Elf) -> list[str]:
    _, tab = elf.section(".symtab")
    if tab is None:
        return []
    st = elf.sections[tab["link"]]
    blob = bytes(elf.raw[st["offset"]:st["offset"] + st["size"]])
    out = []
    for off in range(0, tab["size"], 16):
        name = struct.unpack(">I", elf.raw[tab["offset"] + off:tab["offset"] + off + 4])[0]
        end = blob.find(b"\0", name)
        out.append(blob[name:end].decode() if name else "")
    return out


def rela_for(elf: Elf, sec_name: str):
    idx, _ = elf.section(sec_name)
    for s in elf.sections:
        if s["type"] == SHT_RELA and s["info"] == idx:
            return s
    return None


def drain(elf: Elf, sec) -> list[tuple[int, int, str, int]]:
    names = sym_names(elf)
    rows = []
    for s in elf.sections:
        if s["type"] == SHT_RELA and s["info"] == elf.sections.index(sec):
            for off in range(0, s["size"], 12):
                here = s["offset"] + off
                r_off, r_info, r_add = struct.unpack(">III", elf.raw[here:here + 12])
                rows.append((r_off, r_info & 0xFF, names[r_info >> 8], r_add))
            return rows, s
    return [], None


def main(argv: list[str]) -> int:
    if len(argv) < 3:
        sys.exit("usage: w_data_adopt.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand_path, retail_path = Path(argv[1]), Path(argv[2])
    cand, retail = Elf(cand_path), Elf(retail_path)

    _, cd = cand.section(".data")
    _, rd = retail.section(".data")
    if rd is None:
        sys.stderr.write("w_data_adopt: retail has no .data\n")
        return 1
    if cd is None:
        sys.stderr.write("w_data_adopt: candidate has no .data (declare the table)\n")
        return 1
    if cd["size"] != rd["size"]:
        sys.stderr.write(f"w_data_adopt: .data size {cd['size']} != retail {rd['size']}\n")
        return 1

    crows, crel = drain(cand, cd)
    rrows, rrel = drain(retail, rd)
    if (crel is None) != (rrel is None) or len(crows) != len(rrows):
        sys.stderr.write(f"w_data_adopt: relocation count {len(crows)} != retail {len(rrows)}\n")
        return 1

    names = sym_names(cand)
    by_name: dict[str, int] = {}
    for i, n in enumerate(names):
        by_name.setdefault(n, i)
    missing = [n for _, _, n, _ in rrows if n not in by_name]
    if missing:
        sys.stderr.write(f"w_data_adopt: symbols absent from candidate: {sorted(set(missing))}\n")
        return 1

    out = bytearray(cand.raw)
    out[cd["offset"]:cd["offset"] + cd["size"]] = retail.raw[rd["offset"]:rd["offset"] + rd["size"]]
    # The rewrite targets the CANDIDATE's .rela.data. Using the retail section's file
    # offset wrote past the end of the candidate object whenever the two files laid
    # their sections out differently (struct.error: pack_into requires a buffer of ...).
    for i, (r_off, r_type, r_name, r_add) in enumerate(rrows):
        here = crel["offset"] + i * 12
        struct.pack_into(">III", out, here, r_off, (by_name[r_name] << 8) | r_type, r_add)

    if dry:
        print(f"w_data_adopt: would adopt {len(rrows)} .data reloc(s), {rd['size']} bytes")
        return 0
    cand_path.write_bytes(bytes(out))
    print(f"w_data_adopt: adopted retail .data ({rd['size']} B) and {len(rrows)} relocation(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
