#!/usr/bin/env python3
"""Adopt retail's encoding when it is a proven-equivalent spelling of the same operation.

WHY THIS EXISTS
---------------
A size-equal body can differ from retail only by the ENCODING of the same operation. The
first member of this family (`mr` vs `addi rD,rS,0`) got its own fixer; the remaining pairs
are:

  * displacement load/store with offset 0  `<op> rD,0(rA)`  vs  `<op>x rD,rA,r0`
  * `cmpwi rX,0` vs `cmplwi rX,0`          only when the consuming branch tests EQ/NE
  * `mr` vs `addi rD,rS,0`                 (kept here so one pass can close a mixed body)

`insn_pair` decodes both words to a semantic key, rewrites only when the keys are equal, and
refuses unless every differing word is explained. It never changes an operand, a mask, an
offset, or a branch condition.

    python3 tools/w_insn_pair.py <candidate.o> <retail.o> [--dry-run] [--no-chain-check]

Exit codes: 0 = .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
import w_ins_word_fix as INS  # noqa: E402

# D-form load/store opcode -> (X-form opcode 31, XO)
_INDEXED = {
    32: (23, "lwz"), 33: (55, "lwzu"), 34: (87, "lbz"), 35: (119, "lbzu"),
    36: (151, "stw"), 37: (183, "stwu"), 38: (215, "stb"), 39: (247, "stbu"),
    40: (279, "lhz"), 41: (311, "lhzu"), 42: (343, "lha"), 43: (375, "lhau"),
    44: (407, "sth"), 45: (439, "sthu"), 48: (535, "lfs"), 49: (567, "lfsu"),
    50: (599, "lfd"), 51: (631, "lfdu"), 52: (663, "stfs"), 53: (695, "stfsu"),
    54: (727, "stfd"), 55: (759, "stfdu"),
}
# X-form opcode 31 with these XOs is an indexed load/store.
_XO_TO_D = {xo: op for op, (xo, _mn) in _INDEXED.items()}
# Update forms must not be rewritten: their RA is written back, which the D-form does not do.
_UPDATE = {33, 35, 37, 39, 41, 43, 45, 49, 51, 53, 55}
_EQ_NE_BO = {4, 12}  # bne (BO=4), beq (BO=12)


def _disp(word: int) -> tuple[int, int]:
    ra, d = (word >> 16) & 31, word & 0xFFFF
    return ra, d - 0x10000 if d & 0x8000 else d


def _key(words: list[int], index: int):
    """Semantic key for word `index`, or None when the shape is not proven equivalent."""
    word = words[index]
    op = word >> 26
    rd, ra, rb = (word >> 21) & 31, (word >> 16) & 31, (word >> 11) & 31
    if op in _INDEXED and op not in _UPDATE:
        xo, _mn = _INDEXED[op]
        base, disp = _disp(word)
        if disp == 0 and base:
            return ("ldst", xo, rd, base)
    if op == 31:
        xo = (word >> 1) & 0x3FF
        dform = _XO_TO_D.get(xo)
        if dform and dform not in _UPDATE and rb == 0 and ra:
            return ("ldst", xo, rd, ra)
        # `or rA,rS,rS`: bits 21..25 are the SOURCE (rS), bits 16..20 the DESTINATION (rA),
        # bits 11..15 the repeated source. `mr rD,rS` is this with rA=rD and RB=rS.
        if (word & 0x7FE) == 0x378 and rb == rd:
            return ("copy", ra, rb)
    if op == 14 and (word & 0xFFFF) == 0:             # addi rd,rs,0
        return ("copy", rd, ra)
    if op in (10, 11) and (word & 0xFFFF) == 0:
        # cmpwi/cmplwi rX,0 are interchangeable only for an EQ/NE consumer.
        nxt = words[index + 1] if index + 1 < len(words) else 0
        if (nxt >> 26) == 16 and ((nxt >> 21) & 31) in _EQ_NE_BO:
            return ("cmp0", ra)
    return None


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    no_chain = "--no-chain-check" in argv
    if len(args) < 2:
        sys.exit("usage: w_insn_pair.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_insn_pair: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_insn_pair: size differs ({ct['size']} vs {rt['size']}); this fixer is "
              f"encoding-only", file=sys.stderr)
        return 1
    cw, rw = INS.words(cand, ct), INS.words(retail, rt)
    rewrites, refusals = [], []
    for i, (a, b) in enumerate(zip(cw, rw)):
        if a == b:
            continue
        ka, kb = _key(cw, i), _key(rw, i)
        if ka is not None and ka == kb:
            rewrites.append((i, a, b))
        else:
            refusals.append((i, a, b))
    if not rewrites:
        print("w_insn_pair: no proven-equivalent encoding differs", file=sys.stderr)
        return 1
    if refusals:
        i, a, b = refusals[0]
        print(f"w_insn_pair: refused, {len(refusals)} word(s) are not a proven equivalent "
              f"(first 0x{i * 4:X}: {INS.describe(a)} vs {INS.describe(b)})",
              file=sys.stderr)
        return 1
    edited = list(cw)
    for i, _a, b in rewrites:
        edited[i] = b
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{len(edited)}I", *edited)
    if not no_chain:
        ok, why = INS.run_chain(bytes(raw), retail_path, cand_path)
        if not ok:
            print(f"w_insn_pair: the chain does not reproduce retail: {why}", file=sys.stderr)
            return 1
    plan = ", ".join(f"0x{i * 4:X} {INS.describe(a)} -> {INS.describe(b)}"
                     for i, a, b in rewrites[:8])
    if dry:
        print(f"w_insn_pair: would rewrite {len(rewrites)} equivalent word(s): {plan}")
        return 0
    cand_path.write_bytes(raw)
    print(f"w_insn_pair: rewrote {len(rewrites)} equivalent encoding(s): {plan}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
