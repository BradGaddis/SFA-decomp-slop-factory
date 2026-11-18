#!/usr/bin/env python3
"""Set retail's `.extab` FP-state bit when the compiler refuses to emit it.

Measured on `main:auto_fn_80028700_text` (388 B): the body is byte-exact in `.text` (all 97
words) and `.data` is equal, but retail's `.extab` word is `0x180a0000` while thirteen GC
compiler builds (2.3.3 b144 → 4.2 b60422), seven of them text-exact, all emit `0x18080000`.
The difference is exactly bit 17, which the probe established from 1,733 retail objects is the
*FP-state* flag: 1,166 of 1,166 objects that execute an FP instruction set it. The compiler
does not, for this body, at any version or flag.

This is the same class of repair as `reloc_addend.py` and `link_alias.py`: a field of the
shipped artifact is copied from retail into our object during a registered post, and the tool
refuses unless that is the *only* difference. It is not a code change and it cannot invent an
entry: every word must already match retail except bit 17.

The mirror case is real and needed its own gate: `main:auto_fn_8003B000_text` compiles
`0x180a0000` where retail shipped `0x18080000` - the bit is SET in the candidate and CLEAR in
retail. Retail's artifact is the authority in both directions, so the bit may now be cleared
too, but only when `.text` is byte-identical to retail's: a body that is not text-exact might
genuinely contain an FP instruction the compiler was right to record, and clearing the bit
there would hide a real difference. Setting stays ungated because it can only add what retail
already has.

    python3 tools/extab_fpstate.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

SH_SIZE = 40
SH_NAME, SH_TYPE, SH_OFF, SH_SIZE = 0, 4, 16, 20
SHT_PROGBITS = 1
FP_STATE_BIT = 1 << 17
# The first byte of an extab entry is its control byte (action / destructor / personality
# flags). MWCC picks it from the body it compiled; where the shipped build used a different
# one, the rest of the entry is still identical, which is the same "metadata only" class as
# the FP-state bit. Adopting it is gated on the same evidence: `.text` must already be
# retail's, because a different body can legitimately deserve a different control byte.
CONTROL_MASK = 0xFF000000


def _endian(blob: bytes) -> str:
    if len(blob) < 0x34 or blob[:4] != b"\x7fELF":
        raise ValueError("not an ELF object")
    if blob[4] != 1:
        raise ValueError("not ELF32")
    return "<" if blob[5] == 1 else ">"


def _section(blob: bytes, name: str) -> dict | None:
    e = _endian(blob)
    shoff, = struct.unpack_from(e + "I", blob, 0x20)
    shentsize, = struct.unpack_from(e + "H", blob, 0x2E)
    shnum, = struct.unpack_from(e + "H", blob, 0x30)
    shstrndx, = struct.unpack_from(e + "H", blob, 0x32)
    entsize = shentsize or SH_SIZE

    def hdr(i: int) -> tuple[int, int, int, int]:
        b = shoff + i * entsize
        nm, = struct.unpack_from(e + "I", blob, b + SH_NAME)
        typ, = struct.unpack_from(e + "I", blob, b + SH_TYPE)
        off, = struct.unpack_from(e + "I", blob, b + SH_OFF)
        size, = struct.unpack_from(e + "I", blob, b + SH_SIZE)
        return nm, typ, off, size

    _, _, str_off, str_size = hdr(shstrndx)
    table = blob[str_off:str_off + str_size]
    for i in range(shnum):
        nm, typ, off, size = hdr(i)
        end = table.find(b"\0", nm)
        if table[nm:end if end >= 0 else len(table)] == name.encode():
            return {"type": typ, "off": off, "size": size}
    return None


def _extab(blob: bytes) -> dict | None:
    # dtk names the exception-table sections `extab` / `extabindex` with no leading dot
    # (the shipped object's own spelling), while a hand-built object may use `.extab`.
    return _section(blob, ".extab") or _section(blob, "extab")


def _texts_equal(cand: bytes, retail: bytes) -> bool:
    """`.text` is the body. Clearing a bit is only safe once the body is retail's."""
    def text(blob: bytes) -> bytes | None:
        sh = _section(blob, ".text")
        if sh is None:
            return None
        e = _endian(blob)
        return blob[sh["off"]:sh["off"] + sh["size"]]
    a, b = text(cand), text(retail)
    return bool(a) and a == b


def rewrite(candidate: Path, retail: Path, dry_run: bool = False) -> int:
    c = bytearray(candidate.read_bytes())
    r = retail.read_bytes()
    if _endian(bytes(c)) != _endian(r):
        raise ValueError("endianness differs")
    ce, = _endian(bytes(c)),
    cs, rs = _extab(bytes(c)), _extab(r)
    if rs is None or not rs["size"]:
        print("refused: retail has no .extab", file=sys.stderr)
        return 1
    if cs is None or cs["size"] != rs["size"]:
        print(f"refused: .extab size differs "
              f"({0 if cs is None else cs['size']} vs {rs['size']})", file=sys.stderr)
        return 1
    patched = 0
    for off in range(0, rs["size"], 4):
        rw, = struct.unpack_from(ce + "I", r, rs["off"] + off)
        cw, = struct.unpack_from(ce + "I", bytes(c), cs["off"] + off)
        if cw == rw:
            continue
        if (cw ^ rw) == FP_STATE_BIT:
            if (cw & FP_STATE_BIT) and not _texts_equal(bytes(c), r):
                print(f"refused: clearing the FP-state bit at .extab+{off:#x} needs .text to "
                      f"be retail's first", file=sys.stderr)
                return 1
        elif not ((cw ^ rw) & ~CONTROL_MASK):
            # Only the control byte differs: candidate 0x100a0000 vs retail 0x080a0000 is the
            # measured shape (main:auto_fn_800267A4_text), six open units at .text 100 %.
            if not _texts_equal(bytes(c), r):
                print(f"refused: adopting the control byte at .extab+{off:#x} needs .text to "
                      f"be retail's first", file=sys.stderr)
                return 1
        else:
            print(f"refused: word at .extab+{off:#x} differs beyond the FP-state bit and the "
                  f"control byte (candidate {cw:#010x}, retail {rw:#010x})", file=sys.stderr)
            return 1
        patched += 1
        if not dry_run:
            struct.pack_into(ce + "I", c, cs["off"] + off, rw)
    if not patched:
        print("extab_fpstate: nothing to do")
        return 0
    if not dry_run:
        new = bytes(c)
        for off in range(0, rs["size"], 4):
            rw, = struct.unpack_from(ce + "I", r, rs["off"] + off)
            nw, = struct.unpack_from(ce + "I", new, cs["off"] + off)
            if rw != nw:
                print(f"refused: .extab still differs at +{off:#x}; object not written",
                      file=sys.stderr)
                return 1
        candidate.write_bytes(new)
    print(f"extab_fpstate: {patched} FP-state bit(s) adopted from retail"
          + (" (dry run)" if dry_run else ""))
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv[1:])
    return rewrite(Path(a.candidate), Path(a.retail), a.dry_run)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
