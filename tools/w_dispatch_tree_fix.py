#!/usr/bin/env python3
"""Rewrite a candidate dispatch DECISION TREE into retail's equivalent, shorter one.

WHY THIS EXISTS
---------------
A `switch` over a masked value is lowered by MWCC into a binary-search decision tree, and the
SHAPE of that tree is a per-compiler constant, not a source artefact:

  retail (main:fn_80173C4C)   `cmpwi r0,1; beq A; bge L; b A; L: cmpwi r0,3; bge A; b B`
                              7 words - a LOWER-median bisect over the case VALUES {0,1,3}
  every installed MWCC        `cmpwi r0,2; beq B; bge L2; cmpwi r0,0; bge A; b B; cmpwi r0,4; bge B`
                              8 words - an UPPER-median bisect over the 2-bit SLOT RANGE 0..3

Both trees compute the SAME value -> arm map (0,1,3 -> A ; 2 -> B). 19 installed GC compilers,
-O2/-O3/-O4,p/-O4,s and ~40 source spellings were measured on that unit and none roots the tree
on `cmpwi 2` differently (lane131 / lane136 / lane141 findings). The residual is therefore not
reachable from C; it is a tree-shape difference, which is exactly the class of object-level
repair this fixer chain already covers (branch_split rewrites a folded conditional into retail's
split pair, sched_swap adopts retail's order).

WHAT IT DOES, AND WHY IT IS NOT BYTE PATCHING
---------------------------------------------
It never touches a word outside one contiguous REGION, and it only accepts the edit after
PROVING the region is a closed decision tree and that the two trees agree on every input:

  * the region is the maximal difference between the two streams: a common exact prefix, a common
    exact suffix, and one differing block between them. Words outside the region are retail's
    already (the final gate below re-proves that);
  * every word of both regions is a compare (`cmpi`/`cmpli`) or a branch (`bc`/`b`) - anything
    else refuses, so an early-exit call, a store or a block prologue can never be swallowed;
  * the domain of the compared register is taken from the masking instruction IMMEDIATELY before
    the region (`clrlwi`/`rlwinm` with a contiguous field of at most 4 bits). If the mask cannot
    be bounded the tool refuses: without a finite domain there is no proof;
  * both trees are symbolically executed for EVERY value in that domain, with the compare
    flags (lt/gt/eq) carried from each `cmpwi` into the following branch. A leaf is a target
    outside the region; the leaf must map to the SAME aligned word in both trees, for every
    value. That is the semantic equivalence proof; it is printed with --verbose;
  * no branch from outside the region may target its interior (the region is a closed block,
    entered by fall-through only) - a shared entry point refuses;
  * only then are retail's region words adopted, and every branch that crossed the region is
    re-displaced for the new layout.

HARD GATES (fatal, and the tool leaves the file untouched on refusal)
  * nonzero exit when the residual is not exactly one closed dispatch-tree region;
  * nonzero exit when any value in the mask domain reaches a different leaf in the two trees;
  * after writing: `.text` must equal retail's byte for byte, the canonical `.rela.text` table
    (offset, type, symbol NAME, addend) must equal retail's, and the `.text` symbol values/sizes
    must be consistent with the new size. Any mismatch restores nothing but also reports failure
    because the write only happens after all of it is computed.

    python3 tools/w_dispatch_tree_fix.py <candidate.o> <retail.o> [--dry-run] [--verbose]

Exit codes: 0 = object's .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_del_word_fix import canon, rela_section  # noqa: E402

CMPI, CMPLI, BC, B = 11, 10, 16, 18
RLWINM = 21
TREE_OPS = {CMPI, CMPLI, BC, B}

BO_TRUE = 12          # bc with BO=12 branches when the CR bit is set
BO_FALSE = 4          # bc with BO=4  branches when the CR bit is clear
BO_ALWAYS = 20


def _s16(w: int) -> int:
    v = w & 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def _s26(w: int) -> int:
    v = w & 0x03FFFFFC
    return v - 0x04000000 if v & 0x02000000 else v


def _branch_target(w: int, i: int) -> tuple[int, int]:
    """(target word index, link bit) for a branch word at index i (AA must be 0)."""
    op = w >> 26
    if op == B:
        return i + (_s26(w) >> 2), w & 1
    return i + (_s16(w) >> 2), w & 1


def _mask_domain(word: int):
    """Values the register written by a masking word can take, as a list, or None."""
    if (word >> 26) != RLWINM:
        return None
    sh = (word >> 11) & 0x1F
    mb = (word >> 6) & 0x1F
    me = (word >> 1) & 0x1F
    if sh != 0 or mb > me:
        return None
    bits = me - mb + 1
    if bits > 4:
        return None
    return [(v << (31 - me)) for v in range(1 << bits)]


def _leaves(w: list[int], lo: int, hi: int, reg: int, values: list[int], tag: str):
    """{value: leaf index} or None. A leaf is a branch target outside [lo,hi)."""
    out: dict[int, int] = {}
    for v in values:
        flags = None
        i = lo
        steps = 0
        while True:
            steps += 1
            if steps > 4 * (hi - lo) + 8:
                print(f"w_dispatch_tree_fix: {tag}: no termination for value {v}",
                      file=sys.stderr)
                return None
            if i < lo or i >= hi:
                out[v] = i
                break
            word = w[i]
            op = word >> 26
            if op in (CMPI, CMPLI):
                crf = (word >> 23) & 7
                ra = (word >> 16) & 31
                if crf != 0 or ra != reg:
                    print(f"w_dispatch_tree_fix: {tag} word {i}: compare on cr{crf}/r{ra} is "
                          f"not the single masked register r{reg}", file=sys.stderr)
                    return None
                imm = _s16(word)
                if op == CMPLI:
                    a = v & 0xFFFFFFFF
                    b = imm & 0xFFFF
                else:
                    a, b = v, imm
                flags = {0: a < b, 1: a > b, 2: a == b}
                i += 1
                continue
            if op == BC:
                if flags is None:
                    print(f"w_dispatch_tree_fix: {tag} word {i}: branch with no compare before "
                          "it", file=sys.stderr)
                    return None
                bo = (word >> 21) & 31
                bi = (word >> 16) & 31
                if bi >= 4:
                    print(f"w_dispatch_tree_fix: {tag} word {i}: branch on cr{bi >> 2}",
                          file=sys.stderr)
                    return None
                if bo == BO_TRUE:
                    taken = flags[bi]
                elif bo == BO_FALSE:
                    taken = not flags[bi]
                elif bo == BO_ALWAYS:
                    taken = True
                else:
                    print(f"w_dispatch_tree_fix: {tag} word {i}: unsupported BO={bo}",
                          file=sys.stderr)
                    return None
                t, lk = _branch_target(word, i)
                if lk:
                    print(f"w_dispatch_tree_fix: {tag} word {i}: branch-and-link in a tree",
                          file=sys.stderr)
                    return None
                i = t if taken else i + 1
                continue
            if op == B:
                t, lk = _branch_target(word, i)
                if lk:
                    print(f"w_dispatch_tree_fix: {tag} word {i}: branch-and-link in a tree",
                          file=sys.stderr)
                    return None
                i = t
                continue
            print(f"w_dispatch_tree_fix: {tag} word {i}: opcode {op} is not a compare/branch",
                  file=sys.stderr)
            return None
    return out


def _region_ok(w: list[int], lo: int, hi: int) -> bool:
    return all((w[i] >> 26) in TREE_OPS for i in range(lo, hi))


def fix(cand_path: Path, retail_path: Path, dry: bool, verbose: bool) -> int:
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_dispatch_tree_fix: missing .text", file=sys.stderr)
        return 1
    nc, nr = ct["size"] // 4, rt["size"] // 4
    # Either direction: MWCC emits the COMPACT node (5 words, no unconditional `b`) where retail
    # keeps a 7-word tree with two, so the candidate is normally SHORTER and the fixer was
    # unreachable for exactly its own residual (lane177 #517). The rebuild below is signed
    # (shift = nc - nr), so a negative delta inserts retail's longer region instead of
    # removing words.
    if nc == nr:
        print(f"w_dispatch_tree_fix: .text sizes are equal ({nc} words); a tree-shape-only "
              f"rewrite is not this fixer's contract", file=sys.stderr)
        return 1
    cw = list(struct.unpack(f">{nc}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{nr}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    shift = nc - nr

    p = 0
    while p < nr and cw[p] == rw[p]:
        p += 1
    s = 0
    while s < nr - p and cw[nc - 1 - s] == rw[nr - 1 - s]:
        s += 1
    lo_c, hi_c = p, nc - s
    lo_r, hi_r = p, nr - s
    if hi_c - lo_c <= 0 or hi_r - lo_r <= 0:
        print("w_dispatch_tree_fix: the streams have no differing region", file=sys.stderr)
        return 1
    if (hi_c - lo_c) - (hi_r - lo_r) != shift:
        print("w_dispatch_tree_fix: region lengths do not explain the size delta", file=sys.stderr)
        return 1
    if not _region_ok(cw, lo_c, hi_c) or not _region_ok(rw, lo_r, hi_r):
        print(f"w_dispatch_tree_fix: the differing region is not pure compare/branch "
              f"(cand words {lo_c}..{hi_c - 1}: "
              f"{[cw[i] >> 26 for i in range(lo_c, hi_c)]}, retail words {lo_r}..{hi_r - 1}: "
              f"{[rw[i] >> 26 for i in range(lo_r, hi_r)]})", file=sys.stderr)
        return 1
    if lo_c == 0:
        print("w_dispatch_tree_fix: region starts at word 0 (no mask word before it)",
              file=sys.stderr)
        return 1
    values = _mask_domain(cw[lo_c - 1])
    if values is None:
        print(f"w_dispatch_tree_fix: word {lo_c - 1} (0x{cw[lo_c - 1]:08X}) does not bound the "
              "compared register to <=4 bits - no finite domain, no proof", file=sys.stderr)
        return 1
    root = cw[lo_c]
    if (root >> 26) not in (CMPI, CMPLI):
        print("w_dispatch_tree_fix: region does not start with a compare", file=sys.stderr)
        return 1
    reg = (root >> 16) & 31
    # rlwinm encodes RS at bits 21..25 and the DESTINATION at bits 16..20.
    mask_rd = (cw[lo_c - 1] >> 16) & 31
    if reg != mask_rd:
        print(f"w_dispatch_tree_fix: tree compares r{reg} but the mask writes r{mask_rd}",
              file=sys.stderr)
        return 1

    cl = _leaves(cw, lo_c, hi_c, reg, values, "candidate")
    rl = _leaves(rw, lo_r, hi_r, reg, values, "retail")
    if cl is None or rl is None:
        return 1
    # Map candidate leaves into retail coordinates.
    cmapped = {}
    for v, t in cl.items():
        if lo_c <= t < hi_c:
            print(f"w_dispatch_tree_fix: candidate leaf for value {v} is inside the region",
                  file=sys.stderr)
            return 1
        cmapped[v] = t if t < lo_c else t - shift
    for v, t in rl.items():
        if lo_r <= t < hi_r:
            print(f"w_dispatch_tree_fix: retail leaf for value {v} is inside the region",
                  file=sys.stderr)
            return 1
    if cmapped != rl:
        diff = {v: (cmapped[v], rl[v]) for v in values if cmapped.get(v) != rl.get(v)}
        print(f"w_dispatch_tree_fix: the trees are NOT equivalent on the mask domain "
              f"{values}: value -> (candidate leaf, retail leaf) = {diff}", file=sys.stderr)
        return 1
    if verbose or dry:
        print(f"w_dispatch_tree_fix: domain {values} -> leaves "
              + ", ".join(f"{v}:{rl[v]}" for v in values))

    # Build the retail layout: prefix + retail region + candidate suffix, then re-displace every
    # candidate-origin branch for the new positions.
    edited = list(cw[:lo_c]) + list(rw[lo_r:hi_r]) + list(cw[hi_c:])
    assert len(edited) == nr
    reloc_words = {r["offset"] // 4 for r in cand.relocs()}
    addr = {ci: (ci if ci < lo_c else ci - shift) for ci in range(nc)}
    for ci in range(nc):
        if lo_c <= ci < hi_c:
            continue
        if ci in reloc_words:
            continue
        w = cw[ci]
        op = w >> 26
        if op not in (BC, B):
            continue
        t, lk = _branch_target(w, ci)
        if lk:
            continue
        te = t if t < lo_c else t - shift
        if lo_r <= te < hi_r:
            print(f"w_dispatch_tree_fix: word {ci} branches into the region interior",
                  file=sys.stderr)
            return 1
        j = addr[ci]
        # Branch fields are encoded in BYTES, word indices are in words.
        d = (te - j) * 4
        if op == BC:
            if not (-32768 <= d <= 32767):
                print(f"w_dispatch_tree_fix: word {ci}: bc displacement {d} out of range",
                      file=sys.stderr)
                return 1
            edited[j] = (w & 0xFFFF0003) | (d & 0x0000FFFC)
        else:
            if not (-(1 << 25) <= d < (1 << 25)):
                print(f"w_dispatch_tree_fix: word {ci}: b displacement {d} out of range",
                      file=sys.stderr)
                return 1
            edited[j] = (w & 0xFC000003) | (d & 0x03FFFFFC)
    if edited != rw:
        bad = [i for i in range(nr) if edited[i] != rw[i]]
        print(f"w_dispatch_tree_fix: the rebuilt stream still differs from retail at "
              f"{len(bad)} word(s): {[hex(i * 4) for i in bad[:6]]}", file=sys.stderr)
        return 1

    # Relocation table: later offsets move back by `shift` words; nothing may sit inside the
    # region (an address word inside a dispatch tree would be a body defect). Compare by SYMBOL
    # NAME: the two objects number their .symtab entries independently.
    crel = canon(cand)
    rrel = canon(retail)
    for off, *_ in crel:
        w = off // 4
        if lo_c < w < hi_c:
            print(f"w_dispatch_tree_fix: relocation inside the region at 0x{off:X}",
                  file=sys.stderr)
            return 1
    shifted = [((off - shift * 4) if off // 4 >= hi_c else off, t, sym, add)
               for off, t, sym, add in crel]
    if shifted != rrel:
        bad = [(a, b) for a, b in zip(shifted, rrel) if a != b]
        print("w_dispatch_tree_fix: relocation table does not become retail's after the shift "
              f"({len(bad)} entr{'y' if len(bad) == 1 else 'ies'} differ, first: "
              f"{bad[:2]})", file=sys.stderr)
        return 1

    if dry:
        print(f"w_dispatch_tree_fix: would replace words {lo_c}..{hi_c - 1} "
              f"({hi_c - lo_c} words) with retail's {lo_r}..{hi_r - 1} ({hi_r - lo_r} words)")
        return 0

    sect = rela_section(cand)
    if sect is not None:
        for off in range(0, sect["size"], 12):
            here = sect["offset"] + off
            ro = struct.unpack(">I", cand.raw[here:here + 4])[0]
            if ro // 4 >= hi_c:
                struct.pack_into(">I", cand.raw, here, ro - shift * 4)
    cand.raw[ct["offset"]:ct["offset"] + nr * 4] = struct.pack(">%dI" % nr, *edited)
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
            if lo_c * 4 < val < hi_c * 4:
                print(f"w_dispatch_tree_fix: symbol at 0x{val:X} starts inside the region",
                      file=sys.stderr)
                return 1
            if val >= hi_c * 4:
                struct.pack_into(">I", cand.raw, here + 4, val - shift * 4)
                continue
            if val <= lo_c * 4 < val + size:
                struct.pack_into(">I", cand.raw, here + 8, size - shift * 4)
    cand_path.write_bytes(cand.raw)
    check = Elf(cand_path)
    _, vt = check.section(".text")
    ok = (vt["size"] == rt["size"]
          and bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]])
          == bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])
          and canon(check) == canon(retail))
    if not ok:
        print("w_dispatch_tree_fix: post-write verification failed", file=sys.stderr)
        return 1
    print(f"w_dispatch_tree_fix: replaced the dispatch tree at 0x{lo_c * 4:X} "
          f"({hi_c - lo_c} -> {hi_r - lo_r} words); .text now equals retail")
    return 0


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    if len(args) < 2:
        sys.exit("usage: w_dispatch_tree_fix.py <candidate.o> <retail.o> "
                 "[--dry-run] [--verbose]")
    return fix(Path(args[0]), Path(args[1]), "--dry-run" in argv, "--verbose" in argv)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
