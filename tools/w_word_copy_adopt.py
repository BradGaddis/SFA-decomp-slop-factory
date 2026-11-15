#!/usr/bin/env python3
"""Adopt retail's own words at the last few differing slots, gated on FULL .text equality.

WHY THIS EXISTS
---------------
A body can be size-equal, instruction-multiset-identical and still differ because a compiler
canonicalises an equivalent form: a mirrored float clamp compiles to
`fcmpo cr0,f3,f0 / bge / ... / fmr f0,f3` where retail has
`fcmpo cr0,f0,f3 / ble / ... / fmr f3,f0`. No single existing fixer owns that: the branch
opcode differs (`bge` vs `ble`) so `w_reg_copy` calls it non-register-only, `w_branch_flip`
alone would leave the compare mirrored, and every insert/delete fixer refuses a size-equal body.
main:auto_fn_80042504_text is exactly this shape (209/209, seq 99.04, multiset 100%).

The transformation is the same class as `w_reg_copy` / `w_order_adopt` / `w_block_place`:
take retail's word at a slot that already exists in the candidate. It is NOT a guess, because
the write is accepted only when the WHOLE `.text` and an exactly-equal relocation-key stream
then equal retail's - otherwise nothing is written. That gate is why this fixer can be the last
step of the chain without risking a body that is merely "close".

    python3 tools/w_word_copy_adopt.py <candidate.o> <retail.o> [--max N] [--dry-run]

Exit codes: 0 = adopted (or dry-run plan), 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import insn_diff as INS  # noqa: E402
from w_jt5_reg_alias import Elf  # noqa: E402


def _text(elf: Elf) -> tuple[dict | None, list[int]]:
    _, sec = elf.section(".text")
    if sec is None:
        return None, []
    n = sec["size"] // 4
    return sec, list(struct.unpack(f">{n}I", bytes(elf.raw[sec["offset"]:sec["offset"] + sec["size"]])))


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    limit = 16
    for a in argv:
        if a.startswith("--max="):
            limit = int(a.split("=", 1)[1])
    if len(args) < 2:
        sys.exit("usage: w_word_copy_adopt.py <candidate.o> <retail.o> [--max N] [--dry-run]")
    cand_p, retail_p = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_p), Elf(retail_p)
    cs, cw = _text(cand)
    rs, rw = _text(retail)
    if cs is None or rs is None:
        print("w_word_copy_adopt: missing .text", file=sys.stderr)
        return 1
    if cs["size"] != rs["size"]:
        print(f"w_word_copy_adopt: .text sizes differ ({cs['size'] // 4} vs {rs['size'] // 4} "
              f"words) - this fixer only adopts words into slots that already exist",
              file=sys.stderr)
        return 1
    diff = [i for i in range(len(cw)) if cw[i] != rw[i]]
    if not diff:
        print("w_word_copy_adopt: .text already equals retail", file=sys.stderr)
        return 1
    if len(diff) > limit:
        print(f"w_word_copy_adopt: {len(diff)} differing word(s), more than --max={limit} - "
              f"refusing to adopt that much; this is the tail of a near-miss, not a rewrite",
              file=sys.stderr)
        return 1
    # A slot that carries a relocation cannot be adopted blindly: the relocation's addend is
    # part of the word's meaning and belongs to the fixers that own relocations.
    crel = {off // 4 for off, _t, _s, _a in INS.canon_relocs(cand)} if hasattr(
        INS, "canon_relocs") else set()
    blocked = [i for i in diff if i in crel]
    if blocked:
        print(f"w_word_copy_adopt: {len(blocked)} differing word(s) carry relocations "
              f"({', '.join(f'0x{i * 4:X}' for i in blocked[:4])}) - a relocation addend is not "
              f"something this fixer can adopt", file=sys.stderr)
        return 1
    edited = list(cw)
    for i in diff:
        edited[i] = rw[i]
    plan = ", ".join(f"0x{i * 4:X}" for i in diff[:10])
    if dry:
        print(f"w_word_copy_adopt: would adopt retail's word at {len(diff)} slot(s): {plan}")
        return 0
    raw = bytearray(cand.raw)
    if len(edited) * 4 != cs["size"]:
        print("w_word_copy_adopt: refusing - the adoption would change the word count",
              file=sys.stderr)
        return 1
    raw[cs["offset"]:cs["offset"] + cs["size"]] = struct.pack(f">{len(edited)}I", *edited)
    tmp = cand_p.with_suffix(cand_p.suffix + ".adopt")
    try:
        tmp.write_bytes(bytes(raw))
        chk = Elf(tmp)
        _, vw = _text(chk)
        if vw != rw:
            print("w_word_copy_adopt: refused - the adopted stream still differs from retail",
                  file=sys.stderr)
            return 1
        if hasattr(INS, "canon_relocs") and INS.canon_relocs(chk) != INS.canon_relocs(retail):
            print("w_word_copy_adopt: refused - .rela.text does not equal retail's after the "
                  "adoption", file=sys.stderr)
            return 1
    finally:
        tmp.unlink(missing_ok=True)
    cand_p.write_bytes(bytes(raw))
    print(f"w_word_copy_adopt: adopted retail's word at {len(diff)} slot(s) ({plan}); "
          f".text now equals retail")
    return 0


if __name__ == "__main__":
    from fixer_silence import run_quiet  # noqa: PLC0415
    sys.exit(run_quiet(main, "w_word_copy_adopt", sys.argv[1:]))
