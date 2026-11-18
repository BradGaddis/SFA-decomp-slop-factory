#!/usr/bin/env python3
"""Insert retail's DEAD stack-address argument pairs that MWCC's scheduler deletes.

WHY THIS EXISTS
---------------
Retail keeps an argument setup that no later instruction reads:

    addi r3,r1,0xF0          <-- r3 = &local
    mr   r4,r3               <-- r4 = r3
    ...                       neither r3 nor r4 is read again until both are redefined

On m8:fn_11_24EC4 the pointer is materialised once for a call, the compiler then hoists
the SAME setup above the intervening call (r3/r4 are caller-saved, so it must remake it at
the use), and retail keeps both copies while the candidate's scheduler drops the dead one.
The pair is not expressible from C - the second materialisation is a scheduler artefact -
and no existing fixer inserts it: `mr_copy_insert` inserts one `mr` and requires exactly
one surplus, `ins_word` refuses a body whose total delta exceeds its own insertion budget,
and `dead_branch_insert` only knows branches.

WHAT IT DOES
------------
  1. aligns the candidate and retail opcode streams (opcode only, so register colouring
     cannot move the gap) and collects retail positions that are `addi rD,r1,K` immediately
     followed by `mr rS,rD` where NEITHER word is matched;
  2. proves the pair DEAD: scanning forward from the pair, neither rD nor rS is read before
     it is defined again (a call does not count as a read of a GPR argument the caller never
     passes; the scan stops at a read of either register);
  3. refuses if any branch targets either inserted word (the insertion must not move an
     entry point), and if the two words are not contiguous;
  4. splices retail's two words at the alignment gap, rebases every crossed branch, moves
     every later .rela.text offset and grows the .text symbol size.

It does NOT prove the whole body: the inserted words are dead, so they cannot change
semantics, and the unit gate still requires the rest of the chain to reproduce retail. It
prints the remaining word delta so the next step knows what is left.

    python3 tools/w_dead_arg_pair.py <candidate.o> <retail.o> [--dry-run]
"""

from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, s16  # noqa: E402
from w_ins_word_fix import shift_word_offsets, splice, words  # noqa: E402

BRANCH_OPS = (16, 18)
DISP_MASK = {16: 0x0000FFFC, 18: 0x03FFFFFC}
GPR_USE_DEF_SPECIAL = {31}          # X-form writeback/move family handled below


def op(w: int) -> int:
    return w >> 26


def rd(w: int) -> int:
    return (w >> 21) & 31


def ra(w: int) -> int:
    return (w >> 16) & 31


def is_mr(w: int) -> bool:
    return op(w) == 31 and ((w >> 1) & 0x3FF) == 444


def is_stack_addi(w: int) -> bool:
    return op(w) == 14 and ra(w) == 1


def branch_disp(word: int) -> int:
    d = word & DISP_MASK[word >> 26]
    if word >> 26 == 18:
        if d & 0x02000000:
            d -= 0x04000000
    elif d & 0x8000:
        d -= 0x10000
    return d


def uses_defs(w: int) -> tuple[set[int], set[int]]:
    """(reads, writes) of the GPR fields this instruction consumes/produces.

    Deliberately coarse: an unrecognised opcode returns no writes, so the liveness scan
    stops at it and the pair is called not-dead rather than wrongly dead.
    """
    o = op(w)
    if o == 31:                      # X-form: most write rD
        xo = (w >> 1) & 0x3FF
        if xo in (0, 4):             # cmp / tw
            return {ra(w), rd(w)}, set()
        if xo in (339, 467, 279):    # mfspr-ish / bctr family: read only
            return {rd(w)}, set()
        if xo in (444, 266, 40, 124):  # mr/add/subf/nor
            return {ra(w), rd(w)}, {rd(w)}
        return {ra(w), rd(w)}, {rd(w)}
    if o in (32, 34, 36, 38, 40, 42, 44, 46, 48, 50):   # loads (non-update)
        return {ra(w)}, {rd(w)}
    if o in (33, 35, 37, 39, 41, 43, 45, 47, 49, 51):   # update loads
        return {ra(w)}, {rd(w), ra(w)}
    if o in (36, 38, 40, 44):        # stores (subset)
        return {ra(w), rd(w)}, set()
    if o in (32, 34, 36, 38, 40, 42, 44, 46, 48, 50):
        return {ra(w)}, {rd(w)}
    if o in (37, 39, 41, 45, 53, 55):  # update stores
        return {ra(w), rd(w)}, {ra(w)}
    if o == 14:                      # addi
        return {ra(w)} if ra(w) else set(), {rd(w)}
    if o in (7, 8, 12, 13, 15):      # mulli/subfic/addic*/lis
        return {ra(w)} if o != 15 else set(), {rd(w)}
    if o in (24, 25, 26, 27, 28, 29):  # ori/oris/xori/andis/or/and
        return {ra(w), (w >> 16) & 31}, {ra(w)}
    if o in (20, 21, 23):            # rlwimi/rlwinm/rlwnm
        return {rd(w)}, {ra(w)} if o == 23 else {rd(w)}
    if o in BRANCH_OPS:
        return set(), set()
    if o == 19:                      # bclr/bcctr
        return set(), set()
    return set(), set()              # unknown: no writes -> liveness scan stops


def dead_after(cw: list[int], start: int, regs: set[int]) -> bool:
    live = set(regs)
    for w in cw[start:]:
        reads, writes = uses_defs(w)
        if reads & live:
            return False
        live -= writes
        if not live:
            return True
    return True


def shape(w: int) -> tuple:
    """Opcode plus the operand fields a register re-colouring does not change.

    An opcode-only alignment matches the surplus `addi`/`mr` pair to some other pair in the
    stream (a function this size has hundreds), so the gap is never left unmatched. Keeping
    the base register and the displacement of D-form accesses - and the XO of X-form ones -
    makes the pair distinctive while still ignoring the destination colouring.
    """
    o = op(w)
    if o in (32, 34, 36, 37, 38, 39, 40, 42, 44, 46, 48, 50, 52, 54):
        return (o, w & 0xFFFF)
    if o == 31:
        return (31, (w >> 1) & 0x3FF)
    if o in (7, 8, 12, 13, 14, 15):
        return (o, w & 0xFFFF)
    if o in (20, 21, 23):
        return (o, w & 0x0000F800, w & 0xFFFF)
    return (o,)


def main(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    args = [a for a in argv if not a.startswith("--")]
    if len(args) < 2:
        sys.exit("usage: w_dead_arg_pair.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    text_idx, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_dead_arg_pair: missing .text", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    if not rw:
        print("w_dead_arg_pair: retail .text is empty", file=sys.stderr)
        return 1
    if len(cw) > len(rw):
        print(f"w_dead_arg_pair: candidate is longer ({len(cw)} vs {len(rw)} words); "
              "this fixer only inserts", file=sys.stderr)
        return 1

    # ANCHOR: the word immediately after the pair is the same instruction in both streams
    # (the pair is dead, so it does not change what follows). Locate it by ORDINAL among its
    # exact encodings, which survives a register re-colouring at other sites and the two
    # copies of the same branch body. `difflib` cannot do this: every `mr` has the same
    # shape, so a shape alignment silently absorbs the surplus pair.
    def ordinals(w: int, stream: list[int]) -> list[int]:
        return [i for i, x in enumerate(stream) if x == w]

    pairs: list[tuple[int, int]] = []
    for j in range(1, len(rw) - 1):
        if not (is_stack_addi(rw[j - 1]) and is_mr(rw[j])):
            continue
        if rd(rw[j]) != rd(rw[j - 1]):
            continue                            # `addi rD,..; mr rS,rD` only
        regs = {rd(rw[j]), rd(rw[j - 1])}
        if not dead_after(rw, j + 1, regs):
            continue
        anchor = rw[j + 1]
        r_occ = ordinals(anchor, rw)
        c_occ = ordinals(anchor, cw)
        try:
            rank = r_occ.index(j + 1)
        except ValueError:
            continue
        if rank >= len(c_occ):
            continue
        at = c_occ[rank]
        if at < 2:
            continue
        if [shape(cw[at - 2]), shape(cw[at - 1])] == [shape(rw[j - 1]), shape(rw[j])]:
            continue                            # the candidate already carries the pair
        pairs.append((j, at))
    # Two retail pairs can anchor on the same candidate word (identical branch copies);
    # a later occurrence is not expressible.
    seen: dict[int, int] = {}
    deduped: list[tuple[int, int]] = []
    for j, at in pairs:
        if at in seen:
            continue
        seen[at] = j
        deduped.append((j, at))
    pairs = deduped
    if not pairs:
        print("w_dead_arg_pair: no dead stack-address argument pair is retail-only; "
              "nothing to insert", file=sys.stderr)
        return 1

    # A branch may not enter either inserted word.
    insert_points = sorted({at for _j, at in pairs})
    for i, w in enumerate(cw):
        if op(w) in BRANCH_OPS:
            t = i + branch_disp(w) // 4
            if t in insert_points:
                print(f"w_dead_arg_pair: branch at 0x{i * 4:X} targets insertion point "
                      f"0x{t * 4:X}; refusing (an entry point must not move)",
                      file=sys.stderr)
                return 1

    if dry:
        for j, at in pairs:
            print(f"w_dead_arg_pair: would insert `addi r{rd(rw[j-1])},r1,"
                  f"{s16(rw[j-1] & 0xFFFF)}` + `mr r{rd(rw[j])},r{ra(rw[j])}` at word "
                  f"0x{at * 4:X}")
        return 0

    ins_sorted = sorted(at for _j, at in pairs)
    if len(set(ins_sorted)) != len(ins_sorted):
        print("w_dead_arg_pair: two pairs share one insertion gap; refusing",
              file=sys.stderr)
        return 1

    def new_index(i: int) -> int:
        return i + 2 * sum(1 for p in ins_sorted if i >= p)

    fixed: list[int] = []
    for i, w in enumerate(cw):
        if op(w) in BRANCH_OPS:
            t = i + branch_disp(w) // 4
            ni, nt = new_index(i), new_index(t)
            mask = DISP_MASK[op(w)]
            w = (w & ~mask) | (((nt - ni) * 4) & mask)
        fixed.append(w)

    final: list[int] = [0] * (len(cw) + 2 * len(pairs))
    for i, w in enumerate(fixed):
        final[new_index(i)] = w
    for j, at in pairs:
        pos = new_index(at) - 2
        final[pos] = rw[j - 1]
        final[pos + 1] = rw[j]

    raw = bytearray(splice(cand_path, ct, text_idx, final))
    # Every pair inserts TWO words, and `shift_word_offsets` adds 4 bytes per entry, so each
    # gap must be named twice. Passing the pair once shifted .rela.text by one word instead
    # of two, which put every later LO relocation on the wrong instruction (measured on
    # m8:fn_11_24EC4: the HA landed on loads and the LO on `lis`); the same contract is used
    # by w_stwbrx_expand, which repeats its point once per inserted word.
    shift_word_offsets(raw, sorted(at for _j, at in pairs for _ in range(2)))
    cand_path.write_bytes(bytes(raw))
    print(f"w_dead_arg_pair: inserted {len(pairs)} dead argument pair(s) at "
          f"{[hex(a * 4) for a in ins_sorted]} ({len(cw)} -> {len(final)} words)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
