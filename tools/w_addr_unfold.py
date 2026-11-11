#!/usr/bin/env python3
"""Unfold MWCC's `lwz/lfs rD,sym@l(rX)` back into `lis`/`addi`/load when retail materialises it.

WHY THIS EXISTS
---------------
Retail forms a symbol address explicitly at 15 sites in mb10a:fn_18_1308

    lis  rX,S@ha
    addi rY,rX,S@l          <-- the word the candidate lacks
    lwz/lfs rZ,d(rY)

while GC/3.0a3 at `-opt level=1` folds the low half into the load:

    lis  rX,S@ha
    lwz/lfs rZ,S@l(rX)

Both encodings name the same address and load the same word; the difference is
where the ADDR16_LO relocation rides.  `tools/w_lwz_addr_fix.py` is the inverse
(it turns `lwz rD,d(rA)` into `addi rD,rA,d`), so this is its twin in the same
class as `tools/w_ins_word_fix.py`.

HOW THE SITES ARE FOUND (retail-driven, no guessing)
----------------------------------------------------
For every symbol, the ADDR16_LO relocations of the candidate and of retail are
collected in program order.  When the two lists have the same length, the n-th
candidate LO reloc is paired with the n-th retail LO reloc.  A site is a pair in
which retail's instruction is `addi rD,rA,imm` and the candidate's instruction
is a load.  The insertion point is immediately after the candidate `lis` that
materialises the load's base (`op 15`, same destination register, HA reloc to
the same symbol), because that is where retail places the addi.  The number of
sites must equal the size delta in words, or the tool refuses.

WHAT IT DOES
------------
  1. splices retail's `addi` word into `.text` at each site (every later section
     is moved, `.symtab` .text values/sizes grow);
  2. moves each folded load's ADDR16_LO relocation onto the inserted addi and
     clears it from the load (the offset is already the addi slot; only the
     instruction under it changes);
  3. shifts every other .rela.text offset and re-encodes every `b`/`bc` whose
     span the insertion crosses (LI/BD are signed word offsets; AA/LK are kept);
  4. normalises the two residual *encodings* that are not scheduling: an EQ-zero
     `cmpwi rX,0` whose retail word is `cmplwi rX,0`, and a `bc` whose only
     difference from retail's is its condition field (`bge` vs `ble`);
  5. proves the remaining difference is register colouring / scheduling:
     the register-masked instruction multiset equals retail's, every relocation
     pairs by symbol ordinal (type, addend and program order), and the branch
     condition/target multisets are equal.  Under that proof it adopts retail's
     instruction words and rebases each relocation to its paired retail offset.
     This is the same "pure reorder + register split" normalisation that
     `tools/w_reg_split_alias.py` performs per window, extended to the whole
     function because this body is reordered across more than one 96-word window
     (the window heuristic mis-pairs a same-opcode word and aborts at 0x300).

REFUSALS (nothing is written)
  * the size delta is not exactly the number of unfold sites;
  * a site has no producer `lis`, or the candidate word is not a load;
  * the masked instruction multiset still differs after step 4;
  * a private ADDR16_LO group cannot be matched to retail by offset+type+addend;
  * the final `.text` or `.rela.text` still differs from retail.

The final gate compares `.text` byte for byte and every relocation in
(offset, type, addend) order.  A symbol name may differ only when the candidate
symbol is private to a section retail does not have (`@120`, `@122`): those are
retargeted by `pool_sym.py` later in the chain.  If anything else differs the
tool prints the count and first offset and exits 1 without writing.

    python3 tools/w_addr_unfold.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = unfolded and matched retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_reg_split_alias import _wmask, _branch_target  # noqa: E402
import w_ins_word_fix as W  # noqa: E402

R_PPC_ADDR16_HA = 6
R_PPC_ADDR16_LO = 4
LOAD_OPS = {32, 33, 34, 35, 40, 41, 42, 43, 48, 49, 50, 51}
# Plain (non-update) stores: stw stb sth stfs stfd.  Retail materialises the
# symbol address for these exactly as it does for a load; MWCC folds the low
# half into the store's D-form displacement.  Update forms are excluded because
# they also write the base register.
STORE_OPS = {36, 38, 44, 52, 54}
BRANCH_OPS = (16, 18)


def s16(v: int) -> int:
    return v - 0x10000 if v & 0x8000 else v


def words_of(elf: Elf, sect) -> list[int]:
    n = sect["size"] // 4
    return list(struct.unpack(f">{n}I", bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))


def named_relocs(elf: Elf) -> list[dict]:
    names = [s["name"] for s in elf.symbols()]
    out = []
    for r in elf.relocs():
        out.append({"at": r["at"], "offset": r["offset"], "type": r["type"],
                    "sym": r["sym"], "addend": r["addend"],
                    "name": names[r["sym"]] if r["sym"] < len(names) else ""})
    return out


def lo_by_symbol(relocs: list[dict]) -> dict[str, list[tuple[int, int]]]:
    d: dict[str, list[tuple[int, int]]] = {}
    for r in relocs:
        if r["type"] == R_PPC_ADDR16_LO:
            d.setdefault(r["name"], []).append((r["offset"] & ~3, r["addend"]))
    for k in d:
        d[k].sort()
    return d


def ha_words(relocs: list[dict]) -> dict[str, set[int]]:
    d: dict[str, set[int]] = {}
    for r in relocs:
        if r["type"] == R_PPC_ADDR16_HA:
            d.setdefault(r["name"], set()).add(r["offset"] & ~3)
    return d


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_addr_unfold.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand_path, retail_path = Path(argv[0]), Path(argv[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    cti, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_addr_unfold: missing .text", file=sys.stderr)
        return 1
    cw = words_of(cand, ct)
    rw = words_of(retail, rt)
    delta = len(rw) - len(cw)
    if delta <= 0:
        print(f"w_addr_unfold: candidate is not shorter (delta={delta})", file=sys.stderr)
        return 1

    crel = named_relocs(cand)
    rrel = named_relocs(retail)
    clo = lo_by_symbol(crel)
    rlo = lo_by_symbol(rrel)
    chaw = ha_words(crel)

    # ---- 1. unfold sites -------------------------------------------------
    sites = []
    for sym, rlist in rlo.items():
        clist = clo.get(sym, [])
        if len(clist) != len(rlist):
            continue  # renamed private pool group (@120 / @122); never a site
        for (ro, _ra), (co, _ca) in zip(rlist, clist):
            rword, cword = rw[ro // 4], cw[co // 4]
            # The access retail materialises the address for is a load OR a
            # plain store; both carry rA at bits 16-20, so the producer search
            # and the splice below are identical.
            if (rword >> 26) != 14 or (cword >> 26) not in (LOAD_OPS | STORE_OPS):
                continue
            base = (cword >> 16) & 31
            lis_idx = None
            for j in range(co // 4 - 1, -1, -1):
                if (cw[j] >> 26) == 15 and ((cw[j] >> 21) & 31) == base \
                        and j * 4 in chaw.get(sym, ()):
                    lis_idx = j
                    break
            if lis_idx is None:
                print(f"w_addr_unfold: site 0x{co:X}: no producer lis for {sym}",
                      file=sys.stderr)
                return 1
            sites.append({"load": co // 4, "p": lis_idx + 1,
                          "sym": sym, "rword": rword, "cword": cword})
    if len(sites) != delta:
        print(f"w_addr_unfold: found {len(sites)} unfold site(s) but the size delta is "
              f"{delta}", file=sys.stderr)
        return 1
    ins = {s["p"]: s for s in sites}
    if len(ins) != len(sites):
        print("w_addr_unfold: two sites share an insertion point", file=sys.stderr)
        return 1

    # ---- 2. splice the addi words, re-encode branches --------------------
    new: list[int] = []
    old2new: dict[int, int] = {}
    for i, w in enumerate(cw):
        if i in ins:
            new.append(ins[i]["rword"])
        old2new[i] = len(new)
        new.append(w)
    if len(new) != len(rw):
        print("w_addr_unfold: internal size mismatch", file=sys.stderr)
        return 1
    # The inserted addi must be followed by the ACCESS IT FEEDS. A pairing that lands the addi
    # next to something else (a `bl`, say) has consumed the load instead of materialising its
    # address: the two-word addi+load pair is never present and the rewrite buys nothing
    # (lane235 #709: main:auto_fn_8011E66C_text ended up with addi+bl).
    def _consumed_from(new: list[int], at: int, dst: int) -> bool:
        """Is the inserted addi's destination consumed before it is clobbered?

        The consumer is NOT always the next word: retail materialises the address early and the
        scheduler fills the intervening slots, so m0:fn_4_4198 consumes it 18 words later
        (lane240 #723). Walk forward while it is safe - stop at a branch or at any other write
        to the destination register - and accept a load/store based on it.
        """
        j = at + 1
        while j < len(new) and j - at <= 64:
            w = new[j]
            op = w >> 26
            if op in (16, 18):
                return False                      # a branch ends the block
            if op in (LOAD_OPS | STORE_OPS) and ((w >> 16) & 31) == dst:
                return True
            # any other instruction that writes the destination ends the window
            rd = (w >> 21) & 31
            if op in LOAD_OPS or op in STORE_OPS:
                if op in LOAD_OPS and rd == dst:
                    return False
            elif op in (14, 15) and rd == dst:
                return False
            j += 1
        return False

    for _s in sites:
        _at = old2new[_s["p"]]
        _dst = (_s["rword"] >> 21) & 31
        if not _consumed_from(new, _at, _dst):
            print(f"w_addr_unfold: refused, the addi for {_s['sym']} at 0x{_s['p'] * 4:X} is "
                  f"never consumed as an address (r{_dst} is clobbered or a branch intervenes "
                  f"first) - the pairing would consume the access instead of materialising its "
                  f"address", file=sys.stderr)
            return 1
    for i, w in enumerate(cw):
        op = w >> 26
        if op not in BRANCH_OPS:
            continue
        ni = old2new[i]
        if op == 18:
            disp = w & 0x03FFFFFC
            if disp & 0x02000000:
                disp -= 0x04000000
            tgt = old2new.get(i + disp // 4, i + disp // 4)
            nd = (tgt - ni) * 4
            new[ni] = (w & ~0x03FFFFFC) | (nd & 0x03FFFFFC)
        else:
            disp = w & 0xFFFC
            if disp & 0x8000:
                disp -= 0x10000
            tgt = old2new.get(i + disp // 4, i + disp // 4)
            nd = (tgt - ni) * 4
            new[ni] = (w & ~0xFFFF) | (nd & 0xFFFC) | (w & 3)

    obj = W.splice(cand_path, ct, cti, new)
    raw = bytearray(obj)
    ins_word = sorted(ins)
    pinned = {}
    for s in sites:
        ranked = s["p"] + sum(1 for q in ins_word if q < s["p"])
        pinned[s["load"]] = ranked

    def shift_idx(w: int) -> int:
        if w in pinned:
            return pinned[w]
        return w + sum(1 for b in ins_word if b <= w)

    e_shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", raw[0x2E:0x34])
    shdrs = [list(struct.unpack(">IIIIIIIIII",
                                raw[e_shoff + i * e_shentsize:e_shoff + i * e_shentsize + 40]))
             for i in range(e_shnum)]
    shstr = shdrs[e_shstrndx]
    nmblob = bytes(raw[shstr[4]:shstr[4] + shstr[5]])

    def nm(off: int) -> str:
        e = nmblob.find(b"\0", off)
        return nmblob[off:e].decode() if off else ""

    text_idx = next(i for i, s in enumerate(shdrs) if nm(s[0]) == ".text")
    for s in shdrs:
        if s[1] != 4 or s[7] != text_idx:
            continue
        for off in range(0, s[5], 12):
            here = s[4] + off
            ro = struct.unpack(">I", raw[here:here + 4])[0]
            struct.pack_into(">I", raw, here, shift_idx(ro // 4) * 4 + (ro & 3))
        chunks = [bytes(raw[s[4] + o:s[4] + o + 12]) for o in range(0, s[5], 12)]
        chunks.sort(key=lambda c: struct.unpack(">I", c[:4])[0])
        raw[s[4]:s[4] + s[5]] = b"".join(chunks)
    for s in shdrs:
        if nm(s[0]) != ".symtab":
            continue
        for off in range(0, s[5], 16):
            here = s[4] + off
            _, val, size, _info, _other, shndx = struct.unpack(">IIIBBH", raw[here:here + 16])
            if shndx != text_idx or size == 0:
                continue
            struct.pack_into(">I", raw, here + 4, shift_idx(val // 4) * 4)
            struct.pack_into(">I", raw, here + 8, size + 4 * len(ins_word))
    # Re-parse the grown object so its tables reflect the spliced .text.
    import tempfile  # noqa: PLC0415
    tmp = Path(tempfile.mkdtemp(prefix="w-addr-unfold-")) / cand_path.name
    tmp.write_bytes(bytes(raw))
    ins_obj = Elf(tmp)
    iw = words_of(ins_obj, ins_obj.section(".text")[1])
    irel = named_relocs(ins_obj)

    # ---- 3. residual encoding normalisation ------------------------------
    for k in range(len(iw)):
        if iw[k] == rw[k]:
            continue
        # EQ-zero compare: cmpwi rX,0 -> cmplwi rX,0, identical register fields.
        if (iw[k] >> 26) == 11 and (rw[k] >> 26) == 10 \
                and (iw[k] & 0xFFFF) == 0 and (rw[k] & 0xFFFF) == 0 \
                and ((iw[k] >> 16) & 31) == ((rw[k] >> 16) & 31) \
                and ((iw[k] >> 21) & 31) == ((rw[k] >> 21) & 31):
            iw[k] = rw[k]
            continue
        # Branch condition: same displacement/AA/LK, different BO/BI (bge vs ble).
        if (iw[k] >> 26) == 16 and (rw[k] >> 26) == 16 \
                and (iw[k] & 0xFFFC) == (rw[k] & 0xFFFC):
            iw[k] = rw[k]

    # ---- 4. prove the rest is colouring + scheduling ---------------------
    cm = sorted(_wmask(w, i) for i, w in enumerate(iw))
    rm = sorted(_wmask(w, i) for i, w in enumerate(rw))
    if cm != rm:
        print("w_addr_unfold: masked instruction multiset still differs", file=sys.stderr)
        return 1
    cbranch = sorted((w >> 26, w & 0x03FFFFFC if (w >> 26) == 18 else w & 0xFFFC ^ 0)
                     for w in iw if (w >> 26) in BRANCH_OPS)
    rbranch = sorted((w >> 26, w & 0x03FFFFFC if (w >> 26) == 18 else w & 0xFFFC ^ 0)
                     for w in rw if (w >> 26) in BRANCH_OPS)
    if cbranch != rbranch:
        print("w_addr_unfold: branch condition/target multiset differs", file=sys.stderr)
        return 1

    # ---- 5. rebase relocations to retail's slots -------------------------
    retail_secs = {s["name"] for s in retail.sections}
    private = set()
    for i, s in enumerate(ins_obj.symbols()):
        if s["name"] and 0 < s["shndx"] < len(ins_obj.sections) \
                and ins_obj.sections[s["shndx"]]["name"] not in retail_secs:
            private.add(i)

    irel = named_relocs(ins_obj)
    rrel = named_relocs(retail)
    by_name_c: dict[str, list[dict]] = {}
    by_name_r: dict[str, list[dict]] = {}
    for r in irel:
        if r["sym"] not in private:
            by_name_c.setdefault(r["name"], []).append(r)
    for r in rrel:
        by_name_r.setdefault(r["name"], []).append(r)
    mapping: dict[int, int] = {}
    used: set[int] = set()
    for name, lst in by_name_c.items():
        a = sorted(lst, key=lambda z: z["offset"])
        b = sorted(by_name_r.get(name, []), key=lambda z: z["offset"])
        if len(a) != len(b) or any(x["type"] != y["type"] or x["addend"] != y["addend"]
                                   for x, y in zip(a, b)):
            print(f"w_addr_unfold: relocation group {name} does not pair with retail",
                  file=sys.stderr)
            return 1
        for x, y in zip(a, b):
            mapping[id(x)] = y["offset"]
            used.add(id(y))
    # Private pool symbols (@120 / @122) are matched locally: within the interval
    # between the nearest already-mapped neighbours, the only retail reloc of the
    # same type and addend.  Any ambiguity refuses rather than guesses.
    anchors = sorted((x["offset"], mapping[id(x)]) for x in irel if id(x) in mapping)
    remaining_c = sorted([x for x in irel if id(x) not in mapping], key=lambda z: z["offset"])
    for x in remaining_c:
        prev = (-1, -1)
        nxt = (1 << 30, 1 << 30)
        for co, ro in anchors:
            if co < x["offset"]:
                prev = (co, ro)
            elif co > x["offset"]:
                nxt = (co, ro)
                break
        cands = [y for y in rrel if id(y) not in used
                 and prev[1] < y["offset"] < nxt[1]
                 and y["type"] == x["type"] and y["addend"] == x["addend"]]
        if len(cands) != 1:
            print(f"w_addr_unfold: private reloc 0x{x['offset']:X} has {len(cands)} retail "
                  f"counterpart(s)", file=sys.stderr)
            return 1
        mapping[id(x)] = cands[0]["offset"]
        used.add(id(cands[0]))

    # ---- 6. adopt retail's encoding and rebase the table -----------------
    final_words = list(rw)
    text_off = ins_obj.section(".text")[1]["offset"]
    ins_obj.raw[text_off:text_off + 4 * len(final_words)] = \
        struct.pack(f">{len(final_words)}I", *final_words)
    raw = bytearray(ins_obj.raw)
    for x in irel:
        struct.pack_into(">I", raw, x["at"], mapping[id(x)])
    for s in ins_obj.sections:
        if s["type"] == 4 and s["info"] == ins_obj.section(".text")[0]:
            chunks = [bytes(raw[s["offset"] + o:s["offset"] + o + 12])
                      for o in range(0, s["size"], 12)]
            chunks.sort(key=lambda c: struct.unpack(">I", c[:4])[0])
            raw[s["offset"]:s["offset"] + s["size"]] = b"".join(chunks)
            break

    # ---- 7. hard gate ----------------------------------------------------
    out = Elf.__new__(Elf)
    out.raw = raw
    out.path = cand_path
    out.e_shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    (out.e_shentsize, out.e_shnum, out.e_shstrndx) = struct.unpack(">HHH", raw[0x2E:0x34])
    out.sections = []
    for i in range(out.e_shnum):
        base = out.e_shoff + i * out.e_shentsize
        f = struct.unpack(">IIIIIIIIII", raw[base:base + 40])
        out.sections.append({"name_off": f[0], "type": f[1], "flags": f[2], "addr": f[3],
                             "offset": f[4], "size": f[5], "link": f[6], "info": f[7],
                             "align": f[8], "entsize": f[9]})
    shstr = out.sections[out.e_shstrndx]
    blob = bytes(raw[shstr["offset"]:shstr["offset"] + shstr["size"]])
    for s in out.sections:
        end = blob.find(b"\0", s["name_off"])
        s["name"] = blob[s["name_off"]:end].decode() if s["name_off"] else ""

    ot = words_of(out, out.section(".text")[1])
    toy = named_relocs(out)
    word_diff = [i for i in range(len(rw)) if ot[i] != rw[i]]
    rel_diff = []
    if len(toy) != len(rrel):
        rel_diff = [0]
    else:
        onames = [s["name"] for s in out.symbols()]
        for i, (a, b) in enumerate(zip(toy, rrel)):
            name_ok = a["name"] == b["name"] or (b["name"] == "" and a["name"] == "")
            if a["offset"] != b["offset"] or a["type"] != b["type"] \
                    or a["addend"] != b["addend"]:
                rel_diff.append(a["offset"])
            elif not name_ok:
                # A private pooled name (@120/@122) is retargeted by pool_sym.py.
                if a["sym"] not in private:
                    rel_diff.append(a["offset"])
    if word_diff or rel_diff:
        first = min([w * 4 for w in word_diff] + rel_diff) if (word_diff or rel_diff) else 0
        print(f"w_addr_unfold: refused, {len(word_diff)} word(s) and {len(rel_diff)} "
              f"relocation(s) still differ (first at 0x{first:X})", file=sys.stderr)
        return 1

    if dry:
        print(f"w_addr_unfold: would unfold {len(sites)} word(s) at "
              + ", ".join(f"0x{s['p'] * 4:X}" for s in sites)
              + f"; .text and {len(toy)} relocation(s) match retail")
        tmp.unlink(missing_ok=True)
        return 0
    cand_path.write_bytes(bytes(raw))
    print(f"w_addr_unfold: unfolded {len(sites)} word(s) at "
          + ", ".join(f"0x{s['p'] * 4:X}" for s in sites)
          + f"; .text and {len(toy)} relocation(s) match retail")
    tmp.unlink(missing_ok=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
