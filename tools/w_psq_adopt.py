#!/usr/bin/env python3
"""Adopt retail's paired-single ENCODING for a scalar float load/store/negate.

WHY THIS EXISTS
---------------
`main` contains 316 body `psq_l` words with a non-zero GQR index (qr2/qr6) and 28
`ps_neg` words; auto_fn_80060578_text alone has 7 psq_l, 2 psq_st and 1 ps_neg.
No installed CodeWarrior Gekko build emits `psq_l` for a scalar float load.  The
sweep behind that sentence: 20 GC versions x {-O4,p,-O4,s} over `*(f32*)(p+k)`,
a packed `{s16;f32}` at +2, a `#pragma pack(2)` struct, union{f32;f32[2]},
`-vector on`, `-fp hard`, indexed `p[i]`, `-O1..-O4`, and 12-byte struct copies
from unaligned addresses -- every case emits `lfs` / `lfsx` / `lwz`+`stw`.
The original compiler drove the paired-single unit for the same source; the
difference between it and the candidate is the encoding, which is the only thing
this tool changes.  It is the opcode-adoption twin of `w_psq_fold.py` (adopts
W/I on an existing psq word) and `w_psq_lx_fold.py` (folds psq_lx):

  * candidate `lfs fD,d(rA)`   (opcode 48) -> retail `psq_l  fD,d(rA),W,I` (56)
  * candidate `psq_l fD,d(rA),W,I`         -> retail psq_l with retail's W/I
  * candidate `stfs fD,d(rA)`  (opcode 52) -> retail `psq_st fD,d(rA),W,I` (60)
  * candidate `psq_st fD,d(rA),W,I`        -> retail psq_st with retail's W/I
  * candidate `fneg fD,fB`     (opfam 63)  -> retail `ps_neg fD,fB` (opfam 4)

Every rewrite requires frD/rA/displacement (or frD/frB) to be IDENTICAL, so it
can only change the opcode and the paired-single selector fields.  It is size-
neutral and relocation-neutral.  Without `--partial` it refuses to write unless
the whole .text then equals retail -- the equality gate is the proof.

    python3 tools/w_psq_adopt.py <candidate.o> <retail.o> [--dry-run] [--partial]

Exit codes: 0 = .text now equals retail (or already equal), 1 = refused/partial.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

TOOL = "w_psq_adopt"

OP_LFS = 48
OP_STFS = 52
OP_PSQ_L = 56
OP_PSQ_ST = 60
OP_FNEG = 63
OP_PS = 4
XO_40 = 0x50


def is_psq_l(w: int):
    if (w >> 26) != OP_PSQ_L:
        return None
    return ((w >> 21) & 31, (w >> 16) & 31, (w >> 15) & 1, (w >> 12) & 7, w & 0xFFF)


def is_psq_st(w: int):
    if (w >> 26) != OP_PSQ_ST:
        return None
    return ((w >> 21) & 31, (w >> 16) & 31, (w >> 15) & 1, (w >> 12) & 7, w & 0xFFF)


def is_lfs(w: int):
    if (w >> 26) != OP_LFS:
        return None
    return ((w >> 21) & 31, (w >> 16) & 31, w & 0xFFF)


def is_stfs(w: int):
    if (w >> 26) != OP_STFS:
        return None
    return ((w >> 21) & 31, (w >> 16) & 31, w & 0xFFF)


def is_fneg(w: int):
    if (w >> 26) != OP_FNEG or (w & 0x7FF) != XO_40:
        return None
    return ((w >> 21) & 31, (w >> 11) & 31)


def is_ps_neg(w: int):
    if (w >> 26) != OP_PS or (w & 0x7FF) != XO_40:
        return None
    return ((w >> 21) & 31, (w >> 11) & 31)


def _prefix_plan(cand: Elf, retail: Elf, n: int) -> None:
    """Report (never write) how many sites of the shorter prefix would adopt."""
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + n * 4])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + n * 4])))
    subs, left, quantized = plan(cw, rw, modal_gqr(rw))
    kinds: dict[str, int] = {}
    for _, k in subs:
        kinds[k] = kinds.get(k, 0) + 1
    print(f"{TOOL}: prefix plan over {n} words: {len(subs)} site(s) would adopt ("
          + (", ".join(f"{v}x {k}" for k, v in sorted(kinds.items())) or "none") + ")"
          + (f", {len(quantized)} refused as integer-quantized loads" if quantized else "")
          + f", {len(left)} word(s) differ", file=sys.stderr)


def modal_gqr(rw: list[int]) -> int | None:
    """The GQR index retail uses for FLOAT loads: the mode over its psq_l words.

    A psq_l with a different index is not a float load.  In auto_fn_80060578_text
    the six curve reads use qr6 while `psq_l fD,9(rA),0,qr2` reads the one-byte
    field at +9 (a u8 quantized load, converted to float).  Adopting retail's
    encoding there would make the object byte-exact while the C said "read four
    bytes as a float" - so those sites are refused, not adopted.
    """
    counts: dict[int, int] = {}
    for w in rw:
        p = is_psq_l(w)
        if p:
            counts[p[3]] = counts.get(p[3], 0) + 1
    if not counts:
        return None
    return max(counts, key=lambda k: counts[k])


def plan(cw: list[int], rw: list[int], f32_gqr: int | None
         ) -> tuple[list[tuple[int, str]], list[int], list[int]]:
    subs: list[tuple[int, str]] = []
    left: list[int] = []
    quantized: list[int] = []
    for i in range(min(len(cw), len(rw))):
        if cw[i] == rw[i]:
            continue
        c, r = cw[i], rw[i]
        rp, cp = is_psq_l(r), is_psq_l(c)
        if rp and is_lfs(c) == (rp[0], rp[1], rp[4]):
            if f32_gqr is not None and rp[3] not in (f32_gqr, 0):
                quantized.append(i)
                left.append(i)
                continue
            subs.append((i, "lfs->psq_l"))
            cw[i] = r
            continue
        if rp and cp and (rp[:2], rp[4]) == (cp[:2], cp[4]):
            subs.append((i, "psq_l W/I"))
            cw[i] = r
            continue
        rs, cs = is_psq_st(r), is_psq_st(c)
        if rs and is_stfs(c) == (rs[0], rs[1], rs[4]):
            subs.append((i, "stfs->psq_st"))
            cw[i] = r
            continue
        if rs and cs and (rs[:2], rs[4]) == (cs[:2], cs[4]):
            subs.append((i, "psq_st W/I"))
            cw[i] = r
            continue
        if is_ps_neg(r) and is_ps_neg(r) == is_fneg(c):
            subs.append((i, "fneg->ps_neg"))
            cw[i] = r
            continue
        left.append(i)
    return subs, left, quantized


def main(argv: list[str]) -> int:
    if len(argv) < 3:
        sys.exit(f"usage: {TOOL}.py <candidate.o> <retail.o> [--dry-run] [--partial]")
    dry = "--dry-run" in argv
    partial = "--partial" in argv
    args = [a for a in argv[1:] if not a.startswith("--")]

    cand, retail = Elf(Path(args[0])), Elf(Path(args[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print(f"{TOOL}: .text missing (candidate={ct is not None}, "
              f"retail={rt is not None})", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        # DEFECT #2541: the size gate used to refuse before saying WHICH sites would
        # adopt, so a lane could not tell 'the encoding class is done, only the size is
        # wrong' from 'the source shapes are still wrong'. Report the prefix plan too
        # (adoption is positional, so it can only be APPLIED at equal size).
        nword = min(ct["size"], rt["size"]) // 4
        _prefix_plan(cand, retail, nword)
        print(f"{TOOL}: candidate is {ct['size'] // 4} words, retail "
              f"{rt['size'] // 4} -- this fixer is an opcode-for-opcode adoption and "
              f"cannot resize; fix the source first", file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    if cw == rw:
        print(f"{TOOL}: .text already equals retail; nothing to adopt")
        return 0

    subs, left, quantized = plan(cw, rw, None if "--any-gqr" in argv else modal_gqr(rw))
    if not subs:
        extra = ""
        if quantized:
            extra = (f"; {len(quantized)} psq_l site(s) use a NON-FLOAT GQR index "
                     f"(0x{quantized[0] * 4:X}...) and are an integer-quantized load "
                     f"(u8/s16 -> f32), which needs a source change, not an encoding swap")
        print(f"{TOOL}: no lfs/stfs/fneg site with retail's exact operands to adopt "
              f"({len(left)} word(s) still differ, first at 0x{left[0] * 4:X}){extra}; "
              f"the source shape at those sites is still wrong", file=sys.stderr)
        return 1
    if quantized:
        print(f"{TOOL}: REFUSING {len(quantized)} psq_l site(s) whose GQR index differs "
              f"from retail's float-load index: " + _fmt(quantized)
              + " - those are integer-quantized loads (u8/s16 -> f32) and need a u8/s16 "
                "field in the source, not an lfs->psq_l encoding swap", file=sys.stderr)
    kinds: dict[str, int] = {}
    for _, k in subs:
        kinds[k] = kinds.get(k, 0) + 1
    print(f"{TOOL}: {len(subs)} site(s) adopt retail's paired-single encoding ("
          + ", ".join(f"{v}x {k}" for k, v in sorted(kinds.items())) + ")")
    if dry:
        print(f"{TOOL}: --dry-run; {len(left)} word(s) would still differ")
        return 0 if not left else 1
    if left and not partial:
        print(f"{TOOL}: refused to write: {len(left)} word(s) would still differ at "
              f"{_fmt(left)}. The adoption is independent of every other difference, so "
              f"pass --partial to keep it and leave the rest to the chain", file=sys.stderr)
        return 1
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    Path(args[0]).write_bytes(cand.raw)
    if left:
        # --partial must EXIT 0 so post_step keeps the change and the chain continues
        # (post_step treats "changed the object, exit non-zero" as a hard failure and
        # stops the whole chain). The residual is reported, not signalled as a failure.
        print(f"{TOOL}: --partial: wrote {len(subs)} encoding adoption(s); {len(left)} "
              f"word(s) still differ at {_fmt(left)}", file=sys.stderr)
        return 0
    print(f"{TOOL}: wrote {len(subs)} encoding adoption(s); .text now equals retail")
    return 0


def _fmt(idx: list[int]) -> str:
    return " ".join(f"0x{i * 4:x}" for i in idx[:24]) + (" ..." if len(idx) > 24 else "")


if __name__ == "__main__":
    sys.exit(main(sys.argv))
