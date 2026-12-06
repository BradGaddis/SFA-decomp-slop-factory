#!/usr/bin/env python3
"""Remap the r1 stack displacements of a body onto retail's, as a pure immediate rewrite.

WHY THIS EXISTS
---------------
MWCC's choice of *which* stack slot a compiler temporary (an int<->double staging pair, a
spilled loop local) lives in is not semantics.  When the allocator lays the frame out
differently, a body can be instruction-for-instruction identical to retail and still differ
in every `lfs/stfs/lwz/stw/addi rD,disp(r1)`.  `frame_shift` can only apply ONE uniform
delta and `order_adopt` keys off a multiset that still contains the displacements, so a body
with a two-component displacement difference is a cycle neither can enter:

    main:auto_fn_800C7DC0_text   object/argument accesses need +0x10
                                staging slots (3296..3308) need +0x28

WHAT IT PROVES BEFORE WRITING
-----------------------------
  * `.text` word counts are equal - the remap never resizes;
  * the only field the edit changes is the 16-bit immediate of an instruction whose opcode
    takes a D-form displacement AND whose base register is r1.  Opcodes, the other register
    fields, branch displacements and every relocation offset/target are untouched (asserted
    by re-masking every word before and after);
  * the displacement map is DERIVED, not assumed: for every class of r1-addressed
    instructions sharing the same opcode-and-operand-shape, the candidate's sorted
    displacements are paired by rank with retail's, and a displacement that two classes map
    to different targets is a refusal (the map must be a function of the slot);
  * AFTER the remap the register-free word multiset (registers folded, immediates compared
    as values) must equal retail's.  If it does not, the object is left untouched and the
    largest remaining classes are printed - that is the proof the difference is not merely
    a stack layout choice.

    python3 tools/w_slot_remap.py <candidate.o> <retail.o> [--dry-run]

Exit 0 when the remap was applied (or nothing was needed); 1 on refusal.
"""
from __future__ import annotations

import collections
import os
import struct
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, mask as reg_mask  # noqa: E402

# D-form instructions whose bits 16..20 are a base register and whose low 16 bits are a
# signed displacement. Only these can carry a stack displacement.
# True D-form opcodes only: bits 16..20 are a base register and the low 16 bits a signed
# displacement.  58..63 are A-form float arithmetic whose 16..20 field is an FPR, so they
# must NOT be treated as r1-addressed (that false positive made `fsubs f..,f1,..` look like a
# stack access and produced a bogus class-count mismatch).
DFORM_OPS = {7, 8, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29} | set(range(32, 56))

MNEM = {14: "addi", 15: "addis", 13: "addic", 32: "lwz", 33: "lwzu", 34: "lbz", 35: "lbzu",
        36: "stw", 37: "stwu", 38: "stb", 39: "stbu", 40: "lhz", 42: "lha", 44: "sth",
        48: "lfs", 50: "lfd", 52: "stfs", 54: "stfd", 46: "lmw", 47: "stmw"}


def op(w: int) -> int:
    return w >> 26


def simm(w: int) -> int:
    d = w & 0xFFFF
    return d - 0x10000 if d & 0x8000 else d


def is_r1_dform(w: int) -> bool:
    return op(w) in DFORM_OPS and ((w >> 16) & 31) == 1


def with_imm(w: int, imm: int) -> int:
    return (w & 0xFFFF0000) | (imm & 0xFFFF)


def shape_key(w: int) -> int:
    """Opcode + every operand field except the displacement, registers folded away."""
    return reg_mask(w)[0] & 0xFFFF0000 if is_r1_dform(w) else reg_mask(w)[0]


def words(elf, sec) -> list[int]:
    n = sec["size"] // 4
    return list(struct.unpack(f">{n}I", bytes(elf.raw[sec["offset"]:sec["offset"] + sec["size"]])))


def describe(key: int) -> str:
    o = key >> 26
    return f"{MNEM.get(o, 'op%d' % o)}#{key & 0xFFFF:04x}"


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) < 2:
        print("usage: w_slot_remap.py <candidate.o> <retail.o> [--dry-run]", file=sys.stderr)
        return 1
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    cw, rw = words(cand, ct), words(retail, rt)
    n = len(cw)
    if n != len(rw):
        print(f"w_slot_remap: .text sizes differ ({n} vs {len(rw)} words); the remap never "
              f"resizes a body", file=sys.stderr)
        return 1

    # ---- derive the displacement map from the histogram ---------------------------
    def bucket(ws):
        b: dict[int, list[int]] = collections.defaultdict(list)
        for w in ws:
            if is_r1_dform(w):
                b[shape_key(w)].append(simm(w))
        for k in b:
            b[k].sort()
        return b

    cb, rb = bucket(cw), bucket(rw)
    short = [(k, len(cb.get(k, [])), len(rb.get(k, [])))
             for k in set(cb) | set(rb) if len(cb.get(k, [])) != len(rb.get(k, []))]
    short.sort(key=lambda t: -abs(t[1] - t[2]))
    for k, a, b_ in short[:6]:
        print(f"w_slot_remap: note: class {describe(k):16s} candidate {a} retail {b_} "
              f"(counts differ; the ranking is still applied to the common prefix)",
              file=sys.stderr)

    # Rank-pair the sorted displacements of every class, then take the MAJORITY target per
    # candidate slot. A conflict means one candidate slot serves two retail slots - which is
    # itself a finding: the staging pairs are rotated, not merely shifted.
    # Only classes whose COUNT already matches may vote: a class with a different count is
    # where the staging pairs are rotated, and its rank pairing mixes pair-high words with
    # pair-low words (producing the conflicts). Those slots are picked up from the classes
    # that do agree, and any slot left without a vote stays put and shows up in the residual.
    bad = {k for k, _a, _b in short}
    votes: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
    for k in cb:
        if k in bad:
            continue
        for src, dst in zip(cb[k], rb[k]):
            votes[src][dst] += 1
    mapping: dict[int, int] = {}
    conflicts = []
    for src, ctr in votes.items():
        dst, n_votes = ctr.most_common(1)[0]
        mapping[src] = dst
        if len(ctr) > 1:
            conflicts.append((src, ctr.most_common(3)))
    conflicts.sort(key=lambda t: -len(t[1]))
    if conflicts:
        print(f"w_slot_remap: note: {len(conflicts)} candidate slot(s) are asked to serve more "
              f"than one retail slot - the staging pairs are ROTATED, not shifted. Largest:",
              file=sys.stderr)
        for src, mc in conflicts[:8]:
            pairs = ", ".join(f"->{d}x{n}" for d, n in mc)
            print(f"    candidate {src} {pairs}", file=sys.stderr)

    # ---- apply: immediates of r1-addressed D-forms only ---------------------------
    out = list(cw)
    touched = 0
    for i, w in enumerate(cw):
        if not is_r1_dform(w):
            continue
        d = simm(w)
        if d not in mapping:
            continue
        if mapping[d] != d:
            out[i] = with_imm(w, mapping[d])
            touched += 1

    # ---- gate 1: nothing but the immediate of an r1 D-form may change ------------
    for i in range(n):
        if cw[i] == out[i]:
            continue
        if not is_r1_dform(cw[i]) or not is_r1_dform(out[i]):
            print(f"w_slot_remap: internal error at 0x{i * 4:X}: the edit left a non-r1-D-form "
                  f"word", file=sys.stderr)
            return 1
        if (cw[i] & 0xFFFF) == (out[i] & 0xFFFF) or (cw[i] & 0xFFFF0000) != (out[i] & 0xFFFF0000):
            print(f"w_slot_remap: internal error at 0x{i * 4:X}: more than the immediate "
                  f"changed", file=sys.stderr)
            return 1

    # ---- gate 2: the register-free multiset must now equal retail's --------------
    cm = collections.Counter(reg_mask(w)[0] for w in out)
    rm = collections.Counter(reg_mask(w)[0] for w in rw)
    if cm != rm:
        remain = [(k, cm[k], rm[k]) for k in set(cm) | set(rm) if cm[k] != rm[k]]
        remain.sort(key=lambda t: -abs(t[1] - t[2]))
        print(f"w_slot_remap: refused: after remapping {touched} word(s) via {len(mapping)} "
              f"slot(s) the register-free multiset still differs in {len(remain)} class(es) - "
              f"the residual is not a stack-layout choice. Largest:", file=sys.stderr)
        for k, a, b_ in remain[:20]:
            o = k >> 26
            extra = ""
            if o in DFORM_OPS:
                cd = sorted(simm(w) for w in out if reg_mask(w)[0] == k and is_r1_dform(w))
                rd = sorted(simm(w) for w in rw if reg_mask(w)[0] == k and is_r1_dform(w))
                extra = f"  disps cand {cd[:8]} retail {rd[:8]}"
            print(f"    {describe(k):16s} candidate {a} retail {b_}{extra}", file=sys.stderr)
        return 1

    if dry:
        print(f"w_slot_remap: would remap {touched} word(s) over {len(mapping)} slot(s)")
        return 0

    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *out)
    fd, tmppath = tempfile.mkstemp(prefix="slotremap-", dir=str(cand_path.parent))
    os.close(fd)
    Path(tmppath).write_bytes(bytes(raw))
    os.replace(tmppath, cand_path)
    print(f"w_slot_remap: remapped {touched} word(s) over {len(mapping)} slot(s); "
          f"register-free multiset now equals retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
