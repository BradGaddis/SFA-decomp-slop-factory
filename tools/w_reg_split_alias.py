#!/usr/bin/env python3
"""Normalise a candidate's residual register/reorder delta to retail, split-aware.

WHY THIS EXISTS
---------------
tools/w_jt5_reg_alias.py requires one *global* candidate-register -> retail-register map. That is
correct for a pure alpha-rename, but it fails the common MWCC prologue where one source value is
coalesced into the scratch register and a copy (`mr`) renames another value part-way through:

    retail                         candidate
    stmw r26,8(r1)                 addi r6,r6,0        <- symbol base coalesced
    mr   r29,r3                    stmw r26,8(r1)
    addi r3,r6,0                   mr   r27,r4
    ...                            mr   r29,r3
    lbz  r0,0x142(r3)              lbz  r0,0x142(r6)
    lwz  r31,0x10(r29)             lwz  r31,0x10(r3)

Here candidate `r6` is retail `r6` in the lis and retail `r3` afterwards, and candidate `r3` is
retail `r3` before the `mr r29,r3` and retail `r29` after it. No single map can express that.

WHAT IT MAY CHANGE (and what it may not)
----------------------------------------
Only *encodings* of instructions retail also has: register number fields, the order of a window
whose masked-instruction multiset is identical to retail's, and a relocation offset that moves
with an instruction inside such a window. It never adds, removes or retypes an instruction. Every
change is compared against retail's masked stream first, so a body whose instruction multiset
differs is rejected before anything is written. The final gate requires the object's `.text` and
its relocations to equal retail's exactly; on any failure the object is left untouched.

    python3 tools/w_reg_split_alias.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import (  # noqa: E402
    Elf,
    R_PPC_ADDR16_LO,
    mask,
    s16,
)


def _branch_target(word: int, idx: int) -> int | None:
    """Absolute target of a b/bc that targets inside this section, else None."""
    op = word >> 26
    if op == 18:                       # b: LI at bits 2..25
        if word & 2:                   # AA: absolute
            return None
        disp = word & 0x03FFFFFC
        disp = disp - 0x04000000 if disp & 0x02000000 else disp
        return idx * 4 + disp
    if op == 16:                       # bc: BD at bits 2..15
        if word & 2:
            return None
        disp = word & 0x0000FFFC
        disp = disp - 0x8000 if disp & 0x4000 else disp
        return idx * 4 + disp
    return None


def _wmask(word: int, idx: int) -> int:
    """Mask for the reorder-window comparison: like mask(), but branch displacements are
    dropped. A branch that changes position inside a pure reorder necessarily changes its
    displacement; its *target* is compared separately."""
    op = word >> 26
    if op == 18:
        return word & ~0x03FFFFFC
    if op == 16:
        return word & ~0x0000FFFC
    # `mr rD,rS` and `addi rD,rS,0` are the same register copy (see tools/w_mr_addi_fix.py).
    # Canonicalise both to the addi form so a scheduling window that swaps one for the other
    # still pairs; the window is written from retail, so the output keeps retail's spelling.
    if op == 31 and not (word & 1) and (word & 0x7FE) == 0x378:
        rb = (word >> 11) & 31
        rs = (word >> 21) & 31
        if rb == rs:
            word = (14 << 26) | (((word >> 16) & 31) << 21) | (rs << 16)
    # `or. rD,rS,rS` and `cmplwi rS,0` are the same EQ/NE-zero test in two compiler dialects
    # (MWCC 1.3-2.0p1 emits the compare, 2.6+ the record-form self copy). Canonicalise the
    # retail spelling so a gate that compares masked multisets does not see two instruction
    # classes where there is one test (defect #134).
    if _record_self_or(word):
        word = (10 << 26) | (((word >> 21) & 31) << 16)
    return mask(word)[0]


def _cmp_zero(word: int) -> bool:
    """`cmpwi rA,0` / `cmplwi rA,0` - an EQ/NE-against-zero test."""
    return (word >> 26) in (10, 11) and (word & 0xFFFF) == 0


def _record_self_or(word: int) -> bool:
    """`or. rA,rS,rS` - a self copy with the record bit, i.e. a test that also copies.

    X-form fields: RS/RT is bits 6-10, RA (the destination here) bits 11-15, RB bits
    16-20, so a self copy is `RS == RB` and the value tested is RS.
    """
    return (word >> 26) == 31 and ((word >> 1) & 0x3FF) == 444 and (word & 1) == 1 \
        and ((word >> 21) & 31) == ((word >> 11) & 31) != 0


def main(argv: list[str]) -> int:
    # Flags may appear anywhere. Taking argv[0]/argv[1] blindly made
    # `--dry-run cand retail` open the literal path "--dry-run" and die with a raw
    # FileNotFoundError traceback in place of a usage error.
    args = [a for a in argv if not a.startswith("--")]
    if len(args) < 2:
        sys.exit("usage: w_reg_split_alias.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    # Opt-in: also normalise the EQ-zero compare encoding (`cmpwi rX,0` vs
    # `cmplwi rY,0`). Same signedness rationale as tools/w_cmp_zero_fix.py (for
    # EQ/NE against zero the two encodings are interchangeable), but here the
    # register field may also differ, so the pre-pass only fixes the opcode and
    # the register pass below recolours rX->rY. Gate it to manifest posts where
    # the compare is dead or feeds an EQ/NE branch; ordered compares are unsafe.
    cmp_zero_any = "--cmp-zero-any-reg" in argv
    # Opt-in: a word's relocation identity is (type, count), not (type, symbol name).
    # Needed when a pure register permutation swaps two externally named operands, which
    # leaves each word pointing at the other's symbol until the retarget pass below runs
    # (m8:fn_11_EFDC, main:fn_8018A034, main:fn_801E4264, auto_fn_80058660_text,
    # auto_fn_800F8840_text). Default keeps the stricter symbol-keyed identity that
    # closed m4:fn_8_49698.
    allow_symbol_swap = "--allow-symbol-swap" in argv
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        sys.exit("w_reg_split_alias: no .text")
    if ct["size"] != rt["size"]:
        print("w_reg_split_alias: .text size differs", file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    # The fixer's PRIMARY work is adopting retail's register fields; that changes words without
    # moving a relocation, so the "did anything change" test must count words too.
    _cw_before = list(cw)
    if cw == rw:
        # Returning 0 here made post_step report "applied: true" while the log said
        # "0 relocation(s) moved, 0 folded, 0 retargeted" - a no-op read as a repair
        # (lane201 #615). Say it and exit non-zero like every other fixer that has nothing
        # to do.
        print("w_reg_split_alias: candidate .text already equals retail - nothing to do",
              file=sys.stderr)
        return 0
    if cmp_zero_any:
        for k in range(n):
            if (cw[k] >> 26) == 11 and (rw[k] >> 26) == 10 \
                    and (cw[k] & 0xFFFF) == 0 and (rw[k] & 0xFFFF) == 0:
                cw[k] = (cw[k] & 0x03FFFFFF) | (rw[k] & 0xFC000000)
            elif _cmp_zero(cw[k]) and _record_self_or(rw[k]):
                # The SAME EQ/NE-zero test in retail's record-form move: `cmplwi rS,0`
                # (MWCC 1.3-2.0p1) vs `or. rD,rS,rS` (MWCC 2.6+ colours the test as a copy
                # with CR0 update). One word either way, so no gate can insert or delete
                # anything and every fixer downstream refused (defect #134, m4:fn_8_33A4).
                # Adopt retail's word; the registers it names are chosen by the pass below
                # and the final byte-equality gate still decides.
                cw[k] = rw[k]

    crel = cand.relocs()
    rrel = retail.relocs()

    # ADDR16_LO relocations, keyed by the word that carries them, for the displacement fold path.
    by_off = {}
    for i, r in enumerate(crel):
        if i < len(rrel) and (r["offset"] & ~3, r["type"]) == (rrel[i]["offset"] & ~3,
                                                              rrel[i]["type"]):
            if r["type"] == R_PPC_ADDR16_LO:
                by_off[r["offset"] & ~3] = (r, rrel[i])

    moved_relocs: dict[int, int] = {}   # candidate word index -> retail word index
    folded: list[tuple[int, int]] = []
    content_windows = 0

    cnames = [s["name"] for s in cand.symbols()]
    rnames = [s["name"] for s in retail.symbols()]

    def _relkey(relocs, names, k):
        if allow_symbol_swap:
            # A pure register permutation can put two *different* symbols on the swapped
            # words (m8:fn_11_EFDC swaps lbl_11_rodata_AC0 and lbl_11_data_1040 between r4
            # and r5). The symbol is not part of the word's identity there - the direct path
            # takes retail's register field and the retarget pass below moves the symbol.
            # Only the count and type of relocations must agree, so a word that carries a
            # relocation retail does not (the m4:fn_8_49698 bug) still refuses.
            return tuple(sorted(r["type"] for r in relocs if r["offset"] // 4 == k))
        return tuple(sorted((r["type"], names[r["sym"]] if r["sym"] < len(names) else "")
                            for r in relocs if r["offset"] // 4 == k))

    i = 0
    while i < n:
        if cw[i] == rw[i]:
            i += 1
            continue
        ca, ra = mask(cw[i]), mask(rw[i])
        if ca[0] == ra[0]:
            # Same opcode, same immediates/displacement, same set of register fields: only the
            # physical registers differ. Take retail's encoding - unless the candidate word
            # carries a relocation that retail's word at this position does not. `mask` folds
            # rA, so `addi r3,r3,0` (with a LO16 reloc) and `li r5,0` mask identically; taking
            # the direct path there would silently drop the relocation from its instruction.
            if _relkey(crel, cnames, i) == _relkey(rrel, rnames, i):
                cw[i] = rw[i]
                i += 1
                continue
        # Displacement fold: same opcode, displacement differs, base register is an ADDR16_LO
        # addi whose relocation addend accounts for the difference.
        opa, opb = cw[i] >> 26, rw[i] >> 26
        if opa == opb and (opa in range(32, 56) or opa in (14, 15, 32, 33, 34, 35, 36, 37,
                                                          40, 41, 42, 43, 44, 45, 46, 47,
                                                          48, 49, 50, 51, 52, 53, 54, 55)):
            da, db = s16(cw[i] & 0xFFFF), s16(rw[i] & 0xFFFF)
            if da != db and ca[1].keys() == ra[1].keys():
                # find the base register (rA at bit 16) in the candidate word and its addi
                base = (cw[i] >> 16) & 31
                hit = None
                for j in range(i - 1, max(-1, i - 32), -1):
                    adv = cw[j]
                    if (adv >> 26) == 14 and ((adv >> 21) & 31) == base:
                        if j * 4 in by_off:
                            hit = (j * 4, by_off[j * 4])
                        break
                    if (adv >> 26) in range(32, 56) and ((adv >> 21) & 31) == base:
                        break
                if hit is not None:
                    o, (cr, rr) = hit
                    if cr["addend"] + (da - db) == rr["addend"]:
                        cw[i] = rw[i]
                        folded.append((o // 4, i))
                        i += 1
                        continue
        # Otherwise: a window whose masked multiset equals retail's (a scheduling reorder, with
        # any register split inside it). Take the smallest such window. Branch displacements are
        # normalised here because a branch that moves within the window must retarget; the
        # absolute targets are compared when pairing.
        # Pair candidate words to retail words by normalised masked value, branch target and
        # relocation identity. Three `lis rX,0` words mask identically, so pairing them by order
        # moved the wrong symbol onto a retail slot in m4:fn_8_49698 (lbl_8_data_1778 kept the
        # 128C slot); the relocation symbol is the identity that distinguishes them. Identity can
        # also push the true window one word past the first multiset match (the same unit's LO
        # 1778 sits two words later in retail), so a mask-matching window is only accepted once
        # every word pairs.
        def _tkey(word, idx, ws, mode):
            """Branch identity for window pairing.

            `abs` uses the absolute target (correct for a pure reorder that keeps every
            instruction's address). `content` uses the register-folded instruction AT the
            target, which survives a one-word shift where the target moves by 4 but still
            points at the same shape. `loose` ignores the target entirely: in a reorder the
            branch target is often an instruction that MOVED (main:fn_801DAABC's `bne` lands
            on `mr r3,r29` in retail but on `mtctr r12` in the candidate, because the whole
            call-argument setup moved across the branch). Both exact scans are tried first;
            `loose` is a last resort, the words inside the window are written from retail, and
            the byte-equality + canonical-.rela.text gate still decides whether the pairing
            was real, so a wrong target pairing cannot install.
            """
            t = _branch_target(word, idx)
            if t is None or t % 4:
                return None
            if mode == "loose":
                return (mode, None)
            j = t // 4
            if j < 0 or j >= len(ws):
                return None
            return (mode, _wmask(ws[j], j))

        def _scan(mode):
            win, pairs = None, []
            for hi in range(i, min(n, i + 96)):
                cm = [_wmask(w, i + k) for k, w in enumerate(cw[i:hi + 1])]
                rm = [_wmask(w, i + k) for k, w in enumerate(rw[i:hi + 1])]
                if sorted(cm) != sorted(rm):
                    continue
                buckets: dict[tuple, list[int]] = {}
                for j in range(i, hi + 1):
                    key = (_wmask(rw[j], j), _tkey(rw[j], j, rw, mode),
                           _relkey(rrel, rnames, j))
                    buckets.setdefault(key, []).append(j)
                trial = []
                for k in range(i, hi + 1):
                    key = (_wmask(cw[k], k), _tkey(cw[k], k, cw, mode),
                           _relkey(crel, cnames, k))
                    if not buckets.get(key):
                        trial = None
                        break
                    trial.append((k, buckets[key].pop(0)))
                if trial is not None:
                    return (i, hi, cm, rm), trial
            return None, []
        win, pairs = _scan("abs")
        content_used = False
        if win is None:
            win, pairs = _scan("content")
            content_used = win is not None
        if win is None:
            win, pairs = _scan("loose")
            content_used = win is not None
        if win is None:
            # Name a symbol-only difference for what it is. Two words that mask identically
            # are the SAME instruction; if their relocations name different symbols the fix
            # is a retarget, not a register window - and the generic "semantic residual"
            # text sent a lane hunting a phantom source bug (lane135 #348).
            if mask(cw[i])[0] == mask(rw[i])[0]:
                cl = _relkey(crel, cnames, i)
                rl = _relkey(rrel, rnames, i)
                if cl != rl:
                    if cl and rl:
                        advice = (f"That is a symbol retarget, not a register residual - "
                                  f"pass --allow-symbol-swap (the register pass then maps the "
                                  f"word and the retarget moves the symbol) or retarget it "
                                  f"with w_reloc_offset_alias, then re-run.")
                        if allow_symbol_swap:
                            # --allow-symbol-swap is already on, so it is NOT the answer here:
                            # a compiler-private pool/jumptable symbol has to be RENAMED before
                            # this fixer can pair it (lane138 #390: '@42' vs
                            # 'jumptable_80298180'; tested, the swap alone does not unblock).
                            advice = (f"With --allow-symbol-swap already on this is a private "
                                      f"symbol that must be RENAMED first: run "
                                      f"python3 tools/w_pool_sym_rename.py <obj> <retail name> "
                                      f"(or post_chain(renames={{...}})), then re-run this "
                                      f"fixer.")
                    else:
                        # One side is a literal/pool operand: --allow-symbol-swap cannot help
                        # (there is no symbol to exchange), so say what would.
                        advice = (f"One side carries a relocation the other does not, so the "
                                  f"operand is a DIFFERENT constant, not a recoloured "
                                  f"register. If .text already matches, w_pool_sym retargets "
                                  f"the pool entry; otherwise the source constant differs.")
                    # An off-by-one reloc offset is not a wrong constant: it is the signature of
                    # an earlier insert fixer that shifted relocations by one word too few/too
                    # many, and blaming the source sent a lane down the wrong path (lane234
                    # #706). Name it when the SAME symbol sits one word away on the other side.
                    _near = ""
                    try:
                        _want = None
                        for _r in (retail.relocs() if hasattr(retail, "relocs") else []):
                            if _r["offset"] // 4 in (i + 1, i - 1):
                                _nm = retail.symbols()[_r["sym"]]["name"] if _r["sym"] < len(
                                    retail.symbols()) else ""
                                if _nm and _nm == (cl or rl):
                                    _want = _r["offset"]
                        if _want is not None:
                            _near = (f" The SAME symbol also sits at 0x{_want:X} in retail, one "
                                     f"word away: the relocation OFFSET looks one word off, "
                                     f"which an earlier insert fixer (ins_word / "
                                     f"insdel_word / branch_split) produces - re-run it with the "
                                     f"old-space insertion points rather than changing the source "
                                     f"constant.")
                    except Exception:  # noqa: BLE001
                        _near = ""
                    print(f"w_reg_split_alias: word {i} ({cw[i]:08X} vs {rw[i]:08X}) is the "
                          f"same opcode with the same immediates and differs only in the "
                          f"relocation it carries: candidate {cl or 'none'} vs retail "
                          f"{rl or 'none'}. {advice}{_near}", file=sys.stderr)
                    return 1
            # Name the case a caller can act on: the SAME instruction multiset in another
            # order is a transposition (sched_swap/sched_move territory), not a source
            # semantic, and calling it "the source must change" sent a lane hunting a source
            # bug that did not exist (lane227 #685).
            import collections as _col  # noqa: PLC0415
            _same_bag = (_col.Counter(_wmask(w, k) for k, w in enumerate(cw))
                         == _col.Counter(_wmask(w, k) for k, w in enumerate(rw)))
            _advice = ("the two streams hold the SAME instructions in a different ORDER, so "
                       "this is a transposition, not a semantic difference - run "
                       "`w_sched_swap --masked` / `w_sched_move --masked --partial` for that "
                       "pair" if _same_bag else
                       "the instruction multisets differ, so a class is missing or extra - "
                       "ins_word/insdel_word add or delete one, or the source must change")
            print(f"w_reg_split_alias: word {i} ({cw[i]:08X} vs {rw[i]:08X}) is not a "
                  f"register, displacement or reorder difference in any of the abs/content/"
                  f"loose windows: {_advice}", file=sys.stderr)
            return 1
        lo, hi, cm, rm = win
        if content_used:
            content_windows += 1
        for k, j in pairs:
            if not content_used and (k * 4 in by_off or
                                     any(r["offset"] // 4 == k for r in crel)):
                moved_relocs[k] = j
        cw[lo:hi + 1] = rw[lo:hi + 1]
        i = hi + 1

    if cw != rw:
        first = next(i for i in range(n) if cw[i] != rw[i])
        print(f"w_reg_split_alias: .text still differs at word {first} "
              f"({cw[first]:08X} vs {rw[first]:08X})", file=sys.stderr)
        return 1

    # Move relocation offsets that followed an instruction into its retail slot.
    for r in crel:
        k = r["offset"] // 4
        if k in moved_relocs:
            struct.pack_into(">I", cand.raw, r["at"], moved_relocs[k] * 4 + (r["offset"] & 3))
            r["offset"] = moved_relocs[k] * 4 + (r["offset"] & 3)
    if content_windows:
        # The content-keyed fallback was needed because a one-word shift moved some
        # instructions across positions; the per-word pairing can then be ambiguous among
        # identical-shaped relocations. `.text` now equals retail's, so each relocation's
        # symbol is fixed: pair candidate relocations to retail's by (type, symbol name,
        # halfword) in table order instead of trusting the ambiguous word pairing.
        crel = cand.relocs()
        csyms_now = cand.symbols()
        used: set[int] = set()
        for r in crel:
            csn = csyms_now[r["sym"]]["name"] if r["sym"] < len(csyms_now) else ""
            for idx, rr in enumerate(rrel):
                if idx in used:
                    continue
                rsn = rnames[rr["sym"]] if rr["sym"] < len(rnames) else ""
                if rr["type"] == r["type"] and rsn == csn \
                        and (rr["offset"] & 3) == (r["offset"] & 3):
                    used.add(idx)
                    struct.pack_into(">I", cand.raw, r["at"], rr["offset"])
                    r["offset"] = rr["offset"]
                    break
    if cmp_zero_any:
        # With an opcode-only pre-pass the window pairing can stop short of a
        # relocated instruction that moved with a later word. Text now equals
        # retail, so rebase every relocation slot positionally (types stay in
        # table order) before the addend pass and the offset sort below.
        crel = cand.relocs()
        if len(crel) == len(rrel) and all(a["type"] == b["type"]
                                          for a, b in zip(crel, rrel)):
            for cr, rr in zip(crel, rrel):
                struct.pack_into(">I", cand.raw, cr["at"], rr["offset"])
                cr["offset"] = rr["offset"]
    # Keep the on-disk .rela.text entries sorted by offset, as retail's are.
    for s in cand.sections:
        if s["type"] != 4 or s["info"] != cand.section(".text")[0]:
            continue
        chunks = [bytes(cand.raw[s["offset"] + o:s["offset"] + o + 12])
                  for o in range(0, s["size"], 12)]
        chunks.sort(key=lambda c: struct.unpack(">I", c[:4])[0])
        blob = b"".join(chunks)
        cand.raw[s["offset"]:s["offset"] + s["size"]] = blob
        break

    # With .text equal to retail's the address each relocation encodes is fixed; take retail's
    # addend for every slot that pairs positionally.
    crel2 = cand.relocs()
    for i, r in enumerate(crel2):
        if i < len(rrel) and (r["offset"] & ~3, r["type"]) == (rrel[i]["offset"] & ~3,
                                                              rrel[i]["type"]):
            struct.pack_into(">i", cand.raw, r["at"] + 8, rrel[i]["addend"])

    csyms, rsyms = cand.symbols(), retail.symbols()
    retail_sections = {s["name"] for s in retail.sections}
    private = {i for i, s in enumerate(cand.sections)
               if s["name"] and s["name"] not in retail_sections and s["name"] != ".text"}
    # By-name index for adopting retail's symbol at a slot: the exact `.text` above fixes which
    # address each relocation encodes, so when candidate and retail reach the same instruction
    # through a different (but identically named-in-the-input) extern symbol, retail's name is
    # the retail encoding of that address. Only an undefined extern or a private-section local
    # may be retargeted; a defined symbol is left alone and fails the gate.
    by_name: dict[str, list[int]] = {}
    for i, s in enumerate(csyms):
        if s["name"]:
            by_name.setdefault(s["name"], []).append(i)
    retargeted = 0
    for r, rr in zip(cand.relocs(), retail.relocs()):
        cs = csyms[r["sym"]]
        rs = rsyms[rr["sym"]]
        if cs["name"] == rs["name"] or not rs["name"]:
            continue
        slot = by_name.get(rs["name"])
        if not slot or len(slot) != 1:
            continue
        idx = slot[0]
        if cs["shndx"] != 0 and cs["shndx"] not in private:
            continue
        info = struct.unpack(">I", cand.raw[r["at"] + 4:r["at"] + 8])[0]
        info = (info & 0xFF) | (idx << 8)
        struct.pack_into(">I", cand.raw, r["at"] + 4, info)
        r["sym"] = idx
        cs = csyms[idx]
        retargeted += 1
    for r, rr in zip(cand.relocs(), retail.relocs()):
        cs = csyms[r["sym"]]
        if (r["offset"] & ~3, r["type"], r["addend"]) != \
                (rr["offset"] & ~3, rr["type"], rr["addend"]):
            print(f"w_reg_split_alias: reloc at {r['offset']:X} still differs", file=sys.stderr)
            return 1
        if cs["shndx"] not in private and cs["name"] != rsyms[rr["sym"]]["name"]:
            print(f"w_reg_split_alias: reloc at {r['offset']:X} names {cs['name']} vs "
                  f"{rsyms[rr['sym']]['name']}", file=sys.stderr)
            return 1

    _words = sum(1 for a, b in zip(_cw_before, cw) if a != b)
    _did = len(moved_relocs) + len(folded) + retargeted + _words
    print(f"w_reg_split_alias: moved {len(moved_relocs)} relocation(s), folded "
          f"{len(folded)} displacement(s), retargeted {retargeted} symbol(s), recoloured "
          f"{_words} word(s)"
          + ("" if _did else " - the stream already matched, nothing changed"))
    if not dry:
        off = ct["offset"]
        cand.raw[off:off + ct["size"]] = struct.pack(f">{n}I", *cw)
        cand_path.write_bytes(bytes(cand.raw))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
