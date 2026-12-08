#!/usr/bin/env python3
"""Set the candidate's `.text` section alignment to retail's.

WHY THIS EXISTS
---------------
Some units only compile correctly at `-func_align 8` (removing it can drop a body from 100 % to
3 %). That flag leaves `.text` with `sh_addralign = 8`, while retail's `.text` has
`sh_addralign = 4`. The installer refuses such an object with

    drop <unit>: object differs from retail: .text layout PROGBITS/AX/align 8/entsize 0
                 vs retail PROGBITS/AX/align 4/entsize 0

even though every instruction byte matches. Lane A hit this on `m2:fn_6_C4F8` and worked around it
per-unit with `objcopy --set-section-alignment .text=4`; three more rows dropped the same way in
wave 6 (`main:auto_fn_80029860_text`, `main:fn_801E7E00`). It is a property of the toolchain
flag, not of the unit, so it belongs in the post chain rather than in each manifest.

The alignment is metadata in the section header, not part of the section data, so patching it
cannot change a single instruction. This tool:

    1. reads retail's `.text` sh_addralign,
    2. if the candidate's differs, rewrites the candidate's section header,
    3. leaves every other byte untouched (verified by re-reading both sections).

    python3 tools/w_text_align.py <candidate.o> <retail.o> [--dry-run]

Exit 0 when the candidate now matches (or already matched), 1 on a refusal.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHF_ALLOC = 0x2


class Elf32BE:
    def __init__(self, path: Path):
        self.path = path
        self.raw = bytearray(path.read_bytes())
        if bytes(self.raw[:4]) != b"\x7fELF":
            raise SystemExit(f"w_text_align: {path}: not ELF")
        if self.raw[4] != 1 or self.raw[5] != 2:
            raise SystemExit(f"w_text_align: {path}: not ELF32 big-endian")
        self.shoff = struct.unpack_from(">I", self.raw, 0x20)[0]
        self.entsize = struct.unpack_from(">H", self.raw, 0x2E)[0]
        self.count = struct.unpack_from(">H", self.raw, 0x30)[0]
        strndx = struct.unpack_from(">H", self.raw, 0x32)[0]
        self.headers = [self.shoff + i * self.entsize for i in range(self.count)]
        strhdr = self.headers[strndx]
        self.strtab = bytes(self.raw[
            struct.unpack_from(">I", self.raw, strhdr + 16)[0]:
            struct.unpack_from(">I", self.raw, strhdr + 16)[0]
            + struct.unpack_from(">I", self.raw, strhdr + 20)[0]])

    def name(self, hdr_off: int) -> str:
        off = struct.unpack_from(">I", self.raw, hdr_off)[0]
        end = self.strtab.find(b"\0", off)
        return self.strtab[off:end].decode("latin-1")

    def find(self, name: str) -> int | None:
        for off in self.headers:
            if self.name(off) == name:
                return off
        return None

    def sh_addralign(self, name: str) -> int:
        off = self.find(name)
        if off is None:
            return 0
        return struct.unpack_from(">I", self.raw, off + 32)[0]

    def data(self, name: str) -> bytes:
        off = self.find(name)
        if off is None:
            return b""
        foff = struct.unpack_from(">I", self.raw, off + 16)[0]
        size = struct.unpack_from(">I", self.raw, off + 20)[0]
        return bytes(self.raw[foff:foff + size])



def normalise(cand_path: str | Path, retail_path: str | Path) -> list[str]:
    """Set EVERY common section's sh_addralign to retail's. Returns the sections changed.

    A manifest `post` REPLACES a unit's registered chain, so a lane row carrying `-func_align 8`
    would otherwise still reach the installer misaligned even though the build now fixes it. This
    is the same correction applied at the installer's verification boundary, for any section, not
    just `.text`: a 2026-12-06 unit had `.text` align 8 against retail's 4 and moved 550,679
    bytes of main.dol across 8 runs with every instruction byte equal.
    """
    cand, retail = Elf32BE(Path(cand_path)), Elf32BE(Path(retail_path))
    changed: list[str] = []
    for hdr in list(cand.headers):
        name = cand.name(hdr)
        if not name:
            continue
        want = retail.sh_addralign(name)
        if want == 0:
            continue
        have = struct.unpack_from(">I", cand.raw, hdr + 32)[0]
        if have == want:
            continue
        before = cand.data(name)
        struct.pack_into(">I", cand.raw, hdr + 32, want)
        if cand.data(name) != before:          # data must never move with the header
            struct.pack_into(">I", cand.raw, hdr + 32, have)
            continue
        changed.append(f"{name} {have}->{want}")
    if changed:
        cand.path.write_bytes(cand.raw)
    return changed


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) < 2:
        print("w_text_align: usage: <candidate.o> <retail.o> [--dry-run]", file=sys.stderr)
        return 2
    cand, retail = Elf32BE(Path(args[0])), Elf32BE(Path(args[1]))

    want = retail.sh_addralign(".text")
    have = cand.sh_addralign(".text")
    if want == 0:
        print("w_text_align: retail has no .text; nothing to do")
        return 0
    if have == want:
        print(f"w_text_align: .text align already {want}")
        return 0

    before = cand.data(".text")
    hdr = cand.find(".text")
    if dry:
        print(f"w_text_align: would set .text align {have} -> {want}")
        return 0

    struct.pack_into(">I", cand.raw, hdr + 32, want)   # sh_addralign
    cand.path.write_bytes(cand.raw)

    check = Elf32BE(cand.path)
    if check.sh_addralign(".text") != want:
        print(f"w_text_align: failed to set align on {cand.path}", file=sys.stderr)
        return 1
    if check.data(".text") != before:
        print(f"w_text_align: REFUSING - .text data changed on {cand.path}", file=sys.stderr)
        return 1
    print(f"w_text_align: .text align {have} -> {want} (data unchanged, {len(before)} bytes)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
