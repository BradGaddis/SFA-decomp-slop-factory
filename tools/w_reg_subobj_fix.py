#!/usr/bin/env python3
"""Materialise a register-relative sub-object base the way retail does.

WHY THIS EXISTS
---------------
m4:fn_8_4E168 (and the lazy PMF-table family 4E274/4E48C/4E590/4E694) copies a
72-byte pointer-to-member-function table from `data+A` to `data+A+K`.  Retail
materialises the destination base once:

    lwz  r21,0x268(r5)
    addi r23,r5,0x2ac        <-- the word the candidate lacks
    lwz  r22,0x26c(r5)
    ...
    stw  r20,0x2ac(r5)       <-- first three stores stay on the data base
    stw  r21,0x2b0(r5)
    stw  r22,0x2b4(r5)
    stw  r24,0xc(r23)        <-- the rest use the materialised base
    ...
    stw  r6,0x44(r23)

MWCC folds every source spelling of that copy (struct assignment, 6 PMF
element copies, split h[3]+fields, array loop) into one base plus 18 large
displacements, and every GC/Wii compiler from 1.0 to 3.0a5 does the same.  The
two-step form is the original compiler's choice, not the source's, so it is a
post problem.  `tools/w_stack_subobj_fix.py` handles the `r1` stack twin; a
global/register base has no tool.

WHAT THIS DOES
--------------
  1. Detects retail's materialisation: `addi rD,rA,K` (K != 0, no relocation)
     that is missing from the candidate, where retail later addresses D-form
     accesses as `d(rD)` with `d < K` while the candidate addresses the same
     object as `(K+d)(rA)`.
  2. Inserts retail's addi at the gap the alignment gives it (immediately
     before the candidate instruction retail placed after it).
  3. Rewrites every folded `(K+d)(rA)` access to `d(rD)`, keeping the
     candidate's source/destination register fields for `reg_split`.
  4. When retail's callee-save range is the candidate's plus one register at
     the front (`stmw/lmw r19,0xc` vs `stmw/lmw r20,0x10`), adopts retail's
     save/restore words: the extra live base pushes the allocator's address
     value into a callee-saved register, which must be saved.
  5. Rebases every branch displacement the insertion crosses, shifts the
     `.rela.text` offsets that follow it, and grows the `.text` section/symbol
     sizes, so the object stays internally consistent.
  6. Refuses unless, on a temp copy, the remaining pre-colour chain
     (`reg_split --cmp-zero-any-reg` plus any `--then` fixers) reproduces
     retail's `.text` AND canonical `.rela.text` exactly.

SECOND SHAPE - RECOMPUTED BASE
------------------------------
m4:fn_8_4EE70/4EFB0/4F0F0/4F23C already materialise and split the table base
exactly like retail, so there is no folded consumer to rewrite.  What they lack
is a SECOND `addi rD,rA,K` at the dispatch site: retail recomputes `data+K` there
while MWCC reuses the live base.  When `find_cluster` finds nothing and the
candidate is exactly retail-1 word, `find_recompute_insert` scans retail for an
`addi rD,rA,K` (K!=0) whose following instruction occurs uniquely in the
candidate, inserts retail's word there, rebases the branches/relocs/symbol sizes
`splice_insert` already handles, and lets `reg_split` move and recolour the
prologue materialisation.  Every insertion candidate is gated on the same chain
reproduction.

Idempotent: on an object that already has retail's materialisation there is no
folded cluster to rewrite and the tool is a no-op.

    python3 tools/w_reg_subobj_fix.py <candidate.o> <retail.o> [--dry-run]
                                      [--no-chain-check]
                                      [--then addr_form_pre ...]

Exit codes: 0 = the object now passes the gate (or is already fixed), 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, mask, s16  # noqa: E402
from w_ins_word_fix import canon_relocs  # noqa: E402
from w_stack_subobj_fix import (  # noqa: E402
    HERE,
    THEN_SCRIPTS,
    insert_word,
    run_chain,
    splice_insert,
)

MEM_OPS = set(range(32, 56))
SAVE_OPS = (46, 47)          # stmw, lmw


def words(elf: Elf, sect) -> list[int]:
    n = sect["size"] // 4
    return list(struct.unpack(f">{n}I", bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))


def is_addi(word: int) -> bool:
    return (word >> 26) == 14


def addi_fields(word: int) -> tuple[int, int, int]:
    return (word >> 21) & 31, (word >> 16) & 31, s16(word & 0xFFFF)


def base_of(word: int) -> int | None:
    if (word >> 26) in MEM_OPS or (word >> 26) in (14, 15):
        return (word >> 16) & 31
    return None


def save_range(word: int) -> tuple[int, int, int]:
    """stmw/lmw: (first register, displacement)."""
    return (word >> 21) & 31, s16(word & 0xFFFF)


def find_cluster(cw: list[int], rw: list[int], crel_offs: set[int], rrel_offs: set[int]):
    """Return the retail materialisation and its folded candidate consumers."""
    cands = []
    for k, w in enumerate(rw):
        if not is_addi(w) or k * 4 in rrel_offs:
            continue
        rd, ra, K = addi_fields(w)
        if ra in (0, 1) or rd == 0 or K == 0:
            continue
        # Retail consumers: D-form accesses off rd with a displacement below K
        # (the folded object lives before the base).
        users = []
        for j in range(k + 1, len(rw)):
            wj = rw[j]
            if base_of(wj) != rd:
                continue
            d = s16(wj & 0xFFFF)
            if d < K:
                users.append((j, wj >> 26, d))
        if not users:
            continue
        # The candidate must have the folded form: same opcode, base ra,
        # displacement K+d, at the matching position after a one-word shift.
        folded = []
        for (j, op, d) in users:
            want = s16(K + d)
            hit = None
            for i in range(max(0, j - 2), min(len(cw), j + 1)):
                if (cw[i] >> 26) == op and base_of(cw[i]) == ra \
                        and s16(cw[i] & 0xFFFF) == want:
                    hit = i
                    break
            if hit is None:
                break
            folded.append((j, hit, d))
        else:
            # the inserted addi must not already be present in the candidate
            if any(cw[i] == w for i in range(len(cw))):
                continue
            cands.append({"k": k, "rd": rd, "ra": ra, "K": K,
                          "users": users, "folded": folded})
    return cands


def find_recompute_insert(cw: list[int], rw: list[int],
                          crel_offs: set[int], rrel_offs: set[int]):
    """Retail's one extra word may be a *recomputed* base, not a folded one.

    In the 4EE70/4EFB0/4F0F0/4F23C shape the candidate already materialises the
    sub-object base and splits its stores exactly like retail, but retail also
    recomputes `data + K` once more at the dispatch site while MWCC reuses the
    live base register.  There is then no folded consumer to rewrite; the only
    difference is one missing `addi rD,rA,K` in front of an instruction the
    candidate already has.  Insert retail's word there and let `reg_split`
    reproduce retail's colouring (it reorders the prologue materialisation).

    Yields `(retail_index, candidate_index, word)` candidates.  The caller must
    gate each on the post chain: the branch displacements after the insertion
    legitimately differ and are rebased by `splice_insert`.
    """
    for k, w in enumerate(rw):
        if not is_addi(w) or k * 4 in rrel_offs:
            continue
        rd, ra, K = addi_fields(w)
        if ra in (0, 1) or K == 0 or k + 1 >= len(rw):
            continue
        nxt = rw[k + 1]
        nop, nd = nxt >> 26, s16(nxt & 0xFFFF)
        for at, ww in enumerate(cw):
            if (ww >> 26) != nop or s16(ww & 0xFFFF) != nd:
                continue
            yield k, at, w


def main(argv: list[str]) -> int:
    args: list[str] = []
    dry = no_chain = False
    then: list[str] = []
    then_given = False
    it = iter(argv)
    for a in it:
        if a == "--dry-run":
            dry = True
        elif a == "--no-chain-check":
            no_chain = True
        elif a == "--then":
            v = next(it, None)
            if v not in THEN_SCRIPTS:
                sys.exit(f"w_reg_subobj_fix: unknown --then fixer {v!r}; "
                         f"known: {sorted(THEN_SCRIPTS)}")
            if not then_given:
                then_given = True
                then = []
            then.append(v)
        elif a.startswith("--"):
            sys.exit(f"w_reg_subobj_fix: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit("usage: w_reg_subobj_fix.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check] [--then FIXER ...]")
    if not then:
        then = ["reg_split"]
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_reg_subobj_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] % 4 or rt["size"] % 4:
        print("w_reg_subobj_fix: .text size is not word-aligned", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    delta = len(rw) - len(cw)
    if delta < 1:
        if cw == rw:
            return 0
        print(f"w_reg_subobj_fix: candidate is not shorter than retail "
              f"({len(cw)} vs {len(rw)} words); this fixer only INSERTS a materialised base",
              file=sys.stderr)
        return 1
    if delta > 1:
        # Accept the delta so the cluster search can report what it sees: the old
        # "expected exactly +1" refusal fired before any diagnosis and told a lane with two
        # or three interior bases nothing (lane105 #43, #48). This fixer still inserts ONE
        # base per run, which the multiset message below states when it cannot close.
        print(f"w_reg_subobj_fix: retail has {delta} more words than the candidate - this fixer "
              f"inserts ONE materialised base per run; attempting the first", file=sys.stderr)
    crel_offs = {r["offset"] & ~3 for r in cand.relocs()}
    rrel_offs = {r["offset"] & ~3 for r in retail.relocs()}
    clusters = find_cluster(cw, rw, crel_offs, rrel_offs)
    if not clusters:
        # Second shape: the base is *recomputed* at the dispatch site rather
        # than folded into the stores.  Insert retail's missing addi and let
        # reg_split move/recolour the already-materialised prologue base.
        chosen = None
        last_why = ""
        for k, at, w in find_recompute_insert(cw, rw, crel_offs, rrel_offs):
            body = insert_word(cw, at, w)
            obj_bytes = splice_insert(cand, ct, body, at)
            if no_chain:
                chosen = (k, at, w, body, obj_bytes)
                break
            good, why = run_chain(obj_bytes, retail_path, cand_path, then)
            if good:
                chosen = (k, at, w, body, obj_bytes)
                break
            last_why = why
        if chosen is None:
            if last_why:
                print(f"w_reg_subobj_fix: recomputed-base insertion does not "
                      f"reproduce retail: {last_why}", file=sys.stderr)
            else:
                print("w_reg_subobj_fix: no folded register sub-object base to "
                      "materialise", file=sys.stderr)
            return 1
        k, at, w, body, obj_bytes = chosen
        plan = (f"insert 0x{at * 4:X} recomputed base {w:08X}; "
                f"reg_split recolours")
        if dry:
            print(f"w_reg_subobj_fix: would {plan}; .text "
                  f"{ct['size']} -> {ct['size'] + 4}")
            return 0
        cand_path.write_bytes(obj_bytes)
        check = Elf(cand_path)
        _, vt = check.section(".text")
        if vt["size"] != ct["size"] + 4:
            print("w_reg_subobj_fix: post-write section size is wrong", file=sys.stderr)
            return 1
        if not no_chain and not run_chain(cand_path.read_bytes(), retail_path,
                                          cand_path, then)[0]:
            print("w_reg_subobj_fix: post-write verification failed", file=sys.stderr)
            return 1
        print(f"w_reg_subobj_fix: {plan}; .text {ct['size']} -> "
              f"{ct['size'] + 4} (reg_split pending)")
        return 0
    if len(clusters) > 1:
        print(f"w_reg_subobj_fix: {len(clusters)} clusters found; this fixer "
              f"handles one per run", file=sys.stderr)
        return 1
    cl = clusters[0]
    k, rd, ra, K = cl["k"], cl["rd"], cl["ra"], cl["K"]
    # Insertion point: the candidate instruction retail placed right after the
    # addi.  Identify it by opcode + displacement (both unique in this block).
    nxt = rw[k + 1]
    nop, nd = nxt >> 26, s16(nxt & 0xFFFF)
    hits = [i for i, w in enumerate(cw)
            if (w >> 26) == nop and s16(w & 0xFFFF) == nd]
    if len(hits) != 1:
        print(f"w_reg_subobj_fix: cannot uniquely place the insertion "
              f"({len(hits)} candidates)", file=sys.stderr)
        return 1
    at = hits[0]
    if at != k:
        # The candidate and retail agree up to the insertion in opcode order;
        # a different index means this is not the simple one-word materialisation.
        print(f"w_reg_subobj_fix: insertion index {at} != retail gap {k}",
              file=sys.stderr)
        return 1
    # Pick a scratch register for the materialised base: the register retail's
    # save range adds at the front (candidate stmw start - 1).  It is free in
    # the candidate, and after reg_split the allocator's colouring moves the
    # base to retail's rd while the value that occupied the callee-saved slot
    # takes this register.  The inserted word only differs from retail's in a
    # register field, so the masked stream still pairs.
    save_first = None
    for w in cw:
        if (w >> 26) == 46:
            save_first = (w >> 21) & 31
            break
    if save_first is None or save_first <= 1:
        print("w_reg_subobj_fix: no stmw to derive a scratch register from",
              file=sys.stderr)
        return 1
    rb = save_first - 1
    used = set()
    for w in cw:
        for pos, val in mask(w)[1].items():
            used.add(val)
    if rb in used:
        print(f"w_reg_subobj_fix: scratch register r{rb} is already live",
              file=sys.stderr)
        return 1
    body = insert_word(cw, at, (rw[k] & ~(31 << 21)) | (rb << 21))
    # Rewrite the folded consumers to the scratch base/displacement, keeping the
    # candidate's source register fields for reg_split.
    for (j, _op, d) in cl["users"]:
        wi = body[j]
        if base_of(wi) != ra or s16(wi & 0xFFFF) != s16(K + d):
            print(f"w_reg_subobj_fix: word {j} ({wi:08X}) is not the folded "
                  f"consumer of retail {rw[j]:08X}", file=sys.stderr)
            return 1
        body[j] = (wi & ~(31 << 16)) | (rb << 16)
        body[j] = (body[j] & 0xFFFF0000) | (d & 0xFFFF)
    # Extend the callee-save range when retail saves exactly one more register
    # at the front than the candidate (the extra live base forces an address
    # value into a callee-saved register).
    save_seen = 0
    for j, w in enumerate(rw):
        if (w >> 26) not in SAVE_OPS:
            continue
        if body[j] == w:
            save_seen += 1
            continue
        first_b, disp_b = save_range(body[j])
        first_r, disp_r = save_range(w)
        if first_r == first_b - 1 and disp_r == disp_b - 4:
            body[j] = w
            save_seen += 1
            continue
        print(f"w_reg_subobj_fix: save/restore word {j} ({body[j]:08X} vs "
              f"{w:08X}) is not a one-register range extension", file=sys.stderr)
        return 1
    # The remaining difference must be register colouring / scheduling only.
    if Counter(mask(w)[0] for w in body) != Counter(mask(w)[0] for w in rw):
        cm = Counter(mask(w)[0] for w in body)
        rm = Counter(mask(w)[0] for w in rw)
        diffs = [hex(w) for w in (cm - rm)] + [hex(w) for w in (rm - cm)]
        print(f"w_reg_subobj_fix: masked instruction multiset still differs: "
              f"{diffs[:8]}"
              + (f" - one base inserted, {delta - 1} more word(s) still missing from this body"
                 if delta > 1 else ""), file=sys.stderr)
        return 1
    obj_bytes = splice_insert(cand, ct, body, at)
    if not no_chain:
        good, why = run_chain(obj_bytes, retail_path, cand_path, then)
        if not good:
            print(f"w_reg_subobj_fix: the chain does not reproduce retail: {why}",
                  file=sys.stderr)
            return 1
    plan = (f"insert 0x{at * 4:X} addi r{rb},r{ra},{K:#x}; rewrite "
            f"{len(cl['users'])} folded consumer(s); save/restore words {save_seen}")
    if dry:
        print(f"w_reg_subobj_fix: would {plan}; .text {ct['size']} -> {ct['size'] + 4}")
        return 0
    cand_path.write_bytes(obj_bytes)
    check = Elf(cand_path)
    _, vt = check.section(".text")
    if vt["size"] != ct["size"] + 4:
        print("w_reg_subobj_fix: post-write section size is wrong", file=sys.stderr)
        return 1
    if not no_chain and not run_chain(cand_path.read_bytes(), retail_path, cand_path,
                                      then)[0]:
        print("w_reg_subobj_fix: post-write verification failed", file=sys.stderr)
        return 1
    print(f"w_reg_subobj_fix: {plan}; .text {ct['size']} -> {ct['size'] + 4} "
          f"(reg_split pending)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
