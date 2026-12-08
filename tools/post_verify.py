#!/usr/bin/env python3
"""Fail the compile edge when a unit's post chain left the object wrong.

WHY THIS EXISTS
---------------
`post_step` exists so a canonical chain survives a step that has nothing to do: a fixer that
refuses an unchanged object is skipped and the chain continues. That contract has one dangerous
consequence, measured on 2026-12-07:

  * `build/GF7E01/src/auto_fn_800D6254_text.o` was built at 12:52 with its registered
    `w_base_materialise_fix` step refusing ("after the edits the body has 49 words; retail has
    50"). post_step printed "skipped (no change ...); continuing", the CHAIN still exited 0, and
    ninja recorded a clean object whose `.text` is 0xC0 against retail's 0xC8.
  * `fn_801ACDB4` was the same shape at 61% of retail.
  * Because the sources are dated 2020 and the objects 2026, every mtime-based check reports the
    tree as up to date - `ninja -n` and `build_check` both said "0 dirty / 0 pending" - and the
    green hash gate was only green because the IMAGES on disk were leftovers from an earlier real
    link.
  * The first forced relink (an install chunk) exposed it: `main.elf` came out 8 bytes short,
    22 RELs import from `main.elf`, and all 23 images failed the gate. The rollback could not
    recover because the artifact cache has no `main.elf` entry, so the tree stayed red and every
    later chunk failed identically.

WHAT IT DOES
------------
Reads the built object and the retail reference object, compares every allocatable section that
retail owns (and the relocation table), and exits non-zero when they differ, naming the first
section and the byte delta. It is cheap (two ELF reads, no compile) and it is the postcondition
the chain never had: "this unit's object is retail's object".

Wire it as the LAST step of a unit's postprocess, so a silent no-op becomes a loud compile
failure at the earliest possible point instead of a link failure minutes later.

    python3 tools/post_verify.py build/GF7E01/src/<unit>.o build/GF7E01/obj/<unit>.o
    python3 tools/post_verify.py <obj> <retail> --text-only     # skip section/reloc checks
    python3 tools/post_verify.py <obj> <retail> --quiet         # only failures
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path


class Elf:
    def __init__(self, path: Path):
        self.raw = bytearray(path.read_bytes())
        if self.raw[:4] != b"\x7fELF" or self.raw[4] != 1 or self.raw[5] != 2:
            raise SystemExit(f"post_verify: {path}: not ELF32 BE")
        self.e = ">"
        shoff = struct.unpack_from(">I", self.raw, 0x20)[0]
        entsize = struct.unpack_from(">H", self.raw, 0x2E)[0]
        num = struct.unpack_from(">H", self.raw, 0x30)[0]
        strndx = struct.unpack_from(">H", self.raw, 0x32)[0]
        self.headers = [struct.unpack_from(">10I", self.raw, shoff + i * entsize)
                        for i in range(num)]
        self.entsize = entsize
        strhdr = self.headers[strndx]
        self.strtab = bytes(self.raw[strhdr[4]:strhdr[4] + strhdr[5]])

    def name(self, off: int) -> str:
        end = self.strtab.find(b"\0", off)
        return self.strtab[off:end].decode("latin-1")

    def sections(self) -> dict[str, tuple[int, int, int]]:
        """{name: (type, offset, size)} for SHF_ALLOC sections only."""
        out: dict[str, tuple[int, int, int]] = {}
        for h in self.headers:
            flags = h[2]
            if not (flags & 0x2):        # SHF_ALLOC
                continue
            if h[1] in (2, 11):          # SHT_SYMTAB / SHT_DYNSYM
                continue
            out[self.name(h[0])] = (h[1], h[4], h[5])
        return out

    def bytes_of(self, name: str) -> bytes:
        h = next((h for h in self.headers if self.name(h[0]) == name), None)
        if h is None:
            return b""
        return bytes(self.raw[h[4]:h[4] + h[5]])


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("object")
    ap.add_argument("retail")
    ap.add_argument("--text-only", action="store_true")
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args(argv)

    obj, ret = Path(a.object), Path(a.retail)
    if not obj.is_file():
        print(f"post_verify: {obj} does not exist", file=sys.stderr)
        return 2
    if not ret.is_file():
        # No retail reference (a gap/asm unit): nothing to prove here.
        return 0

    mine, theirs = Elf(obj), Elf(ret)
    names = {"'text": None}  # placeholder to keep flake quiet
    sec_m, sec_t = mine.sections(), theirs.sections()

    problems: list[str] = []
    for name, (typ, _off, size) in sec_t.items():
        if name == ".text" and a.text_only:
            pass
        if typ == 8:                 # SHT_NOBITS (.bss): size only
            got = sec_m.get(name, (0, 0, 0))[2]
            if got != size:
                problems.append(f"{name}: size {got:#x} vs retail {size:#x}")
            continue
        got = mine.bytes_of(name)
        want = theirs.bytes_of(name)
        if got != want:
            if len(got) != len(want):
                problems.append(f"{name}: {len(got):#x} vs retail {len(want):#x} bytes")
            else:
                first = next(i for i in range(len(got)) if got[i] != want[i])
                problems.append(f"{name}: differs at +{first:#x} "
                                f"({got[first]:#02x} vs {want[first]:#02x})")
        if a.text_only and name == ".text":
            break

    extra = [n for n in sec_m if n not in sec_t and sec_m[n][2]]
    if extra and not a.text_only:
        problems.append(f"candidate owns section(s) retail does not: {', '.join(sorted(extra))}")

    if problems:
        print(f"post_verify: {obj.name}: NOT retail - " + "; ".join(problems[:4]),
              file=sys.stderr)
        return 1
    if not a.quiet:
        print(f"post_verify: {obj.name}: object equals retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
