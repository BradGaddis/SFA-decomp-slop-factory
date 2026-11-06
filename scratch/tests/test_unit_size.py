#!/usr/bin/env python3
"""`unit.text_size` must come from the retail object, not from summed symbol sizes.

Measured defect: `db.sync` derived each unit's text size by adding up the sizes of the
unit's functions as listed in the module symbol table. Twelve units installed by a drain
landed in `unit` with `text_size = 0` while their retail objects carried 40-832 B of
`.text`; `main:SetExiInterruptMask` read 4,996 against an object of 5,612 and the
`mbg*:fn_*_7BE0` triple read 100 against 128. Against the build's own per-file progress
the database was 0.09 points low for the identical 4,489-unit set.

The fix reads `.text` sh_size straight out of the ELF32 section headers and caches it on
(obj path, mtime, size). These checks pin the parser and the cache invalidation.
"""
from __future__ import annotations

import sqlite3
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import unit_size  # noqa: E402

SHSTRTAB = b"\0.text\0.shstrtab\0"


def _elf32(endian: str, text_size: int | None) -> bytes:
    """Minimal ELF32 with a `.text` (unless text_size is None) and a `.shstrtab`."""
    names = b"\0.shstrtab\0" if text_size is None else SHSTRTAB
    name_off = 7 if text_size is None else 7
    nsec = 3 if text_size is not None else 2
    shstr_idx = nsec - 1
    shstr_off = 0x40
    shoff = 0x80
    blob = bytearray(shoff + nsec * 40)
    blob[:4] = b"\x7fELF"
    blob[4] = 1                                    # 32-bit
    blob[5] = 1 if endian == "<" else 2            # little / big
    blob[6] = 1                                    # EV_CURRENT
    struct.pack_into(endian + "I", blob, 0x20, shoff)
    struct.pack_into(endian + "H", blob, 0x2E, 40)  # e_shentsize
    struct.pack_into(endian + "H", blob, 0x30, nsec)
    struct.pack_into(endian + "H", blob, 0x32, shstr_idx)
    blob[shstr_off:shstr_off + len(names)] = names
    if text_size is not None:
        # section 1: .text at 0x60 with the requested size
        base = shoff + 40
        struct.pack_into(endian + "I", blob, base + 0, 1)          # sh_name = ".text"
        struct.pack_into(endian + "I", blob, base + 4, 1)          # PROGBITS
        struct.pack_into(endian + "I", blob, base + 8, 6)          # AX
        struct.pack_into(endian + "I", blob, base + 16, 0x60)      # sh_offset
        struct.pack_into(endian + "I", blob, base + 20, text_size)  # sh_size
    # last section: .shstrtab
    base = shoff + (nsec - 1) * 40
    struct.pack_into(endian + "I", blob, base + 0, name_off)
    struct.pack_into(endian + "I", blob, base + 4, 3)              # STRTAB
    struct.pack_into(endian + "I", blob, base + 16, shstr_off)
    struct.pack_into(endian + "I", blob, base + 20, len(names))
    return bytes(blob)


def check_text_size_big_endian():
    assert unit_size.text_size_from_elf(_elf32(">", 0x1F0)) == 0x1F0


def check_text_size_little_endian():
    assert unit_size.text_size_from_elf(_elf32("<", 832)) == 832


def check_no_text_section_is_none_not_zero():
    # "no .text" must stay distinguishable from "an empty .text"; conflating them is how a
    # data-only unit silently becomes a zero-byte code unit in the denominator.
    assert unit_size.text_size_from_elf(_elf32(">", None)) is None


def check_non_elf_raises():
    for bad in (b"", b"not an elf at all", b"\x7fELF" + b"\0" * 8):
        try:
            unit_size.text_size_from_elf(bad)
        except ValueError:
            continue
        raise AssertionError(f"{bad[:8]!r} should have been rejected")


def check_cache_reuses_and_invalidates(tmp: Path = ROOT / "scratch" / "tmp" / "tests"):
    import match  # noqa: F401 - retail_obj only exists there

    tmp.mkdir(parents=True, exist_ok=True)
    obj = tmp / "unit_size_cache.o"
    obj.write_bytes(_elf32(">", 128))
    real = unit_size._retail_obj
    unit_size._retail_obj = lambda module, unit: obj
    try:
        conn = sqlite3.connect(":memory:")
        assert unit_size.sizes(conn, [("mbg0", "fn_19_7BE0")]) == {("mbg0", "fn_19_7BE0"): 128}
        # unchanged object -> cached, still 128
        assert unit_size.sizes(conn, [("mbg0", "fn_19_7BE0")])[("mbg0", "fn_19_7BE0")] == 128
        # object changes -> cache must not serve the old size
        obj.write_bytes(_elf32(">", 96))
        st = obj.stat()
        import os
        os.utime(obj, ns=(st.st_atime_ns, st.st_mtime_ns + 1_000_000))
        got = unit_size.sizes(conn, [("mbg0", "fn_19_7BE0")])[("mbg0", "fn_19_7BE0")]
        assert got == 96, got
    finally:
        unit_size._retail_obj = real


def check_missing_object_is_absent_not_zero():
    real = unit_size._retail_obj

    def boom(module, unit):
        raise FileNotFoundError(unit)

    unit_size._retail_obj = boom
    try:
        conn = sqlite3.connect(":memory:")
        assert unit_size.sizes(conn, [("main", "nope")]) == {}
    finally:
        unit_size._retail_obj = real
