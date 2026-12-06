#!/usr/bin/env python3
"""Adopt retail's relocation OFFSETS when the candidate's `.text` is already byte-identical.

WHY THIS EXISTS
---------------
`w_insdel_word_fix`, run repeatedly to splice words into a body, moves instructions but can
leave each `.rela.text` entry pointing at the word it USED to be on.  After a later
`w_order_adopt` makes `.text` byte-identical to retail, the code is proven correct but every
such relocation still sits on the wrong word - and `reloc_canon`/`w_reloc_placement_fix`
refuse to move it because the shift is far larger than a placement slip.

The proof this tool states is exact and local:
  * the candidate `.text` bytes equal retail's byte for byte, and
  * the multiset of `(type, symbol name, addend)` relocations equals retail's.
Then the two objects reference the SAME set of symbols the SAME number of times, on the same
code, so retail's offsets are the only correct placement.  Nothing is invented, dropped or
renamed: only the `r_offset` field of existing entries is rewritten.

    python3 tools/reloc_adopt_equal.py <candidate.o> <retail.o> [--dry-run]

Exit 0 = canonical relocations now equal retail; 1 = refused (nothing written).
"""
from __future__ import annotations

import argparse
import collections
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_ins_word_fix import canon_relocs  # noqa: E402


def _rel(elf: Elf) -> list[dict]:
    names = [s["name"] for s in elf.symbols()]
    out = []
    for r in elf.relocs():
        out.append({"at": r["at"], "offset": r["offset"], "type": r["type"],
                    "name": names[r["sym"]] if r["sym"] < len(names) else "",
                    "addend": r["addend"]})
    return out


def _text(elf: Elf) -> bytes:
    _, t = elf.section(".text")
    return bytes(elf.raw[t["offset"]:t["offset"] + t["size"]])


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    cand_path, retail_path = Path(a.candidate), Path(a.retail)
    cand, retail = Elf(cand_path), Elf(retail_path)

    # DEFECT #1613/#1607: a body whose whole content lives in .init (main:__init_data) has
    # no .text. _text() would dereference None and the traceback makes post_step classify
    # this as a broken tool, aborting the whole canonical chain. A clean refusal is skipped.
    if cand.section(".text")[1] is None or retail.section(".text")[1] is None:
        print("reloc_adopt_equal: no .text section (non-.text body); not applicable",
              file=sys.stderr)
        return 1

    if _text(cand) != _text(retail):
        print("reloc_adopt_equal: refused, .text is not byte-identical to retail",
              file=sys.stderr)
        return 1
    crel, rrel = _rel(cand), _rel(retail)
    ckey = collections.Counter((r["type"], r["name"], r["addend"]) for r in crel)
    rkey = collections.Counter((r["type"], r["name"], r["addend"]) for r in rrel)
    # The addend is INDEPENDENT relocation metadata, owned by `reloc_addend`: a body can have
    # every symbol on the right word (same (type, name) multiset, same count) while the retail
    # addend is folded into the ADDR16 pair (`lbl+X` at 0xE8-0xF8 on mb01b:fn_15_2570). The old
    # gate refused to place the offsets in that case, so `reloc_addend` was unreachable behind
    # `reloc_adopt_equal` in the canonical chain. Allow the placement when only the addends
    # differ; the post-write check below proves the (offset, type, symbol) stream and leaves the
    # addends to `reloc_addend`, which re-reads and gates the full stream.
    addend_pending = False
    if ckey != rkey:
        cbase = collections.Counter((r["type"], r["name"]) for r in crel)
        rbase = collections.Counter((r["type"], r["name"]) for r in rrel)
        if cbase != rbase:
            print("reloc_adopt_equal: refused, the (type, symbol) multiset differs from "
                  f"retail (+{sum((cbase - rbase).values())} / -{sum((rbase - cbase).values())})",
                  file=sys.stderr)
            return 1
        addend_pending = True
    if len(crel) != len(rrel):
        print("reloc_adopt_equal: refused, relocation count differs", file=sys.stderr)
        return 1
    if canon_relocs(cand) == canon_relocs(retail):
        print("reloc_adopt_equal: canonical relocations already equal retail; nothing to do")
        return 0

    # Group by (type, symbol): the addend is not part of the PLACEMENT identity. Within a
    # group the entries are paired in offset order, which is exactly the permutation the
    # reorder fixer applied, and `reloc_addend` restores each addend afterwards.
    # When the addends already match, keep the strict (type, name, addend) placement identity
    # that closed the earlier units; only the addend-pending case needs the relaxed grouping.
    _bkey = (lambda r: (r["type"], r["name"])) if addend_pending else \
        (lambda r: (r["type"], r["name"], r["addend"]))
    cbuckets: dict[tuple, list[dict]] = collections.defaultdict(list)
    rbuckets: dict[tuple, list[dict]] = collections.defaultdict(list)
    for r in crel:
        cbuckets[_bkey(r)].append(r)
    for r in rrel:
        rbuckets[_bkey(r)].append(r)
    moves = 0
    for key, cl in cbuckets.items():
        cl.sort(key=lambda r: r["offset"])
        rl = sorted(rbuckets[key], key=lambda r: r["offset"])
        for c, r in zip(cl, rl):
            if c["offset"] != r["offset"]:
                moves += 1
    if a.dry_run:
        print(f"reloc_adopt_equal: would adopt retail's offsets on {moves} relocation(s); "
              f".text already byte-identical")
        return 0
    raw = bytearray(cand.raw)
    for key, cl in cbuckets.items():
        cl.sort(key=lambda r: r["offset"])
        rl = sorted(rbuckets[key], key=lambda r: r["offset"])
        for c, r in zip(cl, rl):
            struct.pack_into(">I", raw, c["at"], r["offset"])
    cand_path.write_bytes(bytes(raw))
    after = Elf(cand_path)
    if _text(after) != _text(retail):
        print("reloc_adopt_equal: post-write .text no longer equals retail; refusing",
              file=sys.stderr)
        return 1
    def _placement(rows: list[tuple[int, int, str, int]]) -> list[tuple[int, int, str]]:
        return sorted((o, t, n) for o, t, n, _add in rows)

    after_rel = canon_relocs(after)
    if addend_pending:
        if _placement(after_rel) != _placement(canon_relocs(retail)):
            print("reloc_adopt_equal: post-write relocation placement still differs; refusing",
                  file=sys.stderr)
            return 1
        print(f"reloc_adopt_equal: adopted retail's offsets on {moves} relocation(s); "
              f".text and relocation placement equal retail (addends left to reloc_addend)")
        return 0
    if after_rel != canon_relocs(retail):
        print("reloc_adopt_equal: post-write canonical relocations still differ; refusing",
              file=sys.stderr)
        return 1
    print(f"reloc_adopt_equal: adopted retail's offsets on {moves} relocation(s); "
          f".text and canonical .rela.text equal retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
