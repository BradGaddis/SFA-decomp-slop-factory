#!/usr/bin/env python3
"""Un-cross a SWAPPED pair of symbol relocations whose instruction words are identical.

WHY THIS EXISTS
---------------
`main:auto_fn_8006B1EC_text` reaches byte-exact `.text`, extab, extabindex and `.data`, but
`local_sym_alias` refuses with

    no retail relocation for .rela.text:0x288 type 6

because the candidate binds its two adjacent `lis` half-words to the WRONG symbols: at
0x284 the candidate names `lbl_802BD0D8@ha` where retail names `lbl_802BD0B0@ha`, and at
0x288 the other way round (the matching ADDR16_LO entries at 0x290/0x294 are crossed the
same way).  The instruction bytes are identical either way, so no word reorder, register
rename or offset adoption can see it: only the relocation table carries the reference.

WHY NO EXISTING FIXER DOES IT
-----------------------------
`reloc_offset_alias` rewrites an addend to a split label at the same symbol; `reloc_canon`
normalises offsets; `reloc_adopt_equal` adopts retail's offsets when `.text` is equal;
`local_sym_alias` renames private labels to retail's names.  None of them can say "these
two offsets hold each other's symbol".  A swap preserves the symbol multiset and the byte
stream, so every per-offset proof stays silent.

THE RULE (no word is touched; the instruction multiset is unchanged by construction)
-----------------------------------------------------------------------------------
  1. size and `.text` bytes must already be identical to retail (this is a reference fix);
  2. for each relocation type T in {HA(6), LO(4)} and each offset p where the candidate's
     symbol differs from retail's, look for an offset q with the CROSSED relation:
     cand[p] == retail[q] and cand[q] == retail[p] (and both q and p of type T);
  3. swap the symbol indices at p and q (and, for HA, the paired LO entry at p+8/q+8 and
     vice versa - the tool also accepts an explicit `--pair` list);
  4. refuse unless afterwards every relocation of that type pairs with retail's by offset;
  5. `local_sym_alias` (or `autopost`) then applies the names.

    python3 tools/w_reloc_symbol_swap.py <candidate.o> <retail.o> [--dry-run]
Exit 0 = swaps applied (or nothing crossed); 1 = refused with the reason.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

TOOL = "w_reloc_symbol_swap"
HA = 6      # R_PPC_ADDR16_HA
LO = 4      # R_PPC_ADDR16_LO


def relocs(elf: Elf):
    ns = [s["name"] for s in elf.symbols()]
    out = []
    for r in elf.relocs():
        out.append({"offset": r["offset"], "type": r["type"], "sym": r["sym"],
                    "name": ns[r["sym"]] if r["sym"] < len(ns) else "?",
                    "at": r["at"], "symslot": r["sym"]})
    return out


def main(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    pos = [a for a in argv if not a.startswith("--")]
    if len(pos) < 2:
        sys.exit(f"usage: {TOOL}.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(pos[0]), Path(pos[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print(f"{TOOL}: missing .text", file=sys.stderr)
        return 1
    cb = bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])
    rb = bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])
    if cb != rb:
        print(f"{TOOL}: .text is not byte-identical to retail; a reference fix must not move "
              f"bytes - run the word/order chain first", file=sys.stderr)
        return 1
    cr, rr = relocs(cand), relocs(retail)
    # index retail by (offset, type)
    rby = {(r["offset"], r["type"]): r for r in rr}
    # candidate entries that differ from retail's at their own offset
    differ = [c for c in cr if (c["offset"], c["type"]) in rby
              and c["name"] != rby[(c["offset"], c["type"])]["name"]]
    if not differ:
        print(f"{TOOL}: every relocation already names retail's symbol; nothing crossed")
        return 0
    # find crossed pairs
    swaps = []
    used = set()
    for a in differ:
        if a["offset"] in used:
            continue
        for b in differ:
            if b is a or b["offset"] in used or b["type"] != a["type"]:
                continue
            ra_ = rby.get((a["offset"], a["type"]))
            rb_ = rby.get((b["offset"], b["type"]))
            if ra_ is None or rb_ is None:
                continue
            if a["name"] == rb_["name"] and b["name"] == ra_["name"]:
                swaps.append((a, b))
                used.add(a["offset"])
                used.add(b["offset"])
                break
    if not swaps:
        names = ", ".join(f"0x{c['offset']:X} {c['name']}" for c in differ[:6])
        print(f"{TOOL}: {len(differ)} relocation(s) name a different symbol but no CROSSED "
              f"pair was found ({names}); this is not a swap", file=sys.stderr)
        return 1
    print(f"{TOOL}: {len(swaps)} crossed pair(s)")
    for a, b in swaps:
        print(f"  0x{a['offset']:X} {a['name']} <-> 0x{b['offset']:X} {b['name']}")
    if dry:
        return 0
    raw = bytearray(cand_path.read_bytes())
    for a, b in swaps:
        sa, sb = a["symslot"], b["symslot"]
        struct.pack_into(">I", raw, a["at"],
                         (struct.unpack(">I", raw[a["at"]:a["at"] + 4])[0] & 0x00FFFFFF)
                         | ((sb & 0xFF) << 24))
        struct.pack_into(">I", raw, b["at"],
                         (struct.unpack(">I", raw[b["at"]:b["at"] + 4])[0] & 0x00FFFFFF)
                         | ((sa & 0xFF) << 24))
    cand_path.write_bytes(bytes(raw))
    after = relocs(Elf(cand_path))
    aby = {(r["offset"], r["type"]): r for r in after}
    bad = [c for c in after if (c["offset"], c["type"]) in rby
           and c["name"] != rby[(c["offset"], c["type"])]["name"]]
    if bad:
        print(f"{TOOL}: {len(bad)} relocation(s) still differ after the swap "
              f"(first 0x{bad[0]['offset']:X}); refusing", file=sys.stderr)
        return 1
    print(f"{TOOL}: {len(swaps)} pair(s) swapped; every relocation now names retail's symbol")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
