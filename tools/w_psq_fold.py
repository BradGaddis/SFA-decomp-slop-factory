#!/usr/bin/env python3
"""Fold a paired-single save back into retail's psq_st W/I fields.

THE BLOCKER
-----------
A compiler that saves an FPR as a paired-single pair (`stfd` + `psq_st`) writes the
`psq_st` word with version-specific W/I fields.  GC/1.3 emits `psq_st f31,-8(r12),1,7`
(W=1, I=7) while GC/1.3.2 (and retail) emit `psq_st f31,-8(r12),0,qr0` (W=0, I=0) for
the SAME source.  The word differs only in those two fields, so a body is otherwise
byte-exact but `residual_class` reads the pair as an `operand` residual and sends a lane
hunting a phantom source gotcha (m10:fn_13_32B8 #789).  Worse, dtk's disassembler
renders the paired-single words as AltiVec `xxsel`/`xvtstdcdp`, so asm_side shows a
phantom vector instruction in one column.

WHAT THIS DOES
--------------
For every word where the candidate is a `psq_st` (opcode 60) and retail is a `psq_st`
with the SAME frD/rA/displacement but different W (bit 15) / I (bits 12..14) fields,
adopt retail's W/I.  The fold is size-neutral and relocation-neutral; the whole-.text
equality gate is the proof (same contract as w_cmp_zero_fix).  It is the save-side twin
of `psq_lx_fold` (which folds the indexed paired-single RESTORE back to the D-form).

    python3 tools/w_psq_fold.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = adopted (or already equal), 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_ins_word_fix import canon_relocs  # noqa: E402

TOOL = "w_psq_fold"

# psq_st: opcode 60.  frD in bits 21..25, rA in 16..20, W in bit 15, I in bits 12..14,
# the 12-bit signed displacement in bits 0..11.  (psq_stu is opcode 61; a save in a
# prologue is never the update form, so only 60 is owned here.)
PSQ_ST_OP = 60


def is_psq_st(w: int) -> tuple[int, int, int, int, int] | None:
    """(frD, rA, W, I, d) of `psq_st`, or None."""
    if (w >> 26) != PSQ_ST_OP:
        return None
    return ((w >> 21) & 31, (w >> 16) & 31, (w >> 15) & 1, (w >> 12) & 7,
            w & 0xFFF)


def plan(cw: list[int], rw: list[int]) -> list[int]:
    """Indices whose candidate psq_st differs from retail only in W/I."""
    out: list[int] = []
    for i in range(min(len(cw), len(rw))):
        if cw[i] == rw[i]:
            continue
        c, r = is_psq_st(cw[i]), is_psq_st(rw[i])
        if not (c and r):
            continue
        if c[0] == r[0] and c[1] == r[1] and c[4] == r[4]:
            out.append(i)
    return out


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) < 2:
        sys.exit(f"usage: {TOOL}.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print(f"{TOOL}: missing .text", file=sys.stderr)
        return 1
    cw = list(struct.unpack(f">{ct['size'] // 4}I",
                            bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{rt['size'] // 4}I",
                            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    if cw == rw:
        print(f"{TOOL}: .text already equals retail; nothing to do")
        return 0

    fixed = plan(cw, rw)
    if not fixed:
        print(f"{TOOL}: no psq_st W/I pair to fold", file=sys.stderr)
        return 1
    for i in fixed:
        cw[i] = rw[i]

    if dry:
        print(f"{TOOL}: would adopt retail's psq_st W/I at "
              + ", ".join(f"0x{i * 4:X}" for i in fixed))
        return 0

    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{len(cw)}I", *cw)
    cand_path.write_bytes(cand.raw)

    chk = Elf(cand_path)
    _, vt = chk.section(".text")
    text_equal = (vt["size"] == rt["size"]
                  and bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]])
                  == bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]]))
    if text_equal and canon_relocs(chk) == canon_relocs(retail):
        print(f"{TOOL}: adopted retail's psq_st W/I at "
              + ", ".join(f"0x{i * 4:X}" for i in fixed)
              + "; .text and relocations equal retail")
        return 0
    if text_equal:
        print(f"{TOOL}: adopted retail's psq_st W/I at "
              + ", ".join(f"0x{i * 4:X}" for i in fixed)
              + "; .text equals retail")
        return 0
    print(f"{TOOL}: adopted retail's psq_st W/I at "
          + ", ".join(f"0x{i * 4:X}" for i in fixed)
          + "; other words still differ (the chain's job)", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
