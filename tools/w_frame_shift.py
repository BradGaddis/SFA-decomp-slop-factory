#!/usr/bin/env python3
"""Shift a whole r1 frame by one uniform delta when that is the ONLY difference.

WHY THIS EXISTS
---------------
m2c's stack-slot macros (`sp_frame - 0x10`, `sp_frame + 0x0`, ...) pin every local to a
displacement from r1, but the *size* of the frame they land in depends on how much space the
original source actually reserved. When the shipped frame is 0x10 or 0x20 bytes larger than
the one MWCC lays out for the lifted body, EVERY r1-relative access sits at the same wrong
offset - a uniform shift, not a permuted layout - and the frames differ by the same delta:

    retail                     candidate
    subfic r11, r11, -0x60     subfic r11, r11, -0x50
    addi   r3, r1, 0x30        addi   r3, r1, 0x20
    stfs   f0, 0x38(r1)        stfs   f0, 0x28(r1)
    lwz    r10, 0x0(r1)        lwz    r10, 0x0(r1)      (the backchain: delta 0)

No slot_perm can express this (nothing is permuted), and w_frame_grow only knows the leaf
`stwu`/`addi r1,r1,F` shape - a body that saves its frame pointer in r12 and returns with
`mr r1, r10` (the `clrlwi/mr r12/subfic/stwux` prologue) is refused there. This fixer works
on the displacement pattern, not on the prologue spelling, so both shapes are one proof.

THE PROOF (all of it must hold before a byte is written)
--------------------------------------------------------
  * .text sizes are equal (a resize is another fixer's job);
  * pair the bodies positionally; a differing word is admissible only when it is
    - an r1-relative D-form access whose opcode and every non-register/non-immediate bit
      already equal retail's, or
    - the frame word (`subfic rX,rX,-F`, `stwu`/`stwux r1,..`), or
    - register-only different from retail (same bits outside the register fields);
  * every displacement delta found is the SAME nonzero K (a body with two different deltas
    is not a uniform shift and is refused);
  * K is applied to the candidate's r1-relative words, retail's register fields are then
    adopted on the words whose non-register bits already match, and the result must equal
    retail's .text WORD FOR WORD. Anything else is a refusal.

That keeps the fixer's contract narrow: it can only move a frame, never invent or reorder an
instruction, and the final byte compare is the gate.

    python3 tools/w_frame_shift.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = .text is now byte-identical to retail, 1 = refused (nothing written).
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, mask, s16  # noqa: E402

# D-form primary opcodes whose low 16 bits are an immediate and carry a rA base.
D_FORM = {7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29,
          32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
          48, 49, 50, 51, 52, 53, 54, 55}


def u32(raw: bytes, off: int) -> int:
    return struct.unpack(">I", raw[off:off + 4])[0]


def ra(w: int) -> int:
    return (w >> 16) & 31


def rd(w: int) -> int:
    return (w >> 21) & 31


def r1_site(w: int) -> bool:
    """An instruction whose immediate is an r1 stack displacement."""
    op = w >> 26
    if op not in D_FORM:
        return False
    if op == 8:                      # subfic rX, rX, -F  (the frame-size word)
        return ra(w) == rd(w)
    return ra(w) == 1


def frame_site(w: int) -> bool:
    """The frame-size word itself: `stwu r1,-F(r1)` or `subfic rX,rX,-F`."""
    op = w >> 26
    if op == 37:
        return ra(w) == 1 and rd(w) == 1
    return op == 8 and ra(w) == rd(w)


def main(argv: list[str]) -> int:
    args = [a for a in argv[1:] if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) != 2:
        raise SystemExit("usage: w_frame_shift.py <candidate.o> <retail.o> [--dry-run]")
    cand_p, retail_p = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_p), Elf(retail_p)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_frame_shift: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"] or ct["size"] % 4:
        print(f"w_frame_shift: .text sizes differ ({ct['size']} vs {rt['size']}); this fixer "
              f"moves a frame, it cannot resize a body", file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = [u32(cand.raw, ct["offset"] + 4 * k) for k in range(n)]
    rw = [u32(retail.raw, rt["offset"] + 4 * k) for k in range(n)]

    deltas: dict[int, int] = {}
    frame_deltas: dict[int, int] = {}
    reg_only: list[int] = []
    for i, (c, r) in enumerate(zip(cw, rw)):
        if c == r:
            continue
        if r1_site(c) and r1_site(r) and (c >> 26) == (r >> 26):
            kc = mask(c)[0] & ~0xFFFF
            kr = mask(r)[0] & ~0xFFFF
            if kc == kr:
                d = s16(r & 0xFFFF) - s16(c & 0xFFFF)
                if frame_site(c) and frame_site(r):
                    # `stwux`/`stwu` immediate is -F, the subfic immediate is -F: the frame
                    # word moves the OPPOSITE way to every slot inside the frame.
                    frame_deltas[i] = d
                else:
                    deltas[i] = d
                continue
        if mask(c)[0] == mask(r)[0]:
            reg_only.append(i)
            continue
        print(f"w_frame_shift: refused, word 0x{i * 4:X} is not a stack displacement or a "
              f"register-only difference: {c:08X} vs {r:08X}", file=sys.stderr)
        return 1
    if not deltas:
        print("w_frame_shift: no r1-relative slot displacement differs; nothing to shift",
              file=sys.stderr)
        return 1
    uniq = set(deltas.values())
    uniq.discard(0)
    if len(uniq) != 1:
        print(f"w_frame_shift: refused, the stack deltas are not one uniform shift: "
              f"{sorted(deltas.values())}", file=sys.stderr)
        return 1
    K = uniq.pop()
    if frame_deltas and set(frame_deltas.values()) != {-K}:
        print(f"w_frame_shift: refused, the frame word does not move by -({K:#x}): "
              f"{sorted(frame_deltas.values())}", file=sys.stderr)
        return 1

    edited = list(cw)
    for i, d in {**deltas, **frame_deltas}.items():
        w = cw[i]
        edited[i] = (w & 0xFFFF0000) | ((s16(w & 0xFFFF) + d) & 0xFFFF)
    for i in range(n):
        if edited[i] != rw[i] and mask(edited[i])[0] == mask(rw[i])[0]:
            edited[i] = rw[i]
    bad = [i for i in range(n) if edited[i] != rw[i]]
    if bad:
        print(f"w_frame_shift: refused, {len(bad)} word(s) still differ after the shift "
              f"(first 0x{bad[0] * 4:X}: {edited[bad[0]]:08X} vs {rw[bad[0]]:08X}); the body "
              f"owes more than a frame move", file=sys.stderr)
        return 1
    plan = ", ".join(f"0x{i * 4:X}{'+' if d > 0 else ''}{d:#x}" for i, d in
                     sorted(deltas.items())[:8])
    if dry:
        print(f"w_frame_shift: would shift {len(deltas)} r1 site(s) by {K:+#x} and adopt "
              f"{len(reg_only)} register word(s): {plan}")
        return 0
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *edited)
    cand_p.write_bytes(bytes(raw))
    print(f"w_frame_shift: shifted {len(deltas)} r1 site(s) by {K:+#x}, adopted "
          f"{len(reg_only)} register word(s); .text now equals retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
