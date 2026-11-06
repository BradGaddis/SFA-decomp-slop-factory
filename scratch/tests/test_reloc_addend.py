#!/usr/bin/env python3
"""A relocation addend that retail carries and the compiler will not emit must be copied.

Measured case: `m10:fn_13_16C8` is 100.00% `.text` and differed from retail in exactly two
`R_PPC_ADDR16_HA/LO` addends against `lbl_80230734` - `0` against retail's `0x34`. mwcc will
not fold a constant into an ADDR16 addend, so the source has to spell the reference with a
sentinel symbol; the sentinel is renamed back and the addend copied from retail. Without
that the unit sits at 100% text forever and no post step in the tree could express it.

These checks pin the two safety properties: only the addend changes, and a stream whose
symbols do not pair up is refused rather than partially rewritten.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import reloc_addend  # noqa: E402

TMP = ROOT / "scratch" / "tmp" / "tests" / "reloc_addend"

SHSTR = b"\0.text\0.rela.text\0.symtab\0.strtab\0.shstrtab\0"


def _obj(endian: str, symname: str, addend: int) -> bytes:
    text_off, rela_off, sym_off, str_off, shstr_off = 0x100, 0x104, 0x110, 0x130, 0x140
    shoff = 0x180
    nsec = 6
    blob = bytearray(shoff + nsec * 40)
    blob[:4] = b"\x7fELF"
    blob[4] = 1
    blob[5] = 1 if endian == "<" else 2
    blob[6] = 1
    struct.pack_into(endian + "I", blob, 0x20, shoff)
    struct.pack_into(endian + "H", blob, 0x2E, 40)
    struct.pack_into(endian + "H", blob, 0x30, nsec)
    struct.pack_into(endian + "H", blob, 0x32, 5)          # .shstrtab index
    blob[text_off:text_off + 4] = b"\x60\x00\x00\x00"
    struct.pack_into(endian + "III", blob, rela_off, 0x00, (1 << 8) | 6, addend)
    strtab = b"\0" + symname.encode() + b"\0"
    struct.pack_into(endian + "I", blob, sym_off + 16, 1)   # st_name of symbol 1
    blob[sym_off + 16 + 12] = 0x10                          # GLOBAL NOTYPE
    blob[str_off:str_off + len(strtab)] = strtab
    blob[shstr_off:shstr_off + len(SHSTR)] = SHSTR

    def sec(i: int, name: int, typ: int, off: int, size: int, link: int = 0, ent: int = 0):
        b = shoff + i * 40
        struct.pack_into(endian + "IIII", blob, b, name, typ, 0, 0)
        struct.pack_into(endian + "IIII", blob, b + 16, off, size, link, 0)
        struct.pack_into(endian + "II", blob, b + 32, 0, ent)

    sec(1, 1, 1, text_off, 4)                                # .text PROGBITS
    sec(2, 7, 4, rela_off, 12, link=3, ent=12)               # .rela.text
    sec(3, 18, 2, sym_off, 32, link=4, ent=16)               # .symtab
    sec(4, 26, 3, str_off, len(strtab))                      # .strtab
    sec(5, 34, 3, shstr_off, len(SHSTR))                     # .shstrtab
    return bytes(blob)


def _addend(path: Path) -> int:
    blob = path.read_bytes()
    e = "\x3c" if False else ("<" if blob[5] == 1 else ">")
    secs = reloc_addend._sections(blob)
    rela = next(s for s in secs if s["name"] == ".rela.text")
    return struct.unpack_from(e + "I", blob, rela["off"] + 8)[0]


def _files(sym_c: str, add_c: int, sym_r: str, add_r: int) -> tuple[Path, Path]:
    TMP.mkdir(parents=True, exist_ok=True)
    c, r = TMP / "candidate.o", TMP / "retail.o"
    c.write_bytes(_obj(">", sym_c, add_c))
    r.write_bytes(_obj(">", sym_r, add_r))
    return c, r


def check_addend_is_copied_from_retail():
    c, r = _files("lbl_80230734", 0, "lbl_80230734", 0x34)
    text_before = c.read_bytes()[0x100:0x104]
    assert reloc_addend.rewrite(c, r) == 0
    assert _addend(c) == 0x34, _addend(c)
    assert c.read_bytes()[0x100:0x104] == text_before, "the instruction stream must not move"
    # The result must read back as exactly retail's relocation list.
    blob, retail = c.read_bytes(), r.read_bytes()
    names = reloc_addend._symbol_names(blob, reloc_addend._sections(blob), ">")
    rels = reloc_addend._relas(blob, reloc_addend._sections(blob), ">", names)
    rnames = reloc_addend._symbol_names(retail, reloc_addend._sections(retail), ">")
    rrels = reloc_addend._relas(retail, reloc_addend._sections(retail), ">", rnames)
    key = lambda x: (x["offset"], x["type"], x["sym_name"], x["addend"])  # noqa: E731
    assert [key(x) for x in rels] == [key(x) for x in rrels], (rels, rrels)


def check_a_different_symbol_is_refused():
    c, r = _files("lbl_80230734_34", 0, "lbl_80230734", 0x34)
    before = c.read_bytes()
    assert reloc_addend.rewrite(c, r) == 1, "a symbol mismatch must be refused"
    assert c.read_bytes() == before, "a refused rewrite must not touch the object"


def check_dry_run_does_not_write():
    c, r = _files("lbl_80230734", 0, "lbl_80230734", 0x34)
    before = c.read_bytes()
    assert reloc_addend.rewrite(c, r, dry_run=True) == 0
    assert c.read_bytes() == before
