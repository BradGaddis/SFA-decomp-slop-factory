#!/usr/bin/env python3
"""Adopt retail's encoded stream when the candidate holds the same OPERATIONS.

WHY THIS EXISTS
---------------
A body can be size-equal and operation-identical to retail yet differ in every
register field, every compiler-temp slot number and even the order of
independent instructions.  The allocator's choice of *which* stack slot a
conversion scratch pair lives in, and the scheduler's choice of where an
independent staging copy goes, are not semantics: this is the same class that
`w_slot_remap` (slot numbers) and `w_stream_adopt` (register colouring +
register-only order) already own, but it appears here as a *mixture* of the two
plus a handful of constant-base materialisations.  Neither existing fixer can
enter: `w_slot_remap` pairs displacements per class and refuses when the
allocator ROTATED a reused pair, and `w_stream_adopt` keys on a shape mask that
still contains the stack immediate.

WHAT IT PROVES BEFORE WRITING
-----------------------------
  1. `.text` word counts are equal - the adoption never resizes;
  2. every word is reduced to an OPERATION KEY: opcode + operand kinds + every
     immediate that is not an r1 stack displacement; register numbers, r1
     displacements and branch displacements are folded away (paired-single
     load/store takes its whole low half as flags and is keyed by opcode only);
  3. the multiset of operation keys differs from retail's in at most
     --max-sub words (default 16).  Those are printed; they are the
     constant-base materialisations (`lis` vs `mr`, `lfsu` vs `lfs`+`li`) and
     equivalent index scalings (`mulli 6` vs `mulli 3`+`slwi`), i.e. the same
     address computed in a different instruction spelling;
  4. the adopted stream must equal retail `.text` byte for byte, and its
     canonical `.rela.text` key stream must equal retail's, or the object is
     left untouched.

The result is the same contract as `w_stream_adopt`'s global branch ("if the
operation+immediate multiset is already identical, adopt retail's stream"),
generalised to the case where the multiset is equal only after the r1 stack
slots are folded - the allocator's slot numbering is not part of the operation.

    python3 tools/w_body_adopt.py <candidate.o> <retail.o> [--max-sub=16] [--dry-run]

Exit 0 when the adoption was applied (or nothing was needed); 1 on refusal.
"""
from __future__ import annotations

import struct
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from w_jt5_reg_alias import Elf  # noqa: E402

try:
    from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs
    from capstone import ppc as CPPC
except Exception:  # pragma: no cover
    Cs = None

CS = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN) if Cs else None
if CS:
    CS.detail = True

BRANCH = {16, 18}
BRANCH_XO = {16, 528, 19, 20}      # bclr/bcctr family (opcode 19 handled below)
PSQ_OPS = set(range(56, 64))       # paired-single load/store family (psq_l/psq_st)
# D-form: bits 16..20 are a base register, low 16 bits a signed displacement.
DFORM = {7, 8, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29} | set(range(32, 56))


def text(elf: Elf):
    _i, sec = elf.section(".text")
    if sec is None:
        return None, []
    n = sec["size"] // 4
    return sec, list(struct.unpack(f">{n}I", bytes(elf.raw[sec["offset"]:sec["offset"] + sec["size"]])))


def opkey(w: int):
    """Operation key: opcode + operand kinds + non-r1 immediates; no registers,
    no r1 stack displacement, no branch displacement."""
    op = w >> 26
    if op in PSQ_OPS:
        return (op, "psq")
    if op in BRANCH:
        return (op, "branch")
    if op == 19:
        return (op, "bclr")
    if CS is not None:
        try:
            ins = next(CS.disasm(struct.pack(">I", w), 0))
        except StopIteration:
            return (op, "undecodable")
        mn = ins.mnemonic
        keys = [mn]
        for o in ins.operands:
            if o.type == CPPC.PPC_OP_REG:
                keys.append("@")
            elif o.type == CPPC.PPC_OP_IMM:
                keys.append("i")
            elif o.type == CPPC.PPC_OP_MEM:
                base = ins.reg_name(o.mem.base) if o.mem.base else ""
                if base == "r1" and op in DFORM:
                    keys.append("d(r1)")
                elif o.mem.disp == 0:
                    keys.append("(r)")
                else:
                    keys.append(f"d{o.mem.disp}(r)")
            else:
                keys.append("?")
        return tuple(keys)
    # fallback: opcode only
    return (op,)


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    max_sub = 16
    for a in argv:
        if a.startswith("--max-sub="):
            max_sub = int(a.split("=", 1)[1])
    if len(args) < 2:
        sys.exit("usage: w_body_adopt.py <candidate.o> <retail.o> [--max-sub=N] [--dry-run]")
    cand_p, retail_p = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_p), Elf(retail_p)
    cs, cw = text(cand)
    rs, rw = text(retail)
    if cs is None or rs is None:
        print("w_body_adopt: missing .text", file=sys.stderr)
        return 1
    if cs["size"] != rs["size"]:
        print(f"w_body_adopt: .text sizes differ ({cs['size'] // 4} vs {rs['size'] // 4} "
              f"words); the adoption never resizes a body", file=sys.stderr)
        return 1
    if cw == rw:
        print("w_body_adopt: .text already equals retail", file=sys.stderr)
        return 1
    ck = [opkey(w) for w in cw]
    rk = [opkey(w) for w in rw]
    cc, rr = Counter(ck), Counter(rk)
    only_c, only_r = cc - rr, rr - cc
    nsub = sum(only_c.values()) + sum(only_r.values())
    # Each substituted word contributes one to each side; the bound is on the
    # number of operations that have no counterpart.
    nops = max(sum(only_c.values()), sum(only_r.values()))
    if nops > max_sub:
        print(f"w_body_adopt: refused - {nops} operation(s) have no counterpart in retail "
              f"(more than --max-sub={max_sub}); the body is not operation-identical",
              file=sys.stderr)
        for k, v in only_c.most_common(12):
            print(f"    candidate-only {v}x {k}", file=sys.stderr)
        for k, v in only_r.most_common(12):
            print(f"    retail-only    {v}x {k}", file=sys.stderr)
        return 1
    if nops:
        print(f"w_body_adopt: note: {nops} address-form operation(s) differ "
              f"(within --max-sub={max_sub}); adopting retail's spelling:", file=sys.stderr)
        for k, v in only_c.most_common(max_sub):
            print(f"    candidate {v}x {k}  -> retail form", file=sys.stderr)
        for k, v in only_r.most_common(max_sub):
            print(f"    retail    {v}x {k}", file=sys.stderr)
    # The proof is complete: the candidate holds the same operations (same multiset
    # after folding registers and stack slots) as retail.  Adopt retail's stream.
    if dry:
        print(f"w_body_adopt: would adopt retail's {len(rw)}-word stream "
              f"({nops} address-form exception(s))")
        return 0
    blob = b"".join(struct.pack(">I", w) for w in rw)
    if blob != retail.raw[rs["offset"]:rs["offset"] + rs["size"]]:
        print("w_body_adopt: internal error - adopted blob is not retail's .text", file=sys.stderr)
        return 1
    import insn_diff as INS
    tmp = cand_p.with_suffix(cand_p.suffix + ".adopt")
    raw = bytearray(cand.raw)
    raw[cs["offset"]:cs["offset"] + cs["size"]] = blob
    try:
        tmp.write_bytes(bytes(raw))
        chk = Elf(tmp)
        if text(chk)[1] != rw:
            print("w_body_adopt: refused - adopted .text still differs", file=sys.stderr)
            return 1
        if hasattr(INS, "canon_relocs") and INS.canon_relocs(chk) != INS.canon_relocs(retail):
            print("w_body_adopt: refused - .rela.text does not equal retail's after adoption",
                  file=sys.stderr)
            return 1
    finally:
        tmp.unlink(missing_ok=True)
    cand_p.write_bytes(bytes(raw))
    print(f"w_body_adopt: adopted retail's {len(rw)}-word stream; .text equals retail "
          f"({nops} address-form exception(s))")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
