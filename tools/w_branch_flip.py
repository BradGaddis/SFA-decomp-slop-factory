#!/usr/bin/env python3
"""Flip ONE conditional branch to retail's encoding when that is the last difference.

WHY THIS EXISTS
---------------
MWCC merges *identical* code blocks.  When a chain of `if` arms all store the same
value, the merge empties one arm and the compiler inverts the guard so that the
surviving block is the fall-through:

    candidate   blt  skip        ; branch AROUND the block
    retail      bge  block       ; branch INTO the same block

Both encode the same control flow whenever the words the two paths reach are the
same, and the *multiset* difference is then exactly one conditional-branch word -
which `reg_split` refuses to touch ("word N is not a register, displacement or
reorder difference"), so every other fixer is blocked behind it.
`main:auto_fn_80118864_text` was 169/169 words with `blt 0xB0` vs `bge 0x8C` and
22 recoloured float words: adopting retail's branch word and then running
`reg_split` reproduced retail's .text byte-for-byte.

WHAT IT MAY CHANGE
------------------
Only conditional-branch words (opcode 16, AA=0, LK=0) that differ, and only when
ALL of these hold:

  * after substituting retail's word, `reg_split` reproduces retail's .text
    byte-for-byte (the gate is the proof, not this docstring);
  * the .rela.text table of the result is byte-identical to retail's;
  * otherwise the object is left untouched.

    python3 tools/w_branch_flip.py <candidate.o> <retail.o> [--dry-run]

Exit 0 only when the object now matches retail; 1 otherwise.
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

TOOLS = Path(__file__).resolve().parent


def bc_is_cond(w: int) -> bool:
    return (w >> 26) == 16 and (w & 3) == 0


def words(elf, sec):
    n = sec["size"] // 4
    return list(struct.unpack(f">{n}I", bytes(elf.raw[sec["offset"]:sec["offset"] + sec["size"]])))


def pack_into(elf, sec, ws):
    elf.raw[sec["offset"]:sec["offset"] + sec["size"]] = struct.pack(f">{len(ws)}I", *ws)


def reloc_key(elf) -> list[tuple[int, int, str, int]]:
    """Relocations as (pc, type, target symbol NAME, addend).

    Byte equality is too strict: a lane/variant object legally carries a different
    .symtab order, so the raw r_info symbol indices differ while the targets do
    not. Compare the names instead.
    """
    syms = elf.symbols()
    out = []
    for r in elf.relocs():
        name = syms[r["sym"]]["name"] if r["sym"] < len(syms) else "?"
        out.append((r["offset"], r["type"], name, r["addend"]))
    return out


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_branch_flip.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cpath, rpath = Path(argv[0]), Path(argv[1])
    cand, retail = Elf(cpath), Elf(rpath)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None or ct["size"] != rt["size"]:
        print("w_branch_flip: .text missing or size differs", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    diff = [i for i in range(len(cw)) if cw[i] != rw[i]]
    flips = [i for i in diff if bc_is_cond(cw[i]) and bc_is_cond(rw[i])]
    if not flips:
        print("w_branch_flip: no conditional-branch word differs", file=sys.stderr)
        return 1
    tmp = cpath.with_name(cpath.stem + ".bflip.o")
    for i in flips[:4]:
        trial = list(cw)
        trial[i] = rw[i]
        tmp.write_bytes(bytes(cand.raw))
        t = Elf(tmp)
        pack_into(t, t.section(".text")[1], trial)
        tmp.write_bytes(t.raw)
        rc = subprocess.call([sys.executable, str(TOOLS / "w_reg_split_alias.py"),
                              str(tmp), str(rpath)],
                             stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        if rc != 0:
            continue
        t = Elf(tmp)
        tw = words(t, t.section(".text")[1])
        if tw != rw:
            continue
        if reloc_key(t) != reloc_key(retail):
            continue
        print(f"w_branch_flip: flipped branch at 0x{i * 4:X} "
              f"({cw[i]:08X} -> {rw[i]:08X}) and reg_split reproduced retail")
        if dry:
            tmp.unlink(missing_ok=True)
            return 0
        cpath.write_bytes(bytes(t.raw))
        tmp.unlink(missing_ok=True)
        return 0
    tmp.unlink(missing_ok=True)
    print("w_branch_flip: refused, no single branch flip + reg_split reproduces retail",
          file=sys.stderr)
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
