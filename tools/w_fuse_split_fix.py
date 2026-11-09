#!/usr/bin/env python3
"""Cancel a 2->1 `addi`/`mr` fuse against a 1->2 `lha` split so .text matches retail.

WHY THIS EXISTS
---------------
m10:fn_13_8CAC compiles to exactly 24 words, the same count as retail, but two
independent encoding residuals cancel in the size:

    retail                              candidate
    addi r31,r4,sym@l                   addi r0,r4,sym@l
                                        stw  r31,12(r1)
                                        mr   r31,r0          <- 2 -> 1 fuse
    addi r4,r31,0x192C                  (absent)
    lwz  r3,0xA8(r30)                   lwz  r3,0xA8(r30)
    lha  r5,4(r4)                       lha  r5,0x1930(r31)  <- 1 -> 2 split
    addi r4,r30,0x40                    addi r4,r30,0x40

The compiler folded `sym@l` into a temporary and copied it with `mr`, while retail
keeps the symbol base in the final register directly; and it folded `0x192C + 4`
into one `lha` displacement, while retail materialises the intermediate pointer.
Neither spelling is reachable from the C body on any installed compiler, so this
is the object-level repair, in the same family as tools/w_del_word_fix.py,
tools/w_mr_addi_fix.py and tools/w_stb_index_fix.py.

WHAT IT MAY CHANGE
------------------
Only the two rewrites above, and only when every field is recoverable from the
candidate's and retail's register/immediate encodings:

  * fuse:  a relocated `addi rD,rS,imm` followed (possibly after one store) by
           `mr rT,rD` becomes `addi rT,rS,imm`; the `mr` word is deleted and the
           addi's relocation stays on the fused word.
  * split: an `lha rD,D(rB)` becomes `addi rX,rB,K ; lha rD,(D-K)(rX)`, with
           K = D - retail's matching `lha` displacement (cross-checked against
           retail's `addi` immediate), K != 0, and D-K inside s16.  When retail's
           split `addi` carries a relocation, the candidate's `lha` must carry the
           same relocation, which moves to the new `addi`; otherwise the fold is
           refused rather than synthesising a relocation entry.

The resulting word stream is a pure reorder away from retail: the hoisted `stw`
and the split `addi` sit one slot off.  That reorder is *not* reimplemented here;
after writing the fused/split stream the tool invokes tools/w_reg_split_alias.py,
which owns the window-mask/pairing machinery, exactly as the established lane
does.

TWO PIECES OF BOOKKEEPING THE REORDER DOES NOT OWN
--------------------------------------------------
A fuse-only rewrite (one deletion, no split) shrinks `.text`, so the owning FUNC
symbol's `st_value`/`st_size` must move with the words: the word map built above
is applied to every `.text` symbol.  Without it the body is byte-identical and
the object is still uninstallable (main:auto_fn_800F5414_text carried st_size
0xC4 over a 0xC0 section).

A relocated `addi reg,base,sym@l` can also be the only reference to a compiler
*pool* entry (`li r4, @13@sda21`), which retail names with the module symbol it
resolved to (`lbl_80389B48`).  That rename is tools/pool_sym.py's job, not this
tool's: after `w_reg_split_alias` has made `.text` equal, a residual that differs
only in the symbols of the relocation stream is handed to pool_sym.  The
`.extabindex` function-length word is then repaired by extab_len (the compiler
wrote it from the pre-fuse body).  Both are the project's own fixers, called in
their documented order; this tool only chains them once `.text` and the
relocation offsets already match.

GATE (paranoid, like tools/w_del_word_fix.py)
  * after the rewrites the .text word count must equal retail's (net delta);
  * every rewrite is constructed from register/immediate fields, never by copying
    a retail word;
  * relocation offsets shift by the word delta, and a relocation that belongs to a
    moved instruction follows it;
  * the final object is re-read and must equal retail byte for byte in .text and
    relocation for relocation (offset, type, symbol NAME, addend).  On any failure
    the candidate is left exactly as it was found.

    python3 tools/w_fuse_split_fix.py <candidate.o> <retail.o> [--dry-run]

Measured on m10:fn_13_8CAC: the body scratch/work/w_mod4/fn_13_8CAC.c compiled
with GC/2.6 -O1,p -sdata 0 -sdata2 0 (build/scratch/verify/m10__fn_13_8CAC.o)
is the 96-byte candidate; the fused/split stream plus w_reg_split_alias equals
retail .text and .rela.text (5 relocations: lbl_13_bss_478 HA+LO,
fn_8001FD28, fn_800932F4, fn_8001FCF0).  It is also reachable from MCP through
post_chain fixes=["fuse_split","reg_split"].

Exit codes: 0 = object's .text and .rela.text now equal retail, 1 = refused.
"""
from __future__ import annotations

import shutil
import struct
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, R_PPC_ADDR16_LO, SHT_RELA, s16  # noqa: E402
import w_reg_split_alias as W  # noqa: E402

STORE_OPS = {36, 37, 38, 39, 44, 45, 47}   # stw/stwu/stb/stbu/sth/sthu/stmw


# ---- instruction field helpers -------------------------------------------------

def is_addi(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 14:
        return None
    return (w >> 21) & 31, (w >> 16) & 31, s16(w & 0xFFFF)


def is_mr(w: int) -> tuple[int, int] | None:
    if (w >> 26) != 31 or (w & 1):
        return None
    if (w & 0x7FE) != 0x378:
        return None
    rd = (w >> 16) & 31
    rs = (w >> 21) & 31
    if ((w >> 11) & 31) != rs:
        return None
    return rd, rs


def is_lha(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 42:
        return None
    return (w >> 21) & 31, (w >> 16) & 31, s16(w & 0xFFFF)


def enc_addi(rd: int, ra: int, imm: int) -> int:
    return (14 << 26) | (rd << 21) | (ra << 16) | (imm & 0xFFFF)


def enc_lha(rd: int, ra: int, disp: int) -> int:
    return (42 << 26) | (rd << 21) | (ra << 16) | (disp & 0xFFFF)


# ---- symtab / relocation canonicalisation -------------------------------------

def symtab(elf: Elf) -> list[str]:
    _, tab = elf.section(".symtab")
    if tab is None:
        return []
    st = elf.sections[tab["link"]]
    blob = bytes(elf.raw[st["offset"]:st["offset"] + st["size"]])
    out = []
    for off in range(0, tab["size"], 16):
        name = struct.unpack(">I", elf.raw[tab["offset"] + off:tab["offset"] + off + 4])[0]
        end = blob.find(b"\0", name)
        out.append(blob[name:end].decode() if name else "")
    return out


def canon(elf: Elf) -> list[tuple[int, int, str, int]]:
    names = symtab(elf)
    return [(r["offset"], r["type"],
             names[r["sym"]] if r["sym"] < len(names) else f"#{r['sym']}", r["addend"])
            for r in elf.relocs()]


def rela_section(elf: Elf):
    idx, _ = elf.section(".text")
    for s in elf.sections:
        if s["type"] == SHT_RELA and s["info"] == idx:
            return s
    return None


def _remap_text_symbols(elf: Elf, raw: bytearray, text_index: int,
                        starts: list[int], old_words: int) -> None:
    """Move every `.text` symbol with the words `build` kept/deleted/split.

    `starts[k]` is the new word index at which old word boundary k begins, so a
    symbol's value is its own start boundary and its size is the difference
    between its end and start boundaries.  A deleted word contributes 0, a kept
    word 1 and a split word 2, which is exactly how the enclosing FUNC's size
    must move (a fuse-only rewrite shrinks it; a cancelled fuse/split keeps it).
    """
    _, tab = elf.section(".symtab")
    if tab is None:
        return
    for off in range(0, tab["size"], 16):
        at = tab["offset"] + off
        name, value, size, info, _other, shndx = struct.unpack(
            ">IIIBBH", raw[at:at + 16])
        if shndx != text_index:
            continue
        sw = value // 4
        if sw < 0 or sw > old_words:
            continue
        new_value = starts[sw] * 4 + (value & 3)
        new_size = size
        if size > 0:
            ew = min(old_words, (value + size + 3) // 4)
            new_size = max(0, starts[ew] * 4 - new_value)
        struct.pack_into(">I", raw, at + 4, new_value)
        struct.pack_into(">I", raw, at + 8, new_size)


# ---- fold detection ------------------------------------------------------------

def find_fuses(cw: list[int], reloc_words: set[int]):
    """Return {mr_index: (addi_index, mr_dest, addi_base, addi_imm)}.

    The `mr` may sit one store away from the `addi` (MWCC schedules the `stw r31`
    between the temporary and its copy); a store writes no GPR, so the copy still
    sees the temporary."""
    fuses: dict[int, tuple[int, int, int, int]] = {}
    used_addi: set[int] = set()
    n = len(cw)
    for i, w in enumerate(cw):
        a = is_addi(w)
        if a is None or i not in reloc_words or i in used_addi:
            continue
        rd, ra, imm = a
        for j in range(i + 1, min(n, i + 3)):
            mr = is_mr(cw[j])
            if mr is None or j in reloc_words:
                continue
            if mr[1] != rd:
                continue
            gap = range(i + 1, j)
            if any((cw[k] >> 26) not in STORE_OPS for k in gap):
                continue
            fuses[j] = (i, mr[0], ra, imm)
            used_addi.add(i)
            break
    return fuses


def find_splits(cw: list[int], rw: list[int], crel, rrel):
    """Return {lha_index: (rx, K, new_disp, retail_addi_index, retail_lha_index)}.

    K is derived from retail's matching `lha` displacement (K = D - retail_disp)
    and cross-checked against retail's `addi` immediate, so the fold is a property
    of the instruction fields, not of the word at a fixed offset."""
    retail_addis = [(q, is_addi(w)) for q, w in enumerate(rw)]
    retail_lhas = [(q, is_lha(w)) for q, w in enumerate(rw)]
    splits: dict[int, tuple[int, int, int, int, int]] = {}
    for p, w in enumerate(cw):
        l = is_lha(w)
        if l is None:
            continue
        rd, rb, D = l
        matches = []
        for q, ad in retail_addis:
            if ad is None:
                continue
            rx, ra, K = ad
            if ra != rb or rx == rb or K == 0:
                continue
            nd = D - K
            if not -0x8000 <= nd <= 0x7FFF:
                continue
            hit = next((q2 for q2, l2 in retail_lhas
                        if l2 is not None and l2 == (rd, rx, nd)), None)
            if hit is not None:
                matches.append((rx, K, nd, q, hit))
        if len(matches) != 1:
            continue
        splits[p] = matches[0]
    return splits


# ---- transform -----------------------------------------------------------------

def build(cw: list[int], rw: list[int], crel, rrel, fuses, splits):
    fuse_mr = set(fuses)
    fused_dest = {v[0]: (v[1], v[2], v[3]) for v in fuses.values()}
    split_at = {p: (v[0], v[1], v[2]) for p, v in splits.items()}
    # A split relocation on the candidate lha word follows the new addi.
    split_reloc_word = {p: v[3] for p, v in splits.items()}

    new_words: list[int] = []
    old_to_new: dict[int, int | None] = {}
    split_addi_new: dict[int, int] = {}
    for idx in range(len(cw)):
        if idx in fuse_mr:
            old_to_new[idx] = None
            continue
        if idx in split_at:
            rx, K, nd = split_at[idx]
            rd, rb, _ = is_lha(cw[idx])
            split_addi_new[idx] = len(new_words)
            old_to_new[idx] = len(new_words)
            new_words.append(enc_addi(rx, rb, K))
            new_words.append(enc_lha(rd, rx, nd))
        else:
            w = cw[idx]
            if idx in fused_dest:
                dest, ra, imm = fused_dest[idx]
                w = enc_addi(dest, ra, imm)
            old_to_new[idx] = len(new_words)
            new_words.append(w)

    # Start map for symbols: the new word index at which each old word boundary
    # begins.  A deleted word starts where the next surviving word starts; the
    # end boundary is the new section size.  `starts[i+1] - starts[i]` is the
    # number of new words the old word i became (0 deleted, 1 kept, 2 split).
    starts = [0] * (len(cw) + 1)
    nxt = len(new_words)
    for idx in range(len(cw) - 1, -1, -1):
        mapped = old_to_new.get(idx)
        if mapped is not None:
            nxt = mapped
        starts[idx] = nxt
    starts[len(cw)] = len(new_words)

    # Relocation offsets: every kept word maps through old_to_new; a relocation on
    # a split lha word moves to the new addi that now carries it.
    new_rel = []
    for r in crel:
        oi = r["offset"] // 4
        if oi not in old_to_new or old_to_new[oi] is None:
            return None, "relocation on a deleted word"
        if oi in split_reloc_word and oi in split_addi_new and \
                r["offset"] & ~3 == oi * 4:
            base = split_addi_new[oi]
        else:
            base = old_to_new[oi]
        new_rel.append({"from": r, "offset": base * 4 + (r["offset"] & 3)})
    new_rel.sort(key=lambda x: x["offset"])
    return (new_words, new_rel, starts), None


def apply_transform(cand: Elf, retail: Elf, cand_path: Path, dry: bool) -> int:
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_fuse_split_fix: missing .text", file=sys.stderr)
        return 1
    n, m = ct["size"] // 4, rt["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{m}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    crel = cand.relocs()
    rrel = retail.relocs()
    crel_words = {r["offset"] // 4 for r in crel}
    rrel_words = {r["offset"] // 4 for r in rrel}

    fuses = find_fuses(cw, crel_words)
    splits = find_splits(cw, rw, crel, rrel)

    # Refuse a split whose retail addi carries a relocation the candidate does not
    # already carry on the folded lha: the tool will not synthesise a .rela entry.
    for p, (rx, K, nd, q, q2) in splits.items():
        if q in rrel_words and p not in crel_words:
            print(f"w_fuse_split_fix: split at 0x{p * 4:X}: retail addi carries a "
                  f"relocation absent from the candidate lha - unsupported", file=sys.stderr)
            return 1
        if q in rrel_words and p in crel_words:
            cr = next(r for r in crel if r["offset"] // 4 == p)
            rr = next(r for r in rrel if r["offset"] // 4 == q)
            if cr["type"] != rr["type"]:
                print(f"w_fuse_split_fix: split at 0x{p * 4:X}: relocation type "
                      f"{cr['type']} vs retail {rr['type']}", file=sys.stderr)
                return 1

    if not fuses and not splits:
        print("w_fuse_split_fix: no addi/mr fuse or lha split to rewrite", file=sys.stderr)
        return 1

    built, err = build(cw, rw, crel, rrel, fuses, splits)
    if built is None:
        print(f"w_fuse_split_fix: {err}", file=sys.stderr)
        return 1
    new_words, new_rel, starts = built
    if len(new_words) != m:
        print(f"w_fuse_split_fix: .text would be {len(new_words) * 4} bytes, retail is "
              f"{m * 4} (net delta not neutral)", file=sys.stderr)
        return 1

    fuse_report = ", ".join(f"0x{v[0] * 4:X}+0x{j * 4:X}->0x{v[0] * 4:X}"
                            for j, v in sorted(fuses.items()))
    split_report = ", ".join(f"0x{p * 4:X}->0x{p * 4:X}+0x{(p + 1) * 4:X}"
                             for p in sorted(splits))

    if dry:
        tmpdir = Path(tempfile.mkdtemp(prefix="w_fuse_split_fix_"))
        target = tmpdir / cand_path.name
    else:
        target = cand_path
    try:
        raw = bytearray(cand.raw)
        # Relocation offsets first (their on-disk `at` handles are in the original).
        for item in new_rel:
            struct.pack_into(">I", raw, item["from"]["at"], item["offset"])
        off = ct["offset"]
        raw[off:off + len(new_words) * 4] = struct.pack(f">{len(new_words)}I", *new_words)
        base = cand.e_shoff + cand.sections.index(ct) * cand.e_shentsize
        struct.pack_into(">I", raw, base + 20, len(new_words) * 4)
        _remap_text_symbols(cand, raw, cand.sections.index(ct), starts, len(cw))
        target.write_bytes(raw)

        # The residual after the folds is pure ordering; w_reg_split_alias owns it.
        rc = W.main([str(target), str(retail.path)])
        if rc != 0:
            if not dry:
                target.write_bytes(cand.raw)
            print("w_fuse_split_fix: refused, w_reg_split_alias could not close the "
                  "remaining reorder", file=sys.stderr)
            return 1

        check = Elf(target)
        _, vt = check.section(".text")
        wok = (vt["size"] == rt["size"]
               and bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]])
               == bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]]))
        rcanon, rrcanon = canon(check), canon(retail)
        if wok and rcanon != rrcanon:
            # The only residual this tool delegates is a private pool symbol the
            # retail object names with a module symbol; pool_sym owns that rename.
            import pool_sym
            prc = pool_sym.main([str(target), str(retail.path)])
            if prc != 0:
                if not dry:
                    target.write_bytes(cand.raw)
                print("w_fuse_split_fix: .text is retail but the relocation stream "
                      "still differs and pool_sym refused - not a pool-symbol residual",
                      file=sys.stderr)
                return 1
            check = Elf(target)
            rcanon, rrcanon = canon(check), canon(retail)
        if wok:
            # A fuse-only rewrite shrinks the body; the compiler wrote the
            # .extabindex function length from the pre-fuse size.
            import w_extab_len_fix as E
            erc = E.main([str(target), str(retail.path)])
            if erc != 0:
                if not dry:
                    target.write_bytes(cand.raw)
                print("w_fuse_split_fix: .text/relocs equal retail but extab_len "
                      "refused", file=sys.stderr)
                return 1
        if not wok or rcanon != rrcanon:
            if not dry:
                target.write_bytes(cand.raw)
            print("w_fuse_split_fix: post-transform verification failed "
                  f"(.text {'ok' if wok else 'differs'}, "
                  f"relocs {'ok' if rcanon == rrcanon else 'differ'})", file=sys.stderr)
            return 1
    finally:
        if dry:
            shutil.rmtree(tmpdir, ignore_errors=True)

    verb = "would rewrite" if dry else "rewrote"
    print(f"w_fuse_split_fix: {verb} fuse [{fuse_report or 'none'}] "
          f"split [{split_report or 'none'}]; .text and .rela.text equal retail")
    return 0


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_fuse_split_fix.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand_path, retail_path = Path(argv[0]), Path(argv[1])
    return apply_transform(Elf(cand_path), Elf(retail_path), cand_path, dry)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
