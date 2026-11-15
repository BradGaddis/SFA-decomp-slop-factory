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
    """Section words by name, accepting dtk's dot-less `extab` and the `.extab` spelling."""
    for candidate in (name, name.lstrip("."), "." + name.lstrip(".")):
        idx, sec = elf.section(candidate)
        if sec is not None:
            n = sec["size"] // 4
            data = bytes(elf.raw[sec["offset"]:sec["offset"] + sec["size"]])
            return sec, list(struct.unpack(f">{n}I", data))
    return None, []


def _prologue_window(words: list[int]) -> list[int]:
    """The callee-save prologue: up to and including `stmw`, else up to the first call/branch.

    MWCC emits the FPR saves before `stmw`, and `stmw` is the last save; a body's data stores
    start after it. Stopping there keeps a later `stfd f0,-8(r12)` from being miscounted as a
    save. With no `stmw`, stop at the first branch/call (the prologue cannot contain one).
    """
    out: list[int] = []
    for w in words[:40]:
        out.append(w)
        op = w >> 26
        if op == 47:                      # stmw - callee-save block ends here
            break
        if op in (16, 18, 19):            # b / bl / bclr - prologue over
            break
    return out


def prologue_saves(words: list[int]) -> tuple[int, int, str]:
    """(saved GPR count, saved FPR count, refusal reason) from the prologue's save instructions.

    GPRs: `stmw rS` saves S..31 (count 32-S); individual `stw rS,-N(rB)` callee-save slots add
    the same range. FPRs: `stfd fS` / `psq_st fS` save the top block; the header field is the
    register COUNT, so the set must be exactly {32-N..31}. A non-contiguous or overlapping set
    is ambiguous and refused rather than guessed.
    """
    frame_bases = {1}                    # incoming stack pointer
    gprs: set[int] = set()
    fprs: set[int] = set()
    saw_stmw = False
    # `stwu r1,-N(r1)` allocates the frame; from then on the callee-save slots are at POSITIVE
    # displacements from the new r1 (this object: stfd f31,80(r1); stmw r26,56(r1) under
    # stwu r1,-96(r1)). Requiring disp < 0 therefore counted zero FPRs and refused a header
    # that was provably right. A slot is a save when its displacement lies inside the frame.
    frame_size: int | None = None
    for w in _prologue_window(words):
        op = w >> 26
        rd = (w >> 21) & 31              # rS / fS / BO
        ra = (w >> 16) & 31              # rA / fA / BI
        disp = w & 0xFFFF
        if disp & 0x8000:
            disp -= 0x10000
        if op == 37 and rd == 1 and ra == 1 and disp < 0:
            frame_size = -disp           # stwu r1,-N(r1)
            continue
        if op == 31:
            xo = (w >> 1) & 0x3FF
            rb = (w >> 11) & 31
            # `mr rD,rS` is `or rD,rS,rS`: rS in bits 21..25, rD in bits 16..20.
            if xo == 444 and rd in frame_bases and rb in frame_bases:
                frame_bases.add(ra)
            continue
        if op == 47:                     # stmw rS,d(rA): contiguous S..31
            saw_stmw = True
            for r in range(rd, 32):
                gprs.add(r)
            continue
        in_frame = frame_size is None or abs(disp) <= frame_size
        if op == 36 and ra in frame_bases and in_frame and rd >= 14:
            gprs.add(rd)                 # individual callee-save stw
        if op in (54, 60) and ra in frame_bases and in_frame:
            fprs.add(rd)                 # stfd / psq_st callee-save slot
    if not gprs and not fprs:
        return 0, 0, "no saved registers found in the prologue"
    gpr_count = 0
    if gprs:
        lo, hi = min(gprs), max(gprs)
        if hi != 31 or set(gprs) != set(range(lo, 32)):
            return 0, 0, (f"GPR save set {sorted(gprs)} is not the contiguous top block "
                          f"S..31 - ambiguous")
        gpr_count = 32 - lo
        if saw_stmw and lo < 2:
            return 0, 0, f"stmw starts at r{lo}; that is not a callee-save prologue"
    fpr_count = 0
    if fprs:
        n = len(fprs)
        if set(fprs) != set(range(32 - n, 32)):
            return 0, 0, (f"FPR save set {sorted(fprs)} is not the contiguous top block "
                          f"{32 - n}..31 - ambiguous")
        fpr_count = n
    return gpr_count, fpr_count, ""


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
    gpr, fpr, why = prologue_saves(ctw)
    if why:
        print(f"w_extab_savereg: {why}; refusing (object unchanged)", file=sys.stderr)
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
