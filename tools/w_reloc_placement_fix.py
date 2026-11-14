#!/usr/bin/env python3
"""Move an address relocation from the consumer it was emitted on back onto the
materialising instruction that defines the same symbol.

WHY THIS EXISTS
---------------
A symbol address is materialised by mwcc as

    lis  rB, sym@ha
    addi rD, rB, sym@l        <- the low half belongs HERE

and every consumer then indexes off rD with no relocation of its own.  When the
candidate's `.text` is already the right words in the wrong order, the relocation
table can still disagree about WHICH word owns the `@l`/`@ha` field: measured on
main:auto_fn_800EA548_text, the candidate carries `R_PPC_ADDR16_LO lbl_8025AFE0`
on the `extsb` word that occupies retail's `addi r0,r4,@l` slot, and the same for
`lbl_80215100`.  The `.text` multiset is identical, so no instruction needs to
change - only the offsets in `.rela.text`.

That one-byte-per-entry slip is not cosmetic: it blocks `w_order_adopt`, whose
word pairing keys on (instruction, relocation) so that a `lis r3, A` can never be
permuted into a `lis r3, B` slot.  With the relocations off their instructions no
permutation exists and the unit stalled at 93.02 folded with `.text` equal as a
multiset - i.e. one relocation move away from the ordering pass.

WHAT IT DOES
------------
  1. Reads both objects' `.text` words, `.rela.text`, and symbol names.
  2. Builds the pairing multiset `(masked instruction key, (symbol, addend) | None)`
     for each side - the same key `w_order_adopt.pair_order` uses.
  3. If the two multisets are already equal the object is already right: exit 0
     without writing (a second run is a no-op, which is what makes this safe to
     leave in a fixer chain).
  4. Otherwise, for every relocation that is missing from the pairing, it looks for
     the unique word in the candidate whose instruction key is the one retail
     pairs that relocation with, requires that word to be an address-materialising
     form (`addi`/`ori` with a zero immediate for `@l`, `lis` with a zero immediate
     for `@ha`), requires the move to be <= 0x40 bytes and one-to-one, and rewrites
     the entry's `r_offset`.
  5. Re-encodes `.rela.text` sorted by offset (the order the linker and the retail
     object both use) and re-reads the object.

THE GATE (refusals leave the object untouched)
---------------------------------------------
  * the two `.text` streams must have the same word count and the same
    register-free instruction multiset (otherwise this is a code difference, not a
    relocation one);
  * the set of `(type, symbol, addend)` triples must be identical on both sides -
    this fixer never invents, drops or renames a relocation;
  * every moved entry must find exactly ONE candidate word with the required
    instruction key, and that word must already be an address materialisation;
  * after the edit the pairing multiset must equal retail's EXACTLY;
  * when the candidate `.text` is additionally byte-identical to retail's, the
    canonical relocation list (`offset, type, symbol, addend`) must equal retail's
    exactly as well - the strict form of the same proof.

    python3 tools/w_reloc_placement_fix.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = pairing equal (fixed or already correct), 1 = refused.
"""
from __future__ import annotations

import argparse
import collections
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_ins_word_fix import words  # noqa: E402
from w_order_adopt import _key, _reloc_key  # noqa: E402

R_PPC_ADDR16_HA = 6
R_PPC_ADDR16_LO = 4
# D-form `addi` / `addic` / `ori` and the `lis` form.  A relocation of the low half
# belongs on an addi/ori whose immediate is zero; the high half belongs on a `lis`
# whose immediate is zero.  Anything else is a consumer, not a materialisation.
OP_ADDI, OP_ADDIC, OP_LIS, OP_ORI = 14, 12, 15, 24
MATERIALISE = {R_PPC_ADDR16_LO: (OP_ADDI, OP_ADDIC, OP_ORI),
               R_PPC_ADDR16_HA: (OP_LIS,)}
MAX_SHIFT = 0x40


class Refuse(Exception):
    pass


def imm16(w: int) -> int:
    v = w & 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def is_materialisation(w: int, rtype: int) -> bool:
    """True when this word is the instruction that carries the address half.

    A materialisation has a ZERO immediate (the relocation supplies the half) and a
    real base: `addi`/`addic`/`ori` must read a base register (RA != 0), which is what
    keeps `li r0,0` - also an `addi` with a zero immediate - out of the candidate set.
    """
    op = w >> 26
    if op not in MATERIALISE.get(rtype, ()):
        return False
    if imm16(w) != 0:
        return False
    ra = (w >> 16) & 0x1F
    if rtype == R_PPC_ADDR16_HA:
        return True
    return ra != 0


def rt(w: int) -> int:
    return (w >> 21) & 0x1F


def ra(w: int) -> int:
    return (w >> 16) & 0x1F


def load(path: Path):
    elf = Elf(path)
    idx, sect = elf.section(".text")
    names = [s["name"] for s in elf.symbols()]
    rel = []
    for r in elf.relocs():
        r = dict(r)
        r["symbol"] = names[r["sym"]] if r["sym"] < len(names) else f"#{r['sym']}"
        rel.append(r)
    return elf, words(elf, sect), rel


def triples(rel):
    return collections.Counter((r["type"], r["symbol"], r["addend"]) for r in rel)


def pairing(words_, rel):
    ops = [_key(w) for w in words_]
    return [((ops[i], _reloc_key(rel, i)), i) for i in range(len(words_))]


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--verbose", action="store_true")
    a = ap.parse_args()

    cpath, rpath = Path(a.candidate), Path(a.retail)
    celf, cw, crel = load(cpath)
    _, rw, rrel = load(rpath)
    tag = cpath.name

    if len(cw) != len(rw):
        raise SystemExit(f"w_reloc_placement_fix: {tag}: REFUSED: .text word count "
                         f"{len(cw)} != retail {len(rw)} - this is a size difference, "
                         f"not a relocation placement one")

    c_pair = collections.Counter(k for k, _ in pairing(cw, crel))
    r_pair = collections.Counter(k for k, _ in pairing(rw, rrel))
    if c_pair == r_pair:
        print(f"w_reloc_placement_fix: {tag}: pairing already equals retail; no change")
        return 0

    if collections.Counter(_key(w) for w in cw) != collections.Counter(_key(w) for w in rw):
        raise SystemExit(f"w_reloc_placement_fix: {tag}: REFUSED: the two streams do not "
                         f"hold the same register-free instruction multiset - the "
                         f"difference is code, not relocation placement")

    if triples(crel) != triples(rrel):
        raise SystemExit(f"w_reloc_placement_fix: {tag}: REFUSED: the (type, symbol, "
                         f"addend) relocation triples differ from retail "
                         f"cand-only={sorted((triples(crel) - triples(rrel)).elements())} "
                         f"retail-only={sorted((triples(rrel) - triples(crel)).elements())}")

    # Per relocation identity, compare WHICH instruction key it sits on.  A move is
    # one excess key-class losing the entry and one deficit key-class gaining it.
    ckeys = collections.defaultdict(collections.Counter)
    rkeys = collections.defaultdict(collections.Counter)
    for i, r in enumerate(crel):
        ckeys[(r["type"], r["symbol"], r["addend"])][_key(cw[r["offset"] // 4])] += 1
    for i, r in enumerate(rrel):
        rkeys[(r["type"], r["symbol"], r["addend"])][_key(rw[r["offset"] // 4])] += 1
    if set(ckeys) != set(rkeys):
        raise SystemExit(f"w_reloc_placement_fix: {tag}: REFUSED: relocation identities "
                         f"differ from retail")

    # The `@ha` half names the register the `@l` half must read: `lis rD, sym@ha`
    # pairs with `addi rX, rD, sym@l`.  That register is what tells two simultaneous
    # materialisations apart, so an ambiguous free list cannot swap two symbols.
    ha_base = {}
    for r in crel:
        if r["type"] != R_PPC_ADDR16_HA:
            continue
        w = cw[r["offset"] // 4]
        if r["symbol"] in ha_base and ha_base[r["symbol"]] != rt(w):
            ha_base[r["symbol"]] = None
        else:
            ha_base.setdefault(r["symbol"], rt(w))

    edits = []
    for ident in sorted(ckeys):
        excess = ckeys[ident] - rkeys[ident]
        deficit = rkeys[ident] - ckeys[ident]
        rtype = ident[0]
        if rtype not in MATERIALISE:
            if excess or deficit:
                raise SystemExit(f"w_reloc_placement_fix: {tag}: REFUSED: relocation type "
                                 f"{rtype} has no materialising form, so a placement slip "
                                 f"cannot be repaired here")
            continue
        want_base = ha_base.get(ident[1])
        for icls, n in deficit.items():
            free = [i for i in range(len(cw))
                    if _key(cw[i]) == icls and _reloc_key(crel, i) is None
                    and is_materialisation(cw[i], rtype)]
            if want_base is not None and rtype == R_PPC_ADDR16_LO:
                free = [i for i in free if ra(cw[i]) == want_base]
            if len(free) < n:
                raise SystemExit(
                    f"w_reloc_placement_fix: {tag}: REFUSED: relocation {ident[1]}+"
                    f"{ident[2]} needs {n} address materialisation(s) of instruction "
                    f"{hex(icls)} (type {rtype}, zero immediate"
                    f"{', base r%d' % want_base if want_base is not None else ''}) but "
                    f"only {len(free)} candidate word(s) qualify")
            # sources: words of an excess class that currently carry this identity
            for j in free[:n]:
                src_classes = [k for k, c in excess.items() if c > 0]
                if not src_classes:
                    break
                icls_src = max(src_classes, key=lambda k: excess[k])
                holders = [i for i, r in enumerate(crel)
                           if r["symbol"] == ident[1] and r["addend"] == ident[2]
                           and _key(cw[r["offset"] // 4]) == icls_src]
                if not holders:
                    raise SystemExit(f"w_reloc_placement_fix: {tag}: REFUSED: no word "
                                     f"carries {ident[1]}+{ident[2]} on instruction "
                                     f"{hex(icls_src)}")
                # nearest source keeps the move inside one block
                r = min((crel[i] for i in holders), key=lambda r: abs(r["offset"] - j * 4))
                if abs(r["offset"] - j * 4) > MAX_SHIFT:
                    raise SystemExit(
                        f"w_reloc_placement_fix: {tag}: REFUSED: the nearest word carrying "
                        f"{ident[1]}+{ident[2]} is {abs(r['offset'] - j*4):#x} bytes from "
                        f"its materialisation (> {MAX_SHIFT:#x}); this is a reshuffle, not "
                        f"a placement slip")
                excess[icls_src] -= 1
                edits.append((r, j))

    if len({id(e[0]) for e in edits}) != len(edits) or \
       len({e[1] for e in edits}) != len(edits):
        raise SystemExit(f"w_reloc_placement_fix: {tag}: REFUSED: two relocations want "
                         f"the same word")

    for r, j in edits:
        print(f"w_reloc_placement_fix: {tag}: {r['symbol']}+{r['addend']} "
              f"type {r['type']}: offset {r['offset']:#x} -> "
              f"{j*4 + (r['offset'] & 3):#x} ({hex(cw[j])})")
    if a.dry_run:
        print(f"w_reloc_placement_fix: {tag}: --dry-run, {len(edits)} move(s) not written")
        return 0

    # rewrite r_offset in place, then re-encode the section sorted by offset so the
    # table keeps the order the linker and the retail object use
    for r, j in edits:
        # Keep the half of the word the field lives in: this toolchain puts an
        # ADDR16_* entry on the HALFWORD it patches (word+2 for the low half), so an
        # entry that was at `word*4 + 2` must stay at `word*4 + 2`.
        new_off = j * 4 + (r["offset"] & 3)
        struct.pack_into(">I", celf.raw, r["at"], new_off)
        r["offset"] = new_off
    _, relsect = celf.section(".rela.text")
    entries = [celf.raw[relsect["offset"] + i:relsect["offset"] + i + 12]
               for i in range(0, relsect["size"], 12)]
    entries.sort(key=lambda b: (struct.unpack(">I", b[0:4])[0],
                                struct.unpack(">I", b[4:8])[0]))
    blob = b"".join(entries)
    celf.raw[relsect["offset"]:relsect["offset"] + relsect["size"]] = blob
    cpath.write_bytes(bytes(celf.raw))

    # re-read and re-prove from disk, never from the in-memory copy
    celf2, cw2, crel2 = load(cpath)
    if len(cw) != len(cw2) or [cw2[i] for i in range(len(cw2))] != cw:
        raise SystemExit(f"w_reloc_placement_fix: {tag}: FAILED: .text changed during the "
                         f"write - restoring is the caller's job")
    got = collections.Counter(k for k, _ in pairing(cw2, crel2))
    if got != r_pair:
        raise SystemExit(f"w_reloc_placement_fix: {tag}: FAILED: the pairing after the "
                         f"move still differs from retail "
                         f"(cand-only {sorted((got - r_pair).elements())})")
    if cw2 == rw:
        canon_c = sorted((r["offset"], r["type"], r["symbol"], r["addend"]) for r in crel2)
        canon_r = sorted((r["offset"], r["type"], r["symbol"], r["addend"]) for r in rrel)
        if canon_c != canon_r:
            raise SystemExit(f"w_reloc_placement_fix: {tag}: FAILED: .text is retail's but "
                             f"canonical relocations still differ")
        print(f"w_reloc_placement_fix: {tag}: .text byte-equal and canonical relocations "
              f"equal to retail")
    print(f"w_reloc_placement_fix: {tag}: moved {len(edits)} relocation(s); pairing now "
          f"equals retail - the order pass can pair the words")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Refuse as exc:  # pragma: no cover - Refuse is never raised today
        print(f"w_reloc_placement_fix: {exc}")
        sys.exit(1)
