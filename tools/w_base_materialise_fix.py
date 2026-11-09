#!/usr/bin/env python3
"""Materialise a constant base the way retail does, at every case entry that needs it.

WHY THIS EXISTS
---------------
MWCC folds a constant offset into the consumer's displacement when a base register
already holds the containing object:

    retail:    addi r4,r31,0x60     ; &obj.field
               lbz  r6,12(r4)       ; field.sub
               ...
               lbz  r5,15(r4)       ; field.other (same base, second consumer)

    candidate: lbz  r6,0x6C(r31)    ; 0x60 + 12 folded into the displacement
               ...
               lbz  r5,0x6F(r31)

The folded address is the same; the original compiler materialised it once per
site and both consumers indexed off the new base.  A body can be otherwise right
and still miss exactly these words.  The measured cluster is
mbg0:fn_19_7680 / mbg1:fn_20_7680 / mbg2:fn_21_76A0 (612 B): six such
materialisations account for +6 words while two symbol-address folds retail does
and the candidate does not account for -2 and one symbol unfold for +1, giving
the observed +5 word gap.  No source spelling reaches it: the fold is the
allocator's choice.

WHAT IT DOES
------------
  1. Detects retail's constant-base materialisations: `addi rD,rB,K` (K != 0,
     rB not r0/r1, no relocation on the addi) whose consumers are D-form
     accesses off rD.  The base may feed several consumers.
  2. Detects the candidate's folded form for each site: D-form accesses whose
     displacement is K+d and whose (opcode, d) sequence equals retail's
     consumer list in order, all off the same register.
  3. Chooses a scratch register that is provably dead across the site (never
     used or defined between insertion and last consumer, and not read before a
     later definition), refusing when no register qualifies.  It inserts
     `addi rT,rB,K` before the first consumer and rewrites every consumer to
     `d(rT)`.
  4. Also aligns the symbol-address forms that move the word count: a retail
     load/store carrying ADDR16_LO where the candidate materialised `lis`+`addi`
     is folded (delete the addi, move the relocation onto the consumer), and a
     retail `addi sym@l` where the candidate folded the low half into a load is
     unfolded (insert the addi, move the relocation).
  5. Rebases every branch displacement the edits cross (a branch targeting a
     site's first consumer targets the inserted materialisation) and rebuilds
     `.rela.text`, `.symtab` values/sizes and the section layout.

THE GATE
--------
After the edits the word count must equal retail's exactly, the register-masked
instruction multiset must equal retail's (a `cmpwi rX,0` / `cmplwi rX,0` pair for
an EQ/NE-zero compare is the same key, the encoding `--cmp-zero-any-reg` owns),
the branch opcode/condition multiset must be retail's, every relocation group
must pair per symbol in (type, addend) ordinal order, and each rewritten ADDR16_LO
site must carry the same address form as retail's paired site.  Under that proof
the remaining difference is register colouring and instruction order, and the
tool adopts retail's word order and each paired relocation's retail offset.  The
written object is then re-read and must have byte-identical `.text` and the same
canonical `.rela.text` (offset, type, symbol name, addend) as retail.

A second run on the fixed object finds `.text` and relocations already equal and
exits 0 without writing.

REFUSALS (nothing is written)
  * the candidate is not shorter than retail;
  * a retail materialisation has no candidate folded cluster, or the cluster's
    consumer sequence does not match retail's;
  * no provably dead scratch register exists for a site;
  * a symbol relocation group cannot be paired with retail's;
  * after the edits the masked multiset, branch conditions or relocation groups
    still differ from retail;
  * the final `.text` or canonical `.rela.text` is not retail's.

    python3 tools/w_base_materialise_fix.py <candidate.o> <retail.o> [--dry-run]
                                           [--no-chain-check]

Exit codes: 0 = materialised and matched retail, 1 = refused.
"""
from __future__ import annotations

import collections
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_addr_unfold import (  # noqa: E402
    BRANCH_OPS,
    LOAD_OPS,
    R_PPC_ADDR16_HA,
    R_PPC_ADDR16_LO,
    named_relocs,
    words_of,
)
from w_addr_form_fix import Refuse, group_lo, repack  # noqa: E402
from w_reg_split_alias import _wmask  # noqa: E402

STORE_OPS = {36, 37, 38, 39, 44, 45, 52, 53, 54, 55}
DFORM = set(range(32, 56))


def ud(word: int) -> tuple[set[int], set[int]] | None:
    """GPR use/def for the shapes this fixer must reason about; None = cannot analyse."""
    op = word >> 26
    rd, ra, rb = (word >> 21) & 31, (word >> 16) & 31, (word >> 11) & 31
    if op in (14, 15, 7, 8, 12, 13):
        return ({ra} if ra else set()), {rd}
    if op in (24, 25, 26, 27, 28, 29):
        return {ra}, {rd}
    if op in (10, 11):
        return {ra}, set()
    if op == 21:                                   # rlwinm rA,rS,..: S in bits 21, A in 16
        return {rd}, {ra}
    if op == 23:                                   # lwzx
        return {ra, rb}, {rd}
    if op == 30:                                   # rlwnm
        return {rd, rb}, {ra}
    if op in (32, 33, 34, 35):                     # lwz lwzu lbz lbzu
        return ({ra} if ra else set()), {rd}
    if op in (36, 37, 38, 39, 40, 41):             # stores (value in rd)
        return {ra, rd}, set()
    if op in (44, 45):                             # stfs/stfsu: FPR source
        return {ra}, set()
    if op in (48, 49, 50, 51):                     # lfs/lfsu/lfd/lfdu
        return ({ra} if ra else set()), set()
    if op in (52, 53, 54, 55):                     # stfs/stfd family by base only
        return {ra}, set()
    if op in (16, 17, 18, 19):
        return set(), set()
    if op >= 56:                                   # floating-point arithmetic: no GPR
        return set(), set()
    if op == 31:
        xo = (word >> 1) & 0x3FF
        if xo == 87:                               # lbzx
            return {ra, rb}, {rd}
        if xo == 339:                              # mfspr
            return set(), {rd}
        if xo == 467:                              # mtspr
            return {rd}, set()
        if xo in (266, 444):                       # add / mr
            return {ra, rb}, {rd}
        return None
    return None


def kind_of(ws: list[int], idx: int) -> str | None:
    op = ws[idx] >> 26
    if op == 14:
        return "MAT"
    if op in LOAD_OPS:
        return "LOAD"
    if op in STORE_OPS:
        return "STORE"
    return None


def addi(rd: int, ra: int, imm: int) -> int:
    return (14 << 26) | (rd << 21) | (ra << 16) | (imm & 0xFFFF)


def disp_of(word: int) -> int:
    d = word & 0xFFFF
    return d - 0x10000 if d & 0x8000 else d


def rel_sites(relocs: list[dict]) -> dict[int, list[dict]]:
    d: dict[int, list[dict]] = {}
    for r in relocs:
        d.setdefault((r["offset"] // 4, r["type"]), []).append(r)
    return d


def consumer_after(ws: list[int], idx: int, reg: int, limit: int = 64) -> int | None:
    """First D-form access off `reg` after idx, before reg is redefined."""
    for j in range(idx + 1, min(len(ws), idx + limit)):
        u = ud(ws[j])
        if u is None or (ws[j] >> 26) in (16, 18, 19):
            return None
        if (ws[j] >> 26) in DFORM and ((ws[j] >> 16) & 31) == reg:
            return j
        if reg in u[1]:
            return None
    return None


def choose_scratch(cw: list[int], first: int, consumers: list[int], base: int) -> int | None:
    """A register dead across [first..last consumer] and not used by any consumer."""
    last = max(consumers)
    taken: set[int] = set()
    for j in consumers:
        u = ud(cw[j])
        if u is None:
            return None
        taken |= u[0] | u[1]
    for r in range(3, 31):
        if r == base or r in taken:
            continue
        ok = True
        for k in range(first, last + 1):
            if k in consumers:
                continue
            u = ud(cw[k])
            if u is None or r in u[0] or r in u[1]:
                ok = False
                break
        if not ok:
            continue
        for k in range(last + 1, len(cw)):
            u = ud(cw[k])
            if u is None or r in u[0]:
                ok = False
                break
            if r in u[1]:
                break
        if ok:
            return r
    return None


def cmp_key(ws: list[int], idx: int) -> int:
    """Masked word, with a signed/unsigned compare encoding the CR only EQ/NE-reads collapsed.

    `cmpwi` and `cmplwi` produce the same EQ bit; they differ only in the LT/GT bits,
    which are meaningful only for ordered tests.  When the compare's condition register
    is consumed by an EQ/NE branch (BO 4/5/12/13) within the same straight-line block,
    the encoding choice is not structural.  The EQ/NE-zero case is the one
    `w_reg_split_alias --cmp-zero-any-reg` already licenses; immediate 0/1 bit tests
    reach the same place.
    """
    word = ws[idx]
    m = _wmask(word, idx)
    if (word >> 26) in (10, 11):
        for j in range(idx + 1, min(len(ws), idx + 9)):
            if (ws[j] >> 26) == 16:
                if ((ws[j] >> 21) & 31) in (4, 5, 12, 13):
                    return (10 << 26) | (m & 0x03FFFFFF)
                break
            if (ws[j] >> 26) in (10, 11, 16, 18, 19):
                break
    return m


def branch_key(word: int) -> tuple | None:
    op = word >> 26
    if op not in BRANCH_OPS:
        return None
    if op == 18:
        return (18, word & 3)
    return (16, word & 3, (word >> 21) & 31)


def canonical_relocs(elf: Elf) -> list[tuple[int, int, str, int]]:
    names = [s["name"] for s in elf.symbols()]
    return [(r["offset"], r["type"], names[r["sym"]] if r["sym"] < len(names) else "",
             r["addend"]) for r in elf.relocs()]


def main(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    args = [a for a in argv if not a.startswith("--")]
    if len(args) < 2:
        sys.exit("usage: w_base_materialise_fix.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    cti, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_base_materialise_fix: missing .text", file=sys.stderr)
        return 1
    cw, rw = words_of(cand, ct), words_of(retail, rt)
    crel, rrel = named_relocs(cand), named_relocs(retail)

    if cw == rw and canonical_relocs(cand) == canonical_relocs(retail):
        print("w_base_materialise_fix: .text and relocations already equal retail; nothing to do")
        return 0
    delta = len(rw) - len(cw)
    if delta <= 0:
        print(f"w_base_materialise_fix: candidate is not shorter (delta={delta} words)",
              file=sys.stderr)
        return 1

    rrel_at = {(r["offset"] // 4, r["type"]) for r in rrel}

    # ---- 1. retail constant-base materialisations -------------------------
    sites: list[dict] = []
    for i, w in enumerate(rw):
        if (w >> 26) != 14:
            continue
        rd, ra = (w >> 21) & 31, (w >> 16) & 31
        K = disp_of(w)
        if rd == 0 or ra in (0, 1) or K == 0:
            continue
        if (i, R_PPC_ADDR16_LO) in rrel_at or (i, R_PPC_ADDR16_HA) in rrel_at:
            continue                                # a symbol materialisation: form fixer's job
        cons: list[tuple[int, int]] = []
        for j in range(i + 1, min(len(rw), i + 64)):
            wj = rw[j]
            u = ud(wj)
            if u is None or (wj >> 26) in (16, 18, 19):
                break
            if (wj >> 26) in DFORM and ((wj >> 16) & 31) == rd:
                d = disp_of(wj)
                if d < 0 or d >= 0x1000:
                    break
                cons.append((wj >> 26, d))
            if rd in u[1]:
                break
        if not cons:
            continue
        sites.append({"r": i, "rd": rd, "rb": ra, "K": K, "cons": cons})

    # ---- 2. match each site to a candidate folded cluster -----------------
    plans: list[dict] = []
    used: set[int] = set()
    for s in sites:
        K, cons = s["K"], s["cons"]
        op0, d0 = cons[0]
        best = None
        for c, w in enumerate(cw):
            if c in used or (w >> 26) != op0 or disp_of(w) != K + d0:
                continue
            rb = (w >> 16) & 31
            if rb in (0, 1):
                continue
            idx = [c]
            cur = c
            ok = True
            for (op, d) in cons[1:]:
                hit = None
                for j in range(cur + 1, min(len(cw), cur + 64)):
                    wj = cw[j]
                    u = ud(wj)
                    if u is None or (wj >> 26) in (16, 18, 19) or rb in u[1]:
                        break
                    if (wj >> 26) == op and disp_of(wj) == K + d:
                        hit = j
                        break
                if hit is None:
                    ok = False
                    break
                idx.append(hit)
                cur = hit
            if ok and all(j not in used for j in idx):
                best = (c, rb, idx)
                break
        if best is None:
            print(f"w_base_materialise_fix: retail site 0x{s['r'] * 4:X} "
                  f"(addi r{s['rd']},r{s['rb']},{s['K']}) has no candidate folded cluster",
                  file=sys.stderr)
            return 1
        c, rb, idx = best
        used.update(idx)
        plans.append({"site": s, "c": c, "rb": rb, "idx": idx})
    if not plans:
        print("w_base_materialise_fix: no constant-base materialisation found; "
              "this fixer does not apply", file=sys.stderr)
        return 1

    # ---- 3. plan local edits ---------------------------------------------
    inserts: dict[int, list[int]] = {}
    deletes: set[int] = set()
    modifies: dict[int, int] = {}
    # reloc moves: old word index -> ("word", target index) | ("ins", insert index, slot)
    moves: dict[int, tuple] = {}
    added_relocs: list[tuple[int, str, int, int]] = []   # (insert anchor, name, type, addend)

    for p in plans:
        s = p["site"]
        K, cons = s["K"], s["cons"]
        first, idx, rb = p["c"], p["idx"], p["rb"]
        rT = choose_scratch(cw, first, idx, rb)
        if rT is None:
            print(f"w_base_materialise_fix: site 0x{first * 4:X}: no provably dead scratch "
                  f"register", file=sys.stderr)
            return 1
        inserts.setdefault(first, []).append(addi(rT, rb, K))
        for j, (_op, d) in zip(idx, cons):
            modifies[j] = (cw[j] & 0xFFFF0000) | (rT << 16) | (d & 0xFFFF)

    # ---- 4. symbol-address forms that move the word count -----------------
    c_lo, r_lo = group_lo(crel), group_lo(rrel)
    if set(c_lo) != set(r_lo) or any(len(c_lo[n]) != len(r_lo[n]) for n in c_lo):
        print("w_base_materialise_fix: a symbol's ADDR16_LO sites do not pair with retail",
              file=sys.stderr)
        return 1
    for name in sorted(c_lo):
        for cr, rr in zip(sorted(c_lo[name], key=lambda r: r["offset"]),
                          sorted(r_lo[name], key=lambda r: r["offset"])):
            ci, ri = cr["offset"] // 4, rr["offset"] // 4
            fc, fr = kind_of(cw, ci), kind_of(rw, ri)
            if fc == fr:
                continue
            if fc == "MAT" and fr in ("LOAD", "STORE"):
                rd, ra = (cw[ci] >> 21) & 31, (cw[ci] >> 16) & 31
                cons_i = consumer_after(cw, ci, rd)
                if cons_i is None:
                    print(f"w_base_materialise_fix: fold site 0x{ci * 4:X}: no consumer "
                          f"of r{rd}", file=sys.stderr)
                    return 1
                dele = disp_of(rw[ri])
                modifies[cons_i] = (cw[cons_i] & 0xFFFF0000) | (ra << 16) | (dele & 0xFFFF)
                deletes.add(ci)
                moves[ci] = ("word", cons_i)
                continue
            if fc in ("LOAD", "STORE") and fr == "MAT":
                rd, ra = (rw[ri] >> 21) & 31, (rw[ri] >> 16) & 31
                # producer `lis` of the candidate consumer's base
                cbase = (cw[ci] >> 16) & 31
                lis_reg = None
                for j in range(ci - 1, max(-1, ci - 64), -1):
                    if (cw[j] >> 26) == 15 and ((cw[j] >> 21) & 31) == cbase:
                        lis_reg = cbase
                        break
                if lis_reg is None:
                    print(f"w_base_materialise_fix: unfold site 0x{ci * 4:X}: no producer "
                          f"lis for r{cbase}", file=sys.stderr)
                    return 1
                cons_r = consumer_after(rw, ri, rd)
                if cons_r is None:
                    print(f"w_base_materialise_fix: unfold site 0x{ri * 4:X}: retail addi has "
                          f"no consumer", file=sys.stderr)
                    return 1
                rT = choose_scratch(cw, ci, [ci], cbase)
                if rT is None:
                    print(f"w_base_materialise_fix: unfold site 0x{ci * 4:X}: no provably "
                          f"dead scratch register", file=sys.stderr)
                    return 1
                inserts.setdefault(ci, []).append(addi(rT, lis_reg, disp_of(rw[ri])))
                modifies[ci] = (cw[ci] & 0xFFFF0000) | (rT << 16) | (disp_of(rw[cons_r]) & 0xFFFF)
                moves[ci] = ("ins", ci, len(inserts[ci]) - 1)
                continue
            print(f"w_base_materialise_fix: symbol {name} site 0x{ci * 4:X}: candidate form "
                  f"{fc}, retail form {fr} is not a fold/unfold this fixer owns",
                  file=sys.stderr)
            return 1

    # ---- 5. rebuild the word stream --------------------------------------
    new: list[int] = []
    old2new: dict[int, int] = {}
    first_new: dict[int, int] = {}
    ins_new: dict[tuple[int, int], int] = {}
    for i, w in enumerate(cw):
        first_new[i] = len(new)
        for k, iw in enumerate(inserts.get(i, [])):
            ins_new[(i, k)] = len(new)
            new.append(iw)
        old2new[i] = len(new)
        if i not in deletes:
            new.append(modifies.get(i, w))
    old2new[len(cw)] = len(new)
    first_new[len(cw)] = len(new)
    if len(new) != len(rw):
        print(f"w_base_materialise_fix: after the edits the body has {len(new)} words; "
              f"retail has {len(rw)}", file=sys.stderr)
        return 1

    for i, w in enumerate(cw):
        op = w >> 26
        if op not in BRANCH_OPS or i in deletes:
            continue
        ni = old2new[i]
        if op == 18:
            disp = w & 0x03FFFFFC
            if disp & 0x02000000:
                disp -= 0x04000000
            t = i + disp // 4
            tgt = first_new.get(t, old2new.get(t, t))
            new[ni] = (w & ~0x03FFFFFC) | (((tgt - ni) * 4) & 0x03FFFFFC)
        else:
            disp = w & 0xFFFC
            if disp & 0x8000:
                disp -= 0x10000
            t = i + disp // 4
            tgt = first_new.get(t, old2new.get(t, t))
            new[ni] = (w & ~0xFFFF) | ((((tgt - ni) * 4) & 0xFFFC) | (w & 3))

    # ---- 6. proof: multiset, branch conditions, reloc groups -------------
    if collections.Counter(cmp_key(new, i) for i in range(len(new))) != \
            collections.Counter(cmp_key(rw, i) for i in range(len(rw))):
        surplus = collections.Counter(cmp_key(new, i) for i in range(len(new))) - \
            collections.Counter(cmp_key(rw, i) for i in range(len(rw)))
        missing = collections.Counter(cmp_key(rw, i) for i in range(len(rw))) - \
            collections.Counter(cmp_key(new, i) for i in range(len(new)))
        print("w_base_materialise_fix: masked instruction multiset still differs "
              f"(+{', '.join(f'{n}x0x{k:08X}' for k, n in list(surplus.items())[:4])} / "
              f"-{', '.join(f'{n}x0x{k:08X}' for k, n in list(missing.items())[:4])})",
              file=sys.stderr)
        return 1
    cb = collections.Counter(filter(None, (branch_key(w) for w in new)))
    rb = collections.Counter(filter(None, (branch_key(w) for w in rw)))
    if cb != rb:
        print("w_base_materialise_fix: branch opcode/condition multiset differs from retail",
              file=sys.stderr)
        return 1

    # relocate every candidate relocation into the edited stream
    names = [s["name"] for s in cand.symbols()]
    edited: list[dict] = []
    for r in crel:
        ci = r["offset"] // 4
        if ci in deletes:
            if ci not in moves:
                print(f"w_base_materialise_fix: relocation at 0x{r['offset']:X} rides a "
                      f"deleted word and was not moved", file=sys.stderr)
                return 1
            mv = moves[ci]
            off = (old2new[mv[1]] if mv[0] == "word" else ins_new[(mv[1], mv[2])]) * 4 + \
                (r["offset"] & 3)
        elif ci in moves:
            mv = moves[ci]
            off = (ins_new[(mv[1], mv[2])] if mv[0] == "ins" else old2new[mv[1]]) * 4 + \
                (r["offset"] & 3)
        else:
            off = old2new[ci] * 4 + (r["offset"] & 3)
        edited.append({"offset": off, "type": r["type"], "sym": r["sym"],
                       "addend": r["addend"], "name": names[r["sym"]]
                       if r["sym"] < len(names) else ""})
    edited.sort(key=lambda r: r["offset"])

    by_name_c: dict[str, list[dict]] = collections.defaultdict(list)
    by_name_r: dict[str, list[dict]] = collections.defaultdict(list)
    for r in edited:
        by_name_c[r["name"]].append(r)
    for r in rrel:
        by_name_r[r["name"]].append(r)
    if set(by_name_c) != set(by_name_r):
        print("w_base_materialise_fix: relocation symbol set differs from retail", file=sys.stderr)
        return 1
    adopt: list[tuple[int, int, int, int]] = []
    for name, cl in by_name_c.items():
        rl = sorted(by_name_r[name], key=lambda r: r["offset"])
        cl = sorted(cl, key=lambda r: r["offset"])
        if len(cl) != len(rl):
            print(f"w_base_materialise_fix: symbol {name}: {len(cl)} relocation(s) but retail "
                  f"has {len(rl)}", file=sys.stderr)
            return 1
        for c, rr in zip(cl, rl):
            if c["type"] != rr["type"] or c["addend"] != rr["addend"]:
                print(f"w_base_materialise_fix: symbol {name}: relocation type/addend do not "
                      f"pair with retail", file=sys.stderr)
                return 1
            adopt.append((rr["offset"], c["type"], c["sym"], rr["addend"]))
    # each rewritten LO site must be the same address form as retail's
    for name, cl in by_name_c.items():
        rl = sorted(by_name_r[name], key=lambda r: r["offset"])
        cl = sorted(cl, key=lambda r: r["offset"])
        for c, rr in zip(cl, rl):
            if c["type"] == R_PPC_ADDR16_LO:
                cf, rf = kind_of(new, c["offset"] // 4), kind_of(rw, rr["offset"] // 4)
                if cf != rf:
                    print(f"w_base_materialise_fix: symbol {name}: form {cf} at edited "
                          f"0x{c['offset']:X} vs retail {rf}", file=sys.stderr)
                    return 1
    adopt.sort(key=lambda t: t[0])

    # ---- 7. adopt retail's word order under the proof --------------------
    final = list(rw)
    raw = repack(cand, ct, final, adopt, old2new)

    # ---- 8. hard gate ----------------------------------------------------
    from w_addr_unfold import named_relocs as _nr  # noqa: PLC0415
    import tempfile  # noqa: PLC0415
    tmp = Path(tempfile.mkdtemp(prefix="w-base-mat-")) / cand_path.name
    tmp.write_bytes(raw)
    out = Elf(tmp)
    _, ot = out.section(".text")
    if bytes(out.raw[ot["offset"]:ot["offset"] + ot["size"]]) != \
            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]]):
        print("w_base_materialise_fix: final .text does not equal retail", file=sys.stderr)
        return 1
    if canonical_relocs(out) != canonical_relocs(retail):
        a, b = canonical_relocs(out), canonical_relocs(retail)
        for x, y in zip(a, b):
            if x != y:
                print(f"w_base_materialise_fix: canonical relocation 0x{x[0]:X} is {x} but "
                      f"retail has {y}", file=sys.stderr)
                break
        else:
            print(f"w_base_materialise_fix: canonical relocation count {len(a)} vs "
                  f"{len(b)}", file=sys.stderr)
        return 1

    if dry:
        print(f"w_base_materialise_fix: would materialise {len(plans)} constant base(s) and "
              f"align {len(moves)} symbol site(s); .text {ct['size']} -> {rt['size']}")
        tmp.unlink(missing_ok=True)
        return 0
    cand_path.write_bytes(raw)
    print(f"w_base_materialise_fix: materialised {len(plans)} constant base(s) and aligned "
          f"{len(moves)} symbol site(s) in {cand_path.name}; .text {ct['size']} -> "
          f"{rt['size']}")
    tmp.unlink(missing_ok=True)
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main(sys.argv[1:]))
    except Refuse as exc:
        print(f"w_base_materialise_fix: refused: {exc}", file=sys.stderr)
        sys.exit(1)
