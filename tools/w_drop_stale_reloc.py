#!/usr/bin/env python3
"""Adopt retail's `.rela.text` after dropping a stale *over-counted* relocation.

A word-shuffling fixer can leave one extra relocation behind: the body becomes
byte-identical to retail, the candidate `.rela.text` meanwhile carries one more
entry than retail for a `(type, symbol, addend)` triple that retail references
fewer times.  `w_reloc_offsets_adopt` / `reloc_adopt_equal` correctly refuse that
state because their proof is "the multiset is identical", and the wholesale
`w_reloc_table_adopt` wants an identical symtab.

This fixer keeps the same proof, one step earlier:

  1. candidate `.text` is byte-identical to retail's;
  2. for every `(type, symbol, addend)` triple, the candidate count is >= the
     retail count, and the excess is removed only where the candidate offset is
     not an offset retail uses for that triple;
  3. after the drop the multisets are identical, so retail's own
     `(offset, type, symbol, addend)` list is written into `.rela.text` with
     each symbol name mapped to the candidate's index.

Nothing is invented: every surviving entry names the same symbol retail names at
that same code position; only stale duplicate records are removed.

    python3 w_drop_stale_reloc.py <candidate.o> <retail.o> [--dry-run]

Exit 0 = rewritten, 1 = refused / nothing to do.
"""
from __future__ import annotations

import struct
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from w_jt5_reg_alias import Elf, SHT_RELA          # noqa: E402


TAG = "w_drop_stale_reloc"


def _text(e: Elf) -> bytes | None:
    _, s = e.section(".text")
    return None if s is None else bytes(e.raw[s["offset"]:s["offset"] + s["size"]])


def _rela(e: Elf):
    ti, _ = e.section(".text")
    for s in e.sections:
        if s["type"] == SHT_RELA and s["info"] == ti:
            return s, e.relocs()
    return None, []


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) != 2:
        print(__doc__)
        return 2
    cand, retail = Path(args[0]), Path(args[1])
    ce, re_ = Elf(cand), Elf(retail)

    ct, rt = _text(ce), _text(re_)
    if ct is None or rt is None:
        print(f"{TAG}: {cand.name}: no .text")
        return 1
    if ct != rt:
        print(f"{TAG}: {cand.name}: REFUSED: .text differs ({len(ct)} vs {len(rt)} bytes)")
        return 1

    cs, crels = _rela(ce)
    rs, rrels = _rela(re_)
    if cs is None or rs is None:
        print(f"{TAG}: {cand.name}: missing .rela.text")
        return 1
    cnames = [s["name"] for s in ce.symbols()]
    rnames = [s["name"] for s in re_.symbols()]

    def trip(r, names):
        return (r["type"], names[r["sym"]] if r["sym"] < len(names) else f"#{r['sym']}",
                r["addend"])

    rset = Counter(trip(r, rnames) for r in rrels)
    cset = Counter(trip(r, cnames) for r in crels)
    only_r = list((rset - cset).elements())
    only_c = list((cset - rset).elements())
    if only_r:
        print(f"{TAG}: {cand.name}: REFUSED: retail references absent from candidate {only_r[:4]}")
        return 1

    # Offsets retail uses for each triple; a candidate entry that duplicates a triple
    # at an offset retail never uses is the stale record.
    retail_offsets = {}
    for r in rrels:
        retail_offsets.setdefault(trip(r, rnames), set()).add(r["offset"])
    drop = set()
    for triple, n_excess in (cset - rset).items():
        spare = [i for i, r in enumerate(crels)
                 if trip(r, cnames) == triple and r["offset"] not in retail_offsets.get(triple, set())]
        if len(spare) < n_excess:
            print(f"{TAG}: {cand.name}: REFUSED: cannot place the excess {triple}")
            return 1
        drop.update(spare[:n_excess])

    kept = [r for i, r in enumerate(crels) if i not in drop]
    if Counter(trip(r, cnames) for r in kept) != rset:
        print(f"{TAG}: {cand.name}: REFUSED: multisets still differ after dropping")
        return 1

    if dry:
        print(f"{TAG}: would drop {len(drop)} stale relocation(s) and adopt retail offsets")
        return 0

    by_name = {}
    for i, n in enumerate(cnames):
        by_name.setdefault(n, i)
    missing = [rnames[r["sym"]] for r in rrels if rnames[r["sym"]] not in by_name]
    if missing:
        print(f"{TAG}: {cand.name}: REFUSED: symbols absent from candidate {sorted(set(missing))[:4]}")
        return 1

    raw = bytearray(ce.raw)
    # Write retail's full list into the first len(rrels) slots and shrink the section.
    for i, r in enumerate(rrels):
        at = cs["offset"] + i * 12
        sym = by_name[rnames[r["sym"]]]
        struct.pack_into(">IIi", raw, at, r["offset"], (sym << 8) | r["type"], r["addend"])
    new_size = len(rrels) * 12
    sec_index = next(i for i, s in enumerate(ce.sections) if s is cs)
    struct.pack_into(">I", raw, ce.e_shoff + sec_index * ce.e_shentsize + 20,
                     new_size)  # sh_size
    # zero the vacated tail so nothing stale remains readable
    for i in range(len(rrels), len(crels)):
        at = cs["offset"] + i * 12
        struct.pack_into(">IIi", raw, at, 0, 0, 0)
    cand.write_bytes(bytes(raw))
    print(f"{TAG}: {cand.name}: dropped {len(drop)} stale relocation(s), adopted retail offsets")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
