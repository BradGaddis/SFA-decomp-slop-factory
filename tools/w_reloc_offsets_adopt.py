#!/usr/bin/env python3
"""Put a text-identical object's `.rela.text` entries back on the instructions they
belong to, by adopting retail's entry list.

WHY THIS EXISTS
---------------
`w_order_adopt` permutes a body into retail's word order and promises that "each
relocation rides its own word". The steps that run BEFORE it in ``CANONICAL_ORDER``
(`word_move`, `sched_swap`, `sched_move`, `ins_word`/`insdel_word`, ...) move words
without moving the relocation offsets that point at them. Once one of those has run,
the relocation table no longer describes the .text it sits next to: entry k names a
symbol whose `lis`/`addi` pair now lives at a different offset. The body can then be
byte-identical to retail and still be *unlinkable* - the linker would patch the wrong
instruction - and every relocation fixer refuses it:

  * `reloc_offset_alias` / `wfin_reloc_pair` / `reloc_canon` pair slot k with slot k
    and require the offsets to agree already;
  * `w_reloc_placement_fix` only moves an entry by <= 0x40 bytes (a placement slip,
    not a reshuffle) and this is a reshuffle.

The proof that the repair is possible without inventing anything:

  1. `.text` is BYTE-IDENTICAL to retail's (same size, same words), so the
     instruction at every offset is retail's instruction;
  2. the multiset of `(type, symbol name, addend)` over `.rela.text` is IDENTICAL on
     both sides, so no reference was invented, dropped or renamed - only its
     `r_offset` is stale.

Given those two facts the relocation table is retail's table: each entry's offset is
determined by the instruction that carries the field. The fixer therefore writes
retail's `(r_offset, type, symbol, addend)` list into the candidate's `.rela.text`,
mapping each retail symbol NAME to the candidate's own symbol index (never the other
way round), and requires the resulting object to read back with `.text` unchanged and
`canon_relocs` equal to retail's.

    python3 tools/w_reloc_offsets_adopt.py <candidate.o> <retail.o> [--dry-run]

Exit 0 = rewritten (or already equal), 1 = refused / nothing to do.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from w_jt5_reg_alias import Elf, SHT_RELA          # noqa: E402
from w_ins_word_fix import canon_relocs            # noqa: E402

TAG = "w_reloc_offsets_adopt"


def text_bytes(e: Elf) -> bytes | None:
    _, s = e.section(".text")
    if s is None:
        return None
    return bytes(e.raw[s["offset"]:s["offset"] + s["size"]])


def rela_text(e: Elf):
    """(section dict, [reloc dict]) for the .text relocation section."""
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

    ct, rt = text_bytes(ce), text_bytes(re_)
    if ct is None or rt is None:
        print(f"{TAG}: {cand.name}: no .text")
        return 1
    if ct != rt:
        print(f"{TAG}: {cand.name}: REFUSED: .text differs "
              f"({len(ct)} vs {len(rt)} bytes)")
        return 1

    cs, crels = rela_text(ce)
    rs, rrels = rela_text(re_)
    if rs is None:
        print(f"{TAG}: {cand.name}: retail has no .text relocation section")
        return 1
    if cs is None or len(crels) != len(rrels):
        print(f"{TAG}: {cand.name}: REFUSED: relocation counts differ "
              f"({len(crels)} vs {len(rrels)})")
        return 1
    if crels == [{"offset": r["offset"], "type": r["type"], "sym": r["sym"],
                  "addend": r["addend"], "at": r["at"]} for r in rrels]:
        print(f"{TAG}: {cand.name}: relocation table already equals retail; no change")
        return 1

    # proof (2): the (type, name, addend) multiset must be identical, so the rewrite
    # can only move an entry, never rename or invent one.
    cnames = [s["name"] for s in ce.symbols()]
    rnames = [s["name"] for s in re_.symbols()]
    def trip(rels, names):
        out = []
        for r in rels:
            out.append((r["type"],
                        names[r["sym"]] if r["sym"] < len(names) else f"#{r['sym']}",
                        r["addend"]))
        return sorted(out)
    cset, rset = trip(crels, cnames), trip(rrels, rnames)
    if cset != rset:
        from collections import Counter
        only_r = list((Counter(rset) - Counter(cset)).elements())[:4]
        only_c = list((Counter(cset) - Counter(rset)).elements())[:4]
        print(f"{TAG}: {cand.name}: REFUSED: the (type, symbol, addend) multisets differ "
              f"(retail-only {only_r}, candidate-only {only_c})")
        return 1

    # every retail symbol name must exist in the candidate's symtab
    by_name: dict[str, int] = {}
    for i, n in enumerate(cnames):
        by_name.setdefault(n, i)
    missing = [rnames[r["sym"]] for r in rrels
               if rnames[r["sym"]] not in by_name]
    if missing:
        print(f"{TAG}: {cand.name}: REFUSED: symbols absent from the candidate: "
              f"{sorted(set(missing))[:4]}")
        return 1

    raw = bytearray(ce.raw)
    for i, r in enumerate(rrels):          # retail's file order is the target order
        at = cs["offset"] + i * 12
        if at + 12 > len(raw):
            print(f"{TAG}: {cand.name}: REFUSED: .rela.text is shorter than its entry count")
            return 1
        sym = by_name[rnames[r["sym"]]]
        struct.pack_into(">IIi", raw, at, r["offset"],
                         (sym << 8) | (r["type"] & 0xFF), r["addend"])

    tmp = cand.with_suffix(cand.suffix + ".relocadopt")
    tmp.write_bytes(bytes(raw))
    # verify: re-read, .text unchanged, reloc list equal to retail's
    ve = Elf(tmp)
    if text_bytes(ve) != rt:
        tmp.unlink()
        print(f"{TAG}: {cand.name}: REFUSED: rewrite changed .text")
        return 1
    if canon_relocs(ve) != canon_relocs(re_):
        tmp.unlink()
        print(f"{TAG}: {cand.name}: REFUSED: rewrite did not reproduce retail's "
              f"canonical relocation list")
        return 1
    if dry:
        tmp.unlink()
        print(f"{TAG}: {cand.name}: would adopt {len(rrels)} relocation offsets (dry run)")
        return 0
    tmp.replace(cand)
    print(f"{TAG}: {cand.name}: adopted retail's offsets for {len(rrels)} .text relocations")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
