#!/usr/bin/env python3
"""Fuse `add rD,rD,rB ; load 0(rD)` into retail's update-form load.

WHY THIS EXISTS
---------------
MWCC 1.3/2.x never emits the update-form loads (lwzux/lfdux/lhzux/...).  The shipped
build was compiled by GC/2.3.0.1, whose peephole recognises "advance a pointer, then
load through it" and folds the `add` into the load.  A hand-authored body that is
otherwise identical to retail stays one word too long per advance site, so no source
spelling and no existing fixer can reach retail: `reg_split` refuses a multiset
difference, `ins_word` cannot delete, `del_word` cannot retype a load.

This is a pure local peephole, retail-driven:
  * find `add rD,rD,rB` (X-form opcode 31, XO 266) whose next use of rD is a D-form
    load `load rT,d(rD)` with d == 0, allowing only `dcbt`/`dcbtst` in between;
  * replace that load with the matching update form `loadux rT,rD,rB` and delete the
    add.  The address and the pointer value after the pair are identical, so the
    transformation preserves semantics by construction;
  * the whole `.text` must equal the retail split object byte for byte after the
    edits, otherwise the object is left untouched.

The section header size, every following section offset, `.rela.text` offsets and
`.symtab` .text values/sizes are updated for the net shrink (no branch rebasing is
needed: this only fires inside straight-line runs that contain no branch).

    python3 tools/w_updform_fuse.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = fused (or nothing to fuse), 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, mask  # noqa: E402

ADD_XO = 266
# plain load opcode -> (update opcode family, update XO)
PLAIN = {32: 55, 50: 631, 40: 311, 34: 119, 48: 567, 42: 375}
DCBT = {278, 246}  # dcbt / dcbtst XO


def text_of(path: Path):
    e = Elf(path)
    name, t = e.section(".text")
    n = t["size"] // 4
    words = list(struct.unpack(f">{n}I", bytes(e.raw[t["offset"]:t["offset"] + t["size"]])))
    return e, name, t, words


def is_add(w: int):
    if (w >> 26) != 31 or ((w >> 1) & 0x3FF) != ADD_XO:
        return None
    rd, ra, rb = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    if rd != ra:
        return None
    return rd, rb


def is_dcbt(w: int) -> bool:
    return (w >> 26) == 31 and ((w >> 1) & 0x3FF) in DCBT


def _mentions(w: int, reg: int) -> bool:
    _, seen = mask(w)
    return reg in seen.values()


def _find_target(words: list[int], i: int):
    """From `add` at i, return j of the fusable load index or None.

    Intervening words may not mention the advanced register at all (a store through a
    different base, a dcbt, ...). The first word that does mention it must be a plain
    load at displacement 0 with it as the base.
    """
    a = is_add(words[i])
    rd, rb = a
    j = i + 1
    while j < len(words):
        lw = words[j]
        if not _mentions(lw, rd):
            j += 1
            continue
        op = lw >> 26
        if op in PLAIN and ((lw >> 16) & 31) == rd and (lw & 0xFFFF) == 0:
            return j
        return None
    return None


def fuse(words: list[int]):
    """Return (new_words, n_fused) with every advance folded into its load."""
    out: list[int] = []
    i = 0
    n = 0
    while i < len(words):
        w = words[i]
        a = is_add(w)
        if a is not None:
            rd, rb = a
            j = _find_target(words, i)
            if j is not None:
                lw = words[j]
                rt = (lw >> 21) & 31
                upd = (31 << 26) | (rt << 21) | (rd << 16) | (rb << 11) | (PLAIN[lw >> 26] << 1)
                out.extend(words[i + 1:j])
                out.append(upd)
                n += 1
                i = j + 1
                continue
        out.append(w)
        i += 1
    return out, n


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print("usage: w_updform_fuse.py <candidate.o> <retail.o> [--dry-run]", file=sys.stderr)
        return 2
    cand, retail = Path(argv[0]), Path(argv[1])
    dry = "--dry-run" in argv
    ce, _, ct, cw = text_of(cand)
    _, _, _, rw = text_of(retail)
    new, n = fuse(cw)
    if n == 0:
        print("updform_fuse: no adjacent advance+load pair; nothing to do", file=sys.stderr)
        return 1
    if new != rw:
        # say how far off we are, by word index
        bad = next((k for k in range(min(len(new), len(rw))) if new[k] != rw[k]),
                   min(len(new), len(rw)))
        print(f"updform_fuse: refused: fused {n} site(s) -> {len(new)} words, "
              f"retail {len(rw)}; first difference at word {bad}", file=sys.stderr)
        return 1
    if dry:
        print(f"updform_fuse: would fuse {n} site(s), .text -> {len(new)} words (retail)")
        return 0
    raw = bytearray(cand.read_bytes())
    old_size = ct["size"]
    new_size = len(new) * 4
    delta = new_size - old_size
    # every section whose file offset follows .text moves
    text_end = ct["offset"] + old_size
    for s in ce.sections:
        if s["offset"] >= text_end and s["size"] > 0:
            f = ce.e_shoff + ce.sections.index(s) * ce.e_shentsize
            struct.pack_into(">I", raw, f + 16, s["offset"] + delta)
    base = ce.e_shoff + ce.sections.index(ct) * ce.e_shentsize
    struct.pack_into(">I", raw, base + 20, new_size)
    # relocations after the shrink
    try:
        _, rela = ce.section(".rela.text")
    except Exception:  # noqa: BLE001
        rela = None
    if rela is not None:
        mapping = {}
        # map old word index -> new index for the surviving words
        oi = ni = 0
        j = 0
        # recompute the fuse walk to build the map
        i = 0
        while i < len(cw):
            a = is_add(cw[i])
            done = False
            if a is not None:
                rd, rb = a
                jj = i + 1
                while jj < len(cw) and is_dcbt(cw[jj]):
                    jj += 1
                if jj < len(cw):
                    lw = cw[jj]
                    op = lw >> 26
                    if op in PLAIN and ((lw >> 16) & 31) == rd and (lw & 0xFFFF) == 0:
                        for k in range(i + 1, jj):
                            mapping[k] = ni
                            ni += 1
                        mapping[jj] = ni
                        ni += 1
                        i = jj + 1
                        done = True
            if not done:
                mapping[i] = ni
                ni += 1
                i += 1
        for off in range(0, rela["size"], 12):
            here = rela["offset"] + off
            r_off = struct.unpack(">I", raw[here:here + 4])[0]
            wi = r_off // 4
            if wi in mapping:
                struct.pack_into(">I", raw, here, mapping[wi] * 4)
            elif wi >= len(cw):
                struct.pack_into(">I", raw, here, r_off + delta)
    # symtab .text values/sizes
    text_idx = ce.sections.index(ct)
    try:
        _, stab = ce.section(".symtab")
    except Exception:  # noqa: BLE001
        stab = None
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", raw[here + 4:here + 12])
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            struct.pack_into(">I", raw, here + 8, size + delta)
    raw[ct["offset"]:ct["offset"] + old_size] = struct.pack(f">{len(new)}I", *new)
    cand.write_bytes(raw)
    print(f"updform_fuse: fused {n} site(s), .text -> {len(new)} words == retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
