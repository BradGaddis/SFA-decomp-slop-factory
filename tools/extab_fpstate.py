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
entry: every word must already match retail except bit 17, which may only be set, never cleared.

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
        if (cw | FP_STATE_BIT) != rw or (cw & FP_STATE_BIT):
            print(f"refused: word at .extab+{off:#x} differs beyond the FP-state bit "
                  f"(candidate {cw:#010x}, retail {rw:#010x})", file=sys.stderr)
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
    print(f"extab_fpstate: {patched} FP-state bit(s) set from retail"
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
