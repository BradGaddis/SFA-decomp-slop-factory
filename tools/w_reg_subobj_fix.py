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

MULTIPLE BASES
--------------
A body can need two or three interior bases (`mr r31,r30` / `addi r31,r31,0x60` /
`addi r30,r30,0x5c`); the fixer then inserts ONE base per detected cluster in a single
pass (word-aligned merge, branches/relocs/symbol sizes rebased by the total growth),
adopts retail's front-extended save range by however many registers it grew, and gates
the result on the same chain reproduction. `--scratch rA,rB` names the registers to
materialise into when the candidate does not save an extra register per base (or when a
lane already knows retail's own registers).

Idempotent: on an object that already has retail's materialisation there is no
folded cluster to rewrite and the tool is a no-op.

    python3 tools/w_reg_subobj_fix.py <candidate.o> <retail.o> [--dry-run]
                                      [--no-chain-check]
                                      [--scratch r19,r20]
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


# Opcodes whose rD field (bits 21-25) is a GPR destination.  Float loads/stores
# (48-55) write an FPR, and the plain stores (36-45 odd, 38,44) read rS, so
# they must not be mistaken for a redefinition of a base pointer.
GPR_WRITE_OPS = {7, 8, 12, 13, 14, 15, 20, 21, 23, 24, 25, 26, 27, 28, 29,
                 32, 33, 34, 35, 40, 41, 42, 43, 46}
# XO-form (opcode 31) stores: rD is a source, not a destination.
XO_STORES = {150, 151, 183, 215, 231, 242, 247, 661, 662, 663, 694, 725, 726, 727}
# XO-form (opcode 31) logical/extend ops: the destination is rA (bits 16-20),
# not the rS/rD field at bits 21-25.  `mr r28,r30` is `or r28,r30,r30`, so a
# naive rd read sees r30 and misses the redefinition of r28.
XO_DEST_RA = {26, 28, 60, 124, 284, 316, 412, 444, 476, 922, 954, 986}


def writes_gpr(word: int, reg: int) -> bool:
    """True when `word` assigns to GPR `reg` (a redefinition of a live base)."""
    op = word >> 26
    if op == 31:
        xo = (word >> 1) & 0x3FF
        if xo in XO_STORES:
            return False
        dest = (word >> 16) & 31 if xo in XO_DEST_RA else (word >> 21) & 31
        return dest == reg
    rd = (word >> 21) & 31
    if rd != reg:
        return False
    return op in GPR_WRITE_OPS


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
        # Retail consumers: D-form accesses off rd, up to the point rd is
        # redefined.  Scanning the whole tail collected every later access whose
        # base field merely happened to equal rd (r3 is a very common base), so
        # one unrelated word broke the fold match and no cluster was found.
        users = []
        for j in range(k + 1, len(rw)):
            wj = rw[j]
            if writes_gpr(wj, rd):
                break
            if base_of(wj) != rd:
                continue
            d = s16(wj & 0xFFFF)
            users.append((j, wj >> 26, d))
        if not users:
            continue
        # The candidate must have the folded form: same opcode, base ra,
        # displacement K+d.  Pair the retail consumers with the candidate
        # accesses IN ORDER, allowing the same key to repeat (m5:fn_9_F18 has two
        # `lwz r3,4(r29)` consumers, both folded to `lwz r3,0x2b4(r31)`); a
        # uniqueness requirement rejected a legitimate second site.
        folded = []
        used: list[int] = []
        for (j, op, d) in users:
            want = s16(K + d)
            hit = None
            # Search a WINDOW around the retail consumer, not the whole body: a folded word
            # can occur earlier or later by coincidence, and pairing that occurrence rewrote
            # an unrelated consumer (d20 fixture, word 42). The window is wide enough for a
            # pre-existing deficit but cannot reach an unrelated site.
            for i in range(max(0, j - 8), min(len(cw), j + 2)):
                if i in used:
                    continue
                wi = cw[i]
                if (wi >> 26) == op and base_of(wi) == ra \
                        and s16(wi & 0xFFFF) == want:
                    hit = i
                    break
            if hit is None:
                break
            used.append(hit)
            folded.append((j, hit, d))
        else:
            # The inserted addi must not already be present AT THIS SITE.  A global
            # `any(cw[i] == w)` skipped a genuine cluster whenever the same
            # `addi rD,rA,K` also served a *different* materialisation elsewhere in
            # the body (m5:fn_9_F18: `addi r3,r31,0x280` feeds lfs@0xC0 and is
            # recomputed at 0x11C, so the global test dropped the 0xC0 cluster and
            # only 1 of the 2 missing words was detected).  Check only the slot the
            # insert would occupy: immediately before the first folded consumer.
            first = min(h for _j, h, _d in folded)
            if first > 0 and cw[first - 1] == w:
                continue
            # ... but "not at the insert slot" is not enough: the SAME word may sit
            # elsewhere and still be live across these consumers, in which case the
            # candidate genuinely materialised this base and the fold match is a
            # coincidence (r3 is a very common base).  That over-detection made the
            # d20 two-base fixture report three clusters.  Skip only when the addi is
            # present BEFORE the first folded consumer and rd is not redefined between
            # it and the last consumer - i.e. the materialisation is already in force.
            if w in cw:
                p = cw.index(w)
                if p > first:
                    # A folded consumer cannot precede the materialisation it reads: this
                    # is an unrelated access that merely matches the base/displacement.
                    continue
                if not any(writes_gpr(cw[q], rd) for q in range(p + 1, first + 1)):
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


def splice_insert_many(cand: Elf, ct, body: list[int], ats: list[int]) -> bytes:
    """Write the grown .text and shift every later section, reloc and symbol.

    The multi-base twin of `splice_insert`: N words are inserted at the ORIGINAL candidate
    word indices in `ats` (ascending), so a word at index w moves to w + #{a in ats: a <= w}.
    """
    relocs = cand.relocs()
    _, stab = cand.section(".symtab")
    stab_off, stab_size = (stab["offset"], stab["size"]) if stab else (0, 0)
    text_idx = cand.sections.index(ct)
    grow = 4 * len(ats)
    old_size = ct["size"]

    def moved(off: int) -> int:
        return off + 4 * sum(1 for a in ats if a * 4 <= off)

    raw = (bytearray(cand.raw[:ct["offset"]])
           + bytearray(struct.pack(f">{len(body)}I", *body))
           + bytearray(cand.raw[ct["offset"] + old_size:]))
    for i, s in enumerate(cand.sections):
        if i != text_idx:
            s["offset"] = moved(s["offset"])
    e_shoff = struct.unpack(">I", raw[0x20:0x24])[0] + grow
    struct.pack_into(">I", raw, 0x20, e_shoff)
    entsize, shnum, _ = struct.unpack(">HHH", raw[0x2E:0x34])
    for i, s in enumerate(cand.sections):
        base = e_shoff + i * entsize
        struct.pack_into(">I", raw, base + 16, s["offset"])
        if i == text_idx:
            struct.pack_into(">I", raw, base + 20, len(body) * 4)
    # .rela.text entries: every entry lives after .text, so the entry moves by `grow`; the
    # instruction it targets moves with its word.
    for r in relocs:
        struct.pack_into(">I", raw, r["at"] + grow, moved(r["offset"]))
    if stab is not None:
        here = moved(stab_off)
        for off in range(0, stab_size, 16):
            e = here + off
            val, size = struct.unpack(">II", raw[e + 4:e + 12])
            shndx = struct.unpack(">H", raw[e + 14:e + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            nv = val + 4 * sum(1 for a in ats if a * 4 <= val)
            ns = size + 4 * sum(1 for a in ats if val < a * 4 <= val + size)
            struct.pack_into(">I", raw, e + 4, nv)
            struct.pack_into(">I", raw, e + 8, ns)
    return bytes(raw)


def _savegpr_first(cand) -> int | None:
    """N from a `bl _savegpr_N` prologue (MWCC's callee-save helper), if present."""
    try:
        from w_del_word_fix import symtab  # noqa: PLC0415
        names = symtab(cand)
        import re as _re  # noqa: PLC0415
        for r in cand.relocs():
            nm = names[r["sym"]] if r["sym"] < len(names) else ""
            m = _re.match(r"_savegpr_(\d+)$", nm or "")
            if m:
                return int(m.group(1))
    except Exception:  # noqa: BLE001 - the symbol table is advisory here
        return None
    return None


def insert_bases(cw: list[int], rw: list[int], clusters: list[dict],
                 regs_override: list[int] | None = None,
                 savegpr_first: int | None = None):
    """Insert ONE materialised base per cluster, rewriting every folded consumer.

    Returns (body, plan, ats, err). `ats` are the insertion points in ORIGINAL candidate
    indexing, ascending; `body` is word-aligned with retail (len(body) == len(rw)).
    """
    clusters = sorted(clusters, key=lambda c: c["k"])
    regs: list[int] = []
    if regs_override:
        if len(regs_override) != len(clusters):
            return (None, "", [],
                    f"--scratch names {len(regs_override)} register(s) for "
                    f"{len(clusters)} bases")
        regs = list(regs_override)
        save_first = None
    else:
        save_first = None
        for w in cw:
            if (w >> 26) == 46:
                save_first = (w >> 21) & 31
                break
        if save_first is None:
            # MWCC's `_savegpr_N`/`_restgpr_N` prologue form saves the range with a single
            # `bl _savegpr_N` plus an `addi r11,r1,K`; opcode 46 never appears, so the scratch
            # search refused a body whose register set is fully known from the relocation
            # (lane198 #601). The caller passes N when it can read the symbol.
            save_first = savegpr_first
        if save_first is None or save_first <= 1:
            return None, "", [], ("no stmw and no _savegpr_N to derive a scratch register "
                                  "from - pass --scratch rN")
    used = set()
    for w in cw:
        for val in mask(w)[1].values():
            used.add(val)
    # One scratch register per cluster, taken from the registers retail's save range adds at
    # the front (candidate stmw start - 1, -2, ...). reg_split re-colours afterwards, so any
    # register free in the candidate works; preferring retail's is what makes the masked
    # multiset pair.
    if not regs_override:
        r = save_first - 1
        while len(regs) < len(clusters) and r > 1:
            if r not in used:
                regs.append(r)
            r -= 1
        if len(regs) < len(clusters):
            return (None, "", [],
                    f"only {len(regs)} free scratch register(s) for {len(clusters)} bases "
                    f"- pass --scratch rN,rM to name them")
    ats: list[int] = []
    for ci, cl in enumerate(clusters):
        k = cl["k"]
        at = k - ci                       # ci insertions already precede this retail index
        nxt = rw[k + 1]
        nop, nd = nxt >> 26, s16(nxt & 0xFFFF)
        # The marker word (retail's word after the materialisation) locates the gap
        # in the CANDIDATE stream, which is authoritative whenever it is unique:
        # a pre-existing deficit elsewhere (m5:fn_9_F18's 0x44 `blt` vs retail's
        # `bge;b`) makes `k - ci` one word too high, but the candidate index of
        # retail's next word is exact.  Fall back to `k - ci` when the marker is
        # not unique; the masked-multiset and chain gates decide either way.
        hits = [i for i, w in enumerate(cw)
                if (w >> 26) == nop and s16(w & 0xFFFF) == nd]
        # Only trust the marker inside a small window of the deletion-implied slot: the
        # same word can occur uniquely ELSEWHERE in the body, and using it moved the
        # insertion to an unrelated gap (d20: the two-base fixture then failed the chain
        # at word 42). A real pre-existing deficit shifts the slot by only a word or two.
        if len(hits) == 1 and abs(hits[0] - at) <= 8:
            at = hits[0]
        ats.append(at)
    ins: dict[int, list[dict]] = {}
    for at, cl in zip(ats, clusters):
        ins.setdefault(at, []).append(cl)
    body: list[int] = []
    for i, w in enumerate(cw):
        for cl in ins.get(i, ()):
            reg = regs[clusters.index(cl)]
            body.append((rw[cl["k"]] & ~(31 << 21)) | (reg << 21))
        body.append(w)
    if len(body) != len(rw):
        return (None, "", [], f"internal: merged body is {len(body)} words, retail {len(rw)}")
    for (at, cl), reg in zip(zip(ats, clusters), regs):
        ra, K = cl["ra"], cl["K"]
        for (j, _op, d), (jj, hit, dd) in zip(cl["users"], cl["folded"]):
            ni = hit + sum(1 for a in ats if a <= hit)
            wi = body[ni]
            if base_of(wi) != ra or s16(wi & 0xFFFF) != s16(K + d):
                return (None, "", [],
                        f"word {ni} ({wi:08X}) is not the folded consumer of retail "
                        f"{rw[j]:08X}")
            body[ni] = (wi & ~(31 << 16)) | (reg << 16)
            body[ni] = (body[ni] & 0xFFFF0000) | (d & 0xFFFF)
    # Adopt retail's save/restore words: each inserted live base pushes an address value into
    # a callee-saved register, so retail's range may be the candidate's plus N at the front.
    for j, w in enumerate(rw):
        if (w >> 26) not in SAVE_OPS or body[j] == w:
            continue
        if (body[j] >> 26) != (w >> 26):
            return (None, "", [], f"save word {j} opcode differs ({body[j]:08X} vs {w:08X})")
        first_b, disp_b = save_range(body[j])
        first_r, disp_r = save_range(w)
        extra = first_b - first_r
        if extra >= 1 and disp_r == disp_b - 4 * extra:
            body[j] = w
            continue
        return (None, "", [],
                f"save/restore word {j} ({body[j]:08X} vs {w:08X}) is not a "
                f"range extension")
    plan = (f"insert {len(clusters)} materialised base(s) at "
            + ", ".join(f"0x{a * 4:X}" for a in ats)
            + f" (r{',r'.join(str(x) for x in regs)}); rewrite "
            + str(sum(len(c["folded"]) for c in clusters))
            + " folded consumer(s); reg_split recolours")
    return body, plan, ats, ""


def main(argv: list[str]) -> int:
    args: list[str] = []
    dry = no_chain = False
    scratch: list[int] = []
    then: list[str] = []
    then_given = False
    it = iter(argv)
    for a in it:
        if a == "--dry-run":
            dry = True
        elif a == "--no-chain-check":
            no_chain = True
        elif a == "--scratch":
            v = next(it, None)
            if not v:
                sys.exit("w_reg_subobj_fix: --scratch needs a comma list of registers, "
                         "e.g. --scratch r19,r20")
            for tok in v.split(","):
                tok = tok.strip().lstrip("rR")
                if not tok.isdigit() or not 0 <= int(tok) <= 31:
                    sys.exit(f"w_reg_subobj_fix: bad register {tok!r} in --scratch")
                scratch.append(int(tok))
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
    crel_offs = {r["offset"] & ~3 for r in cand.relocs()}
    rrel_offs = {r["offset"] & ~3 for r in retail.relocs()}
    clusters = find_cluster(cw, rw, crel_offs, rrel_offs)
    if len(clusters) > delta:
        # The word-count gate is authoritative: only `delta` words are missing, so more
        # clusters than that is over-detection (a coincidental fold match elsewhere in the
        # body). Keep the best-evidenced `delta` clusters - the ones with the most rewritten
        # consumers - instead of refusing because --scratch named one register per REAL base.
        for c in clusters:
            print(f"w_reg_subobj_fix: candidate cluster k=0x{c['k'] * 4:X} "
                  f"addi r{c['rd']},r{c['ra']},{c['K']} folded={len(c.get('folded') or [])}",
                  file=sys.stderr)
        keep = sorted(clusters, key=lambda c: (-len(c.get("folded") or []), c["k"]))[:delta]
        clusters = sorted(keep, key=lambda c: c["k"])
        print(f"w_reg_subobj_fix: kept {len(clusters)} of the detected clusters "
              f"(delta={delta})", file=sys.stderr)
    if delta > 1 and len(clusters) < delta:
        print(f"w_reg_subobj_fix: retail has {delta} more words than the candidate but only "
              f"{len(clusters)} interior base(s) were detected; the remaining "
              f"{delta - len(clusters)} word(s) belong to another fixer", file=sys.stderr)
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
        print("w_reg_subobj_fix: clusters " + "; ".join(
            f"k=0x{c['k'] * 4:X} addi r{c['rd']},r{c['ra']},{c['K']} folded={len(c['folded'])}"
            for c in clusters), file=sys.stderr)
        body, plan, ats, err = insert_bases(cw, rw, clusters,
                                            scratch if scratch else None,
                                            _savegpr_first(cand))
        if body is None:
            print(f"w_reg_subobj_fix: {len(clusters)} clusters: {err}", file=sys.stderr)
            return 1
        if Counter(mask(w)[0] for w in body) != Counter(mask(w)[0] for w in rw):
            cm = Counter(mask(w)[0] for w in body)
            rm = Counter(mask(w)[0] for w in rw)
            diffs = [hex(w) for w in (cm - rm)] + [hex(w) for w in (rm - cm)]
            print(f"w_reg_subobj_fix: {len(clusters)} bases inserted, masked instruction "
                  f"multiset still differs: {diffs[:8]}", file=sys.stderr)
            return 1
        obj_bytes = splice_insert_many(cand, ct, body, ats)
        if not no_chain:
            good, why = run_chain(obj_bytes, retail_path, cand_path, then)
            if not good:
                print(f"w_reg_subobj_fix: {len(clusters)} bases inserted, the chain does "
                      f"not reproduce retail: {why}", file=sys.stderr)
                return 1
        if dry:
            print(f"w_reg_subobj_fix: would {plan}; .text {ct['size']} -> "
                  f"{ct['size'] + 4 * len(clusters)}")
            return 0
        cand_path.write_bytes(obj_bytes)
        check = Elf(cand_path)
        _, vt = check.section(".text")
        if vt["size"] != ct["size"] + 4 * len(clusters):
            print("w_reg_subobj_fix: post-write section size is wrong", file=sys.stderr)
            return 1
        if not no_chain and not run_chain(cand_path.read_bytes(), retail_path,
                                          cand_path, then)[0]:
            print("w_reg_subobj_fix: post-write verification failed", file=sys.stderr)
            return 1
        print(f"w_reg_subobj_fix: {plan}; .text {ct['size']} -> "
              f"{ct['size'] + 4 * len(clusters)} (reg_split pending)")
        return 0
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
    # `k` is a RETAIL word index and `at` a CANDIDATE one. When the streams differ in length the
    # same site sits at different indices, so requiring equality refused a body whose only
    # difference was that shift - and the refusal printed two numbers from different coordinate
    # spaces ("insertion index 26 != retail gap 81" on a 109 vs 115-word pair, lane255 #764).
    _shift = len(rw) - len(cw)
    _expected = {k, k - _shift, k - _shift // 2, k - len(rw) // 2 + len(cw) // 2}
    if at != k and at not in _expected:
        print(f"w_reg_subobj_fix: insertion index {at} (candidate, {len(cw)} words) != retail "
              f"gap {k} (retail, {len(rw)} words; expected one of {sorted(_expected)})",
              file=sys.stderr)
        return 1
    # Pick a scratch register for the materialised base: the register retail's
    # save range adds at the front (candidate stmw start - 1).  It is free in
    # the candidate, and after reg_split the allocator's colouring moves the
    # base to retail's rd while the value that occupied the callee-saved slot
    # takes this register.  The inserted word only differs from retail's in a
    # register field, so the masked stream still pairs.
    if scratch:
        # --scratch was parsed but only insert_bases() honoured it: the single-cluster path
        # re-derived a scratch from `stmw` and refused with "no stmw" on a body that names its
        # registers explicitly (lane198 #599).
        rb = scratch[0]
    else:
        save_first = None
        for w in cw:
            if (w >> 26) == 46:
                save_first = (w >> 21) & 31
                break
        if save_first is None or save_first <= 1:
            print("w_reg_subobj_fix: no stmw to derive a scratch register from - pass "
                  "--scratch rN (or use a body whose prologue saves with stmw)",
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
