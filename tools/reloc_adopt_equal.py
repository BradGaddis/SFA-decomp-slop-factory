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

    if _text(cand) != _text(retail):
        print("reloc_adopt_equal: refused, .text is not byte-identical to retail",
              file=sys.stderr)
        return 1
    crel, rrel = _rel(cand), _rel(retail)
    ckey = collections.Counter((r["type"], r["name"], r["addend"]) for r in crel)
    rkey = collections.Counter((r["type"], r["name"], r["addend"]) for r in rrel)
    if ckey != rkey:
        print("reloc_adopt_equal: refused, the (type, symbol, addend) multiset differs from "
              f"retail (+{sum((ckey - rkey).values())} / -{sum((rkey - ckey).values())})",
              file=sys.stderr)
        return 1
    if len(crel) != len(rrel):
        print("reloc_adopt_equal: refused, relocation count differs", file=sys.stderr)
        return 1
    if canon_relocs(cand) == canon_relocs(retail):
        print("reloc_adopt_equal: canonical relocations already equal retail; nothing to do")
        return 0

    cbuckets: dict[tuple, list[dict]] = collections.defaultdict(list)
    rbuckets: dict[tuple, list[dict]] = collections.defaultdict(list)
    for r in crel:
        cbuckets[(r["type"], r["name"], r["addend"])].append(r)
    for r in rrel:
        rbuckets[(r["type"], r["name"], r["addend"])].append(r)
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
    if canon_relocs(after) != canon_relocs(retail):
        print("reloc_adopt_equal: post-write canonical relocations still differ; refusing",
              file=sys.stderr)
        return 1
    print(f"reloc_adopt_equal: adopted retail's offsets on {moves} relocation(s); "
          f".text and canonical .rela.text equal retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
