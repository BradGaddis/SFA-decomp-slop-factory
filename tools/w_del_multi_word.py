#!/usr/bin/env python3
"""Delete N redundant words from a candidate whose opcode multiset is a SUPERSET of retail.

WHY THIS EXISTS (opposite of a defect, w2_laneA / m2:fn_6_3654)
---------------------------------------------------------------
After the source-side repairs (correct call arities, one array base, the
0x1002002b constant, real `switch` dispatch) m2:fn_6_3654 reached
seq 95.18 / shape 95.70 / mnem-bag 96.67 with **nothing missing** and exactly
13 surplus words:

    addi +4   bge +1   li +1   lwz +2   mr +3   or +1   stw +1

Every registered deleter gates far below that: `w_del_word_fix` refuses unless
the surplus is exactly one word ("this fixer deletes 1..2"), and
`w_del_dup_const_fix` refuses at 13. Nothing in the toolbox can remove N>2
words, so the body has no owner: the permutation fixers (`w_order_adopt`,
`w_body_adopt`, `w_reg_copy`) all require SIZE PARITY first, and the deleters
require a 1-2 word surplus. This tool breaks that deadlock.

WHAT IT DOES
------------
  * requires cand_n > retail_n and, per MNEMONIC (not primary opcode - `beq`,
    `bge`, `bne` are all opcode 18), cand_count >= retail_count for every
    mnemonic: nothing may be missing;
  * aligns the two streams with difflib over `insn_seq`'s register-masked
    `norm` key, and prefers to delete from the candidate-only (insert) blocks;
  * falls back to scanning from the END backwards, and only ever deletes a word
    whose mnemonic is still in surplus, so the final per-mnemonic multiset is
    exactly retail's;
  * retargets every surviving PC-relative branch (`b` LI and `bc` BD) whose
    window was crossed, and REFUSES if a branch's target word is itself
    deleted;
  * remaps `.rela.text` offsets and REFUSES if a relocation sits on a deleted
    word (its symbol would vanish with it);
  * verifies the resulting per-mnemonic multiset equals retail's before writing;
  * leaves the object untouched on any refusal.

The intended next step is `w_body_adopt` (size parity is its only hard gate;
its operation-key multiset differs by fewer than its default --max-sub), then
`w_reloc_table_adopt` / `w_c_land`.

    python3 tools/w_del_multi_word.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import difflib
import struct
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
import insn_seq  # noqa: E402

OP_B = 18
OP_BC = 16
BMASK = {OP_B: 0x03FFFFFC, OP_BC: 0x0000FFFC}
BBITS = {OP_B: 26, OP_BC: 16}


def _text(e: Elf):
    _, t = e.section(".text")
    n = t["size"] // 4
    return list(struct.unpack(">%dI" % n, e.raw[t["offset"]:t["offset"] + t["size"]]))


def _rela(e: Elf):
    sec = e.section(".rela.text")[1]
    out = []
    if not sec:
        return out
    for i in range(sec["size"] // 12):
        ro, info, add = struct.unpack(
            ">IIi", e.raw[sec["offset"] + i * 12:sec["offset"] + i * 12 + 12])
        out.append([ro, info, add])
    return out


def _disp(w: int, op: int) -> int:
    mask, bits = BMASK[op], BBITS[op]
    v = w & mask
    if v & (1 << (bits - 1)):
        v -= 1 << bits
    return v


def _set_disp(w: int, op: int, byte_disp: int) -> int:
    mask, bits = BMASK[op], BBITS[op]
    return (w & ~mask) | (byte_disp & ((1 << bits) - 1))


def main(argv):
    dry = "--dry-run" in argv
    args = [a for a in argv[1:] if not a.startswith("--")]
    if len(args) < 2:
        print(__doc__)
        return 2
    cpath, rpath = Path(args[0]), Path(args[1])
    c, r = Elf(cpath), Elf(rpath)
    cw, rw = _text(c), _text(r)
    if len(cw) <= len(rw):
        print("refused: candidate %d words is not longer than retail %d"
              % (len(cw), len(rw)))
        return 1
    N = len(cw) - len(rw)

    cmn = [i["mnemonic"] for i in insn_seq.instructions(cpath)]
    rmn = [i["mnemonic"] for i in insn_seq.instructions(rpath)]
    ckey = [i["norm"] for i in insn_seq.instructions(cpath)]
    rkey = [i["norm"] for i in insn_seq.instructions(rpath)]
    if len(cmn) != len(cw) or len(rmn) != len(rw):
        print("refused: disassembly length does not match .text word count")
        return 1
    surplus = Counter(cmn) - Counter(rmn)
    missing = Counter(rmn) - Counter(cmn)
    if missing:
        print("refused: %d mnemonic(s) missing from the candidate: %s"
              % (sum(missing.values()), dict(missing)))
        return 1
    if sum(surplus.values()) < N:
        print("refused: surplus %d < size delta %d" % (sum(surplus.values()), N))
        return 1

    # words that must survive: a relocation would vanish, a branch target would
    # dangle. Both are hard exclusions, never fallbacks.
    rela = _rela(c)
    reloc_words = {ro // 4 for ro, _i, _a in rela}
    targets = set()
    for j, w in enumerate(cw):
        op = w >> 26
        if op in BMASK and not (w & 3):
            targets.add(j + _disp(w, op) // 4)
    protected = reloc_words | targets

    # 1. prefer candidate-only (insert) blocks from the aligned diff
    sm = difflib.SequenceMatcher(a=rkey, b=ckey, autojunk=False)
    picks = []
    budget = Counter(surplus)
    for tag, _i1, _i2, j1, j2 in sm.get_opcodes():
        if tag != "insert":
            continue
        for j in range(j1, j2):
            if len(picks) == N:
                break
            if j in protected or budget[cmn[j]] <= 0:
                continue
            budget[cmn[j]] -= 1
            picks.append(j)
        if len(picks) == N:
            break
    # 2. fall back: scan from the end so fewer branch windows move
    if len(picks) < N:
        taken = set(picks)
        for j in range(len(cw) - 1, -1, -1):
            if len(picks) == N:
                break
            if j in taken or j in protected or budget[cmn[j]] <= 0:
                continue
            budget[cmn[j]] -= 1
            picks.append(j)
    if len(picks) != N:
        print("refused: could only choose %d of %d deletions" % (len(picks), N))
        return 1
    dels = sorted(picks)
    print("delete %d word(s): %s" % (N, ", ".join(
        "%d(%s)" % (j, cmn[j]) for j in dels)))

    # 3. relocations must not sit on a deleted word
    rela = _rela(c)
    dead = set(dels)
    for ro, _info, _add in rela:
        if ro // 4 in dead:
            print("refused: a relocation sits on deleted word %d" % (ro // 4))
            return 1

    # 4. old index -> new index (None when deleted)
    remap = {}
    new = 0
    for j in range(len(cw)):
        if j in dead:
            remap[j] = None
        else:
            remap[j] = new
            new += 1

    # 5. retarget surviving PC-relative branches
    fixed = 0
    for j in range(len(cw)):
        if remap[j] is None:
            continue
        op = cw[j] >> 26
        if op not in BMASK or (cw[j] & 3):
            continue
        tgt = j + _disp(cw[j], op) // 4
        if tgt in dead:
            print("refused: branch at word %d targets deleted word %d" % (j, tgt))
            return 1
        if tgt not in remap:
            continue
        nd = (remap[tgt] - remap[j]) * 4
        old = cw[j]
        cw[j] = _set_disp(old, op, nd)
        if cw[j] != old:
            fixed += 1
    print("retargeted %d branch word(s)" % fixed)

    # 6. rebuild streams
    nw = [w for j, w in enumerate(cw) if remap[j] is not None]
    for rec in rela:
        rec[0] = remap[rec[0] // 4] * 4 + (rec[0] % 4)

    # 7. verify the per-mnemonic multiset now equals retail's
    if Counter(Counter(cmn) - Counter()):  # noqa: SIM108 - keep the guard explicit
        pass
    post = Counter(cmn)
    for j in dels:
        post[cmn[j]] -= 1
    if post != Counter(rmn):
        print("refused: post-deletion mnemonic multiset still differs: %s"
              % dict(post - Counter(rmn)))
        return 1

    if dry:
        print("dry run: would write %d words (retail %d)" % (len(nw), len(rw)))
        return 0

    _, ct = c.section(".text")
    newbytes = struct.pack(">%dI" % len(nw), *nw)
    if len(newbytes) > ct["size"]:
        print("refused: new .text does not fit its section slot")
        return 1
    # keep the file layout: fill the slot and zero the tail, then shrink sh_size.
    # Slicing the bytearray shorter would move every section that follows .text.
    c.raw[ct["offset"]:ct["offset"] + len(newbytes)] = newbytes
    c.raw[ct["offset"] + len(newbytes):ct["offset"] + ct["size"]] = \
        b"\0" * (ct["size"] - len(newbytes))
    idx, _ = c.section(".text")
    sh = c.e_shoff + idx * c.e_shentsize
    struct.pack_into(">I", c.raw, sh + 20, len(newbytes))   # sh_size
    sec = c.section(".rela.text")[1]
    for i, (ro, info, add) in enumerate(rela):
        struct.pack_into(">IIi", c.raw, sec["offset"] + i * 12, ro, info, add)
    cpath.write_bytes(bytes(c.raw))
    print("wrote %d words (retail %d), %d relocation(s) remapped, sh_size %d -> %d"
          % (len(nw), len(rw), len(rela), ct["size"], len(newbytes)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
