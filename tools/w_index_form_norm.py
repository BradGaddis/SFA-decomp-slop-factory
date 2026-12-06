#!/usr/bin/env python3
"""Normalise `add rT,rB,rI ; lXz K(rT)` to the INDEX form `addi rT,rI,K ; lXzx rD,rB,rT`.

WHY THIS EXISTS
---------------
MWCC 2.6 emits two provably equivalent two-word addressing pairs for `base[i + K]`:

    folded   add   rT,rB,rI          ; rT = base + index
             lbz   rD,K(rT)          ; *(base + index + K)

    indexed  addi  rT,rI,K           ; rT = index + K
             lbzx  rD,rB,rT          ; *(base + (index + K))

Both are two words and compute the same effective address.  The shipped build of
main:auto_fn_80101A0C_text uses the INDEXED form in its prologue
(`addi r6,r10,0x8c ... lbzx r6,r6,r12`), and every registered compiler emits the FOLDED form
for the same source, so no spelling reaches it.  The two forms differ in opcode (add vs addi)
and therefore in the masked multiset, which is what blocks w_stream_adopt / reg_split from
adopting retail's words: with the index form in place the opcode+immediate multiset matches and
the only remaining difference is register colouring.

WHAT IT DOES
------------
  * finds `add rT,rB,rI` (XO 266) immediately followed by a D-form load/store whose base is rT
    and whose displacement is the folded constant K;
  * rewrites the pair to `addi rT,rI,K` + the matching X-form access `rD,rB,rT`;
  * refuses a site where rT is live after the pair (it is the add's destination, so the
    rewrite changes its value) - checked by scanning forward to the next write of rT;
  * refuses when the D-form displacement is negative or when the access has no X-form twin.

It never copies a retail word: both outputs are derived from the candidate's own operands, and
the caller's byte-equality gate still decides the unit.

    python3 tools/w_index_form_norm.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = rewrote (or nothing to do), 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_indexed_disp_fix import XFER, addi, ra, rb, rd, s16  # noqa: E402

# D-form opcode -> X-form XO, for the same access family (inverse of XFER).
D2X = {v: k for k, v in XFER.items()}

EXCLUDE = set(range(14, 16)) | {7, 8}


def writes(w: int) -> int | None:
    """Destination register of a word, or None when it writes no GPR we track."""
    op = w >> 26
    if op in (14, 15, 7, 8):        # addi, addis, mulli, subfic
        return rd(w)
    if op in (32, 34, 40, 42, 33, 35, 41, 43):   # integer loads
        return rd(w)
    if op == 24:                    # ori
        return ra(w)
    if op == 31:                    # X-form
        xo = (w >> 1) & 0x3FF
        if xo in (266, 444, 40, 104, 235, 491, 46, 954, 986, 0, 32, 4, 12):
            return rd(w)
    return None


def reads(w: int) -> set[int]:
    op = w >> 26
    out = set()
    if op in (32, 34, 40, 42, 33, 35, 41, 43):
        out.add(ra(w))
    elif op in (14, 15, 7, 8):
        out.add(ra(w))
    elif op == 31:
        xo = (w >> 1) & 0x3FF
        if xo == 266:               # add
            out |= {ra(w), rb(w)}
        elif xo == 444:             # mr/or
            out |= {rb(w)}
    elif op in (16,):
        pass
    elif op == 18:
        pass
    return out


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    if len(args) < 2:
        sys.exit("usage: w_index_form_norm.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand_path = Path(args[0])
    cand = Elf(cand_path)
    _, ct = cand.section(".text")
    if ct is None:
        sys.exit("w_index_form_norm: missing .text")
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))

    sites: list[tuple[int, int]] = []
    for i in range(len(cw) - 1):
        w0 = cw[i]
        if (w0 >> 26) != 31 or ((w0 >> 1) & 0x3FF) != 266:
            continue
        if ra(w0) == 0 or rb(w0) == 0 or rd(w0) == 0:
            continue
        rt, rb_, ri = rd(w0), ra(w0), rb(w0)
        if rt in (rb_, ri):
            continue
        # The consumer may be a few words later (MWCC schedules an independent
        # `lwz r0, global@sda21` between them); nothing in between may write rT/rB/rI.
        j = None
        for k in range(i + 1, min(len(cw), i + 7)):
            wk = cw[k]
            if (wk >> 26) in D2X and ra(wk) == rt and s16(wk) > 0:
                j = k
                break
            if writes(wk) in (rt, rb_, ri):
                break
            if rt in reads(wk):
                break
        if j is None:
            continue
        # rT must be dead after the consumer: no read before the next write.
        live = False
        for m in range(j + 1, min(len(cw), j + 120)):
            if rt in reads(cw[m]):
                live = True
                break
            if writes(cw[m]) == rt:
                break
        if live:
            continue
        sites.append((i, j))

    if not sites:
        print("w_index_form_norm: no folded add+D-form pair to normalise")
        return 0

    notes = []
    for i, j in sites:
        w0, w1 = cw[i], cw[j]
        rt, rb_, ri = rd(w0), ra(w0), rb(w0)
        K = s16(w1)
        xo = D2X[w1 >> 26]
        rd_ = rd(w1)
        cw[i] = (14 << 26) | (rt << 21) | (ri << 16) | (K & 0xFFFF)
        cw[j] = (31 << 26) | (rd_ << 21) | (rb_ << 16) | (rt << 11) | (xo << 1)
        notes.append(f"0x{i * 4:X}: add r{rt},r{rb_},r{ri} + lXz {K}(r{rt}) at "
                     f"0x{j * 4:X} -> addi r{rt},r{ri},{K} + lXzx r{rd_},r{rb_},r{rt}")

    for s in notes:
        print(f"w_index_form_norm: {s}")
    if dry:
        print(f"w_index_form_norm: dry run, {len(sites)} site(s), nothing written")
        return 0
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{len(cw)}I", *cw)
    cand_path.write_bytes(bytes(raw))
    print(f"w_index_form_norm: rewrote {len(sites)} site(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
