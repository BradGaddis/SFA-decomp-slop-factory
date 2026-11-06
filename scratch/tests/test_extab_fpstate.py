#!/usr/bin/env python3
"""Copying retail's `.extab` FP-state bit must be provably the *only* difference.

Measured: `main:auto_fn_80028700_text` is byte-exact in `.text` (97/97 words) and `.data`, and
blocked only because retail's extab word is `0x180a0000` while thirteen GC builds emit
`0x18080000`. The probe established from 1,733 retail objects that the differing bit (17) is
the FP-state flag. `tools/extab_fpstate.py` copies it, and must refuse anything else - a
partial or over-broad rewrite would silently change exception behaviour.

Also pinned: dtk spells the section `extab`, with no leading dot.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import extab_fpstate as E  # noqa: E402

TMP = ROOT / "scratch" / "tmp" / "tests" / "extab_fpstate"
SHSTR = b"\0extab\0.text\0.shstrtab\0"


def _obj(word: int, second: int = 0, section: str = "extab") -> bytes:
    extab_off, text_off, shstr_off, shoff = 0x100, 0x110, 0x120, 0x180
    blob = bytearray(shoff + 4 * 40)
    blob[:4] = b"\x7fELF"
    blob[4], blob[5], blob[6] = 1, 2, 1
    struct.pack_into(">I", blob, 0x20, shoff)
    struct.pack_into(">H", blob, 0x2E, 40)
    struct.pack_into(">H", blob, 0x30, 4)
    struct.pack_into(">H", blob, 0x32, 3)
    struct.pack_into(">II", blob, extab_off, word, second)
    blob[text_off:text_off + 4] = b"\x60\x00\x00\x00"
    blob[shstr_off:shstr_off + len(SHSTR)] = SHSTR
    name = 1 if section == "extab" else 7  # "extab" at 1, ".text" at 7

    def sec(i: int, nm: int, typ: int, off: int, size: int):
        b = shoff + i * 40
        struct.pack_into(">IIIIIIIIII", blob, b, nm, typ, 0, 0, off, size, 0, 0, 4, 0)

    sec(1, name, 1, extab_off, 8)
    sec(2, 13, 3, shstr_off, len(SHSTR))   # .shstrtab entry reused as the name table
    sec(3, 13, 3, shstr_off, len(SHSTR))
    return bytes(blob)


def _files(cword: int, rword: int) -> tuple[Path, Path]:
    TMP.mkdir(parents=True, exist_ok=True)
    c, r = TMP / "c.o", TMP / "r.o"
    c.write_bytes(_obj(cword))
    r.write_bytes(_obj(rword))
    return c, r


def check_the_fp_bit_is_set_from_retail():
    c, r = _files(0x18080000, 0x180a0000)
    assert E.rewrite(c, r) == 0
    word, = struct.unpack_from(">I", c.read_bytes(), 0x100)
    assert word == 0x180a0000, hex(word)


def check_a_different_bit_is_refused():
    c, r = _files(0x18080000, 0x18080004)
    before = c.read_bytes()
    assert E.rewrite(c, r) == 1
    assert c.read_bytes() == before, "a refused rewrite must not touch the object"


def check_clearing_the_bit_is_refused():
    # The tool may only ADD retail's flag; clearing one would change behaviour the other way.
    c, r = _files(0x180a0000, 0x18080000)
    before = c.read_bytes()
    assert E.rewrite(c, r) == 1
    assert c.read_bytes() == before


def check_an_already_equal_section_is_a_no_op():
    c, r = _files(0x180a0000, 0x180a0000)
    before = c.read_bytes()
    assert E.rewrite(c, r) == 0
    assert c.read_bytes() == before


def check_the_dot_less_section_name_is_found():
    blob = _obj(0x180a0000, section="extab")
    assert E._extab(blob) is not None, "dtk writes `extab`, not `.extab`"
