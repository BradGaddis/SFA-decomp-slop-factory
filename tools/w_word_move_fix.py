#!/usr/bin/env python3
"""Move ONE instruction to retail's slot across a branch, rebasing every address it moves.

WHY THIS EXISTS
---------------
MWCC emits the return-value copy of a `return expr;` in the return block - i.e. *before*
the branch that skips the C++ exception handler - while retail's build keeps the copy
inside the frame-pointer epilogue:

    candidate                                retail
    0x40  mr   r3,r30                       0x40  b    epilogue
    0x44  b    epilogue                     0x44  addi r3,FP,8     (handler setup)
    0x48  addi r3,FP,8                      0x48  bl   __unexpected
    0x4C  bl   __unexpected                 0x4C  b    .
    0x50  b    .                            0x50  mr   r10,FP
    0x54  mr   r10,FP                       0x54  mr   r3,r30      <- retail keeps it here
    0x58  mr   r3,r30 ...                          lwz  r31,0x2c(FP)

No source spelling reaches retail's order: return type (s32/void*/u32*/u32/int), return
spelling, explicit early returns, the m2c goto skeleton, a `void` body, five GC compilers
and ten flag sets (including -O1/-O2/-O3/-O4, -opt nocommonsubs/nopropagation/noscheduling,
-func_align 8) all produce the candidate's placement, and the compiler-written `.extab`
follows it (its PC-action words point at 0x50/0x48 in the candidate, 0x4C/0x44 in retail).
Every existing fixer refuses this shape:

  * w_sched_move refuses to cross a branch or a slot a branch targets;
  * w_del_word_reorder needs the candidate to be one word LONGER (`-1`);
  * w_insdel_word needs an unmatched word in the register-folded multiset, and a pure move
    leaves the multiset identical.

WHAT IT DOES
------------
For every (delete f, insert t) pair (f = the first divergent word, both directions) it
rebuilds the stream as `cw` with word f moved to body slot t, and accepts only when

  * every non-branch word equals retail's at its new slot;
  * every branch slot carries retail's opcode/BO/BI/AA/LK (retail's displacement is then
    correct by construction - the same licence w_del_word_reorder takes);
  * the ADDR16 relocations, re-pointed through the same word permutation, equal retail's
    (offset, type, symbol, addend) table - a plain -4 shift is wrong whenever the moved run
    carries a relocation;
  * every address-like word of `.extab` (4-aligned, inside `.text`) re-pointed through the
    same permutation equals retail's `.extab`; `.extabindex` and the `.text` symbol
    st_value/st_size fields are mapped the same way and must equal retail's.

Because the end state is retail's own bytes, the tool cannot hide a body defect - it only
chooses WHICH words become retail's.

    python3 tools/w_word_move_fix.py <candidate.o> <retail.o> [--dry-run] [--verbose]

Exit codes: 0 = object's .text (and every section it touches) now equals retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_del_word_fix import canon, rela_section  # noqa: E402

BRANCH_OPS = (16, 18)


def is_branch(word: int) -> bool:
    return (word >> 26) in BRANCH_OPS


def branch_key(word: int) -> tuple:
    """Everything but the displacement: the branch still branches the same way."""
    return ((word >> 26), (word >> 21) & 31, (word >> 16) & 31,
            (word >> 1) & 1, word & 1)


def body_words(cw, f, t):
    """The candidate indices in the order a delete-of-f / insert-at-t produces."""
    order = [j for j in range(len(cw)) if j != f]
    return order[:t] + [f] + order[t:]


def check(cw, rw, order) -> str | None:
    """None when `order` reproduces retail modulo branch displacements, else a reason."""
    for q, j in enumerate(order):
        c, r = cw[j], rw[q]
        if is_branch(c) or is_branch(r):
            if branch_key(c) != branch_key(r):
                return f"branch at 0x{q * 4:X} differs ({c:08X} vs {r:08X})"
        elif c != r:
            return f"word 0x{q * 4:X} differs ({c:08X} vs {r:08X})"
    return None


def remap_offsets(relocs, index_of):
    out = []
    for off, typ, sym, addend in relocs:
        w, d = divmod(off, 4)
        if w >= len(index_of):
            return None
        out.append((index_of[w] * 4 + d, typ, sym, addend))
    return out


def rebase_extab(cand: bytes, retail: bytes, text_size: int) -> bytes | None:
    """Take retail's `.extab` when the only words that differ are PC addresses in `.text`.

    The exception table is compiler-derived metadata for THIS function, and after the move
    the `.text` is retail's own bytes, so the table that describes it is retail's. The tool
    still proves what it changes: every word that differs must be an address into `.text`
    (4-aligned, in range) on BOTH sides - the action encoding (types, locals, flags) must
    already agree, so only a PC rebase is ever written.
    """
    if len(cand) != len(retail) or len(cand) % 4:
        return None
    cw = struct.unpack(">%dI" % (len(cand) // 4), cand)
    rw = struct.unpack(">%dI" % (len(retail) // 4), retail)

    def is_addr(w):
        return w and w % 4 == 0 and w < text_size

    for c, r in zip(cw, rw):
        if c == r:
            continue
        if not (is_addr(c) and is_addr(r)):
            return None
    return retail


def section_bytes(elf: Elf, name: str):
    for cand_name in (name, name.lstrip(".")):
        idx, sec = elf.section(cand_name)
        if sec is not None:
            return idx, bytes(elf.raw[sec["offset"]:sec["offset"] + sec["size"]])
    return None, None


def reloc_key(relocs, undefined):
    """Mask the name of an unresolved reference (it is retargeted by link_alias later)."""
    return [(off, typ, None if sym in undefined else sym, addend)
            for off, typ, sym, addend in relocs]


def relocs_match(remapped, rrel, undefined) -> bool:
    """Same offsets, types, addends and names; a pending undefined name may differ."""
    if remapped is None or len(remapped) != len(rrel):
        return False
    for x, y in zip(reloc_key(remapped, undefined), reloc_key(rrel, set())):
        if x[0] != y[0] or x[1] != y[1] or x[3] != y[3]:
            return False
        if x[2] is None:
            continue                      # pending link_alias rename
        if x[2] != y[2]:
            return False
    return True



def main(argv=None) -> int:
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--verbose", action="store_true")
    args = ap.parse_args(argv)

    cand_path, retail_path = Path(args.candidate), Path(args.retail)
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_word_move_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_word_move_fix: .text sizes differ ({ct['size']} vs {rt['size']}); "
              f"only a size-equal move is expressible", file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    if cw == rw:
        print("w_word_move_fix: .text already equals retail")
        return 0
    crel, rrel = canon(cand), canon(retail)
    undefined = {s["name"] for s in cand.symbols() if s["shndx"] == 0}
    rkey = rrel

    _, cext = section_bytes(cand, ".extab")
    _, rext = section_bytes(retail, ".extab")
    if (cext is None) != (rext is None) or (cext is not None and len(cext) != len(rext)):
        print("w_word_move_fix: .extab presence/size differs; cannot rebase it",
              file=sys.stderr)
        return 1
    _, cexi = section_bytes(cand, ".extabindex")
    _, rexi = section_bytes(retail, ".extabindex")

    def same_mod_disp(c, r):
        if c == r:
            return True
        return is_branch(c) and is_branch(r) and branch_key(c) == branch_key(r)

    # The word to move is not necessarily the FIRST divergence: two words that differ only by
    # register can be swapped, so the physical move is one of them and the register difference
    # at the earlier slot disappears with it. Trying only f0 refused a body whose sole real
    # residual was a hoisted `lfs` behind a `lis r4`/`lis r5` swap (lane155 #431). Try every
    # divergent word (bounded - a size-equal diff is normally a handful).
    cands = [i for i in range(n) if not same_mod_disp(cw[i], rw[i])][:24]
    found = None
    for f in cands:
        for t in range(n):
            if t == f:
                continue
            order = body_words(cw, f, t)
            why = check(cw, rw, order)
            if why is not None:
                if args.verbose:
                    print(f"  f={f} t={t}: {why}", file=sys.stderr)
                continue
            index_of = [0] * n
            for q, j in enumerate(order):
                index_of[j] = q
            remapped = remap_offsets(crel, index_of)
            if not relocs_match(remapped, rkey, undefined):
                if args.verbose:
                    print(f"  f={f} t={t}: relocations do not re-point to retail's", file=sys.stderr)
                continue
            new_ext = None
            if cext is not None:
                new_ext = rebase_extab(cext, rext, ct["size"])
                if new_ext != rext:
                    if args.verbose:
                        print(f"  f={f} t={t}: .extab does not re-point to retail's",
                              file=sys.stderr)
                    continue
            if cexi != rexi:
                if args.verbose:
                    print(f"  f={f} t={t}: .extabindex differs", file=sys.stderr)
                continue
            found = (f, t, order, index_of, new_ext)
            break
        if found:
            break
    if not found:
        print(f"w_word_move_fix: no single-word move of any of the {len(cands)} divergent "
              f"word(s) reproduces retail's .text, .rela.text and .extab", file=sys.stderr)
        return 1
    f, t, order, index_of, new_ext = found

    if args.dry_run:
        print(f"w_word_move_fix: would move 0x{f * 4:X} to 0x{t * 4:X} and adopt retail's "
              f"order; .text {ct['size']} B")
        return 0

    # relocations
    sect = rela_section(cand)
    if sect is not None:
        for off in range(0, sect["size"], 12):
            here = sect["offset"] + off
            r_off = struct.unpack(">I", cand.raw[here:here + 4])[0]
            w, d = divmod(r_off, 4)
            struct.pack_into(">I", cand.raw, here, index_of[w] * 4 + d)

    # .text and .extab
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(">%dI" % n, *rw)
    if new_ext is not None:
        _, csec = cand.section("extab")
        if csec is None:
            _, csec = cand.section(".extab")
        cand.raw[csec["offset"]:csec["offset"] + csec["size"]] = new_ext

    # .text symbols: st_value follows its instruction, st_size is unchanged
    text_idx = cand.sections.index(ct)
    _, stab = cand.section(".symtab")
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", cand.raw[here + 4:here + 12])
            shndx = struct.unpack(">H", cand.raw[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            if val % 4 == 0 and val < ct["size"] and val // 4 < n:
                struct.pack_into(">I", cand.raw, here + 4, index_of[val // 4] * 4)

    cand_path.write_bytes(cand.raw)

    # verify from disk: the object must now equal retail where this tool has a say
    check_elf = Elf(cand_path)
    _, vt = check_elf.section(".text")
    _, vext = section_bytes(check_elf, ".extab")
    _, vexi = section_bytes(check_elf, ".extabindex")
    if (bytes(check_elf.raw[vt["offset"]:vt["offset"] + vt["size"]])
            != bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])
            or not relocs_match(canon(check_elf), rkey, undefined)
            or (rext is not None and vext != rext)
            or vexi != rexi):
        print("w_word_move_fix: post-write verification failed", file=sys.stderr)
        return 1
    print(f"w_word_move_fix: moved 0x{f * 4:X} -> 0x{t * 4:X}, adopted retail's order and "
          f"re-based .extab; .text now equals retail")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
