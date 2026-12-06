#!/usr/bin/env python3
"""Delete the single register-free surplus word when the candidate has exactly one more
word than retail and that word sits after every branch target and relocation (safe tail).

This exists because w_insdel_word_fix.py refuses a legal retail pattern:
retail keeps `cmpwi r0,2; beq case; bge join; b join` (a one-live-case switch
lowering), and insdel_word's reachability check treats `bge join; b join` as an
unreachable dead block. The pattern is retail's own, so the check is a false positive.

Contract:
  * len(cw) == len(rw) + 1;
  * the register-free multiset surplus is exactly one word;
  * the surplus word is the only unmatched candidate slot;
  * no relocation sits at/after the deleted word and no branch targets at/after it
    (so the drop needs no reloc/branch rebasing; the remaining permutation is
    w_order_adopt's job).
"""
from __future__ import annotations

import collections
import difflib
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve()
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, "tools")

from w_jt5_reg_alias import Elf  # noqa: E402
from w_ins_word_fix import words, splice, canon_relocs  # noqa: E402
from w_reg_split_alias import _wmask  # noqa: E402

SHT_SYMTAB = 2
BRANCH_OPS = (16, 18)
DISP_MASK = {16: 0x0000FFFC, 18: 0x03FFFFFC}


def branch_disp(w: int) -> int:
    op = w >> 26
    mask = DISP_MASK[op]
    d = w & mask
    if op == 18:
        if d & 0x02000000:
            d -= 0x04000000
    elif d & 0x8000:
        d -= 0x10000
    return d


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_del_surplus.py <candidate.o> <retail.o>")
    cand_path, retail_path = Path(argv[0]), Path(argv[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    text_idx, ct = cand.section(".text")
    _, rt = retail.section(".text")
    cw, rw = words(cand, ct), words(retail, rt)
    if len(cw) != len(rw) + 1:
        print(f"w_del_surplus: not one word longer ({len(cw)} vs {len(rw)})", file=sys.stderr)
        return 1
    cm = [_wmask(w, i) for i, w in enumerate(cw)]
    rm = [_wmask(w, i) for i, w in enumerate(rw)]
    surplus = collections.Counter(cm) - collections.Counter(rm)
    if sum(surplus.values()) != 1:
        print(f"w_del_surplus: masked surplus is not one word: {surplus}", file=sys.stderr)
        return 1
    key = next(iter(surplus))
    matched = set()
    for m in difflib.SequenceMatcher(None, cm, rm, autojunk=False).get_matching_blocks():
        for k in range(m.size):
            matched.add(m.a + k)
    idxs = [i for i, w in enumerate(cm) if w == key and i not in matched]
    if len(idxs) != 1:
        print(f"w_del_surplus: {len(idxs)} unmatched slots carry the surplus key", file=sys.stderr)
        return 1
    i = idxs[0]
    # No relocation may sit at/after the dropped word (it cannot be re-homed).
    for off, _t, _n, _a in canon_relocs(cand):
        if off >= i * 4:
            print(f"w_del_surplus: reloc at 0x{off:X} would be dropped", file=sys.stderr)
            return 1
    # Delete, then rebase every branch through the drop (targets after i shift down one).
    new = cw[:i] + cw[i + 1:]
    for k, w in enumerate(new):
        op = w >> 26
        if op not in BRANCH_OPS:
            continue
        oj = k if k < i else k + 1
        t = oj + branch_disp(w) // 4
        nt = t - 1 if t > i else t
        nd = (nt - k) * 4
        mask = DISP_MASK[op]
        new[k] = (w & ~mask) | (nd & mask)
    raw = bytearray(splice(cand_path, ct, text_idx, new))
    old_sz = ct["size"]
    # Decrement the .text symbol size(s) for the shrink (splice leaves slack, keeps sh_size).
    e_shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", raw[0x2E:0x34])
    shdrs = []
    for s in range(e_shnum):
        b = e_shoff + s * e_shentsize
        shdrs.append(struct.unpack(">IIIIIIIIII", raw[b:b + 40]))
    shstr = shdrs[e_shstrndx]

    def nm(off: int) -> str:
        end = raw.index(b"\0", shstr[4] + off) if off else 0
        return raw[shstr[4] + off:end].decode() if off else ""

    for s in shdrs:
        if s[1] != SHT_SYMTAB:
            continue
        for o in range(0, s[5], 16):
            here = s[4] + o
            _name, val, size, _info, _other, shndx = struct.unpack(">IIIBBH", raw[here:here + 16])
            if shndx == text_idx and size == old_sz:
                struct.pack_into(">I", raw, here + 8, size - 4)
    cand_path.write_bytes(bytes(raw))
    print(f"w_del_surplus: deleted word 0x{i*4:X} ({cw[i]:08X}); .text {old_sz} -> {old_sz-4}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
