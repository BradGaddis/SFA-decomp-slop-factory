#!/usr/bin/env python3
"""Match retail's .text padding/alignment when the code itself already equals retail's.

WHY THIS EXISTS
---------------
Some units are sequence-identical and still refused for layout: retail's `.text` carries a
4-byte padding word (or an alignment) that the candidate does not, so the section size,
symbol size and every following offset differ while the instructions do not. `data_split`
handles data sections; no canonical fixer handles `.text` padding. This one adopts retail's
trailing padding, its section alignment, and the FUNC symbol size that covers it - and
refuses unless the full object (allocatable sections, canonical relocations, symtab) then
equals retail.

    python3 tools/w_section_align.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = sections/relocations/symtab now equal retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from w_jt5_reg_alias import Elf  # noqa: E402
import w_ins_word_fix as INS  # noqa: E402

SHF_ALLOC = 0x2
STT_FUNC = 2


def _symtab(elf: Elf) -> list[tuple]:
    _, tab = elf.section(".symtab")
    if tab is None:
        return []
    strtab = elf.sections[tab["link"]]
    blob = bytes(elf.raw[strtab["offset"]:strtab["offset"] + strtab["size"]])
    out = []
    for off in range(0, tab["size"], 16):
        name, value, size, info, other, shndx = struct.unpack(
            ">IIIBBH", elf.raw[tab["offset"] + off:tab["offset"] + off + 16])
        end = blob.find(b"\0", name)
        out.append((blob[name:end].decode() if name else "", value, size, info, other, shndx))
    return out


def _alloc(elf: Elf) -> dict[str, tuple]:
    out = {}
    for s in elf.sections:
        if s["flags"] & SHF_ALLOC and s["name"]:
            out[s["name"]] = (s["type"], s["size"], s["align"],
                              bytes(elf.raw[s["offset"]:s["offset"] + s["size"]]))
    return out


def _equal(cand: Elf, retail: Elf) -> tuple[bool, str]:
    a, b = _alloc(cand), _alloc(retail)
    if set(a) != set(b):
        return False, f"section set differs ({sorted(a)} vs {sorted(b)})"
    for name in a:
        ta, sa, aa, ba = a[name]
        tb, sb, ab, bb = b[name]
        if ba != bb:
            return False, f"{name}: contents differ"
        if sa != sb:
            return False, f"{name}: size {sa} vs {sb}"
        if aa != ab:
            return False, f"{name}: alignment {aa} vs {ab}"
        if ta != tb:
            return False, f"{name}: type {ta} vs {tb}"
    if INS.canon_relocs(cand) != INS.canon_relocs(retail):
        return False, ".rela.text differs"
    if _symtab(cand) != _symtab(retail):
        return False, ".symtab differs"
    return True, ""


def _text_header(raw: bytearray) -> tuple[int, int, int, list, bytes]:
    shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    shentsize, shnum, shstrndx = struct.unpack(">HHH", raw[0x2E:0x34])
    shdrs = []
    for i in range(shnum):
        base = shoff + i * shentsize
        shdrs.append(list(struct.unpack(">IIIIIIIIII", raw[base:base + 40])))
    names = bytes(raw[shdrs[shstrndx][4]:shdrs[shstrndx][4] + shdrs[shstrndx][5]])
    return shoff, shentsize, shstrndx, shdrs, names


def _name(names: bytes, off: int) -> str:
    end = names.find(b"\0", off)
    return names[off:end].decode() if off else ""


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    unknown = [a for a in argv if a.startswith("--") and a != "--dry-run"]
    if unknown:
        sys.exit(f"w_section_align: unknown option {unknown[0]}")
    if len(args) < 2:
        sys.exit("usage: w_section_align.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_section_align: missing .text", file=sys.stderr)
        return 1
    cw, rw = INS.words(cand, ct), INS.words(retail, rt)

    def strip(words):
        n = len(words)
        while n and words[n - 1] == 0:
            n -= 1
        return words[:n]

    if strip(cw) != strip(rw):
        print("w_section_align: the non-padding words differ; padding cannot fix a code "
              "difference", file=sys.stderr)
        return 1
    if len(cw) == len(rw) and ct.get("align") == rt.get("align"):
        print("w_section_align: sizes and alignment already match", file=sys.stderr)
        return 1

    edited = list(cw)
    if len(edited) > len(rw):
        edited = edited[:len(rw)]
    elif len(edited) < len(rw):
        edited = edited + [0] * (len(rw) - len(edited))

    if len(edited) != len(cw):
        points = [len(cw)] * (len(edited) - len(cw))
        raw = bytearray(INS.splice(cand_path, ct, cand.sections.index(ct), edited))
        INS.shift_word_offsets(raw, points)
        # A FUNC symbol that reached the old end covers the padding: grow/shrink it with the
        # section so the symtab can equal retail's.
        delta = 4 * (len(edited) - len(cw))
        shoff, shentsize, _shstrndx, shdrs, names = _text_header(raw)
        text_idx = next(i for i, s in enumerate(shdrs) if _name(names, s[0]) == ".text")
        old_end = len(cw) * 4
        for i, s in enumerate(shdrs):
            if _name(names, s[0]) != ".symtab":
                continue
            for off in range(0, s[5], 16):
                here = s[4] + off
                _, value, size, info, _other, shndx = struct.unpack(
                    ">IIIBBH", raw[here:here + 16])
                if shndx == text_idx and (info & 0xF) == STT_FUNC and value + size == old_end:
                    struct.pack_into(">I", raw, here + 8, size + delta)
    else:
        raw = bytearray(cand.raw)
    # Adoption of retail's alignment, independent of whether the size moved.
    shoff, shentsize, _shstrndx, shdrs, names = _text_header(raw)
    for i, s in enumerate(shdrs):
        if _name(names, s[0]) == ".text":
            struct.pack_into(">I", raw, shoff + i * shentsize + 32, rt["align"])

    tmp = cand_path.with_suffix(cand_path.suffix + ".align")
    try:
        tmp.write_bytes(bytes(raw))
        ok, why = _equal(Elf(tmp), retail)
    finally:
        tmp.unlink(missing_ok=True)
    if not ok:
        print(f"w_section_align: refused, the object would still differ: {why}",
              file=sys.stderr)
        return 1
    if dry:
        print(f"w_section_align: would match retail's .text size {ct['size']} -> "
              f"{rt['size']} and alignment {ct.get('align')} -> {rt.get('align')}")
        return 0
    cand_path.write_bytes(bytes(raw))
    print(f"w_section_align: matched retail's .text size {ct['size']} -> {rt['size']} and "
          f"alignment; sections, relocations and symtab equal")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
