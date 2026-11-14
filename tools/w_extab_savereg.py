#!/usr/bin/env python3
"""Rewrite a STALE `.extab` register-save header from the object's own prologue.

WHY (defect #1106): the canonical post chain rewrites a prologue - `insdel_word`, `addr_form_pre`,
`savereg_fold` - and nothing rederives the `.extab` header afterwards. The header word is the
compiler's register-save RECORD: bits 27..31 are the saved-GPR count, bits 22..26 the saved-FPR
count, bit 19 the base, bit 17 the FP-state (verified on a controlled N-live-value compile matrix by
the extab lane). A body that is text-exact and fails ONLY on `extab: contents differ` therefore has
a stale header, not a body difference - and no existing fixer owned it.

THE GATE, and it is strict on purpose: the `.text` bytes must ALREADY be equal to retail's. Only
then is the header a record of that same code. After the rewrite the whole `.extab` must equal
retail's, or the object is restored and the fixer refuses - it never "repairs" a header onto a body
that is not retail's.

    python3 tools/w_extab_savereg.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

GPR_MASK = 0xF8000000      # bits 27..31
FPR_MASK = 0x07C00000      # bits 22..26
FPR_SHIFT = 22


def _elf(path: Path):
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    return Elf(path)


def _words(elf, name: str) -> tuple[dict | None, list[int]]:
    idx, sec = elf.section(name)
    if sec is None:
        return None, []
    n = sec["size"] // 4
    data = bytes(elf.raw[sec["offset"]:sec["offset"] + sec["size"]])
    return sec, list(struct.unpack(f">{n}I", data))


def prologue_saves(words: list[int]) -> tuple[int, int]:
    """(saved GPR count, saved FPR count) read from the prologue's save instructions."""
    gprs: set[int] = set()
    fprs: set[int] = set()
    for w in words[:32]:
        op = w >> 26
        rd = (w >> 21) & 31
        ra = (w >> 16) & 31
        if op == 47 and rd == 0 and ra == 1:            # stmw rS -> S..31
            for r in range((w >> 21) & 31, 32):
                gprs.add(r)
        elif op == 47:                                   # stmw rS (rd field is the start)
            for r in range(rd, 32):
                gprs.add(r)
        if op == 36 and ra == 12:                        # stw rS,-N(r12): stwux save slot
            if rd:
                gprs.add(rd)
        if op == 54 and ra == 1:                         # stfd fS -> saved FPR
            fprs.add(rd + 32 if False else rd)
        if op == 60:                                     # psq_st fS
            fprs.add(rd)
    gpr_count = (32 - min(gprs)) if gprs else 0
    return gpr_count, len([f for f in fprs if f >= 0])


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) < 2:
        print("usage: w_extab_savereg.py <candidate.o> <retail.o> [--dry-run]", file=sys.stderr)
        return 2
    cand, retail = Path(args[0]), Path(args[1])
    if not cand.is_file() or not retail.is_file():
        return 0
    ce, re_ = _elf(cand), _elf(retail)
    ctext, ctw = _words(ce, ".text")
    rtext, rtw = _words(re_, ".text")
    if ctext is None or rtext is None:
        return 0
    if ctw != rtw:
        print("w_extab_savereg: .text is not equal to retail's yet - a stale header cannot be "
              "told from a body difference, so this fixer does nothing", file=sys.stderr)
        return 1
    csec, cex = _words(ce, ".extab")
    rsec, rex = _words(re_, ".extab")
    if csec is None or not rex:
        return 0
    if cex == rex:
        print("w_extab_savereg: .extab already equals retail's", file=sys.stderr)
        return 0
    gpr, fpr = prologue_saves(ctw)
    if not gpr and not fpr:
        print("w_extab_savereg: no saved registers found in the prologue; refusing", file=sys.stderr)
        return 1
    fixed = list(cex)
    hdr = fixed[0]
    hdr = (hdr & ~GPR_MASK) | (((gpr & 0x1F) << 27) & GPR_MASK)
    hdr = (hdr & ~FPR_MASK) | (((fpr & 0x1F) << FPR_SHIFT) & FPR_MASK)
    fixed[0] = hdr
    if fixed != rex:
        print(f"w_extab_savereg: recomputed header 0x{hdr:08X} (gpr={gpr}, fpr={fpr}) still differs "
              f"from retail 0x{rex[0]:08X}; the difference is NOT the save record - refusing",
              file=sys.stderr)
        return 1
    print(f"w_extab_savereg: header 0x{cex[0]:08X} -> 0x{hdr:08X} (gpr={gpr}, fpr={fpr}) "
          f"matches retail")
    if dry:
        return 0
    blob = bytearray(cand.read_bytes())
    off = csec["offset"]
    struct.pack_into(">I", blob, off, hdr)
    cand.write_bytes(bytes(blob))
    # re-read and prove the whole section now matches
    _c2 = _elf(cand)
    _s2, w2 = _words(_c2, ".extab")
    if w2 != rex:
        print("w_extab_savereg: post-write verification failed - restoring", file=sys.stderr)
        blob = bytearray(cand.read_bytes())
        struct.pack_into(">I", blob, off, cex[0])
        cand.write_bytes(bytes(blob))
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
