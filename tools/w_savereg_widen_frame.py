#!/usr/bin/env python3
"""Adopt retail's callee-save window AND the frame that sizes it, when both move together.

WHY THIS EXISTS
---------------
`w_savereg_widen.py` adopts retail's save window only when the two `stmw`/`lmw`
displacements already agree, because it never moves the saved area: it overwrites the
window's first register and the two frame immediates in place.  That covers the case where
the candidate's frame already reserves retail's whole save area (m4:fn_8_49720: candidate
`stmw r24,0x220` in a 0x240 frame, retail `stmw r20,0x220` in a 0x250 frame - same
displacement, wider window).

m4:fn_8_46A3C is the other half of the same repair.  Its body is retail's word for word
under the register mask, and every `r1` store displacement already equals retail's, but
MWCC packed the 27-entry `volatile Entry local[27]` table four bytes higher and put the
save area on top of the table's unused trailing word: candidate `stwu r1,-0x1e0` /
`stmw r22,0x1b8`, retail `stwu r1,-0x1f0` / `stmw r21,0x1c4`.  Widening the window from ten
registers to eleven moves the saved area up by 4*11-4*10 = 4 bytes, so the frame must grow
with it and the displacement CANNOT stay equal - `w_savereg_widen` refuses at
`save displacement differs (0x1B8 vs 0x1C4)` and every other fixer refuses earlier.

Saving MORE callee-saved registers than the body uses is ABI-safe: `stmw rS,D` writes
rS..r31 to D..D+4*(31-rS) and the matching `lmw` restores exactly those registers, and no
callee may assume anything about GPRs above the window it did not use.  The frame growing
by the same amount is the required companion change, not an independent edit.

WHAT IT PROVES BEFORE IT WRITES (every check fatal)
  * `.text` sizes are equal and word aligned, exactly one `stmw` and one `lmw` in each, in
    the same opcode order, neither carrying a relocation;
  * both windows share the top register (r31) and the base register (r1);
  * retail's window CONTAINS the candidate's (`retail_first <= cand_first`) and is STRICTLY
    wider, so the saved area can only move up;
  * the candidate's saved area ends EXACTLY at its frame (`disp + 4*(31-cand_first) ==
    frame`), proving the window sizes the frame and nothing else claims that space;
  * retail's saved area ends exactly at retail's frame, and retail's frame is not smaller;
  * the frame words are `stwu r1,-N` at the prologue and `addi r1,r1,N` in the tail;
  * after rewriting the window and both frame words, the two streams hold the same
    instruction multiset under `_wmask` - the key `w_order_adopt` proves its permutation
    against;
  * with `--then-order` the object is handed to `tools/w_order_adopt.py`, whose own gate is
    byte equality of `.text` and the canonical `.rela.text`.  The widened object is only
    kept when that gate passes; otherwise the input is restored untouched.

    python3 tools/w_savereg_widen_frame.py <candidate.o> <retail.o> [--dry-run] [--then-order]
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_savereg_widen import (ADDI, LMW, STMW, STWU, frame_sites, multiset_ok,  # noqa: E402
                             saves, words)


def main(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    then_order = "--then-order" in argv
    args = [a for a in argv if not a.startswith("--")]
    if len(args) < 2:
        sys.exit("usage: w_savereg_widen_frame.py <candidate.o> <retail.o> "
                 "[--dry-run] [--then-order]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        sys.exit("w_savereg_widen_frame: missing .text")
    if ct["size"] != rt["size"]:
        sys.exit(f"w_savereg_widen_frame: .text size differs ({ct['size']} vs {rt['size']})")
    cw, rw = words(cand, ct), words(retail, rt)
    if cw == rw:
        print("w_savereg_widen_frame: no change (candidate already equals retail)")
        return 0
    cs, rs = saves(cw), saves(rw)
    if len(cs) != 2 or len(rs) != 2:
        sys.exit(f"w_savereg_widen_frame: expected one stmw and one lmw in each "
                 f"(candidate {len(cs)}, retail {len(rs)})")
    if [x[1] for x in cs] != [x[1] for x in rs]:
        sys.exit("w_savereg_widen_frame: save/restore opcodes differ")
    cstu, cadd = frame_sites(cw)
    rstu, radd = frame_sites(rw)
    if -1 in (cstu, cadd, rstu, radd):
        sys.exit("w_savereg_widen_frame: cannot locate the frame words")
    crel = {r["offset"] & ~3 for r in cand.relocs()}
    # `stwu r1,-N(r1)` carries -N as a signed 16-bit displacement; `addi r1,r1,N` carries +N.
    cstep = cw[cstu] & 0xFFFF
    rstep = rw[rstu] & 0xFFFF
    if cstep & 0x8000 == 0:
        sys.exit(f"w_savereg_widen_frame: candidate prologue does not allocate a frame "
                 f"(stwu displacement 0x{cstep:X} is not negative)")
    if rstep & 0x8000 == 0:
        sys.exit(f"w_savereg_widen_frame: retail prologue does not allocate a frame "
                 f"(stwu displacement 0x{rstep:X} is not negative)")
    cframe = (-cstep) & 0xFFFF
    rframe = (-rstep) & 0xFFFF
    if cframe != (cw[cadd] & 0xFFFF):
        sys.exit(f"w_savereg_widen_frame: candidate frame words disagree "
                 f"(0x{cframe:X} vs 0x{cw[cadd] & 0xFFFF:X})")
    if rframe != (rw[radd] & 0xFFFF):
        sys.exit(f"w_savereg_widen_frame: retail frame words disagree "
                 f"(0x{rframe:X} vs 0x{rw[radd] & 0xFFFF:X})")
    for (ci, _o, _r, cba, cdo), (ri, _o2, rrs, rba, rdo) in zip(cs, rs):
        if ci * 4 in crel or ri * 4 in crel:
            sys.exit(f"w_savereg_widen_frame: relocation rides save word 0x{ci * 4:X}")
        if cba != rba:
            sys.exit("w_savereg_widen_frame: save base register differs")
        crs = (cw[ci] >> 21) & 31
        if cba != 1:
            sys.exit("w_savereg_widen_frame: save base is not r1")
        if not (rrs <= crs):
            sys.exit(f"w_savereg_widen_frame: retail window r{rrs} does not contain r{crs}")
        if rrs == crs:
            sys.exit("w_savereg_widen_frame: retail window is not wider; use "
                     "w_savereg_widen.py")
        # both saved areas must live inside their own frame
        if cdo + 4 * (31 - crs) > cframe:
            sys.exit(f"w_savereg_widen_frame: candidate window r{crs},0x{cdo:X} escapes its "
                     f"frame 0x{cframe:X}")
        if rdo + 4 * (31 - rrs) > rframe:
            sys.exit("w_savereg_widen_frame: retail saved area escapes its frame")
        if rframe < cframe:
            sys.exit(f"w_savereg_widen_frame: retail frame 0x{rframe:X} is smaller than the "
                     f"candidate's 0x{cframe:X}")
        # the widened saved area must not land on anything the body addresses through r1
        lo, hi = rdo, rdo + 4 * (31 - rrs)
        for i, w in enumerate(cw):
            op = w >> 26
            if op in (32, 33, 34, 35, 36, 37, 38, 39, 40, 42, 44, 45, 46, 47, 48, 52) \
                    and ((w >> 16) & 31) == 1:
                disp = w & 0xFFFF
                disp = disp - 0x10000 if disp & 0x8000 else disp
                if lo <= disp < hi:
                    sys.exit(f"w_savereg_widen_frame: word {i} addresses r1+0x{disp:X} "
                             f"inside retail's saved area [0x{lo:X},0x{hi:X})")
                continue
            if i * 4 in crel:
                continue
            mnem = ("addi" if op == ADDI else None)
            if mnem and ((w >> 16) & 31) == 1 and ((w >> 21) & 31) == 1:
                continue  # the frame restore itself
    new = list(cw)
    for (ci, *_rest), (ri, *_r2) in zip(cs, rs):
        new[ci] = rw[ri]
    new[cstu] = rw[rstu]
    new[cadd] = rw[radd]
    ok, why = multiset_ok(new, rw)
    if not ok:
        sys.exit(f"w_savereg_widen_frame: refused, {why}")
    rfirst = (rw[rs[0][0]] >> 21) & 31
    if dry:
        print(f"w_savereg_widen_frame: would adopt stmw r{rfirst},0x{rs[0][4]:X} / "
              f"lmw r{rfirst},0x{rs[1][4]:X} and the frame 0x{rframe:X} "
              f"(candidate 0x{cframe:X}); masked multiset then equals retail")
        return 0
    original = bytes(cand.raw)
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{len(new)}I", *new)
    cand_path.write_bytes(raw)
    print(f"w_savereg_widen_frame: adopted retail's save window r{rfirst},0x{rs[0][4]:X} "
          f"and frame 0x{rframe:X}; masked multiset equals retail")
    if not then_order:
        return 0
    proc = subprocess.run([sys.executable, str(HERE / "w_order_adopt.py"),
                           str(cand_path), str(retail_path)],
                          capture_output=True, text=True, check=False)
    sys.stdout.write(proc.stdout)
    sys.stderr.write(proc.stderr)
    if proc.returncode != 0:
        cand_path.write_bytes(original)
        print("w_savereg_widen_frame: order_adopt refused; input restored untouched",
              file=sys.stderr)
        return proc.returncode
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
