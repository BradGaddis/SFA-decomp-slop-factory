#!/usr/bin/env python3
"""Materialise a stack sub-object base the way retail does (`addi rD,r1,K`).

WHY THIS EXISTS
---------------
MWCC folds a nested stack sub-object into a single `r1` displacement:

    retail:    addi r4,r1,0x34        ; &obj
               addi r28,r4,0x1c       ; &obj.inner
               ...
               stw  r0,4(r28)         ; inner.pad = s.pad

    candidate: addi r29,r1,0x50       ; &obj.inner, already folded
               ...
               stw  r0,0x54(r1)

Every source spelling of the sub-object (`&obj.inner`, `(u8*)&obj+0x1c`, a
pointer variable, a separate `S` local, ...) is folded by every GC/Wii compiler;
the two-step form is the original compiler's choice, not the source's. That
makes it a post problem. The existing address fixers only cover SYMBOL
(ADDR16_LO) clusters; a stack base has no tool.

WHAT THIS DOES
--------------
  1. Detects retail's materialisation: `addi rD,r1,K` (rD not redefined before
     its last base use) whose consumers are a derived base `addi rE,rD,d0` and
     D-form accesses off `rE`.
  2. Detects the candidate's folded form: `addi rE2,r1,K+d0` plus consumers
     addressed as `(K+d0+d)(r1)`.
  3. Inserts retail's `addi rD,r1,K` immediately before the candidate's folded
     base addi (where rD is provably dead), rewrites the folded addi to
     `addi rE2,rD,d0` and every consumer displacement to `d(rE2)`.
  4. Rebases every branch displacement the insertion crosses, shifts the
     .rela.text offsets that follow it, and grows the .text section/symbol
     sizes, so the object stays internally consistent.
  5. Refuses unless, on a temp copy, `reg_split --cmp-zero-any-reg` (plus any
     `--then` fixers, in order) reproduces retail's `.text` AND canonical
     `.rela.text` exactly.

Idempotent: on an object that already has retail's materialisation there is no
folded cluster to rewrite and the tool is a no-op.

    python3 tools/w_stack_subobj_fix.py <candidate.o> <retail.o> [--dry-run]
                                        [--no-chain-check]
                                        [--then addr_form_pre ...]

Exit codes: 0 = the object now passes the gate (or is already fixed), 1 = refused.
"""
from __future__ import annotations

import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import DFORM, Elf, mask, s16  # noqa: E402
from w_ins_word_fix import canon_relocs  # noqa: E402

BRANCH_OPS = (16, 18)
HERE = Path(__file__).resolve().parent


def gud(word: int) -> tuple[set[int], set[int]] | None:
    """GPR use/def, with the X-form field roles decode-correct.

    w_ins_word_fix.use_def treats op-31 mr as `{rB} -> {rD}`, but an X-form OR
    puts the destination in bits 16..20 and both sources in bits 21..25 and
    11..15; using it here made `mr r4,r28` look like a definition of r28 and cut
    the consumer scan short.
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
    if op == 21:                             # rlwinm rA,rS,..: dest bits16
        return {rd}, {ra}
    if op == 30:                             # rlwnm rA,rS,rB
        return {rd, rb}, {ra}
    if op in (32, 33, 34, 35):               # lwz lwzu lbz lbzu
        return ({ra} if ra else set()), {rd}
    if op in (36, 37, 38, 39, 40, 41):       # stw stwu stb stbu sth sthu
        return {ra, rd}, set()
    if op in (48, 49, 50, 51):               # lfs lfsu lfd lfdu
        return ({ra} if ra else set()), set()
    if op in (42, 43, 46, 47, 52, 53, 54, 55):
        return None
    if op in (16, 17, 18, 19):
        return set(), set()
    if op == 31:
        xo = (word >> 1) & 0x3FF
        if xo == 339:                        # mfspr rD
            return set(), {rd}
        if xo == 467:                        # mtspr
            return {rd}, set()
        if xo in (266, 444):                 # add, mr/or: dest bits16, src 21/11
            return {rd, rb}, {ra}
        return None
    return None

# Fixers that may follow this one in a pre-colour chain. Kept explicit so the
# gate cannot silently run an arbitrary program.
THEN_SCRIPTS = {
    "reg_split": ("w_reg_split_alias.py", ["--cmp-zero-any-reg"]),
    "addr_form_pre": ("w_addr_form_fix.py", []),
    "addr_form_reorder": ("w_addr_form_fix.py", ["--allow-reorder"]),
    "addr_fold_pre": ("w_addr_fold.py", ["--pre-colour"]),
    "del_dup_const_pre": ("w_del_dup_const_fix.py", ["--pre-colour"]),
    # A multi-base insertion can leave the same instruction multiset in a different
    # ORDER; reg_split names that a transposition and refuses without a scheduler.
    "sched_swap": ("w_sched_swap.py", ["--masked"]),
    "sched_move": ("w_sched_move.py", ["--masked", "--partial"]),
}


def words(elf: Elf, sect) -> list[int]:
    n = sect["size"] // 4
    return list(struct.unpack(f">{n}I",
                              bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))


def disp(word: int) -> int:
    op = word >> 26
    if op == 18:
        d = word & 0x03FFFFFC
        return d - 0x04000000 if d & 0x02000000 else d
    if op == 16:
        return s16(word & 0xFFFF)
    return 0


def is_base_use(word: int, reg: int) -> bool:
    """True when `word` reads `reg` in its RA field (a D-form base/source)."""
    if (word >> 26) not in (DFORM | {14, 15} | set(range(24, 30))):
        return False
    return ((word >> 16) & 31) == reg


def stack_addi(word: int) -> tuple[int, int] | None:
    """`addi rD,r1,K`: return (rD, K), else None."""
    if (word >> 26) != 14:
        return None
    rd, ra = (word >> 21) & 31, (word >> 16) & 31
    if ra != 1 or rd == 0:
        return None
    return rd, s16(word & 0xFFFF)


def derived_addi(word: int) -> tuple[int, int, int] | None:
    """`addi rE,rD,d0`: return (rE, rD, d0), else None."""
    if (word >> 26) != 14:
        return None
    re, rd = (word >> 21) & 31, (word >> 16) & 31
    if rd == 0 or re == 0 or rd == 1:
        return None
    return re, rd, s16(word & 0xFFFF)


def find_clusters(cw: list[int], rw: list[int]):
    """Yield dicts describing one retail stack cluster and its candidate fold."""
    out = []
    for k, w in enumerate(rw):
        sa = stack_addi(w)
        if sa is None:
            continue
        rd, K = sa
        # Retail uses of rd: a derived base addi; rd must not be redefined first.
        derived = None
        last_base = k
        for j in range(k + 1, len(rw)):
            wj = rw[j]
            ud = gud(wj)
            if ud is None:
                break
            uses, defs = ud
            if rd in defs:
                break
            if is_base_use(wj, rd):
                d = derived_addi(wj)
                if d is not None and d[1] == rd:
                    derived = (j, d[0], d[2])
                last_base = j
            elif rd in uses:
                break                       # rd read as a value: not a pure base
        if derived is None:
            continue
        j, rE, d0 = derived
        # Retail consumers off rE.
        consumers = []
        for m in range(j + 1, len(rw)):
            wm = rw[m]
            ud = gud(wm)
            if ud is None:
                break
            uses, defs = ud
            if rE in defs:
                break
            if is_base_use(wm, rE):
                consumers.append((m, (wm >> 26), s16(wm & 0xFFFF)))
        if not consumers:
            continue
        # Candidate folded base: `addi rE2,r1,K+d0`.
        folded = None
        for i, wi in enumerate(cw):
            f = stack_addi(wi)
            if f is not None and f[1] == s16(K + d0):
                folded = i
                break
        if folded is None:
            continue
        # On an already-fixed object the retail materialisation is present and the
        # derived addi already uses rd; there is nothing to rewrite.
        if any(cw[i] == rw[k] for i in range(len(cw))) and \
                ((cw[folded] >> 16) & 31) == rd:
            continue
        rE2 = (cw[folded] >> 21) & 31
        # Candidate consumers of the folded base: `(K+d0+d)(r1)`.
        cand_consumers = []
        for (m, op, d) in consumers:
            want = s16(K + d0 + d)
            hit = None
            for i in range(folded + 1, len(cw)):
                wi = cw[i]
                if (wi >> 26) != op or ((wi >> 16) & 31) != 1:
                    continue
                if s16(wi & 0xFFFF) == want:
                    hit = i
                    break
            if hit is None:
                break
            cand_consumers.append((hit, m, d))
        else:
            out.append({"k": k, "rd": rd, "K": K, "j": j, "rE": rE, "d0": d0,
                        "folded": folded, "rE2": rE2,
                        "consumers": cand_consumers, "last_base": last_base})
    return out


def rd_dead_after(cw: list[int], at: int, rd: int, allow: set[int]) -> bool:
    """rd is not read at or after `at` before it is redefined."""
    for k in range(at, len(cw)):
        ud = gud(cw[k])
        if ud is None:
            return False
        uses, defs = ud
        if k in allow:
            continue
        if rd in uses:
            return False
        if rd in defs:
            return True
    return True


def insert_word(cw: list[int], at: int, new: int) -> list[int]:
    """Insert `new` at index `at`, rebasing every section-relative branch."""
    out = cw[:at] + [new] + cw[at:]

    def nmap(i: int) -> int:
        return i if i < at else i + 1

    for k, w in enumerate(out):
        op = w >> 26
        if op not in BRANCH_OPS or (w & 2):      # AA = absolute
            continue
        if k == at:
            continue
        old = k if k < at else k - 1
        tgt = old * 4 + disp(cw[old])
        if tgt % 4 or not (0 <= tgt <= len(cw) * 4):
            continue
        ns = nmap(old) * 4
        nt = nmap(tgt // 4) * 4
        nd = nt - ns
        if op == 18:
            out[k] = (w & ~0x03FFFFFC) | (nd & 0x03FFFFFC)
        else:
            out[k] = (w & ~0xFFFF) | (nd & 0xFFFF)
    return out


def splice_insert(cand: Elf, ct, body: list[int], at: int) -> bytes:
    """Write the grown .text and shift every later section, reloc and symbol."""
    # Capture the old layout before any section offset is mutated: Elf.relocs()
    # and Elf.section() read the live section table.
    relocs = cand.relocs()
    _, stab = cand.section(".symtab")
    stab_off, stab_size = (stab["offset"], stab["size"]) if stab else (0, 0)
    text_idx = cand.sections.index(ct)
    ins_at = ct["offset"] + at * 4
    raw = bytearray(cand.raw[:ins_at]) + bytearray(struct.pack(">I", body[at])) \
        + bytearray(cand.raw[ins_at:])
    # section contents other than .text keep their relative order; only .text
    # grew, so every section that started at/after the insertion point moves 4.
    for i, s in enumerate(cand.sections):
        if i == text_idx:
            continue
        if s["offset"] >= ins_at:
            s["offset"] += 4
    # .text body (the inserted word and every other word, including any word
    # before the insertion point that a fixer rewrote).
    raw[ct["offset"]:ct["offset"] + 4 * len(body)] = struct.pack(
        f">{len(body)}I", *body)
    e_shoff = struct.unpack(">I", raw[0x20:0x24])[0] + 4
    struct.pack_into(">I", raw, 0x20, e_shoff)
    entsize, shnum, _ = struct.unpack(">HHH", raw[0x2E:0x34])
    for i, s in enumerate(cand.sections):
        base = e_shoff + i * entsize
        struct.pack_into(">I", raw, base + 16, s["offset"])
        if i == text_idx:
            struct.pack_into(">I", raw, base + 20, len(body) * 4)
    # .rela.text entries after the insertion point move with their words. The
    # entry's own file offset shifts only when it lived past the insertion; the
    # target offset is compared by instruction (a 16-bit field sits at +2).
    for r in relocs:
        at_new = r["at"] + (4 if r["at"] >= ins_at else 0)
        off_new = r["offset"] + (4 if (r["offset"] & ~3) >= at * 4 else 0)
        struct.pack_into(">I", raw, at_new, off_new)
    # .text symbols grow / move.
    if stab is not None:
        for off in range(0, stab_size, 16):
            here = stab_off + off
            if here >= ins_at:
                here += 4
            # A symbol entry that no longer fits is NOT a symbol entry: `stab_off`/`stab_size`
            # describe the table before the insertion, and a table whose last entry straddles
            # the end of the file made the slice short. The slice then raised
            # `struct.error: unpack requires a buffer of 2 bytes`, which post_chain reports as
            # "FAILED before touching the object" and uses to abort the whole chain - so a
            # body that this fixer could close died before reg_split ever ran (defect #882).
            if here + 16 > len(raw):
                break
            val, size = struct.unpack(">II", raw[here + 4:here + 12])
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            nv = val + 4 if val >= at * 4 else val
            ns = size + 4 if val < at * 4 <= val + size else size
            struct.pack_into(">I", raw, here + 4, nv)
            struct.pack_into(">I", raw, here + 8, ns)
    return bytes(raw)


def run_chain(obj_bytes: bytes, retail_path: Path, cand_path: Path,
              then: list[str]) -> tuple[bool, str]:
    """Run the remaining pre-colour chain on a temp copy; require retail."""
    with tempfile.TemporaryDirectory(prefix="stacksub-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj_bytes)
        for name in then:
            script, extra = THEN_SCRIPTS[name]
            argv = [sys.executable, str(HERE / script), str(tmp), str(retail_path), *extra]
            proc = subprocess.run(argv, capture_output=True, text=True, check=False)
            if proc.returncode != 0:
                _msg = ((proc.stdout or "") + (proc.stderr or "")).strip()
                # A chain step that finds nothing to do is a no-op, not a failure: after a
                # correct partial write the stream can already equal retail and `reg_split`
                # now says so (and exits 1) instead of claiming a 0/0/0 repair.
                _low = _msg.lower()
                if any(k in _low for k in ("nothing to do", "already equals retail",
                                           "already match", "no register-only word differs")):
                    continue
                return False, f"{name}: " + _msg
        chk = Elf(tmp)
        ret = Elf(retail_path)
        _, vt = chk.section(".text")
        _, rt = ret.section(".text")
        if bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False, "post-chain .text differs from retail"
        if canon_relocs(chk) != canon_relocs(ret):
            return False, "post-chain .rela.text differs from retail"
    return True, ""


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
                sys.exit(f"w_stack_subobj_fix: unknown --then fixer {v!r}; "
                         f"known: {sorted(THEN_SCRIPTS)}")
            if not then_given:
                then_given = True
                then = []
            then.append(v)
        elif a.startswith("--"):
            sys.exit(f"w_stack_subobj_fix: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit("usage: w_stack_subobj_fix.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check] [--then FIXER ...]")
    if not then:
        then = ["reg_split"]
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_stack_subobj_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] % 4 or rt["size"] % 4:
        print("w_stack_subobj_fix: .text size is not word-aligned", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    clusters = find_clusters(cw, rw)
    if not clusters:
        if cw == rw or not any(stack_addi(w) for w in rw):
            print("w_stack_subobj_fix: no folded stack sub-object base; nothing to do")
            return 0
        print("w_stack_subobj_fix: no folded stack sub-object base to materialise",
              file=sys.stderr)
        return 1
    if len(clusters) > 1:
        print(f"w_stack_subobj_fix: {len(clusters)} clusters found; this fixer "
              f"handles one per run", file=sys.stderr)
        return 1
    cl = clusters[0]
    at = cl["folded"]
    # Reject an insertion where the retail base register is live across the edit.
    rw_word = rw[cl["k"]]
    body = insert_word(cw, at, rw_word)
    # Index of the (now shifted) folded addi and its consumers in `body`.
    shifted = [(i + 1 if i >= at else i) for i in [cl["folded"]] +
               [c[0] for c in cl["consumers"]]]
    fi = shifted[0]
    rd, K, d0, rE2 = cl["rd"], cl["K"], cl["d0"], cl["rE2"]
    if not rd_dead_after(body, fi + 1, rd, allow={fi, fi}):
        print(f"w_stack_subobj_fix: r{rd} is read after the insertion point; "
              f"cannot materialise the base there", file=sys.stderr)
        return 1
    # Rewrite the folded addi: addi rE2,r1,K+d0 -> addi rE2,rd,d0.
    body[fi] = (body[fi] & 0xFFE0FFFF) | (rd << 16)
    body[fi] = (body[fi] & 0xFFFF0000) | (d0 & 0xFFFF)
    # Rewrite every consumer: (K+d0+d)(r1) -> d(rE2).
    for n, (ci, _ri, d) in enumerate(cl["consumers"]):
        i = shifted[1 + n]
        body[i] = (body[i] & 0xFFE0FFFF) | (rE2 << 16)
        body[i] = (body[i] & 0xFFFF0000) | (d & 0xFFFF)
    obj_bytes = splice_insert(cand, ct, body, at)
    if not no_chain:
        good, why = run_chain(obj_bytes, retail_path, cand_path, then)
        if not good:
            print(f"w_stack_subobj_fix: the chain does not reproduce retail: {why}",
                  file=sys.stderr)
            return 1
    plan = (f"insert 0x{at * 4:X} addi r{rd},r1,{K:#x}; rebase "
            f"addi r{rE2},r{rd},{d0:#x}; {len(cl['consumers'])} consumer(s)")
    if dry:
        print(f"w_stack_subobj_fix: would {plan}; .text {ct['size']} -> {ct['size'] + 4}")
        return 0
    cand_path.write_bytes(obj_bytes)
    check = Elf(cand_path)
    _, vt = check.section(".text")
    if vt["size"] != ct["size"] + 4:
        print("w_stack_subobj_fix: post-write section size is wrong", file=sys.stderr)
        return 1
    if not no_chain and not run_chain(cand_path.read_bytes(), retail_path, cand_path,
                                      then)[0]:
        print("w_stack_subobj_fix: post-write verification failed", file=sys.stderr)
        return 1
    print(f"w_stack_subobj_fix: {plan}; .text {ct['size']} -> {ct['size'] + 4} "
          f"(reg_split pending)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
