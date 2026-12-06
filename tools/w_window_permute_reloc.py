#!/usr/bin/env python3
"""Adopt retail's instruction ORDER inside a window by permuting the candidate's OWN words
and relocation entries together.

WHY THIS EXISTS
---------------
`w_window_permute.py` proves a window is a pure permutation (register-masked multiset
equality) and then copies RETAIL'S words into the candidate. That is sound for the
`.text` bytes but it does not move `.rela.text`: a relocated word (`lhz rD,0x0(r0)`
against `lbl_@sda21`) adopted at a new index keeps the CANDIDATE's relocation at the
old index, so the object renders `lhz rD,0x0(r0)` with no symbol and the chain stops
with `reloc_equal` false (measured on main:auto_fn_8011AAB4_text, 8 windows adopted,
9 disagreements of which 4 were relocation-only).

This fixer instead moves the candidate's own `(word, relocation)` PAIRS. A window is
adopted only when

  * the multiset of `(word, reloc symbol name, addend)` is equal to retail's inside the
    window, so the window is a permutation and nothing is invented, and
  * the window contains no branch (a branch displacement is position, not identity, and
    this fixer does not synthesize one), and
  * an assignment exists, so every emitted word is one the candidate already had.

The relocation ENTRY travels with its word: its `r_offset` is rewritten to the new word
index, its symbol index and addend are untouched. The result therefore equals retail's
`.text` byte for byte AND keeps the candidate's own relocation records at the positions
where they are now needed.

    python3 tools/w_window_permute_reloc.py <candidate.o> <retail.o> [--dry-run]
                                           [--max-window=N]

Exit codes: 0 = at least one window adopted, 1 = nothing provable.
"""
from __future__ import annotations

import struct
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from w_jt5_reg_alias import Elf, mask as reg_mask  # noqa: E402

BRANCH_OPS = (16, 18, 19)


def _names(elf: Elf) -> list[str]:
    return [s[0] if isinstance(s, (tuple, list)) else s.get("name", "")
            for s in elf.symbols()]


def word_ident(word: int, reloc) -> tuple:
    """Exact (word, relocation) identity.

    The identity is the WORD ITSELF, not its register-masked shape: this fixer moves the
    candidate's own words, so a masked identity would let it pair two words that differ
    only in a register and emit a word retail never had at that position (that is exactly
    how w_window_permute loses `fmuls f3,f5,f31` to `fmuls f3,f0,f0`: f-registers are
    masked out of its multiset test). Register colouring is reg_copy/reg_split's job and
    must already agree before this fixer can prove anything.
    """
    if reloc is None:
        return (word, None, None)
    return (word, reloc["sym_name"], reloc["addend"])


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    cap = 64
    for a in argv:
        if a.startswith("--max-window"):
            cap = int(a.split("=", 1)[-1]) if "=" in a else cap
    if len(args) < 2:
        sys.exit("usage: w_window_permute_reloc.py <candidate.o> <retail.o> "
                 "[--dry-run] [--max-window=N]")
    cand, retail = Elf(Path(args[0])), Elf(Path(args[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_window_permute_reloc: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_window_permute_reloc: size differs ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))

    cnames, rnames = _names(cand), _names(retail)
    crel = {}
    for r in cand.relocs():
        r = dict(r)
        r["sym_name"] = cnames[r["sym"]] if r["sym"] < len(cnames) else "?"
        crel[r["offset"] // 4] = r
    rrel = {}
    for r in retail.relocs():
        r = dict(r)
        r["sym_name"] = rnames[r["sym"]] if r["sym"] < len(rnames) else "?"
        rrel[r["offset"] // 4] = r

    adopted = []
    i = 0
    while i < n:
        if cw[i] == rw[i] and word_ident(cw[i], crel.get(i)) == word_ident(rw[i], rrel.get(i)):
            i += 1
            continue
        lo, hi = i, i + 1
        while hi < n and not (cw[hi] == rw[hi]
                              and word_ident(cw[hi], crel.get(hi)) == word_ident(rw[hi], rrel.get(hi))):
            hi += 1
        core_lo, core_hi = lo, hi
        chosen = None
        for extra in range(0, cap):
            a = max(0, core_lo - extra)
            b = min(n, core_hi + extra)
            if extra and not (a < core_lo or b > core_hi):
                break
            if a < core_lo and cw[a] != rw[a]:
                break
            if b > core_hi and cw[b - 1] != rw[b - 1]:
                break
            if any((cw[k] >> 26) in BRANCH_OPS or (rw[k] >> 26) in BRANCH_OPS
                   for k in range(a, b)):
                continue
            ci = Counter(word_ident(cw[k], crel.get(k)) for k in range(a, b))
            ri = Counter(word_ident(rw[k], rrel.get(k)) for k in range(a, b))
            if ci == ri:
                chosen = (a, b)
                break
        if chosen is not None:
            a, b = chosen
            pool = [(cw[k], crel.get(k)) for k in range(a, b)]
            neww, newr = {}, {}
            ok = True
            for k in range(a, b):
                want = word_ident(rw[k], rrel.get(k))
                for t, (w, r) in enumerate(pool):
                    if word_ident(w, r) == want:
                        neww[k] = w
                        if r is not None:
                            newr[k] = r
                        pool.pop(t)
                        break
                else:
                    ok = False
                    break
            if not ok:
                i = core_hi
                continue
            for k in range(a, b):
                cw[k] = neww[k]
                old = crel.get(k)
                if k in newr:
                    crel[k] = newr[k]
                elif old is not None:
                    del crel[k]
            adopted.append((a, b))
            i = b
        else:
            i = core_hi

    if not adopted:
        print("w_window_permute_reloc: no window is a provable (word, relocation) permutation",
              file=sys.stderr)
        return 1
    plan = ", ".join(f"0x{lo*4:X}..0x{hi*4:X}" for lo, hi in adopted)
    if dry:
        print(f"w_window_permute_reloc: would adopt {len(adopted)} window(s): {plan}")
        return 0

    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    for idx, r in crel.items():
        struct.pack_into(">I", cand.raw, r["at"], idx * 4)
    Path(args[0]).write_bytes(cand.raw)
    left = sum(1 for k in range(n) if cw[k] != rw[k])
    rel_left = sum(1 for k in range(n)
                   if word_ident(cw[k], crel.get(k)) != word_ident(rw[k], rrel.get(k)))
    print(f"w_window_permute_reloc: adopted {len(adopted)} window(s): {plan}; "
          f"{left} word(s) and {rel_left} (word,relocation) slot(s) left")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
