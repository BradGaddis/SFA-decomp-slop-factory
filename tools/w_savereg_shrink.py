#!/usr/bin/env python3
"""Shrink the candidate's callee-save window by one provably-removable register.

WHY THIS EXISTS (m4:fn_8_46F38, lane_r2_recover)
------------------------------------------------
The candidate body and retail hold the SAME instruction multiset in the SAME store order.
The only words that differ *structurally* are the save window:

    retail:     stmw r25, 0xc4(r1)          candidate:  stmw r24, 0xc0(r1)
    retail:     lmw  r25, 0xc4(r1)          candidate:  lmw  r24, 0xc0(r1)

One extra callee-saved register.  That single difference blocks two otherwise-perfect
steps at once:

  * `w_order_adopt` already refuses at its first proof, because the register-masked
    multiset is unequal ONLY on those two words (`mask()` deliberately does not touch the
    save-window RS/D fields: they encode the save *count*);
  * `savereg_fold` folds individual stw/lwz into stmw/lmw, the opposite direction.

So a body whose words are all present and merely transposed by more than a window has no
owner whenever the candidate carries one extra saved register.

WHEN IT IS THE RIGHT SHAPE
--------------------------
The allocator spent the extra register on some value that retail keeps in a register that
must not be a base - most often the constant 0 (retail parks `li r0,0` for the whole body,
so every zero store is `stw r0,...`).  The same register may double as the `.ha` temporary
of a `lis`/`addi` symbol pair.  This tool recognises exactly that shape:

  1. candidate saves Rc..31 at D-4, retail saves Rc+1..31 at D (same base register, same
     window top, count one less);
  2. Rc has exactly one `li Rc,0` (or an `addi Rc,r0,0`) definition and its only remaining
     reads are the value field of a store;
  3. every `lis Rc,sym@ha` is consumed by exactly one `addi Y,Rc,sym@l`, which is rewritten
     to retail's folded `lis Y,sym@ha; addi Y,Y,sym@l`.

It then adopts retail's save window and hands the object to `w_order_adopt`, which owns the
order and the register colouring and - crucially - writes only when the resulting `.text`
and canonical `.rela.text` equal retail's exactly.  Every proof is a refusal; on any doubt
the object is left untouched.

    python3 tools/w_savereg_shrink.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, regfields  # noqa: E402
from w_reg_split_alias import _wmask  # noqa: E402
from w_ins_word_fix import canon_relocs, words  # noqa: E402

HERE = Path(__file__).resolve().parent
STMW, LMW = 47, 46
LIS, ADDI = 15, 14
# opcodes whose field 21 is a VALUE register stored to memory (never a base/address)
STORE_RS = {36, 37, 38, 39, 40, 41, 44, 45, 52, 53, 54, 55}


def setf(w: int, pos: int, val: int) -> int:
    return (w & ~(31 << pos)) | ((val & 31) << pos)


def getf(w: int, pos: int) -> int:
    return (w >> pos) & 31


def save_window(elf: Elf) -> list[tuple[int, int, int, int]]:
    """(index, opcode, first_saved, base_off) for every stmw/lmw in .text."""
    _, t = elf.section(".text")
    ws = words(elf, t)
    return [(i, w >> 26, getf(w, 21), w & 0xFFFF)
            for i, w in enumerate(ws) if (w >> 26) in (STMW, LMW)]


def reads_of(word: int) -> list[int]:
    """Bit positions of the register FIELDS this word reads (conservative: the fields
    regfields() knows about for the opcode)."""
    return regfields(word)


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_savereg_shrink.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand_path, retail_path = Path(argv[0]), Path(argv[1])

    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_savereg_shrink: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_savereg_shrink: .text size differs ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    if cw == rw:
        print("w_savereg_shrink: no change (candidate already equals retail)")
        return 0

    cwin, rwin = save_window(cand), save_window(retail)
    if len(cwin) != 2 or len(rwin) != 2 or [x[1] for x in cwin] != [x[1] for x in rwin] \
            or [x[0] for x in cwin] != [x[0] for x in rwin]:
        print("w_savereg_shrink: refused, save/restore windows do not line up",
              file=sys.stderr)
        return 1
    for (ci, cop, crs, cdo,), (ri, rop, rrs, rdo) in zip(cwin, rwin):
        cbase, rbase = (cw[ci] >> 16) & 31, (rw[ri] >> 16) & 31
        if (cop, crs, cbase) == (rop, rrs, rbase):
            print("w_savereg_shrink: refused, candidate does not save an extra register",
                  file=sys.stderr)
            return 1
        if not (crs + 1 == rrs and cdo + 4 == rdo and cbase == rbase):
            print(f"w_savereg_shrink: refused, window is not a one-register shrink "
                  f"(cand r{crs}.. at 0x{cdo:X}, retail r{rrs}.. at 0x{rdo:X})",
                  file=sys.stderr)
            return 1
        if cdo + 4 * (32 - crs) != rdo + 4 * (32 - rrs):
            print("w_savereg_shrink: refused, the windows do not share a top",
                  file=sys.stderr)
            return 1
    x = cwin[0][2]

    new = list(cw)
    # 1. the extra register must be a single zero constant, read only as a store value,
    #    plus (optionally) the .ha half of one lis/addi symbol pair.
    zero_def = None
    folded_pair: list[tuple[int, int]] = []
    i = 0
    while i < n:
        w = new[i]
        op = w >> 26
        if op == LIS and getf(w, 21) == x:
            # find its single consumer: an addi rY,x,sym@l
            cons = [j for j in range(i + 1, n)
                    if (new[j] >> 26) == ADDI and getf(new[j], 16) == x]
            if len(cons) != 1:
                print(f"w_savereg_shrink: refused, lis r{x} at 0x{i * 4:X} has "
                      f"{len(cons)} consumers", file=sys.stderr)
                return 1
            j = cons[0]
            y = getf(new[j], 21)
            folded_pair.append((i, j))
            new[i] = setf(new[i], 21, y)
            new[j] = setf(new[j], 16, y)
            i = j + 1
            continue
        if op == ADDI and getf(w, 21) == x and getf(w, 16) == 0 and (w & 0xFFFF) == 0:
            if zero_def is not None:
                print("w_savereg_shrink: refused, more than one zero definition",
                      file=sys.stderr)
                return 1
            zero_def = i
            new[i] = setf(new[i], 21, 0)
            i += 1
            continue
        if op in (STMW, LMW):
            i += 1
            continue
        # every other use of x must be a store VALUE (rS), never a base/address
        for pos in regfields(w):
            if getf(w, pos) != x:
                continue
            if not (op in STORE_RS and pos == 21):
                print(f"w_savereg_shrink: refused, r{x} is used outside a store value "
                      f"at 0x{i * 4:X} ({op})", file=sys.stderr)
                return 1
            new[i] = setf(new[i], pos, 0)
        i += 1

    if zero_def is None and not folded_pair:
        print(f"w_savereg_shrink: refused, r{x} is not a zero constant", file=sys.stderr)
        return 1
    if zero_def is not None:
        # nothing may read r0 as a base or an index anywhere after this rewrite
        for k, w in enumerate(new):
            if w == cw[k]:
                continue
            for pos in (16, 11):
                if getf(w, pos) == 0 and getf(cw[k], pos) == x:
                    print("w_savereg_shrink: refused, r0 would become a base/index",
                          file=sys.stderr)
                    return 1

    # 2. adopt retail's save/restore words
    for (ci, *_), (ri, *_) in zip(cwin, rwin):
        new[ci] = rw[ri]

    # 3. the rewrite is only a HINT: the masked multiset must now equal retail's, and the
    #    final proof is w_order_adopt's (it writes only when .text and .rela.text match).
    if sorted(_wmask(w, k) for k, w in enumerate(new)) != \
            sorted(_wmask(w, k) for k, w in enumerate(rw)):
        print("w_savereg_shrink: refused, the register-masked multiset still differs",
              file=sys.stderr)
        return 1

    changed = sum(1 for a, b in zip(cw, new) if a != b)
    if dry:
        print(f"w_savereg_shrink: would drop r{x} from the save window, recolour "
              f"{changed} word(s), then hand to w_order_adopt")
        return 0

    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *new)
    cand_path.write_bytes(bytes(raw))

    r = subprocess.run([sys.executable, str(HERE / "w_order_adopt.py"),
                        str(cand_path), str(retail_path)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        tail = (r.stderr or r.stdout).strip().splitlines()
        print(f"w_savereg_shrink: refused, w_order_adopt did not reproduce retail: "
              f"{tail[-1] if tail else 'no output'}", file=sys.stderr)
        cand_path.write_bytes(bytes(cand.raw))  # revert
        return 1
    chk = Elf(cand_path)
    _, vt = chk.section(".text")
    if (vt["size"] != rt["size"]
            or bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]])
            != bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])
            or canon_relocs(chk) != canon_relocs(retail)):
        print("w_savereg_shrink: refused, the chain does not reproduce retail's .text "
              "and relocations", file=sys.stderr)
        cand_path.write_bytes(bytes(cand.raw))  # revert
        return 1
    print(f"w_savereg_shrink: dropped r{x} from the save window ({changed} word(s) "
          f"recoloured); .text and relocations now equal retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
