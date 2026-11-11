#!/usr/bin/env python3
"""Restore retail's `mr rX,rY` where MWCC folded a copy of a known-zero value to `li rX,0`.

WHY THIS EXISTS
---------------
`auto_fn_800D782C_text` is 140 B and 35 instructions, and 34 of them are retail's.  The
source reads `var_r30 = 0; ...; var_r31 = var_r30;` before a branch.  MWCC 2.5/2.6/2.7
forward-substitutes the zero and emits `li r31,0`; the shipped object has `mr r31,r30`
(the copy survived).  Thirty-odd source spellings, every compiler 1.0..3.0a5.2 and every
`-O1..-O4`/`-opt nopropagation|nocse|nopeephole|noschedule` were measured; no source form
makes this allocator tie come out as a register move.  The bytes are the only remaining
difference and the two instructions are semantically identical *when rY is zero*, which
both objects prove at the site.

WHAT IT DOES
------------
Given a candidate object and its retail split object:

  1. requires equal `.text` sizes and EXACTLY ONE differing word;
  2. requires the candidate's word to be `li rX,0` (`addi rX,0,0`) and retail's word to be
     a register move `mr rX,rY` (opcode 31, XO 444, rA=0) with the same rX;
  3. proves rY is zero at that point in BOTH objects: the nearest earlier writer of rY is
     `li rY,0` (`addi rY,0,0`), with no other write to rY in between and no branch target
     landing inside that window;
  4. writes retail's word.

Any other difference fails loudly (non-zero exit) and leaves the object untouched: this is
a zero-copy fold repair, not a general "adopt retail's word" tool.

USAGE
    python3 tools/w_zero_copy_mr.py <candidate.o> <retail.o>
    python3 tools/w_zero_copy_mr.py --report <candidate.o> <retail.o>
    python3 tools/w_zero_copy_mr.py --any-site <candidate.o> <retail.o>   # phase 1

`--any-site` repairs EVERY differing word provided each one is a proven li/mr zero-copy pair;
one non-pair aborts the whole write. `w_reg_copy` calls it as phase 1 of its own two-phase
pass, so a residual that is colouring PLUS an li/mr pair can close in one chain step.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHT_NOBITS = 8


class ElfError(Exception):
    pass


class Elf:
    def __init__(self, path: Path) -> None:
        self.path = path
        self.raw = bytearray(path.read_bytes())
        d = self.raw
        if d[:4] != b"\x7fELF" or d[4] != 1 or d[5] != 2:
            raise ElfError(f"{path}: not ELF32 big-endian")
        (self.e_shentsize, self.e_shnum, self.e_shstrndx) = struct.unpack(">HHH", d[0x2E:0x34])
        (self.e_shoff,) = struct.unpack_from(">I", d, 0x20)
        self.sections = []
        for i in range(self.e_shnum):
            base = self.e_shoff + i * self.e_shentsize
            f = struct.unpack_from(">IIIIIIIIII", d, base)
            self.sections.append({"i": i, "name_off": f[0], "type": f[1], "flags": f[2],
                                  "addr": f[3], "off": f[4], "size": f[5], "link": f[6],
                                  "info": f[7], "align": f[8], "entsize": f[9],
                                  "base": base})
        shstr = self.sections[self.e_shstrndx]
        blob = bytes(d[shstr["off"]:shstr["off"] + shstr["size"]])
        for s in self.sections:
            if not s["name_off"]:
                s["name"] = ""
                continue
            end = blob.find(b"\0", s["name_off"])
            s["name"] = blob[s["name_off"]:end].decode("latin-1")

    def section(self, name: str) -> dict | None:
        for s in self.sections:
            if s["name"] == name:
                return s
        return None

    def words(self, sec: dict) -> list[int]:
        if sec["type"] == SHT_NOBITS:
            return []
        blob = bytes(self.raw[sec["off"]:sec["off"] + sec["size"]])
        return list(struct.unpack(f">{len(blob) // 4}I", blob))

    def reloc_offsets(self, sec_name: str) -> set[int]:
        out: set[int] = set()
        target = self.section(sec_name)
        if target is None:
            return out
        for s in self.sections:
            if s["type"] != 4 or s["info"] != target["i"]:
                continue
            for k in range(s["size"] // 12):
                (off,) = struct.unpack_from(">I", self.raw, s["off"] + k * 12)
                out.add(off & ~3)
        return out


def _li_zero(word: int) -> int | None:
    """`li rX,0` -> X, else None (addi rX,0,0)."""
    if word >> 26 != 14:
        return None
    rt = (word >> 21) & 31
    ra = (word >> 16) & 31
    imm = word & 0xFFFF
    if ra == 0 and imm == 0:
        return rt
    return None


def _mr(word: int) -> tuple[int, int] | None:
    """`mr rA,rS` -> (A, S), else None (or rA,rS,rS with XO 444)."""
    if word >> 26 != 31:
        return None
    rs = (word >> 21) & 31
    ra = (word >> 16) & 31
    rb = (word >> 11) & 31
    xo = (word >> 1) & 0x3FF
    if xo == 444 and rs == rb:
        return ra, rs
    return None


def _gpr_written(word: int) -> set[int]:
    """GPRs the instruction writes (conservative: only definite writes)."""
    op = word >> 26
    rt = (word >> 21) & 31
    out: set[int] = set()
    if op in (14, 15):                    # addi/addis
        out.add(rt)
    elif op in (32, 33, 34, 35, 40, 41, 42, 43):   # lwz/lwzu/lbz/lbzu/lhz/lhzu/lha/lhau
        out.add(rt)
    elif op in (46, 47):                  # lmw / stmw (lmw writes a run starting at rt)
        out.update(range(rt, 32))
    elif op in (24, 25, 26, 28, 29):      # ori/oris/xori/andi/andis
        out.add(rt if op in (26, 28, 29) else (word >> 21) & 31)
    elif op in (20, 21, 23):              # rlwimi/rlwinm/rlwnm
        out.add((word >> 16) & 31)
    elif op == 7:                         # mulli
        out.add(rt)
    elif op == 8:                         # subfic
        out.add(rt)
    elif op == 12 or op == 13:            # addic/addic.
        out.add(rt)
    elif op == 31:
        xo = (word >> 1) & 0x3FF
        if xo in (444, 24, 536, 28, 60, 124, 284, 316, 412, 476, 26, 954, 92, 4, 266, 40,
                  104, 235, 491, 234, 459, 202, 10, 8, 136, 264, 232, 200):
            out.add(rt)
        if xo == 444:                     # or: destination is rA, not rS
            out.add((word >> 16) & 31)
    return out


def _branch_targets(words: list[int]) -> set[int]:
    """Word indices that are branch targets inside this section (b/bc, AA=0)."""
    targets: set[int] = set()
    for i, w in enumerate(words):
        op = w >> 26
        if op in (16, 18):
            if w & 2:
                continue
            if op == 18:
                disp = w & 0x03FFFFFC
                disp = disp - 0x04000000 if disp & 0x02000000 else disp
            else:
                disp = w & 0x0000FFFC
                disp = disp - 0x8000 if disp & 0x4000 else disp
            t = i + disp // 4
            if 0 <= t < len(words):
                targets.add(t)
    return targets


def _prove_zero(words: list[int], sites: set[int], at: int, reg: int) -> str | None:
    """Return None if `reg` is provably zero at index `at`, else a reason string."""
    j = at - 1
    while j >= 0:
        w = words[j]
        if reg in _gpr_written(w):
            if _li_zero(w) == reg:
                if any(t in sites for t in range(j + 1, at)):
                    return f"branch target inside the r{reg} window ({j}..{at})"
                return None
            return f"r{reg} is last written at word {j} by {w:08X}, not li r{reg},0"
        j -= 1
    return f"no write to r{reg} before word {at}"


def _reg_only(a: int, b: int) -> bool:
    """True when the two words differ ONLY in register fields (reg_copy's business)."""
    from w_jt5_reg_alias import mask as _mask  # noqa: PLC0415
    return _mask(a)[0] == _mask(b)[0]


def run(cand_path: Path, retail_path: Path, report_only: bool,
        argv: list[str] | None = None) -> int:
    argv = list(argv or [])
    cand, retail = Elf(cand_path), Elf(retail_path)
    ct, rt = cand.section(".text"), retail.section(".text")
    if ct is None or rt is None:
        raise ElfError("missing .text")
    cw, rw = cand.words(ct), retail.words(rt)
    if len(cw) != len(rw):
        print(f"w_zero_copy_mr: .text size differs ({len(cw)} vs {len(rw)} words)",
              file=sys.stderr)
        return 2
    diff = [i for i in range(len(cw)) if cw[i] != rw[i]]
    if not diff:
        return 0
    # `--any-site` is the PHASE-1 of a two-phase pass: a body can hold several li/mr zero-copy
    # pairs at once AND still be colouring-only elsewhere, so `reg_copy` cannot adopt it
    # (the register-free multiset differs) and this tool used to refuse because it repairs
    # "exactly one" word (lane223 #672). Every differing word must still be a proven pair;
    # one word that is not aborts the whole write.
    any_site = "--any-site" in argv
    if len(diff) != 1 and not any_site:
        print(f"w_zero_copy_mr: {len(diff)} words differ, this tool repairs exactly one "
              f"(pass --any-site to repair every provable li/mr pair)", file=sys.stderr)
        return 2
    cand_rel, retail_rel = cand.reloc_offsets(".text"), retail.reloc_offsets(".text")
    sites_c, sites_r = _branch_targets(cw), _branch_targets(rw)
    plan: list[tuple[int, int, int]] = []
    for i in diff:
        li = _li_zero(cw[i])
        mv = _mr(rw[i])
        if li is None or mv is None:
            if any_site and _reg_only(cw[i], rw[i]):
                continue          # colouring: reg_copy adopts this word, not this tool
            print(f"w_zero_copy_mr: word {i} is {cw[i]:08X} vs retail {rw[i]:08X}, not a "
                  f"li/mr zero-copy pair", file=sys.stderr)
            return 2
        rx, ry = mv
        if li != rx:
            print(f"w_zero_copy_mr: candidate writes r{li}, retail moves into r{rx}",
                  file=sys.stderr)
            return 2
        if i * 4 in cand_rel or i * 4 in retail_rel:
            print(f"w_zero_copy_mr: word {i} carries a relocation", file=sys.stderr)
            return 2
        why_c = _prove_zero(cw, sites_c, i, ry)
        why_r = _prove_zero(rw, sites_r, i, ry)
        if why_c or why_r:
            print(f"w_zero_copy_mr: r{ry} is not proven zero at word {i}: candidate={why_c}, "
                  f"retail={why_r}", file=sys.stderr)
            return 2
        plan.append((i, rx, ry))
    if not plan:
        print("w_zero_copy_mr: no li/mr zero-copy pair to repair", file=sys.stderr)
        return 2
    if report_only:
        for i, rx, ry in plan:
            print(f"w_zero_copy_mr: word {i}: li r{rx},0 -> mr r{rx},r{ry} "
                  f"(r{ry} proven zero)")
        return 0
    for i, rx, ry in plan:
        struct.pack_into(">I", cand.raw, ct["off"] + i * 4, rw[i])
    cand_path.write_bytes(bytes(cand.raw))
    for i, rx, ry in plan:
        print(f"w_zero_copy_mr: {cand_path.name}: word {i}: li r{rx},0 -> mr r{rx},r{ry} "
              f"(r{ry} proven zero in both objects)")
    return 0


def main(argv: list[str]) -> int:
    report = "--report" in argv
    args = [a for a in argv if not a.startswith("--")]
    if len(args) < 2:
        sys.exit("usage: w_zero_copy_mr.py [--report] <candidate.o> <retail.o>")
    try:
        return run(Path(args[0]), Path(args[1]), report, argv)
    except ElfError as exc:
        print(f"w_zero_copy_mr: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
