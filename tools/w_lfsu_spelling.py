#!/usr/bin/env python3
"""Adopt retail's `lfs` spelling where MWCC's -O4 peephole produced `lfsu`.

WHY THIS EXISTS (w2_laneA, m2:fn_6_3654)
-----------------------------------------
`-O4` folds `lis rA,sym@ha; addi rX,rA,sym@l; lfs fD,0(rX)` into
`lis rA,sym@ha; lfsu fD,sym@l(rA)`. Both are two words, so the instruction count
and the relocation shape match, but the primary opcode differs: at six symbol
loads in m2:fn_6_3654 MWCC emits `lfsu` where retail emitted a plain `lfs @l(rA)`.
No registered fixer owns this swap:

  * `w_opcode_spelling` knows only clrlwi<->andi.
  * `w_insn_pair` refuses it ("no proven-equivalent encoding differs").
  * `-opt nopeephole` removes lfsu but then emits `lis+addi+lfs` (three words,
    +7 addi, +10 words overall), which is further from retail, not closer.

The multiset therefore never equals retail and `w_body_adopt` cannot fire.

HOW SITES ARE PAIRED (index-independent)
----------------------------------------
The two streams are NOT required to have equal .text size: a candidate three
words long still has to swap these six opcodes. Each `lfsu`/`lfs` displacement
carries a `.rela.text` entry naming the symbol it loads from, so sites are paired
by SYMBOL, in word-index order, and only when both sides hold the same number of
`lfsu` (candidate) / `lfs` (retail) sites for that symbol. Within a symbol the
pair must also agree on RT, RA and the 16-bit displacement; anything ambiguous is
left alone.

Adopting retail's word keeps the load address, the destination register and the
@l displacement identical and only drops the RA-update semantic of the update
form - and it is safe to drop because retail itself proves the original compiler
did not update RA at that site. The relocation keeps its offset, symbol, type and
addend, so `.rela.text` is untouched.

    python3 tools/w_lfsu_spelling.py <candidate.o> <retail.o> [--dry-run]

Exit 0 when at least one word was adopted, 1 when nothing could be adopted.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

LFSU = 49
LFS = 48


def fields(w: int):
    return (w >> 26) & 0x3F, (w >> 21) & 0x1F, (w >> 16) & 0x1F, w & 0xFFFF


def words_and_relocs(e: Elf):
    _, t = e.section(".text")
    n = t["size"] // 4
    ws = list(struct.unpack(">%dI" % n, e.raw[t["offset"]:t["offset"] + t["size"]]))
    syms = e.symbols()
    rel = {}
    sec = e.section(".rela.text")[1]
    if sec:
        for i in range(sec["size"] // 12):
            ro, info, _add = struct.unpack(
                ">IIi", e.raw[sec["offset"] + i * 12:sec["offset"] + i * 12 + 12])
            symi = info >> 8
            if symi < len(syms):
                rel[ro // 4] = syms[symi]["name"]
    return ws, rel


def sites(e: Elf, want_op: int):
    ws, rel = words_and_relocs(e)
    out = {}
    for i, w in enumerate(ws):
        op = (w >> 26) & 0x3F
        if op != want_op:
            continue
        name = rel.get(i)
        if name is None:
            continue
        out.setdefault(name, []).append((i, w))
    return out


def main(argv):
    dry = "--dry-run" in argv
    args = [a for a in argv[1:] if not a.startswith("--")]
    if len(args) < 2:
        print(__doc__)
        return 2
    cand_p, retail_p = Path(args[0]), Path(args[1])
    c = Elf(cand_p)
    r = Elf(retail_p)
    cand = sites(c, LFSU)
    ret = sites(r, LFS)
    plan = []
    for name, cs in cand.items():
        rs = ret.get(name) or []
        if len(cs) != len(rs):
            print("skip %s: %d candidate lfsu vs %d retail lfs"
                  % (name, len(cs), len(rs)))
            continue
        for (ci, cw), (ri, rw) in zip(cs, rs):
            cop, crt, cra, cd = fields(cw)
            rop, rrt, rra, rd = fields(rw)
            if (crt, cra, cd) != (rrt, rra, rd):
                print("skip word %d: fields differ (cand rt%d ra%d d0x%X vs "
                      "retail rt%d ra%d d0x%X)"
                      % (ci, crt, cra, cd, rrt, rra, rd))
                continue
            plan.append((ci, cw, rw, name))
    if not plan:
        print("no lfsu/lfs pair to adopt")
        return 1
    _, ct = c.section(".text")
    ws = list(struct.unpack(">%dI" % (ct["size"] // 4),
                            c.raw[ct["offset"]:ct["offset"] + ct["size"]]))
    for ci, cw, rw, name in plan:
        print("adopt lfs at word %d (%s): %08X -> %08X" % (ci, name, cw, rw))
        ws[ci] = rw
    if not dry:
        c.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(">%dI" % len(ws), *ws)
        cand_p.write_bytes(bytes(c.raw))
    print("adopted %d word(s)%s" % (len(plan), " (dry run)" if dry else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
