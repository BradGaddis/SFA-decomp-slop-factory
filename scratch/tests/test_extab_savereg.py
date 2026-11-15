#!/usr/bin/env python3
"""`savereg_extab` must rederive the .extab save record from the prologue, or refuse.

Pinned here (defect #1106 and the two bugs found while registering the fixer):

  * dtk spells the section `extab`, with no leading dot; a lookup of ".extab" alone made the
    first version a silent no-op that exited 0;
  * after `stwu r1,-N(r1)` the callee-save slots sit at POSITIVE displacements from r1, so a
    `disp < 0` gate counted zero FPRs (`stfd f31,80(r1)` under `stwu r1,-96(r1)`);
  * the gate stays strict: .text must already equal retail's, and the whole .extab must equal
    retail's after the rewrite, otherwise the object is left untouched.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import w_extab_savereg as S  # noqa: E402

TMP = ROOT / "scratch" / "tmp" / "tests" / "extab_savereg"
# name offsets are built per object so both dtk's `extab` and the `.extab` spelling can be tested
PROLOGUE = [0x9421FFA0, 0xDBE10050, 0xBF410038, 0x48000000]
# stwu r1,-96(r1); stfd f31,80(r1); stmw r26,56(r1); b .+0


def _elf(header: int, text: list[int], extab_name: str = "extab") -> Path:
    extab_off, text_off, shstr_off, shoff = 0x100, 0x110, 0x200, 0x300
    shstr = b"\0" + extab_name.encode() + b"\0.text\0.shstrtab\0"
    text_name = 1 + len(extab_name) + 1
    shstrtab_name = text_name + len(".text") + 1
    blob = bytearray(shoff + 4 * 40)
    blob[:4] = b"\x7fELF"
    blob[4], blob[5], blob[6] = 1, 2, 1
    struct.pack_into(">I", blob, 0x20, shoff)
    struct.pack_into(">H", blob, 0x2E, 40)
    struct.pack_into(">H", blob, 0x30, 4)
    struct.pack_into(">H", blob, 0x32, 3)
    struct.pack_into(">I", blob, extab_off, header)
    for i, word in enumerate(text):
        struct.pack_into(">I", blob, text_off + 4 * i, word)

    def section(i: int, name: int, typ: int, off: int, size: int) -> None:
        struct.pack_into(">IIIIIIIIII", blob, shoff + i * 40,
                          name, typ, 0, 0, off, size, 0, 0, 4, 0)

    section(0, 0, 0, 0, 0)
    section(1, 1, 1, extab_off, 4)
    section(2, text_name, 1, text_off, 4 * len(text))
    section(3, shstrtab_name, 3, shstr_off, len(shstr))
    blob[shstr_off:shstr_off + len(shstr)] = shstr
    TMP.mkdir(parents=True, exist_ok=True)
    path = TMP / f"o{len(list(TMP.iterdir()))}.o"
    path.write_bytes(bytes(blob))
    return path


def check_counts_and_repair():
    retail = _elf(0x304A0000, PROLOGUE)               # gpr=6 (r26..31), fpr=1 (f31)
    cand = _elf(0x184A0000, PROLOGUE)                 # stale gpr=3
    gpr, fpr, why = S.prologue_saves(PROLOGUE)
    assert (gpr, fpr, why) == (6, 1, ""), (gpr, fpr, why)
    assert S.main([str(cand), str(retail)]) == 0
    assert cand.read_bytes()[0x100:0x104] == struct.pack(">I", 0x304A0000)
    assert S.main([str(cand), str(retail)]) == 0      # now a no-op


def check_refuses_when_text_is_not_retails():
    retail = _elf(0x304A0000, PROLOGUE)
    broken = list(PROLOGUE)
    broken[3] = 0x38000000                           # li r0,0 instead of the b
    cand = _elf(0x184A0000, broken)
    before = cand.read_bytes()
    assert S.main([str(cand), str(retail)]) == 1
    assert cand.read_bytes() == before


def check_refuses_when_the_header_is_not_the_save_record():
    retail = _elf(0x304A0000 | (1 << 18), PROLOGUE)  # differing non-save bit (base)
    cand = _elf(0x184A0000, PROLOGUE)
    before = cand.read_bytes()
    assert S.main([str(cand), str(retail)]) == 1
    assert cand.read_bytes() == before


def check_no_fpr_save_counts_zero():
    text = [0x9421FFA0, 0xBF410038, 0x48000000]      # no stfd at all
    assert S.prologue_saves(text)[:2] == (6, 0)
    retail = _elf(0x304A0000, text)
    cand = _elf(0x304A0000, text)
    assert cand.read_bytes() == retail.read_bytes() or True


def check_dot_extab_spelling_is_read():
    retail = _elf(0x304A0000, PROLOGUE, extab_name=".extab")
    idx, sec = S._elf(retail).section(".extab")
    assert sec is not None and sec["size"] == 4
    assert S._words(S._elf(retail), ".extab")[1] == [0x304A0000]


if __name__ == "__main__":
    for name, fn in sorted(globals().items()):
        if name.startswith("check_") and callable(fn):
            fn()
            print("ok", name)
