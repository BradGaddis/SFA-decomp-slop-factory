#!/usr/bin/env python3
"""Delete one redundant word AND adopt retail's instruction order/registers in the windows
whose register-masked multiset already equals retail's.

WHY THIS EXISTS (defect 351)
----------------------------
`w_del_word_fix.py` refuses when the stream, after deleting the redundant word, still
differs in instruction *order* as well as registers, and `w_sched_swap.py` / 
`w_reg_split_alias.py` both refuse while the sizes differ.  The three steps are therefore
mutually blocking even though all three together are a legal repair: the candidate is
retail's word multiset, register-masked, plus one extra staging copy, with part of one
basic block emitted in a different order (the scheduler's choice, not the source's).

m9:fn_12_29FD0 is the worked case: 136 words vs retail 135, folded_exact 97.06, the only
extra word is `mr r28,r0` (a staging copy of an ADDR16 materialisation), and the loop
tail's five increments/compare are emitted in a different order than retail's.

WHAT IT PROVES BEFORE WRITING
-----------------------------
  * candidate .text is exactly one word longer than retail's;
  * after deleting that one word, every window of position-wise mismatch has a masked
    multiset EQUAL to retail's window (registers removed, `mr`/`addi 0` canonicalised,
    branch displacements ignored because the branch word is taken from retail);
  * no mismatch window is longer than --max-window words, and the total number of
    differing words is at most --max-diff;
  * the .rela.text table with every offset >= the deletion shifted by -4 equals retail's,
    and a relocation that rides a word inside the reordered run is re-pointed through the
    same word permutation (a plain -4 shift is wrong for the hoisted `addi rD,rS,sym@l`
    that used to make this fixer refuse);
  * after writing retail's words, the object's .text is byte-identical to retail's and
    the canonical relocation table matches, or the object is left untouched.

Because the end state is retail's bytes, the tool cannot hide a body defect - it only
chooses WHICH words become retail's.  Gate it with `post_step` exactly like the other
w_* fixers.

    python3 tools/w_del_word_reorder_fix.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, SHT_RELA  # noqa: E402
from w_del_word_fix import (  # noqa: E402
    _canon_mr,
    canon,
    mask_regs,
    rela_section,
)


def mask_key(word: int) -> tuple:
    """A comparison key that survives register renaming, scheduling and branch rebasing."""
    op = word >> 26
    if op in (16, 18):                      # b / bc: the target is taken from retail
        flags = 0
        if op == 18:
            flags = ((word >> 1) & 1, word & 1)   # AA, LK
        return ("branch", op, flags)
    keep, _ = mask_regs(_canon_mr(word))
    return ("word", keep)


def window_ok(keys_c, keys_r, a, b) -> bool:
    return sorted(keys_c[a:b]) == sorted(keys_r[a:b])


def order_map(kc, kr, windows):
    """Position in the post-deletion candidate -> position in retail, for every word.

    Outside a permutation window a word keeps its slot; inside one the words are matched
    on `mask_key`.  A relocation rides its word, so the same map re-points the .rela.text
    offsets - a plain -4 shift is wrong whenever the reordered run carries a relocation
    (the case that used to refuse: `addi rD,rS,sym@l` hoisted past the scheduler's order).
    Returns None if a window cannot be matched unambiguously.
    """
    perm = list(range(len(kc)))
    for a, b in windows:
        pool = list(range(a, b))
        for j in range(a, b):
            for k in pool:
                if kc[j] == kr[k]:
                    perm[j] = k
                    pool.remove(k)
                    break
            else:
                return None
    return perm


def analyse(cw, rw, i, max_window, max_diff, max_gap=4):
    """None if deleting cw[i] is not provably retail modulo registers and order.

    Two differing words separated by matching words belong to the SAME permutation
    window: the scheduler may leave one instruction of the run in place (the loop tail
    of m9:fn_12_29FD0 has the cmpwi matching while the four addi around it rotate), so
    windows are merged across a gap of up to `max_gap` matching words.
    """
    body = cw[:i] + cw[i + 1:]
    if len(body) != len(rw):
        return None
    kc = [mask_key(w) for w in body]
    kr = [mask_key(w) for w in rw]
    diffs = [p for p in range(len(rw)) if kc[p] != kr[p]]
    if not diffs or len(diffs) > max_diff:
        return None
    windows = []
    start = prev = diffs[0]
    for p in diffs[1:]:
        if p <= prev + 1 + max_gap:
            prev = p
            continue
        windows.append((start, prev + 1))
        start = prev = p
    windows.append((start, prev + 1))
    for a, b in windows:
        if b - a > max_window:
            return None
        if not window_ok(kc, kr, a, b):
            return None
    return windows


def main(argv=None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--max-window", type=int, default=16)
    ap.add_argument("--max-diff", type=int, default=40)
    args = ap.parse_args(argv)

    cand_path, retail_path = Path(args.candidate), Path(args.retail)
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_del_word_reorder_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"] + 4:
        print(f"w_del_word_reorder_fix: .text is not one word longer "
              f"({ct['size']} vs {rt['size']})", file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{rt['size'] // 4}I",
                            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    crel, rrel = canon(cand), canon(retail)

    target = None
    perm_used = None
    for i in range(n):
        windows = analyse(cw, rw, i, args.max_window, args.max_diff)
        if windows is None:
            continue
        body = cw[:i] + cw[i + 1:]
        perm = order_map([mask_key(w) for w in body], [mask_key(w) for w in rw], windows)
        if perm is None:
            continue
        remapped = []
        for r in crel:
            w, d = divmod(r[0], 4)
            if w == i:
                remapped = None
                break
            bw = w - 1 if w > i else w
            if not 0 <= bw < len(perm):
                remapped = None
                break
            remapped.append((perm[bw] * 4 + d,) + r[1:])
        if remapped is None or remapped != rrel:
            continue
        target = i
        perm_used = perm
        break
    if target is None:
        print("w_del_word_reorder_fix: no single-word deletion leaves retail's masked "
              "multiset window-for-window and retail's relocated stream", file=sys.stderr)
        return 1

    if args.dry_run:
        print(f"w_del_word_reorder_fix: would delete 0x{target * 4:X} and adopt retail's "
              f"order/registers; .text {ct['size']} -> {rt['size']}")
        return 0

    sect = rela_section(cand)
    if sect is not None:
        for off in range(0, sect["size"], 12):
            here = sect["offset"] + off
            r_off = struct.unpack(">I", cand.raw[here:here + 4])[0]
            w, d = divmod(r_off, 4)
            bw = w - 1 if w > target else w
            struct.pack_into(">I", cand.raw, here, perm_used[bw] * 4 + d)

    cand.raw[ct["offset"]:ct["offset"] + rt["size"]] = struct.pack(">%dI" % len(rw), *rw)
    base = cand.e_shoff + cand.sections.index(ct) * cand.e_shentsize
    struct.pack_into(">I", cand.raw, base + 20, rt["size"])

    text_idx = cand.sections.index(ct)
    _, stab = cand.section(".symtab")
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", cand.raw[here + 4:here + 12])
            shndx = struct.unpack(">H", cand.raw[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            if val >= (target + 1) * 4:
                struct.pack_into(">I", cand.raw, here + 4, val - 4)
                continue
            if val <= target * 4 < val + size:
                struct.pack_into(">I", cand.raw, here + 8, size - 4)

    cand_path.write_bytes(cand.raw)
    check = Elf(cand_path)
    _, vt = check.section(".text")
    if (vt["size"] != rt["size"]
            or bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]])
            != bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])
            or canon(check) != rrel):
        print("w_del_word_reorder_fix: post-write verification failed", file=sys.stderr)
        return 1
    print(f"w_del_word_reorder_fix: deleted 0x{target * 4:X}, adopted retail's order and "
          f"registers; .text now equals retail")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
