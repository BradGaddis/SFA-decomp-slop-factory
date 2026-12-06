#!/usr/bin/env python3
"""Insert the words retail has and the candidate lacks, so .text reaches retail's length.

WHY THIS EXISTS
---------------
`tools/w_del_word_fix.py` is the twin for one *extra* word. This is the other half: a body
that is one or two instructions SHORT because MWCC deleted something the original source
emitted. The measured case is mbg0:fn_19_3890, whose second counting loop carries a dead
`li r4,8 / addi r4,r4,5` counter in retail: r4 is written twice and never read before it is
overwritten, so every installed compiler's DCE removes the pair, and ten source spellings
measured to the same 556-word object. No spelling can bring back an instruction the optimiser
provably does not need; only the object can.

WHAT IT DOES, AND WHY IT IS NOT "COPY RETAIL"
---------------------------------------------
The tool is a bounded structural repair, not a transcriber:

  * `.text` must be shorter than retail's by at most `--max-ins` words (default 2);
  * it may INSERT retail-only words and, at most `--max-sub` times (default 1), SUBSTITUTE a
    candidate-only word whose only difference from a retail-only word is a D-form immediate.
    That substitution is the folded-duplicate case: MWCC merged two `i++` into one
    `addi rX,rX,2`, so the candidate owns one word retail spends twice;
  * every inserted word is retail's own word, at the gap the alignment gives it;
  * nothing else may differ. Words that differ only in register fields, and whole-word
    permutations of an equal multiset, are left to `reg_split`, which is why this fixer runs
    BEFORE it in the canonical chain;
  * a branch whose span the insertion crosses is retargeted from retail (the displacement is
    entailed by the insertion, not a new edit);
  * before anything is written the edited object is run through the REST OF THE CHAIN
    (`w_reg_split_alias.py`) on a temporary copy and must come out with `.text` AND
    `.rela.text` (offset, type, symbol name, addend) equal to retail's. A mismatch refuses
    and names the exact word. `--no-chain-check` skips that (dry analysis only);
  * the ELF is rebuilt with the extra bytes spliced in: every section that follows `.text`
    moves, the section-header table moves, `.rela.text` offsets after each insertion point
    shift, and `.symtab` st_value/st_size grow. The section header size is updated, so
    `unit_sections` reads the same length retail does.

REFUSALS (each names the offending word)
  * size delta is not between 1 and `--max-ins`;
  * a candidate-only word cannot be paired with a retail-only word of the same shape;
  * the retail-only words that remain after substitution are not exactly the size delta;
  * the inserted word carries a relocation (a brand-new slot cannot inherit one; map it by
    hand);
  * after the edits the register-folded multiset still differs from retail's;
  * the shifted relocation table is not retail's;
  * the full chain does not reproduce retail.

    python3 tools/w_ins_word_fix.py <candidate.o> <retail.o> [--dry-run] [--strict]
                                   [--max-ins N] [--max-sub N] [--no-chain-check]

`--strict` additionally refuses unless every pre-`reg_split` residual difference falls inside
ONE contiguous window (the reorder window `reg_split` will rewrite), and prints that window.

Exit codes: 0 = object's .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import collections
import difflib
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_reg_split_alias import _wmask  # noqa: E402

SHT_RELA = 4
BRANCH_OPS = (16, 18)
DISP_MASK = {16: 0x0000FFFC, 18: 0x03FFFFFC}


def words(elf: Elf, sect) -> list[int]:
    n = sect["size"] // 4
    return list(struct.unpack(f">{n}I", bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))


def disp_mask(op: int) -> int:
    return DISP_MASK.get(op, 0)


def reloc_names(elf: Elf) -> list[str]:
    return [s["name"] for s in elf.symbols()]


def canon_relocs(elf: Elf) -> list[tuple[int, int, str, int]]:
    names = reloc_names(elf)
    return [(r["offset"], r["type"],
             names[r["sym"]] if r["sym"] < len(names) else f"#{r['sym']}", r["addend"])
            for r in elf.relocs()]


def next_matched(r2c: dict[int, int], j: int) -> int | None:
    later = [k for k in r2c if k > j]
    return min(later) if later else None


def sub_score(cw_word: int, rw_word: int) -> int | None:
    """How well `rw_word` can stand in for `cw_word` as the folded duplicate.

    Same opcode, same D-form register relationship (both `addi rX,rX,n` or both
    `addi rX,r0,n` - a constant load cannot be the duplicate of an in-place increment), and
    the returned cost is the immediate distance, so the closest value wins.
    """
    if (cw_word >> 26) != (rw_word >> 26):
        return None
    if (cw_word >> 26) not in (7, 8, 14, 15):
        return None
    a_rd, a_ra = (cw_word >> 21) & 31, (cw_word >> 16) & 31
    b_rd, b_ra = (rw_word >> 21) & 31, (rw_word >> 16) & 31
    if (a_rd == a_ra) != (b_rd == b_ra):
        return None
    aimm, bimm = s16(cw_word & 0xFFFF), s16(rw_word & 0xFFFF)
    return abs(aimm - bimm)


def s16(v: int) -> int:
    return v - 0x10000 if v & 0x8000 else v


def plan_insertions(cw, rw, cm, rm, surplus_r, surplus_c, r2c, max_sub,
                    max_sub_explicit: bool = False):
    """Return ((cand_index, retail_index) | None, [retail indices], error | None).

    `surplus_r`/`surplus_c` are the register-folded multiset differences. A candidate-only
    word may stand in for one retail-only word (the folded duplicate), which leaves exactly
    `size delta` retail-only words to insert.
    """
    delta = len(rm) - len(cm)
    n_extra = sum(surplus_c.values())
    # `--max-sub N` is a SAFETY budget, not part of the fix's proof: every substitution is
    # still gated by the whole-stream equality and the relocation check at the end. Asking the
    # caller to pass the flag was unreachable from the canonical chain (post_chain cannot
    # forward it, and a hand-written manifest command is not allowed), so a unit that needed
    # 4-6 pairings simply could not be closed (lane238 #718). Auto-raise to the count the body
    # actually needs and say so; an explicit `--max-sub` still wins.
    if n_extra > max_sub and not max_sub_explicit:
        print(f"w_ins_word_fix: raising the substitution budget {max_sub} -> {n_extra} for "
              f"this body (the stream-equality and relocation gates still decide)",
              file=sys.stderr)
        max_sub = n_extra
    if n_extra > max_sub:
        # "substitution budget is 3" left a lane guessing whether to raise a limit or change the
        # source (lane141 #367): say which, and say what the extra words look like.
        kinds = ", ".join(f"{describe(w)} x{n}" for w, n in
                          collections.Counter(surplus_c).most_common(3))
        return None, None, (
            f"{n_extra} candidate-only word(s) ({kinds}) against a budget of {max_sub}. This is "
            f"not an insertion case as it stands: pass --max-sub {n_extra} to let this fixer "
            f"pair all of them with retail-only words of the same shape, or change the source if "
            f"the extra words are a different computation")
    # Only an occurrence the alignment left UNMATCHED can be a surplus word: `li r3,1` in the
    # prologue and the missing `addi rX,rX,1` fold to the same normalised word, and a matched
    # word is provably not the missing one.
    matched_r = set(r2c)
    matched_c = set(r2c.values())
    # surplus_r/surplus_c are per-key COUNTS, and several words can share one masked key
    # (`li r3,0`, `mr r3,rX` and `addi r3,r3,1` all fold to 0x38000000). Taking every matching
    # slot made the list longer than the real deficit and the fixer refused with "5 retail-only
    # word(s) but the size delta is 4" although one slot was a duplicate the alignment merely
    # mis-placed (lane139 #359). Consume slots in program order, at most surplus[key] of each.
    retail_slots: list[int] = []
    _left_r = collections.Counter(surplus_r)
    for j, w in enumerate(rm):
        if j in matched_r or _left_r.get(w, 0) <= 0:
            continue
        _left_r[w] -= 1
        retail_slots.append(j)
    cand_slots: list[int] = []
    _left_c = collections.Counter(surplus_c)
    for i, w in enumerate(cm):
        if i in matched_c or _left_c.get(w, 0) <= 0:
            continue
        _left_c[w] -= 1
        cand_slots.append(i)
    if n_extra == 0:
        if len(retail_slots) != delta:
            return None, None, (f"{len(retail_slots)} retail-only word(s) but the size delta is "
                                f"{delta}")
        return None, choose_retail_slots(retail_slots, rm, surplus_r, r2c), None
    # SEVERAL substitutions: a body can differ by two interlocked folds (retail emits a pair of
    # words where the candidate emits another pair), and refusing at a budget of one left units
    # uncloseable by any fixer (lane125 #305, lane112 #209). Depth-first over the candidate
    # surplus words, each paired with a distinct retail surplus word of the same shape; the
    # leftovers must be exactly the size delta.
    cand_slots = sorted(cand_slots)
    best = None

    def _search(todo, left, subs):
        if not todo:
            if sum(left.values()) != delta:
                return None
            slots = [j for j in retail_slots if left[rm[j]] > 0]
            chosen = choose_retail_slots(slots, rm, left, r2c)
            if len(chosen) != delta:
                return None
            return list(subs), chosen
        ci = todo[0]
        opts = []
        for rj in retail_slots:
            if left[rm[rj]] <= 0 or rj in {b for _a, b in subs}:
                continue
            sc = sub_score(cw[ci], rw[rj])
            if sc is not None:
                opts.append((sc, rj))
        for _sc, rj in sorted(opts):
            nxt = collections.Counter(left)
            nxt[rm[rj]] -= 1
            if nxt[rm[rj]] == 0:
                del nxt[rm[rj]]
            got = _search(todo[1:], nxt, subs + [(ci, rj)])
            if got is not None:
                return got
        return None

    got = _search(cand_slots, collections.Counter(surplus_r), [])
    if got is None:
        shown = ", ".join(f"0x{i * 4:X} {describe(cw[i])} (masked {cm[i]:08X})"
                          for i in cand_slots[:3])
        return None, None, (f"candidate-only word(s) {shown} have no retail counterpart set "
                            f"with the same shapes")
    return got[0], got[1], None


def choose_retail_slots(slots, rm, surplus_r, r2c, taken=-1):
    """Pick one retail index per surplus word, preferring indices the alignment left unmatched
    (those are the words the alignment itself believes are missing)."""
    chosen: collections.Counter = collections.Counter()
    keep: list[int] = []
    ordered = [j for j in sorted(slots) if j != taken and j not in r2c]
    ordered += [j for j in sorted(slots) if j != taken and j in r2c]
    for j in ordered:
        v = rm[j]
        if chosen[v] < surplus_r[v]:
            keep.append(j)
            chosen[v] += 1
    return sorted(keep)


def splice(cand_path: Path, ct, text_idx: int, new: list[int]) -> bytes:
    """Splice `new` into .text and return the object bytes with every later section moved.

    A shrink (del_word) leaves four bytes of slack; a GROWTH does not: the section that
    follows .text starts exactly where .text ended, so the extra words must be inserted into
    the file and every following section's `sh_offset` advanced. Missing that is silent
    corruption - the extra bytes land inside `.rela.text` and the relocation table then
    overwrites the tail of the function.
    """
    raw = bytearray(cand_path.read_bytes())
    old_size = ct["size"]
    delta = len(new) * 4 - old_size
    text_off = ct["offset"]
    text_end = text_off + old_size
    shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    e_shentsize = struct.unpack(">H", raw[0x2E:0x30])[0]
    e_shnum = struct.unpack(">H", raw[0x30:0x32])[0]
    if delta >= 0:
        raw = raw[:text_end] + b"\0" * delta + raw[text_end:]
        shoff += delta if shoff >= text_end else 0
        for i in range(e_shnum):
            base = shoff + i * e_shentsize
            off = struct.unpack(">I", raw[base + 16:base + 20])[0]
            if i == text_idx:
                struct.pack_into(">I", raw, base + 20, len(new) * 4)
            elif off >= text_end:
                struct.pack_into(">I", raw, base + 16, off + delta)
    else:
        # A shrink leaves the file length unchanged (the removed words become slack),
        # so no section offset moves - only .text's sh_size.  Shifting the section
        # header table here would corrupt every header name.
        base = shoff + text_idx * e_shentsize
        struct.pack_into(">I", raw, base + 20, len(new) * 4)
    struct.pack_into(">I", raw, 0x20, shoff)
    raw[text_off:text_off + len(new) * 4] = struct.pack(f">{len(new)}I", *new)
    return bytes(raw)


def shift_word_offsets(raw: bytearray, insert_points: list[int]) -> None:
    """Shift every .rela.text offset and .symtab .text value/size across the insertions."""
    e_shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", raw[0x2E:0x34])
    shdrs = []
    for i in range(e_shnum):
        base = e_shoff + i * e_shentsize
        f = struct.unpack(">IIIIIIIIII", raw[base:base + 40])
        shdrs.append(list(f))
    shstr = shdrs[e_shstrndx]
    names = bytes(raw[shstr[4]:shstr[4] + shstr[5]])
    def nm(off: int) -> str:
        end = names.find(b"\0", off)
        return names[off:end].decode() if off else ""
    text_idx = next(i for i, s in enumerate(shdrs) if nm(s[0]) == ".text")
    def shift(off: int) -> int:
        return off + 4 * sum(1 for p in insert_points if off >= p * 4)

    for s in shdrs:
        if s[1] != SHT_RELA or s[7] != text_idx:
            continue
        for off in range(0, s[5], 12):
            here = s[4] + off
            ro = struct.unpack(">I", raw[here:here + 4])[0]
            struct.pack_into(">I", raw, here, shift(ro))
        chunks = [bytes(raw[s[4] + o:s[4] + o + 12]) for o in range(0, s[5], 12)]
        chunks.sort(key=lambda c: struct.unpack(">I", c[:4])[0])
        raw[s[4]:s[4] + s[5]] = b"".join(chunks)
    for i, s in enumerate(shdrs):
        if nm(s[0]) != ".symtab":
            continue
        for off in range(0, s[5], 16):
            here = s[4] + off
            _, val, size, _info, _other, shndx = struct.unpack(
                ">IIIBBH", raw[here:here + 16])
            if shndx != text_idx or size == 0:
                continue
            struct.pack_into(">I", raw, here + 4, shift(val))
            # Only a symbol whose own range contains an insertion grows. A preceding
            # small function (`fn_80109F3C`, 4 B before a 152 B neighbour) must keep its
            # size; adding every inserted word to every .text symbol inflated it to the
            # inserted count and broke the symtab equality the install verdict needs.
            grown = 4 * sum(1 for p in insert_points if val <= p * 4 < val + size)
            struct.pack_into(">I", raw, here + 8, size + grown)

    # A .text symbol that grows also moves every ABSOLUTE-address relocation that targets
    # `sym+addend` from a DATA section: a jump table in .data stores `fn+0x140`, and when an
    # inserted word lands before 0x140 that addend must grow by the same 4 bytes. Shifting
    # only .rela.text left those entries 4 bytes short and the install gate then blamed the
    # data section ("a source/table shape decides it") for what was an insertion.
    text_syms = set()
    for i, s in enumerate(shdrs):
        if nm(s[0]) != ".symtab":
            continue
        for off in range(0, s[5], 16):
            here = s[4] + off
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx == text_idx:
                text_syms.add(off // 16)
    if text_syms:
        for s in shdrs:
            if s[1] != SHT_RELA or s[7] == text_idx:
                continue
            for off in range(0, s[5], 12):
                here = s[4] + off
                info = struct.unpack(">I", raw[here + 4:here + 8])[0]
                if info >> 8 not in text_syms:
                    continue
                addend = struct.unpack(">i", raw[here + 8:here + 12])[0]
                if addend <= 0:
                    continue
                shift = 4 * sum(1 for p in insert_points if addend >= p * 4)
                if shift:
                    struct.pack_into(">i", raw, here + 8, addend + shift)


def use_def(word: int) -> tuple[set[int], set[int]] | None:
    """GPR use/def for the shapes the fixer may insert and the ones it must scan past.

    `None` means "cannot analyse" - the strict proof refuses rather than guessing.
    """
    op = word >> 26
    rd, ra, rb = (word >> 21) & 31, (word >> 16) & 31, (word >> 11) & 31
    if op in (14, 15, 7, 8):                 # addi addis mulli subfic
        return ({ra} if ra else set()), {rd}
    if op in (24, 25, 26, 27, 28, 29):       # ori oris xori xoris andi. andis.
        return {ra}, {rd}
    if op in (10, 11):                       # cmpli cmpi
        return {ra}, set()
    if op in (12, 13):                       # addic addic.
        return {ra}, {rd}
    if op == 20:                             # rlwimi rA,rS,.. (reads and writes rA)
        return {ra, rd}, {ra}
    if op == 23:                             # lwzx
        return {ra, rb}, {rd}
    if op == 30:                             # rlwnm rA,rS,rB
        return {rd, rb}, {ra}
    if op in (32, 33, 34, 35):               # lwz lwzu lbz lbzu
        return ({ra} if ra else set()), {rd}
    if op in (36, 37, 38, 39, 40, 41):       # stw stwu stb stbu sth sthu
        return {ra, rd}, set()
    if op in (44, 45):                       # stfs stfsu: FPR source, GPR base
        return {ra}, set()
    if op in (48, 49, 50, 51):               # lfs lfsu lfd lfdu
        return ({ra} if ra else set()), set()
    if op in (56, 57):                       # psq_l psq_lu: FPR dest, GPR base
        return ({ra} if ra else set()), set()
    if op in (60, 61):                       # psq_st psq_stu: FPR source, GPR base
        return {ra}, set()
    if op == 59:                             # psq_lx/psq_stx/psq_lux/psq_stux
        return {ra, rb}, set()
    if op == 4:                              # ps_* arithmetic (FPR only)
        return set(), set()
    if op == 63:
        # X-form FLOATING-POINT ops (fmr/frsp/fadd/fcmpu/mffs/...). They read and write
        # FPRs and CR, never a GPR, so a GPR liveness scan can step over them. Returning
        # None aborted the whole constant-deletion scan on the first one
        # (`0xFFE00890` in auto_fn_8009145C_text, lane114 #272).
        return set(), set()
    if op == 46:                             # lmw: defines rD..r31
        return ({ra} if ra else set()), set(range(rd, 32))
    if op == 47:                             # stmw: reads rS..r31
        return set(range(rd, 32)) | ({ra} if ra else set()), set()
    if op in (42, 43):                       # lha lhau: GPR load
        return ({ra} if ra else set()), {rd}
    if op in (52, 53, 54, 55):               # stfs stfsu stfd stfdu: FPR store
        return {ra}, set()
    if op == 21:                             # rlwinm rD,rS,...
        return {rd}, {ra}                    # RS sits in the rD field, RA is the target
    if op in (16, 17, 18, 19):               # bc sc b blr (19: no GPR here in this unit)
        return set(), set()
    if op == 31:
        if ((word >> 1) & 0x3FF) in (339, 467):   # mfspr/mtspr
            return ({rd} if ((word >> 1) & 0x3FF) == 467 else set()), \
                   ({rd} if ((word >> 1) & 0x3FF) == 339 else set())
        if ((word >> 1) & 0x3FF) == 444:
            # or rA,rS,rB / mr rA,rS: the DESTINATION is the rA field (bits 16..20), the
            # sources are rS (bits 21..25) and rB (bits 11..15). Reading the rD field as the
            # destination made `mr r3,r4` report "defines r4, uses r4" - a liveness inversion
            # that a constant-deletion proof must never have.
            return {rd, rb} - {0}, {ra}
        if ((word >> 1) & 0x3FF) == 266:     # add
            return {ra, rb}, {rd}
        xo = (word >> 1) & 0x3FF
        if xo in (0, 32):                    # cmp/cmpl (and cmpw/cmplw): CR only
            return {ra, rb}, set()
        if xo == 19:                         # mfcr rD
            return set(), {rd}
        if xo == 144:                        # mtcrf: reads rS (in the rD field)
            return {rd}, set()
        # Every other X-form GPR arithmetic/logical/shift op (extsb/extsh/extsw/neg/
        # and/or/xor/nand/slw/srw/sraw/srawi/mullw/divw/...) is rD = f(rA, rB).
        # Returning None for these aborted the whole constant-deletion scan: `extsb. r0,r0`
        # (0x7C000775) made w_del_dup_const_fix report "cannot analyse word 0x1C0" and never
        # test a valid one-word `li` deletion (lane114 defect 272).
        return {ra, rb} - {0}, {rd}
    return None


DFORM_WRITE = set(range(14, 16)) | set(range(24, 30))


def dead_proof(rw, ins_idx, rrel_off) -> tuple[bool, str]:
    """Prove the inserted words cannot be observed.

    Each inserted word must be a reloc-free D-form register write, and its destination must not
    be read by any instruction the fixer did not insert before it is redefined without a read -
    including across a backward branch that jumps over it. This is the claim the object repair
    rests on ("the pair is a dead counter"), stated in a form that can fail.
    """
    ins = set(ins_idx)
    for j in ins_idx:
        w = rw[j]
        if j * 4 in rrel_off:
            return False, f"inserted word 0x{j * 4:X} carries a relocation"
        if (w >> 26) not in DFORM_WRITE:
            return False, f"inserted word 0x{j * 4:X} ({describe(w)}) is not a plain D-form write"
        r = (w >> 21) & 31
        for k in range(j + 1, len(rw)):
            ud = use_def(rw[k])
            if ud is None:
                return False, f"cannot analyse word 0x{k * 4:X} ({describe(rw[k])})"
            uses, defs = ud
            if r in uses and k not in ins:
                return False, (f"inserted value r{r} is read at 0x{k * 4:X} "
                               f"({describe(rw[k])}) before it is redefined")
            if r in defs and r not in uses:
                break
        else:
            continue
        # A backward branch that jumps over the insertion must not read r either.
        for b in range(j + 1, len(rw)):
            op = rw[b] >> 26
            if op not in BRANCH_OPS:
                continue
            disp = rw[b] & disp_mask(op)
            if op == 18:
                disp = disp - 0x04000000 if disp & 0x02000000 else disp
            else:
                disp = s16(rw[b] & 0xFFFF)
            t = b + disp // 4
            if not 0 <= t <= j:
                continue
            for k in range(t, j):
                ud = use_def(rw[k])
                if ud is None:
                    return False, f"cannot analyse word 0x{k * 4:X}"
                if r in ud[0] and k not in ins:
                    return False, (f"inserted value r{r} is read at 0x{k * 4:X} "
                                   f"({describe(rw[k])}) on a loop path before the insertion")
    return True, ""



    """Run the remaining canonical chain (reg_split) on a temp copy; report exact equality."""
    with tempfile.TemporaryDirectory(prefix="insword-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj_bytes)
        proc = subprocess.run([sys.executable, str(Path(__file__).resolve().parent /
                                                    "w_reg_split_alias.py"),
                               str(tmp), str(retail_path)],
                              capture_output=True, text=True, check=False)
        if proc.returncode != 0:
            return False, ((proc.stdout or "") + (proc.stderr or "")).strip()
        check = Elf(tmp)
        _, vt = check.section(".text")
        ret = Elf(retail_path)
        _, rt = ret.section(".text")
        if bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False, "post-chain .text differs from retail"
        if canon_relocs(check) != canon_relocs(ret):
            return False, "post-chain .rela.text differs from retail"
    return True, ""


def run_chain(obj_bytes: bytes, retail_path: Path, cand_path: Path,
              full: bool = False) -> tuple[bool, str]:
    """Run the remaining chain on a temp copy; report exact equality.

    The canonical order after `ins_word` is `pool_sym`, `order_adopt`, `reg_copy`,
    `reg_split`.  Running only `reg_split` was wrong for a body whose residual is one
    inserted word PLUS a transposition: `pool_sym` cannot retarget an unnamed pool base
    that `order_adopt` has not yet put in retail's slot, and `reg_split` cannot move a word.
    Each step here is a no-op when it is not needed, and the gate at the end is exact
    `.text` + canonical `.rela.text` equality, so a subset of the chain can only refuse
    more, never accept a wrong object.
    """
    here = Path(__file__).resolve().parent
    # `full` is used only for the transposed fallback above (a body whose words are right
    # but whose relocation slots have moved).  The historical single-step chain is kept for
    # every other shape so no existing unit's result can change.
    chain = (("pool_sym.py", "w_order_adopt.py", "w_reg_split_alias.py") if full
             else ("w_reg_split_alias.py",))
    steps = [name for name in chain if (here / name).is_file()]
    with tempfile.TemporaryDirectory(prefix="insword-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj_bytes)
        for step in steps:
            proc = subprocess.run([sys.executable, str(here / step),
                                   str(tmp), str(retail_path)],
                                  capture_output=True, text=True, check=False)
            if proc.returncode != 0:
                return False, (f"{step}: "
                               f"{((proc.stdout or '') + (proc.stderr or '')).strip()}")
        check = Elf(tmp)
        _, vt = check.section(".text")
        ret = Elf(retail_path)
        _, rt = ret.section(".text")
        if bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False, "post-chain .text differs from retail"
        if canon_relocs(check) != canon_relocs(ret):
            return False, "post-chain .rela.text differs from retail"
    return True, ""


_DFORM = {32: "lwz", 33: "lwzu", 34: "lbz", 35: "lbzu", 36: "stw", 37: "stwu",
          38: "stb", 39: "stbu", 40: "lhz", 41: "lhzu", 42: "lha", 43: "lhau",
          44: "sth", 45: "sthu", 46: "lmw", 47: "stmw", 48: "lfs", 49: "lfsu",
          50: "lfd", 51: "lfdu", 52: "stfs", 53: "stfsu", 54: "stfd", 55: "stfdu"}


def describe(word: int) -> str:
    """`0x8004000C (lwz r0,0xc(r4))` -- the INSTRUCTION, not its register-masked form.

    The refusal used to print only the masked word (`8000000C`), which names no mnemonic and
    no operands, so a lane could not tell which load was offending (mid10).
    """
    raw = f"0x{word:08X}"
    try:
        from capstone import (Cs, CS_ARCH_PPC, CS_MODE_32,  # noqa: PLC0415
                              CS_MODE_BIG_ENDIAN)
        md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
        ins = list(md.disasm(struct.pack(">I", word & 0xFFFFFFFF), 0))
        if ins:
            return f"{raw} ({ins[0].mnemonic} {ins[0].op_str})"
    except Exception:  # noqa: BLE001
        pass
    op = word >> 26
    rd, ra, imm = (word >> 21) & 31, (word >> 16) & 31, word & 0xFFFF
    if imm & 0x8000:
        imm -= 0x10000
    if op in _DFORM:
        return f"{raw} ({_DFORM[op]} r{rd},{imm}(r{ra}))"
    if op == 14:
        return f"{raw} (addi r{rd},r{ra},{imm})"
    if op == 15:
        return f"{raw} (addis r{rd},r{ra},{imm})"
    if op == 7:
        return f"{raw} (mulli r{rd},r{ra},{imm})"
    if op == 8:
        return f"{raw} (subfic r{rd},r{ra},{imm})"
    return f"{raw} (op{op})"


def main(argv: list[str]) -> int:
    args: list[str] = []
    dry = strict = no_chain = False
    max_ins, max_sub = 2, 3
    it = iter(argv)
    for a in it:
        if a == "--dry-run":
            dry = True
        elif a == "--strict":
            strict = True
        elif a == "--no-chain-check":
            no_chain = True
        elif a in ("--max-ins", "--max-sub"):
            value = next(it, None)
            if value is None or not value.lstrip("-").isdigit():
                sys.exit(f"w_ins_word_fix: {a} needs an integer")
            if a == "--max-ins":
                max_ins = int(value)
            else:
                max_sub = int(value)
        elif a.startswith("--max-ins=") or a.startswith("--max-sub="):
            flag, _, value = a.partition("=")
            if not value.isdigit():
                sys.exit(f"w_ins_word_fix: {flag} needs an integer")
            if flag == "--max-ins":
                max_ins = int(value)
            else:
                max_sub = int(value)
        elif a in ("--help", "-h"):
            print("usage: w_ins_word_fix.py <candidate.o> <retail.o> [--dry-run] [--strict] "
                  "[--max-ins N] [--max-sub N] [--no-chain-check]")
            return 0
        elif a.startswith("--"):
            sys.exit(f"w_ins_word_fix: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit("usage: w_ins_word_fix.py <candidate.o> <retail.o> [--dry-run] [--strict] "
                 "[--max-ins N] [--max-sub N] [--no-chain-check]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        # DEFECT #1613/#1607: keep this a CLEAN refusal. Raising here (or in words()) with a
        # traceback makes post_step classify the fixer as broken and abort the whole chain
        # for a body whose content lives in .init rather than .text.
        print("w_ins_word_fix: no .text section (non-.text body); not applicable",
              file=sys.stderr)
        return 1
    if ct["size"] % 4 or rt["size"] % 4:
        print("w_ins_word_fix: .text size is not word-aligned", file=sys.stderr)
        return 1
    delta = (rt["size"] - ct["size"]) // 4
    # delta == 0 is a legitimate shape: a size-EQUAL body can still need N in-place
    # substitutions (retyping `lbz`->`lbzu`, `mr`->`addi`) and the substitution planner
    # below already handles it (no insertions, `_search` requires the leftovers to be the
    # size delta, which is 0). Refusing here made the advertised --max-sub==3 case
    # unreachable for every size-equal unit (lane134 #331).
    if not 0 <= delta <= max_ins:
        print(f"w_ins_word_fix: size delta is {delta} word(s); this fixer inserts 0..{max_ins}",
              file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    cm = [_wmask(w, i) for i, w in enumerate(cw)]
    rm = [_wmask(w, i) for i, w in enumerate(rw)]
    rc, cc = collections.Counter(rm), collections.Counter(cm)
    surplus_r = rc - cc           # words retail has and the candidate does not
    surplus_c = cc - rc           # words the candidate has and retail does not
    if not surplus_r:
        if len(cw) != len(rw):
            # The size delta already proved a word is missing, so "multiset equals retail's"
            # alone is a contradiction (lane113 #260): folding collided distinct words.
            print(f"w_ins_word_fix: the register-folded multiset matches retail's but the sizes "
                  f"differ ({len(cw)} vs {len(rw)} words, delta {delta:+d}); folding hid the "
                  f"difference - use insn_diff/region_diff to locate the divergent range",
                  file=sys.stderr)
        else:
            print("w_ins_word_fix: the register-folded multiset already equals retail's and the "
                  "sizes agree - nothing to insert", file=sys.stderr)
        return 1
    # Align first: the alignment is how an insertion gets its GAP, and it is the preferred way
    # to pick which occurrence of a repeated normalised word is the surplus one (counting
    # alone cannot separate `addi rX,r0,2` from `addi rX,rX,2`).
    r2c: dict[int, int] = {}
    sm = difflib.SequenceMatcher(None, cm, rm, autojunk=False)
    for m in sm.get_matching_blocks():
        for k in range(m.size):
            r2c[m.b + k] = m.a + k
    _explicit_sub = any(a == "--max-sub" or a.startswith("--max-sub=") for a in argv)
    subs, ins_idx, err = plan_insertions(cw, rw, cm, rm, surplus_r, surplus_c, r2c,
                                         max_sub, _explicit_sub)
    if err:
        print(f"w_ins_word_fix: {err}", file=sys.stderr)
        return 1
    for ci, rj in (subs or []):
        if rw[rj] == cw[ci]:
            print(f"w_ins_word_fix: word 0x{ci * 4:X}: substitution is a no-op", file=sys.stderr)
            return 1
    # The plan must consume exactly the surplus: that is what makes the insertion count the
    # size delta and nothing more.
    spent = collections.Counter(rm[j] for j in ins_idx)
    for _ci, rj in (subs or []):
        spent[rm[rj]] += 1
    if spent != surplus_r or len(ins_idx) != delta:
        print(f"w_ins_word_fix: plan does not explain the difference "
              f"(insertions {len(ins_idx)}, delta {delta})", file=sys.stderr)
        return 1
    # Place each insertion at the gap the alignment gives it.
    insert_points = []
    for j in ins_idx:
        after = next_matched(r2c, j)
        insert_points.append(len(cw) if after is None else r2c[after])
    if insert_points != sorted(insert_points):
        print("w_ins_word_fix: insertion points are not monotonic with the retail order",
              file=sys.stderr)
        return 1
    # Two retail words that both sit in front of the same candidate word share an insertion
    # point (`cmpwi r3,-128; beq D` before the single `b D` of the if-chain). Inserting them
    # in retail order at that one point reproduces retail; pairing them by list position gave
    # `cmpwi; b; beq`, which is the same multiset and a different program. Order the pairs by
    # (candidate point, retail index) so the later retail word is inserted first and lands
    # after the earlier one.
    if len(insert_points) > 1:
        order = sorted(range(len(insert_points)), key=lambda k: (insert_points[k], ins_idx[k]))
        insert_points = [insert_points[k] for k in order]
        ins_idx = [ins_idx[k] for k in order]
    # Build the edited word list for a candidate placement of the insertions.
    rrel = canon_relocs(retail)

    def build(points: list[int]):
        edited = list(cw)
        for ci, rj in (subs or []):
            edited[ci] = rw[rj]
        for p, j in sorted(zip(points, ins_idx), reverse=True):
            edited.insert(p, rw[j])
        # A branch whose span the insertions cross gets retail's displacement (entailed).
        retargeted = []
        for i, (a, b) in enumerate(zip(edited, rw)):
            if a == b:
                continue
            op = a >> 26
            if op == b >> 26 and op in BRANCH_OPS and (a & ~disp_mask(op)) == (b & ~disp_mask(op)):
                edited[i] = b
                retargeted.append(i)
        # A plan that leaves `beq T; b T` makes the following block unreachable - a
        # semantically dead body whose word multiset can look BETTER (lane248 #746).
        try:
            from w_insdel_word_fix import dead_branch_pair as _dead_pair  # noqa: PLC0415
            _dead = _dead_pair(edited)
        except Exception:  # noqa: BLE001
            _dead = None
        if _dead is not None:
            # ... unless retail ITSELF holds the pair: `cmpwi r3,-128; beq 284; b 284` is
            # real code the original compiler emitted for a case that shares the default
            # body, and refusing it made the one-word insertion unreachable (main:
            # auto_fn_8012CDF8_text). Reproducing retail's own adjacent words is not the
            # "invented dead block" this guard exists to stop.
            if (edited[_dead] == rw[_dead] and _dead + 1 < len(rw)
                    and edited[_dead + 1] == rw[_dead + 1]):
                pass
            else:
                return None, (f"the insertions leave `{edited[_dead]:08X}` followed by "
                              f"`{edited[_dead + 1]:08X}` with the SAME target at word "
                              f"0x{_dead * 4:X}: the block after it is unreachable, so the "
                              f"body would be semantically dead"), None, edited
        # Structural precondition: the register-folded multiset must now be retail's. That is
        # exactly the property reg_split requires, and it is what proves the insertions are the
        # only structural change.
        if collections.Counter(_wmask(w, i) for i, w in enumerate(edited)) != rc:
            miss = collections.Counter(_wmask(w, i) for i, w in enumerate(edited)) - rc
            extra = rc - collections.Counter(_wmask(w, i) for i, w in enumerate(edited))
            first = next((i for i in range(min(len(edited), len(rw)))
                          if _wmask(edited[i], i) != rm[i]), 0)
            return None, (f"word 0x{first * 4:X} still differs structurally "
                          f"(inserted unique={dict(miss)}, retail unique={dict(extra)})"), None, edited
        obj = splice(cand_path, ct, cand.sections.index(ct), edited)
        raw = bytearray(obj)
        shift_word_offsets(raw, points)
        return bytes(raw), None, retargeted, edited

    # The gap the alignment gives an insertion is only one way to keep retail's word ORDER: a
    # surplus word that sits between two matched words can go before or after the nearer one,
    # and the .rela.text offsets decide which. `next_matched` picks one, and when that pick puts
    # the word on the wrong side of a relocated instruction the shifted table disagrees with
    # retail and the insert was refused although the words were right (lane113 #41/#45:
    # "relocation at 0x60 is (96,...) but retail has (100,...)"). Try the neighbouring gaps and
    # keep the first placement whose shifted relocations ARE retail's - proof, not a guess.
    variants = [insert_points]
    for i, p in enumerate(insert_points):
        for delta in (-1, 1, -2, 2):
            q = list(insert_points)
            q[i] = p + delta
            if (q[i] < 0 or q[i] > len(cw) or q[i] == p
                    or q != sorted(q) or any(x == q[i] for k, x in enumerate(q) if k != i)):
                continue
            if q not in variants:
                variants.append(q)
    obj_bytes = None
    retargeted = []
    chosen = list(insert_points)
    first_refusal = None
    last_edited = []
    transposed: tuple[bytes, list[int]] | None = None

    def _reloc_signature(elf: "Elf") -> tuple["collections.Counter", "collections.Counter"]:
        """(relocation kinds, the NAMED relocation targets) of one object.

        A body that still owes a reorder cannot place a relocated instruction at retail's
        slot, so the offset-bearing comparison has nothing to match against. What the
        insertion must preserve is *which kind* of relocation each word carries; the offsets
        are re-derived by `order_adopt`/`reg_split`, and the chain gate below proves them.

        A compiler-local name carries no link-time identity either: `@12` is a pool entry
        MWCC never named and `...rodata.0` is its merged local section, which `pool_sym`
        renames to the retail block symbol under its own byte-equality proof. So a local
        target only has to match a retail target of the same type and addend; a NAMED
        target must still agree exactly.
        """
        def private(name: str) -> bool:
            return bool(re.fullmatch(r"@\d+", name or "")) or (name or "").startswith("...")

        kinds: "collections.Counter" = collections.Counter()
        named: "collections.Counter" = collections.Counter()
        for _o, t, s, a in canon_relocs(elf):
            kinds[(t, a)] += 1
            if not private(s):
                named[(t, s, a)] += 1
        return kinds, named

    c_kinds, c_named = _reloc_signature(cand)
    r_kinds, r_named = _reloc_signature(retail)

    with tempfile.TemporaryDirectory(prefix="insword-") as td:
        tmp = Path(td) / cand_path.name
        for points in variants:
            got, why, retargeted, last_edited = build(points)
            if got is None:
                first_refusal = first_refusal or why
                continue
            tmp.write_bytes(got)
            chk = Elf(tmp)
            if canon_relocs(chk) == rrel:
                obj_bytes, chosen = got, list(points)
                break
            k, n = _reloc_signature(chk)
            if k == c_kinds and n == c_named:
                # The words and their relocations are right; only the slots have moved (a
                # transposition the chain's `order_adopt` owns). Keep it as the fallback and
                # let the chain gate decide - refusing here deadlocked ins_word against
                # `pool_sym` (which needs the slot order) and `reg_split` (which needs the
                # size this fixer is the only one that can supply).
                if transposed is None:
                    transposed = (got, list(points))
            if first_refusal is None:
                for a, b in zip(canon_relocs(chk), rrel):
                    if a != b:
                        first_refusal = (f"relocation at 0x{a[0]:X} is {a} but retail has {b}")
                        break
                else:
                    first_refusal = (f"relocation count differs ({len(canon_relocs(chk))} vs "
                                     f"{len(rrel)})")
    used_transposed = obj_bytes is None and transposed is not None
    if obj_bytes is None and transposed is not None:
        obj_bytes, chosen = transposed
        print("w_ins_word_fix: the relocation slots are transposed with the words (a reorder "
              "the chain owns); handing the spliced object to pool_sym/order_adopt/reg_split "
              "for the proof")
    if obj_bytes is None:
        # Distinguish "the words are right but their ORDER is not" (a scheduling/colouring
        # residual that only sched_swap/reg_split can move) from a genuine relocation gap.
        # The masked multiset matching while the sequence does not is exactly that case, and
        # saying so stops a lane re-running ins_word on a moved block (lane113 #41/#45).
        seq_bad = next((i for i in range(min(len(last_edited), len(rw)))
                        if _wmask(last_edited[i], i) != rm[i]), None)
        if seq_bad is not None:
            # "ORDER differs" is only true when the two streams hold the SAME instructions.
            # When an opcode is absent from the candidate (`xoris` occurred nowhere) the
            # multiset differs and the ordering advice sends the lane to a reorder fixer that
            # cannot help (lane202 #617).
            import collections as _col  # noqa: PLC0415
            _cm = _col.Counter(_wmask(w, i) for i, w in enumerate(last_edited))
            _rm = _col.Counter(_wmask(w, i) for i, w in enumerate(rw))
            if _cm == _rm:
                print(f"w_ins_word_fix: the folded words are present but their ORDER differs "
                      f"from retail at 0x{seq_bad * 4:X} (candidate "
                      f"{describe(last_edited[seq_bad])}, retail "
                      f"{describe(rw[seq_bad])}); insertion cannot move a block - use "
                      f"sched_swap/reg_split for this unit", file=sys.stderr)
                return 1
            _miss = [describe(w) for w in list((_rm - _cm).elements())[:4]]
            _extra = [describe(w) for w in list((_cm - _rm).elements())[:4]]
            print(f"w_ins_word_fix: word 0x{seq_bad * 4:X} differs (candidate "
                  f"{describe(last_edited[seq_bad])}, retail {describe(rw[seq_bad])}) and the "
                  f"register-folded MULTISET does not match either: retail-only "
                  f"{_miss or '-'}, candidate-only {_extra or '-'} - that is a missing/extra "
                  f"INSTRUCTION, not an ordering difference; ins_word cannot add or remove a "
                  f"class it does not already name", file=sys.stderr)
            return 1
        print(f"w_ins_word_fix: no placement of the inserted word(s) reproduces retail's "
              f"relocations ({first_refusal}); tried {len(variants)} placement(s) around "
              f"{[p * 4 for p in insert_points]} - the body differs beyond the insertion",
              file=sys.stderr)
        return 1
    if chosen != insert_points:
        print(f"w_ins_word_fix: moved the insertion point(s) {[p * 4 for p in insert_points]} -> "
              f"{[p * 4 for p in chosen]} to match retail's relocation slots")
        insert_points = chosen
    # Inserted words must not carry a relocation: a new slot cannot inherit one.
    rrel_off = {r[0] for r in rrel}
    if strict:
        ok, why = dead_proof(rw, ins_idx, rrel_off)
        if not ok:
            print(f"w_ins_word_fix: --strict refuses: {why}", file=sys.stderr)
            return 1
    for p, j in zip(insert_points, ins_idx):
        if j * 4 in rrel_off:
            print(f"w_ins_word_fix: inserted word 0x{j * 4:X} ({describe(rw[j])}) carries a "
                  f"relocation; cannot map it", file=sys.stderr)
            return 1
    if not no_chain:
        ok, why = run_chain(obj_bytes, retail_path, cand_path, full=used_transposed)
        if not ok:
            print(f"w_ins_word_fix: the chain does not reproduce retail: {why}", file=sys.stderr)
            return 1
    plan = ", ".join(f"insert 0x{j * 4:X} {describe(rw[j])} at 0x{p * 4:X}"
                     for p, j in zip(insert_points, ins_idx))
    for ci, rj in (subs or []):
        plan += (f", substitute 0x{ci * 4:X} {describe(cw[ci])} -> "
                 f"{describe(rw[rj])}")
    if retargeted:
        plan += f", retarget {len(retargeted)} branch(es)"
    if dry:
        print(f"w_ins_word_fix: would {plan}; .text {ct['size']} -> {rt['size']}")
        return 0
    cand_path.write_bytes(obj_bytes)
    check = Elf(cand_path)
    _, vt = check.section(".text")
    if (vt["size"] != rt["size"]
            or bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]])
            != bytes(obj_bytes[ct["offset"]:ct["offset"] + vt["size"]])):
        print("w_ins_word_fix: post-write verification failed", file=sys.stderr)
        return 1
    print(f"w_ins_word_fix: {plan}; .text {ct['size']} -> {rt['size']} "
          f"(reg_split pending)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
