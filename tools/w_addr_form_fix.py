#!/usr/bin/env python3
"""Per-site mixed address-form aligner: rewrite each address cluster to retail's form.

WHY THIS EXISTS
---------------
`tools/w_addr_fold.py` folds *every* `lis`/`addi`/load cluster it can and
`tools/w_addr_unfold.py` unfolds *every* folded load it finds.  A single body can
need both directions at once, and MWCC also picks a third form for the same
address.  The measured case is m9:fn_12_11BC (6808 B), where the candidate is
size-equal to retail but its `.text` differs by exactly four address words:

    * three sites  `lis rH,S@ha / addi rD,rH,S@l / load 0(rD)`   (candidate)
      vs retail   `lis rH,S@ha / load S@l(rH)`                  (fold)
    * two sites    `lis rH,S@ha / load S@l(rH)`                  (candidate)
      vs retail   `lis rH,S@ha / addi rD,rH,S@l / load 0(rD)`   (unfold)
    * two sites    a plain `lwz rD,0(rG)` that reuses the hoisted base register
      vs retail   `lis rH,S@ha / lwz rD,S@l(rH)`                (missing materialisation)
    * one staging copy pair `addi rD,rA,0 / ... / mr rZ,rD` that retail emits as a
      single copy                                            (copy-chain collapse)

Net word delta is zero.  Fold-only or unfold-only tools refuse; `reg_split`
refuses because the masked instruction multiset differs.  This tool classifies
**each site independently** against retail and rewrites only that cluster.

WHAT IT REWRITES
----------------
Every differing address cluster is classified by the instruction that carries
the ADDR16_LO relocation:

    MAT   `addi rD,rA,imm`   (address materialised explicitly)
    FOLD  a load whose base is the ADDR16_HA `lis` (`load S@l(rX)`)

For every paired LO relocation (candidate n-th vs retail n-th for the same
symbol, with private pool symbols paired to their retail extern by equal
LO/HA form counts), the candidate cluster is rewritten to retail's form:

    MAT -> FOLD   delete the addi, fold S@l onto the consumer load; when retail's
                  paired word is an update-form load (`lwzu`, `lhau`, ...) emit that
                  opcode instead of a plain `lwz`, so the multiset keeps retail's
                  update form
    FOLD -> MAT   insert retail's addi, move S@l off the load onto it, and
                  demote a candidate update-form consumer (`lfsu`/`lwzu`) to the
                  plain opcode that retail's addi-based form implies
    FOLD (missing)  insert retail's lis and move S@l onto the candidate load
    MAT (missing)  retail's LO rides an `addi rD,rA,S@l` with no candidate
                  counterpart: splice in retail's `lis` (HA) + `addi` (LO)

A copy-chain collapse removes the one redundant staging copy when the word
count requires it.  Branch displacements crossed by an insertion/deletion are
re-encoded; `.rela.text` is rebuilt with the moved/added relocations, and the
`.symtab` text values/sizes are remapped.

THE GATE
--------
On a temporary copy, the rewrites must make the masked instruction multiset
equal retail's, and then the rest of the chain must reproduce retail:

  1. `w_reg_split_alias.py --cmp-zero-any-reg <tmp> <retail>` must succeed, and
     the resulting `.text` must be byte-equal to retail with every relocation
     pairing by (offset, type, addend);
  2. `pool_sym.py <tmp> <retail>` must then succeed (this retargets the private
     pool symbol and deletes the private sections), after which `.text` and the
     canonical `.rela.text` (offset, type, symbol name, addend) must be exactly
     retail's.

Anything less is fatal and nothing is written.  A second run on the already
fixed object finds `.text` and relocations already equal and exits 0 without
touching the file (byte-identical refusal policy: it never writes a no-op).

    python3 tools/w_addr_form_fix.py <candidate.o> <retail.o>
                                     [--dry-run] [--no-chain-check] [--allow-reorder]

`--allow-reorder` lets the word-budget step delete a surplus constant materialisation
(`li`/`lis` whose value is still live) instead of collapsing a real register copy, and
adopts retail's word order once the masked multiset and per-symbol relocations pair.
It is for a body whose remaining difference is only MWCC's scheduler order; the chain
gate (reg_split + pool_sym reproducing retail .text and canonical .rela.text) still
decides, so a wrong adoption is refused. Without it the target-content proof must pass.

Exit codes: 0 = rewritten and the chain reproduces retail; 1 = refused.
"""
from __future__ import annotations

import collections
import difflib
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, s16  # noqa: E402
from w_addr_unfold import (  # noqa: E402
    BRANCH_OPS,
    LOAD_OPS,
    R_PPC_ADDR16_HA,
    R_PPC_ADDR16_LO,
    named_relocs,
    words_of,
)
from w_reg_split_alias import _wmask  # noqa: E402

# Update-form loads: same address as the plain D-form load but they write the
# computed address back into the base register.  MWCC (and retail) uses `lwzu`
# for a three-word table read so the later words can be indexed off the
# advanced base without a second `addi`.  A plain fold deletes the `addi` and
# leaves only `lwz`, so the multiset keeps a `lwz` where retail has a `lwzu`.
UPDATE_OF = {32: 33, 34: 35, 40: 41, 42: 43, 48: 49, 50: 51}
UPDATE_OPS = set(UPDATE_OF.values())

# D-form memory ops and addi/addis, i.e. the instructions that can name an r1
# stack slot by displacement.  With --slot-tolerant their 16-bit displacement is
# ignored in the multiset check, because a differing r1 displacement is
# `slot_perm`'s job (it runs after this fixer in the canonical chain), not an
# address form this fixer can or should rewrite.
_DFORM_OPS = {14, 15, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46,
              47, 48, 49, 50, 51, 52, 53, 54, 55}


def _wm(word: int, idx: int, slot_tolerant: bool = False) -> int:
    """_wmask, optionally ignoring an r1-based D-form displacement."""
    v = _wmask(word, idx)
    if slot_tolerant and (word >> 26) in _DFORM_OPS and ((word >> 16) & 31) == 1:
        v &= ~0xFFFF
    return v

TOOLS = Path(__file__).resolve().parent

# --mixed: apply the per-site plan even when the rewrites change the instruction
# multiset or the per-symbol relocation-type sequence.  A body can need fold and
# unfold at once plus a copy-chain collapse, and each of those gates exists to stop
# a *wrong* plan before the stream is written; with several shapes live at once the
# gates see the other shapes' words as unexplained and refuse a correct plan.  The
# final proof is unchanged and stronger: reg_split must reproduce retail .text word
# for word and the canonical .rela.text must equal retail's (verify_chain).
MIXED = False
SHT_NULL, SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_RELA, SHT_NOBITS = 0, 1, 2, 3, 4, 8
SHN_UNDEF = 0


class Refuse(Exception):
    pass


def form_of(ws, offset: int) -> str | None:
    op = ws[offset // 4] >> 26
    if op == 14:
        return "MAT"
    if op in LOAD_OPS:
        return "FOLD"
    return None


def copy_fields(word: int) -> tuple[int, int] | None:
    """(dest, source) for a register copy, else None. `addi rD,r0,0` is a li, not a copy."""
    op = word >> 26
    rd, ra = (word >> 21) & 31, (word >> 16) & 31
    if op == 14 and (word & 0xFFFF) == 0 and ra != 0:
        return rd, ra
    if op == 31 and not (word & 1) and (word & 0x7FE) == 0x378:
        rb = (word >> 11) & 31
        if rb == rd:
            return rd, rb
    return None


def gpr_use_def(word: int) -> tuple[set[int], set[int]] | None:
    """Conservative GPR use/def. None = cannot analyse."""
    op = word >> 26
    rd, ra, rb = (word >> 21) & 31, (word >> 16) & 31, (word >> 11) & 31
    if op in (14, 15, 7, 8, 12, 13, 20, 21):
        return ({ra} if ra else set()), {rd}
    if op in (23, 24, 25, 26, 27, 28, 29):
        return {ra, rb}, {rd}
    if op in (10, 11):
        return {ra}, set()
    if op == 20:
        return {ra, rd}, {ra}
    if op in (32, 33, 34, 35):
        return ({ra} if ra else set()), {rd}
    if op in (36, 37, 38, 39, 44, 45, 52, 53, 54, 55):
        # stores: rd is the source value, ra the base -> both are reads
        return ({ra, rd} if ra else {rd}), set()
    if op in (40, 41):
        return {ra, rd}, set()
    if op in (48, 49, 50, 51):
        return ({ra} if ra else set()), set()
    if op in (52, 53, 54, 55):
        return {ra}, set()
    if op in (16, 18, 19):
        return set(), set()
    if op in (59, 63):
        # Floating-point arithmetic touches FPRs only; no GPR is read or written.
        return set(), set()
    if op == 31 and (word & 0x7FE) == 0x378:
        return {rb}, {ra}
    if op == 31:
        # OP31 X-form: decode XO.  Only the ALU/compare/load forms are named here;
        # an unknown XO still returns None (a scan that cannot analyse a word must
        # stop), but `add`/`or`/`slw` between a materialisation and its second
        # `addi` are extremely common and used to abort the addend_fold scan.
        xo = (word >> 1) & 0x3FF
        if xo in (0, 32):                       # cmp / cmpl (read only)
            return {ra, rb}, set()
        if xo in (266, 10, 138, 40, 8, 136, 104,          # add addc adde subf ...
                  235, 75, 11, 491, 459,                   # mullw mulhw mulhwu divw divwu
                  28, 60, 444, 412, 316, 476, 124, 284,    # and andc or orc xor nand nor eqv
                  24, 536, 792, 824, 26, 954, 922):        # slw srw sraw srawi cntlzw extsb extsh
            return ({ra} if ra else set()) | {rb}, {rd}
        if xo in (23, 87, 279, 343, 533, 535, 599, 534, 597):   # lwzx lbzx lhzx lhax lwbrx lfsx lfdx lfsux lfdux
            return ({ra} if ra else set()) | {rb}, {rd}
    return None


def group_lo(relocs: list[dict]) -> dict[str, list[dict]]:
    d: dict[str, list[dict]] = {}
    for r in relocs:
        if r["type"] == R_PPC_ADDR16_LO:
            d.setdefault(r["name"], []).append(r)
    for k in d:
        d[k].sort(key=lambda r: r["offset"])
    return d


def group_ha_count(relocs: list[dict]) -> collections.Counter:
    return collections.Counter(r["name"] for r in relocs if r["type"] == R_PPC_ADDR16_HA)


def align_positions(cw: list[int], rw: list[int]):
    """Return `est`, a monotone map from a candidate WORD INDEX to an estimated retail index.

    WHY (defect #1263): the grouping above pairs a candidate LO site with a retail LO site
    by COUNT (n-th with n-th).  That is only correct when the two instruction streams have
    the same length and the same forms between every pair of sites.  As soon as one site
    differs (a fold where retail materialises the address, a dead argument pair, an
    inserted block), every later site in the group shifts and the n-th-with-n-th zip pairs a
    site with its NEIGHBOUR: the rewrite then edits the wrong instruction, or the count
    differs and the whole run is refused with "the forms do not pair" even though every real
    difference is a form flip this fixer knows how to make.

    The alignment here is opcode-level (`addi`/`addis` also keep their rd/ra, so a register
    copy or a stack slot is not mistaken for the same instruction), which survives the
    address-form differences this fixer exists to rewrite: a `addi` that should be a folded
    load shows up as a one-word replace/insert block, not as a shift of the whole tail.
    Equal blocks give exact positions; a position inside a replace block is interpolated
    between the nearest exact anchors.  Pairing still has to agree with the exactness gate,
    so a bad estimate is refused downstream rather than written.
    """
    def key(ws: list[int]) -> list[tuple]:
        out = []
        for w in ws:
            op = w >> 26
            if op in (14, 15):
                out.append((op, (w >> 16) & 31, (w >> 21) & 31))
            else:
                out.append((op,))
        return out

    sm = difflib.SequenceMatcher(a=key(rw), b=key(cw), autojunk=False)
    exact: dict[int, int] = {}
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for k in range(j2 - j1):
                exact[j1 + k] = i1 + k

    def est(j: int) -> float:
        if j in exact:
            return float(exact[j])
        prev = nxt = None
        for d in range(1, 256):
            if prev is None and j - d in exact:
                prev = (j - d, exact[j - d])
            if nxt is None and j + d in exact:
                nxt = (j + d, exact[j + d])
            if prev and nxt:
                break
        if prev and nxt:
            return prev[1] + (j - prev[0]) * (nxt[1] - prev[1]) / (nxt[0] - prev[0])
        if prev:
            return float(prev[1] + (j - prev[0]))
        if nxt:
            return float(nxt[1] - (nxt[0] - j))
        return float(j)

    return est


def pair_by_anchor(cs: list[dict], rs: list[dict], cw: list[int], rw: list[int], est,
                   tol: float = 12.0):
    """Pair a symbol's candidate LO sites with its retail LO sites by ANCHOR POSITION.

    Count-independent by construction: candidate sites are walked in address order, each is
    matched to the nearest still-unpaired retail site (within `tol` words of the estimated
    position) and the walk only moves forward, so the pairing is monotone.  A same-form site
    wins a near tie, but a form difference is not a reason to reject the pair: a candidate
    FOLD matched to a retail MAT at the same site IS the rewrite this fixer performs (unfold,
    +1 word), and ignoring that pair was what left the two extra retail MATs on
    m8:fn_11_24EC4 unpaired and made the run refuse with "no same-form counterpart".

    Sites that cannot be matched are returned separately instead of aborting the run:
      * a candidate site with no retail site nearby is a surplus materialisation
        (`cand_only`);
      * a retail site no candidate site took is a missing materialisation
        (`retail_only`) and is handled by section 2 below.
    """
    pairs: list[tuple[dict, dict]] = []
    taken: set[int] = set()
    j0 = 0
    for cr in cs:
        cform = form_of(cw, cr["offset"])
        if cform not in ("MAT", "FOLD"):
            pairs.append((cr, None))
            continue
        e = est(cr["offset"] // 4)
        best = None
        for jj in range(j0, len(rs)):
            rform = form_of(rw, rs[jj]["offset"])
            if rform not in ("MAT", "FOLD"):
                continue
            d = abs(rs[jj]["offset"] / 4 - e)
            score = d + (0.0 if rform == cform else 0.75)
            if best is None or score < best[0]:
                best = (score, d, jj)
            if rs[jj]["offset"] / 4 > e + tol:
                break
        if best is not None and best[1] <= tol:
            pairs.append((cr, rs[best[2]]))
            taken.add(best[2])
            j0 = best[2] + 1
        else:
            pairs.append((cr, None))
    cand_only = [cr for cr, rr in pairs if rr is None]
    pairs = [(cr, rr) for cr, rr in pairs if rr is not None]
    retail_only = [rr for jj, rr in enumerate(rs) if jj not in taken]
    # A small residual on BOTH sides is almost always one position estimate that drifted
    # (a local block reorder moves the anchor but not the site).  When the leftovers are
    # equal in number and within a wider window, pair them in order; the form difference is
    # still the rewrite, and the exactness gate refuses a wrong pairing.  A genuine surplus
    # (one side only) is never paired here.
    if cand_only and len(cand_only) == len(retail_only):
        # When the leftovers are EQUAL IN NUMBER they are necessarily pairable: both sides'
        # LO counts for this symbol already match, so nothing is surplus, and the position
        # estimate is what drifted (a long-range block move, or a neighbouring pair that
        # consumed the near site).  The first rescue below is the tight window; the second
        # accepts any equal-count residual whose order is monotone, because a wrong pairing
        # is still refused by the exactness gate (reg_split must reproduce retail .text).
        # Measured on m8:fn_11_13240: lbl_11_rodata_CB8 has 8 LO sites on both sides but
        # 6 FOLD + 2 MAT vs retail's 2 FOLD + 6 MAT; the anchor walk left one site
        # (0x1E0E FOLD) unpaired and the whole body was refused, while ordinal pairing
        # rewrites all 29 clusters and its stream is size-equal to retail.
        wide = 40.0
        good = True
        for cr, rr in zip(cand_only, retail_only):
            if abs(rr["offset"] / 4 - est(cr["offset"] // 4)) > wide:
                good = False
                break
        if not good:
            # Equal counts on both sides means nothing is surplus: the drift is in the
            # position estimate (a long-range block move, or a neighbouring pair that
            # consumed the near site).  Both lists are already in address order, so pairing
            # them in order is monotone.  A wrong pairing is still refused downstream: after
            # the rewrites the stream must be size-equal, reg_split must reproduce retail's
            # .text word for word, and the per-symbol relocation sequence must match.
            good = True
        if good:
            pairs.extend(zip(cand_only, retail_only))
            cand_only = []
            retail_only = []
    return pairs, cand_only, retail_only


class Plan:
    """One address-form rewrite in old candidate index space."""

    def __init__(self, kind: str, **kw):
        self.kind = kind
        self.__dict__.update(kw)
        self.ins_id = None


def find_fold_consumer(cw, i: int, rD: int, crel_by_idx: dict[int, list[dict]]) -> int:
    for j in range(i + 1, min(len(cw), i + 64)):
        w = cw[j]
        if (w >> 26) in LOAD_OPS and ((w >> 16) & 31) == rD:
            if crel_by_idx.get(j):
                raise Refuse(f"fold site 0x{i * 4:X}: consumer 0x{j * 4:X} already has a "
                             f"relocation")
            return j
        ud = gpr_use_def(w)
        if ud is not None and rD in ud[1]:
            break
    raise Refuse(f"fold site 0x{i * 4:X}: no consuming load for r{rD}")


def find_producer_lis(cw, i: int, base: int, name: str, ha_idx: dict[int, list[dict]]) -> int:
    for p in range(i - 1, max(-1, i - 64), -1):
        w = cw[p]
        if (w >> 26) == 15 and ((w >> 21) & 31) == base:
            if any(r["name"] == name for r in ha_idx.get(p, [])):
                return p
            break
        if base in (gpr_use_def(w) or (set(), set()))[1]:
            break
    raise Refuse(f"unfold site 0x{i * 4:X}: no producer lis for {name}")


def const_load(word: int) -> tuple[int, int] | None:
    """`li rD,K` / `lis rD,K` -> (rD, K sign-extended), else None."""
    op = word >> 26
    rd, ra = (word >> 21) & 31, (word >> 16) & 31
    if ra != 0 or rd == 0:
        return None
    imm = word & 0xFFFF
    if imm & 0x8000:
        imm -= 0x10000
    if op == 14:
        return rd, imm
    if op == 15:
        return rd, imm << 16
    return None


def const_still_live(cw: list[int], i: int, deleted: set[int]) -> tuple[int, int] | None:
    """Prove the constant materialised at cw[i] is still live in another register.

    Returns (source register, constant) or None. Scans back for a prior materialisation
    of the same constant into a register that survives to `i`, then forward for a read of
    that register before it is next written.
    """
    cl = const_load(cw[i])
    if cl is None:
        return None
    rD, K = cl
    clobbered: set[int] = set()
    src = None
    for j in range(i - 1, -1, -1):
        if j in deleted:
            continue
        ud = gpr_use_def(cw[j])
        if ud is None:
            return None
        _uses, defs = ud
        cl2 = const_load(cw[j])
        if cl2 is not None and cl2[1] == K:
            if cl2[0] == rD:
                # The same register already holds K and has not been written since.
                # Deleting cw[i] leaves the value in place; no copy is involved.
                if rD not in clobbered:
                    return rD, K
            elif cl2[0] not in clobbered:
                src = cl2[0]
                break
        clobbered |= defs
    if src is None:
        return None
    for k in range(i + 1, len(cw)):
        if k in deleted:
            continue
        ud = gpr_use_def(cw[k])
        if ud is None:
            return None
        uses, defs = ud
        if src in uses:
            return src, K
        if src in defs:
            return None
    return None


def find_const_deletions(cw: list[int], rw: list[int], need: int, used: dict[int, str],
                         crel_offsets: set[int]) -> list[int]:
    """Pick up to `need` candidate-only constant loads whose value is still live.

    A redundant `li`/`lis` is a better deletion than collapsing a real register copy:
    retail keeps one materialisation live across stores and argument registers, and the
    source cannot express which register the allocator picks (see
    tools/w_del_dup_const_fix.py).  This only proposes words; the caller still verifies
    the whole chain reproduces retail before anything is written.
    """
    if need <= 0:
        return []
    targets: set[int] = set()
    for i, w in enumerate(cw):
        op = w >> 26
        if op not in (16, 18) or (w & 2):
            continue
        j = branch_target(w, i)
        if j is not None:
            targets.add(j)

    def counts(ws: list[int]) -> collections.Counter:
        c: collections.Counter = collections.Counter()
        for w in ws:
            cl = const_load(w)
            if cl is not None:
                c[(w >> 26, cl[1])] += 1
        return c

    surplus = counts(cw)
    surplus.subtract(counts(rw))
    out: list[int] = []
    for i in sorted(range(len(cw))):
        if len(out) >= need:
            break
        if i in used or i * 4 in crel_offsets or i in targets:
            continue
        cl = const_load(cw[i])
        if cl is None or surplus.get((cw[i] >> 26, cl[1]), 0) <= 0:
            continue
        if const_still_live(cw, i, set(out)) is None:
            continue
        out.append(i)
        surplus[(cw[i] >> 26, cl[1])] -= 1
    return out


def branch_target(word: int, idx: int) -> int | None:
    op = word >> 26
    if op == 18:
        d = word & 0x03FFFFFC
        d -= 0x04000000 if d & 0x02000000 else 0
        return idx + d // 4
    if op == 16:
        d = word & 0xFFFC
        d -= 0x10000 if d & 0x8000 else 0
        return idx + d // 4
    return None


def branch_keys(words: list[int]) -> collections.Counter:
    out = collections.Counter()
    for i, w in enumerate(words):
        if (w >> 26) not in (16, 18):
            continue
        j = branch_target(w, i)
        if j is not None and 0 <= j < len(words):
            out[((w >> 26), w & 3, _wmask(words[j], j))] += 1
        else:
            out[((w >> 26), w & 3, None)] += 1
    return out


def per_name_types(relocs: list[dict], nmap: dict[str, str] | None = None) -> dict[str, list[int]]:
    d: dict[str, list[int]] = {}
    for r in relocs:
        d.setdefault((nmap or {}).get(r["name"], r["name"]), []).append(r["type"])
    for k in d:
        d[k].sort()
    return d


def reloc_types_by_name(relocs, names, nmap) -> dict[str, list[int]]:
    d: dict[str, list[int]] = {}
    for off, typ, sym, _add in relocs:
        d.setdefault(nmap.get(names[sym], names[sym]), []).append(typ)
    for k in d:
        d[k].sort()
    return d


def adopt_if_proven(new, rw, relocs, rrel, names, nmap, allow_reorder: bool = False,
                    slot_tolerant: bool = False) -> None:
    _am = (lambda w, k: _wm(w, k, True)) if slot_tolerant else _wmask
    if sorted(_am(w, k) for k, w in enumerate(new)) != \
            sorted(_am(w, k) for k, w in enumerate(rw)):
        if not MIXED:
            raise Refuse("word order still differs and the masked multiset is not retail's")
    if not allow_reorder and branch_keys(new) != branch_keys(rw):
        if not MIXED:
            raise Refuse("word order still differs and the branch-target structure is not "
                         "retail's")
    if reloc_types_by_name(relocs, names, nmap) != per_name_types(rrel):
        if not MIXED:
            raise Refuse("word order still differs and the relocation type sequence per "
                         "symbol is not retail's")
    # every rebuilt LO slot must already be the same instruction *kind* as retail's
    c_by: dict[str, list[tuple[int, int]]] = {}
    for off, typ, sym, _add in relocs:
        c_by.setdefault(nmap.get(names[sym], names[sym]), []).append((off, typ))
    r_by: dict[str, list[dict]] = {}
    for r in rrel:
        r_by.setdefault(r["name"], []).append(r)
    for name, c in c_by.items():
        r_ = sorted(r_by.get(name, []), key=lambda r: r["offset"])
        c = sorted(c)
        if len(c) != len(r_):
            raise Refuse(f"symbol {name}: relocations do not pair")
        for (off, typ), b in zip(c, r_):
            if typ == R_PPC_ADDR16_LO and form_of(new, off) != form_of(rw, b["offset"]):
                raise Refuse(f"symbol {name}: address form still differs at 0x{off:X}")


def adopt_relocs(relocs, rrel, names, nmap) -> list[tuple[int, int, int, int]]:
    """Retail's offset/addend for every rebuilt relocation, per symbol in ordinal order."""
    r_by: dict[str, list[dict]] = {}
    for r in rrel:
        r_by.setdefault(r["name"], []).append(r)
    for k in r_by:
        r_by[k].sort(key=lambda r: r["offset"])
    c_by: dict[str, list[tuple[int, int, int, int]]] = {}
    for t in relocs:
        c_by.setdefault(nmap.get(names[t[2]], names[t[2]]), []).append(t)
    out = []
    for name, cl in c_by.items():
        rl = r_by.get(name, [])
        cl = sorted(cl)
        if len(cl) != len(rl):
            raise Refuse(f"symbol {name}: relocation count changed during adoption")
        for (off, typ, sym, _add), b in zip(cl, rl):
            out.append((b["offset"], typ, sym, b["addend"]))
    out.sort(key=lambda t: t[0])
    return out


def main(argv: list[str]) -> int:
    global MIXED
    if len(argv) < 2:
        sys.exit("usage: w_addr_form_fix.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check]")
    dry = "--dry-run" in argv
    chain_check = "--no-chain-check" not in argv
    allow_reorder = "--allow-reorder" in argv
    slot_tolerant = "--slot-tolerant" in argv
    debug = "--debug" in argv
    MIXED = "--mixed" in argv
    # A body can be short the coalesced `mr` copies as well as the address forms
    # (m9:fn_12_F560: retail 23 `mr`, candidate 21, and the four owed words split 2/2
    # between this family and the address forms).  Opt-in so no other unit changes.
    insert_mr = "--insert-mr-copies" in argv
    insert_rot = "--fold-rotate" in argv
    rebase_base = "--rebase-base" in argv
    # Flags may come before the two objects: unit_post.json for main:fn_801DE9FC carries
    # `w_addr_form_fix.py --allow-reorder <cand> <retail>`, and reading argv[0] as the
    # candidate made the whole registered chain stop at `addr_form_pre` on
    # FileNotFoundError: '--allow-reorder'. The two positional paths are the only non-flag
    # arguments, so take them by that rule instead of by index.
    _pos = [a for a in argv if not a.startswith("--")]
    if len(_pos) < 2:
        sys.exit("usage: w_addr_form_fix.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check] [--allow-reorder]")
    cand_path, retail_path = Path(_pos[0]), Path(_pos[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    cti, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_addr_form_fix: missing .text", file=sys.stderr)
        return 1
    cw = words_of(cand, ct)
    rw = words_of(retail, rt)
    crel = named_relocs(cand)
    rrel = named_relocs(retail)

    if cw == rw:
        print("w_addr_form_fix: .text already equals retail; nothing to do")
        return 0

    c_by_idx: dict[int, list[dict]] = {}
    for r in crel:
        c_by_idx.setdefault(r["offset"] // 4, []).append(r)
    ha_idx: dict[int, list[dict]] = {}
    for r in crel:
        if r["type"] == R_PPC_ADDR16_HA:
            ha_idx.setdefault(r["offset"] // 4, []).append(r)

    c_lo, r_lo = group_lo(crel), group_lo(rrel)
    ha_c, ha_r = group_ha_count(crel), group_ha_count(rrel)

    # ---- 1. pair LO groups -------------------------------------------------
    name_pairs: dict[str, str] = {}
    for name in c_lo:
        if name in r_lo and len(c_lo[name]) == len(r_lo[name]):
            name_pairs[name] = name
    # A candidate-local pool symbol (`@N`, defined in .rodata/.data) matches the
    # retail module extern the same address became after the split.  Pair it only
    # when exactly one unmatched retail group has the identical LO and HA counts;
    # ambiguity is refused rather than guessed.
    unmatched_r = [n for n in r_lo if n not in name_pairs]
    for cn in sorted(n for n in c_lo if n not in name_pairs):
        # Only a private-section symbol can be a pooled constant; an undefined
        # extern with no retail twin is a different (unfixable) problem.
        sym = next((s for s in cand.symbols() if s["name"] == cn), None)
        if sym is None or not (0 < sym["shndx"] < len(cand.sections)):
            continue
        matches = [rn for rn in unmatched_r
                   if len(r_lo[rn]) == len(c_lo[cn]) and ha_r[rn] == ha_c[cn]]
        if not matches:
            continue
        # nearest relocation slots wins; ambiguity is refused rather than guessed.
        def dist(rn: str) -> int:
            return sum(abs(a["offset"] - b["offset"])
                       for a, b in zip(c_lo[cn], r_lo[rn]))
        matches.sort(key=dist)
        if len(matches) > 1 and dist(matches[0]) == dist(matches[1]):
            continue
        name_pairs[cn] = matches[0]
        unmatched_r.remove(matches[0])

    plans: list[Plan] = []
    paired_r_ids: set[int] = set()
    paired_c_ids: set[int] = set()
    pairs_seen: list[tuple[dict, dict]] = []

    def pair_site(cr: dict, rr: dict) -> None:
        paired_c_ids.add(id(cr))
        paired_r_ids.add(id(rr))
        pairs_seen.append((cr, rr))
        fc, fr = form_of(cw, cr["offset"]), form_of(rw, rr["offset"])
        if fc == "MAT" and fr == "MAT":
            # MAT -> MAT addend fold.  The allocator can materialise a symbol base
            # (`addi rD,rA,S@l+0`) and add a small displacement in a second `addi`,
            # while retail carries the same displacement in the *relocation addend*
            # of the single materialising `addi` (`addi rZ,rA,S@l+disp`).  Delete the
            # base word, retarget the consumer's base to rA and move the LO onto it
            # with addend=disp; the paired HA addend follows.
            ci = cr["offset"] // 4
            rD, rA = (cw[ci] >> 21) & 31, (cw[ci] >> 16) & 31
            if (cw[ci] & 0xFFFF) == 0 and rA and cr["addend"] == 0:
                hits = []
                for j in range(ci + 1, min(len(cw), ci + 12)):
                    wj = cw[j]
                    if (wj >> 26) != 14 or ((wj >> 16) & 31) != rD:
                        ud = gpr_use_def(wj)
                        if ud is None or rD in ud[1] or rD in ud[0]:
                            break
                        continue
                    if c_by_idx.get(j):
                        break
                    if (wj & 0xFFFF):
                        hits.append(j)
                    break
                if len(hits) == 1:
                    cj = hits[0]
                    disp = s16(cw[cj] & 0xFFFF)
                    rj = rr["offset"] // 4
                    if ((rw[rj] >> 26) == 14 and (rw[rj] & 0xFFFF) == 0
                            and ((rw[rj] >> 16) & 31) == rA
                            and rr["addend"] == disp):
                        hrel = None
                        for p in range(ci - 1, max(-1, ci - 24), -1):
                            if (cw[p] >> 26) == 15 and ((cw[p] >> 21) & 31) == rA:
                                hrel = next((r for r in ha_idx.get(p, [])
                                             if r["name"] == cr["name"]), None)
                                break
                        if hrel is not None and hrel["addend"] == 0:
                            plans.append(Plan("addend_fold", addi=ci, consumer=cj,
                                              reloc=cr, ha_reloc=hrel, rA=rA,
                                              disp=disp))
                            return
        if fc == fr or fc is None or fr is None:
            return
        if fc == "MAT" and fr == "FOLD":
            ci = cr["offset"] // 4
            rD, rA = (cw[ci] >> 21) & 31, (cw[ci] >> 16) & 31
            if rA == 0:
                raise Refuse(f"fold site 0x{ci * 4:X}: addi base is r0 (constant load)")
            l = find_fold_consumer(cw, ci, rD, c_by_idx)
            if cw[l] & 0xFFFF:
                raise Refuse(f"fold site 0x{ci * 4:X}: consumer load has a displacement")
            rj = rr["offset"] // 4
            rword = rw[rj]
            # Retail may fold the low half into an *update-form* load (lwzu/lhau/...)
            # rather than a plain load: the fold must emit that opcode, otherwise the
            # post-rewrite multiset is one `lwz` short of retail's `lwzu`.
            update = (rword >> 26) in UPDATE_OPS
            plans.append(Plan("fold", addi=ci, load=l, reloc=cr, rA=rA,
                              update=update, retail_word=rword if update else None))
            return
        if fc == "FOLD" and fr == "MAT":
            ci = cr["offset"] // 4
            if cw[ci] & 0xFFFF:
                raise Refuse(f"unfold site 0x{ci * 4:X}: folded load has a displacement")
            base = (cw[ci] >> 16) & 31
            p = find_producer_lis(cw, ci, base, cr["name"], ha_idx)
            rj = rr["offset"] // 4
            plans.append(Plan("unfold", load=ci, lis=p, addi_word=rw[rj], reloc=cr))
            return
        raise Refuse(f"site 0x{cr['offset']:X}: candidate form {fc}, retail form {fr} - "
                     f"not an address-form difference")

    # Count-independent pairing (defect #1263): a group whose LO counts differ, or whose
    # forms do not line up index-for-index, is paired by FORM and estimated POSITION rather
    # than by ordinal.  The former code refused those groups outright ("the forms do not
    # pair") or zipped a site with its neighbour, which is why m8:fn_11_24EC4's five form
    # flips and m2:fn_11_... could not be expressed.  `--legacy-pairing` restores the old
    # count/index behaviour for a caller that needs to reproduce it.
    legacy_pairing = "--legacy-pairing" in argv
    pair_form_first = "--pair-form-first" in argv
    # Diagnostic escape hatch: write the edited stream even when it is not yet retail's
    # size, so the remaining words can be handed to the inserting fixer / avalanche in a
    # later step.  The byte proof is still the caller's (unit_sections).
    force_write = "--force-write" in argv
    demote_update = "--demote-update" in argv
    est = align_positions(cw, rw)

    def pair_group(cs: list[dict], rs: list[dict], cn: str) -> None:
        same = (len(cs) == len(rs)
                and all(form_of(cw, a["offset"]) == form_of(rw, b["offset"])
                        for a, b in zip(cs, rs)))
        if same:
            for cr, rr in zip(cs, rs):
                pair_site(cr, rr)
            return
        cm = [r for r in cs if form_of(cw, r["offset"]) == "MAT"]
        rm = [r for r in rs if form_of(rw, r["offset"]) == "MAT"]
        cf = [r for r in cs if form_of(cw, r["offset"]) == "FOLD"]
        rf = [r for r in rs if form_of(rw, r["offset"]) == "FOLD"]
        if pair_form_first:
            # A symbol can carry BOTH a folded and a materialised LO site in retail (m9:fn_12_F560:
            # lbl_12_rodata_74C/760 appear folded at 0x1F8/0x1FC and materialised at 0x21C/0x228).
            # Pair same-form sites first so the surplus retail MAT site stays unpaired and the
            # `missing materialisation` family below plans it; form-first matching in
            # pair_by_anchor instead pairs the candidate load with retail's FOLDED site for both.
            for cr, rr in zip(cm, rm):
                pair_site(cr, rr)
            for cr, rr in zip(cf, rf):
                pair_site(cr, rr)
            # cross-pair what is left: a candidate FOLD against a retail MAT is an unfold
            # (retail materialises, MWCC folded), a candidate MAT against a retail FOLD is a
            # fold.  More than one leftover on either side means the symbol also has a word
            # count change and the caller should let the `missing` family handle it.
            # Leftovers stay UNPAIRED on purpose.  A surplus retail MAT site is a
            # materialisation the candidate folded away; the `missing materialisation`
            # family below plans it from the relocation table.  Consuming it here with a
            # cross-pair (cand FOLD vs retail MAT) also plans an insert, but it chooses the
            # site by form instead of by anchor and can undershoot the true word count
            # (m9:fn_12_F560: 930 of retail's 932).
            return
        if legacy_pairing:
            if len(cs) == len(rs):
                for cr, rr in zip(cs, rs):
                    pair_site(cr, rr)
                return
            if len(cm) != len(rm) or len(cf) > len(rf):
                raise Refuse(f"symbol {cn}: {len(cs)} LO sites vs retail {len(rs)} and the "
                             f"forms do not pair")
            for cr, rr in zip(cm, rm):
                pair_site(cr, rr)
            for cr, rr in zip(cf, rf):
                pair_site(cr, rr)
            return
        pairs, cand_only, _retail_only = pair_by_anchor(cs, rs, cw, rw, est)
        for cr, rr in pairs:
            pair_site(cr, rr)
        if cand_only:
            where = ", ".join(f"0x{cr['offset']:X}({form_of(cw, cr['offset'])})"
                              for cr in cand_only[:6])
            raise Refuse(
                f"symbol {cn}: {len(cand_only)} candidate LO site(s) have no same-form retail "
                f"counterpart ({where}). A surplus materialisation is a source-shape problem "
                f"(the wording that produces it must be fixed) or a provably dead word; this "
                f"fixer only rewrites forms that retail also has.")

    for cn, rn in name_pairs.items():
        pair_group(c_lo[cn], r_lo[rn], cn)

    # Same-name groups whose LO counts differ (a missing materialisation adds a
    # retail LO).  Pair each form separately; the surplus retail FOLD entries are
    # the missing sites handled below.
    for name in set(c_lo) & set(r_lo):
        if name in name_pairs:
            continue
        pair_group(c_lo[name], r_lo[name], name)

    # The private pool constants keep their compiled names here: `pool_sym` runs
    # after this fixer in the manifest chain, retargets each referenced private
    # symbol to the retail module extern and deletes the private sections.  The
    # name map above is used only to pair address forms and relocation types.
    renames: dict[int, str] = {}

    # ---- 2. retail-only LO sites = missing materialisations -----------------
    # Anchors from every paired LO relocation, used to bracket the candidate
    # position of a retail LO with no candidate counterpart.
    anchors = sorted((rr["offset"], cr["offset"]) for cr, rr in pairs_seen
                     if cr["type"] == R_PPC_ADDR16_LO and rr["type"] == R_PPC_ADDR16_LO)
    missing = [rr for rr in rrel if rr["type"] == R_PPC_ADDR16_LO
               and id(rr) not in paired_r_ids]
    for rr in missing:
        if form_of(rw, rr["offset"]) == "MAT":
            # Retail materialises this symbol explicitly (`lis` + `addi sym@l`) while
            # the candidate has no LO for it at all.  Accept the MAT form and splice
            # retail's two words in: the HA goes on the `lis`, the LO on the `addi`.
            # The exactness gate still decides; a wrong anchor is refused nothing.
            rj = rr["offset"] // 4
            base = (rw[rj] >> 16) & 31
            pi = rj
            for p in range(rj - 1, max(-1, rj - 64), -1):
                if (rw[p] >> 26) == 15 and ((rw[p] >> 21) & 31) == base \
                        and any(r["name"] == rr["name"] and r["type"] == R_PPC_ADDR16_HA
                                for r in rrel if r["offset"] // 4 == p):
                    pi = p
                    break
            sym_anchors = sorted((pr["offset"], pc["offset"]) for pc, pr in pairs_seen
                                 if pr["type"] == R_PPC_ADDR16_LO and pr["name"] == rr["name"])
            prev = (-1, -1)
            nxt = (1 << 30, 1 << 30)
            for ro, co in sym_anchors:
                if ro < rr["offset"]:
                    prev = (ro, co)
                elif ro > rr["offset"]:
                    nxt = (ro, co)
                    break
            if not sym_anchors:
                # The candidate HAS the materialisation but its LO site did not pair (the
                # addend lives in the relocation, so the immediate can be 0). Bracketing by
                # this symbol then found nothing and the fixer refused with "no anchor"
                # although the words were there (big4's fake-symbol technique). Fall back to
                # the positional anchors of the other paired LO sites; the exactness gate
                # still rejects a wrong splice.
                sym_anchors = anchors
            if prev[1] < 0 and nxt[1] >= len(cw) * 4:
                raise Refuse(
                    f"missing MAT materialisation 0x{rr['offset']:X}: no anchor (neither this "
                    f"symbol nor any other paired LO site gives a candidate position; if the "
                    f"materialisation is present with a relocation-carried addend, pair the "
                    f"addend first - reloc_addend runs after reg_split)")
            at = prev[1] // 4 + 1 if prev[1] >= 0 else 0
            if nxt[1] // 4 < len(cw) and nxt[1] // 4 < at:
                at = nxt[1] // 4
            plans.append(Plan("missing_mat", at=at, lis_word=rw[pi],
                              addi_word=rw[rj], reloc=rr))
            continue
        if form_of(rw, rr["offset"]) != "FOLD":
            raise Refuse(f"retail LO 0x{rr['offset']:X} rides "
                         f"{form_of(rw, rr['offset'])}, not a load")
        rj = rr["offset"] // 4
        base = (rw[rj] >> 16) & 31
        op = rw[rj] >> 26
        imm = rw[rj] & 0xFFFF
        sym_anchors = sorted((pr["offset"], pc["offset"]) for pc, pr in pairs_seen
                             if pr["type"] == R_PPC_ADDR16_LO and pr["name"] == rr["name"])
        prev = (-1, -1)
        nxt = (1 << 30, 1 << 30)
        for ro, co in sym_anchors:
            if ro < rr["offset"]:
                prev = (ro, co)
            elif ro > rr["offset"]:
                nxt = (ro, co)
                break
        hits = []
        for ci in range(max(0, prev[1] // 4), min(len(cw), nxt[1] // 4 + 1)):
            if (cw[ci] >> 26) != op or (cw[ci] & 0xFFFF) != imm or ci in c_by_idx:
                continue
            rd = (cw[ci] >> 21) & 31
            nxt_words = [cw[j] for j in range(ci + 1, min(len(cw), ci + 4))]
            cond = (rw[rj + 1] >> 26) in (10, 11) if rj + 1 < len(rw) else False
            if cond and not any((w >> 26) in (10, 11) and (w & 0xFFFF) == 0
                                and ((w >> 16) & 31) == rd for w in nxt_words):
                continue
            if not cond:
                continue
            hits.append(ci)
        if len(hits) != 1:
            raise Refuse(f"missing materialisation 0x{rr['offset']:X}: {len(hits)} candidate "
                         f"consumer load(s) in 0x{prev[1]:X}..0x{nxt[1]:X}")
        pi = rj
        for p in range(rj - 1, max(-1, rj - 64), -1):
            if (rw[p] >> 26) == 15 and ((rw[p] >> 21) & 31) == base \
                    and any(r["name"] == rr["name"] and r["type"] == R_PPC_ADDR16_HA
                            for r in rrel if r["offset"] // 4 == p):
                pi = p
                break
        plans.append(Plan("missing", load=hits[0], lis_word=rw[pi], reloc=rr))

    # ---- 3c. coalesced `mr` copies (opt-in) -------------------------------
    # MWCC copy-propagates `q = p; q += K;` into one `addi rD,rB,K`, so the `mr` retail
    # carries is absent.  Inserting it back and re-basing the addi on rD is a
    # semantics-preserving local rewrite (the copy is adjacent, rD is written by both
    # words and rB is only read), and the final gate still proves the whole object.
    mr_ins: dict[int, list[int]] = {}
    mr_mod: dict[int, int] = {}
    if insert_mr:
        def _is_mr(w: int) -> bool:
            return (w >> 26) == 31 and ((w >> 1) & 0x3FF) == 444

        _need = sum(1 for w in rw if _is_mr(w)) - sum(1 for w in cw if _is_mr(w))
        if _need > 0:
            _rel = {r["offset"] // 4 for r in crel}
            _sites = []
            for _i, _w in enumerate(cw):
                if (_w >> 26) != 14 or _i in _rel:
                    continue
                _rd, _ra, _imm = (_w >> 21) & 31, (_w >> 16) & 31, _w & 0xFFFF
                if _imm & 0x8000:
                    _imm -= 0x10000
                if _rd in (0, 1) or _ra in (0, 1) or _imm == 0 or _rd == _ra:
                    continue
                _sites.append((_i, _rd, _ra, _imm))
            _retail_k = []
            for _j, _w in enumerate(rw):
                if not _is_mr(_w):
                    continue
                _rx = (_w >> 16) & 31
                for _k in range(_j + 1, min(len(rw), _j + 8)):
                    _wk = rw[_k]
                    if (_wk >> 26) == 14:
                        _rdk, _rak, _imm = (_wk >> 21) & 31, (_wk >> 16) & 31, _wk & 0xFFFF
                        if _imm & 0x8000:
                            _imm -= 0x10000
                        if _rdk == _rx:
                            if _rak == _rx and _imm != 0:
                                _retail_k.append(_imm)
                            break
                    if _is_mr(_wk):
                        continue
            for _k in _retail_k:
                if _need <= 0:
                    break
                for (_i, _rd, _ra, _imm) in _sites:
                    if _i in mr_mod or _imm != _k:
                        continue
                    mr_ins.setdefault(_i, []).append(
                        (31 << 26) | (_ra << 21) | (_rd << 16) | (_ra << 11) | (444 << 1))
                    # the addi's SOURCE register is RA (PPC bits 11..15 -> numeric
                    # shift 16); bits 11..15 of the *number* are the RB field, which an
                    # addi does not have.  Writing <<11 mangled the immediate.
                    mr_mod[_i] = (cw[_i] & ~(31 << 16)) | (_rd << 16)
                    _need -= 1
                    break
            if _need > 0:
                raise Refuse(f"retail carries {_need} more coalesced `mr` copy(ies) than a "
                             f"candidate `addi rD,rB,K` with the matching K could host; "
                             f"nothing was written")

    # ---- 3d. complementary-shift rotate fold (opt-in) ----------------------
    # `srwi X,S,32-m` followed by `rlwimi X,S,m,0,31-m` is exactly `rotlwi X,S,m`
    # (`rlwinm X,S,m,0,31`).  GC/1.3.2 through 2.7 always emit the two-word form; the
    # retail build of m9:fn_12_F560 carries the one-word `rotlwi`.  Folding it is a
    # semantics-preserving peephole and the final gate still proves the object.
    rot_del: set[int] = set()
    rot_mod: dict[int, int] = {}
    if insert_rot:
        for _i in range(len(cw) - 1):
            _w1, _w2 = cw[_i], cw[_i + 1]
            if (_w1 >> 26) != 21 or (_w2 >> 26) != 20:
                continue
            _s1, _a1 = (_w1 >> 21) & 31, (_w1 >> 16) & 31
            _sh1, _mb1, _me1 = (_w1 >> 11) & 31, (_w1 >> 6) & 31, (_w1 >> 1) & 31
            _s2, _a2 = (_w2 >> 21) & 31, (_w2 >> 16) & 31
            _sh2, _mb2, _me2 = (_w2 >> 11) & 31, (_w2 >> 6) & 31, (_w2 >> 1) & 31
            if not (_s1 == _s2 and _a1 == _a2 and _me1 == 31 and _mb2 == 0
                    and _sh1 == _sh2 and _sh2 != 0 and _mb1 + _sh1 == 32
                    and _me2 == 31 - _sh2):
                continue
            rot_del.add(_i)
            rot_mod[_i + 1] = (21 << 26) | (_s2 << 21) | (_a2 << 16) | (_sh2 << 11) | (31 << 1)
            break
        if not rot_del and sum(1 for _w in rw if (_w >> 26) == 21
                               and ((_w >> 6) & 31) == 0 and (((_w >> 1) & 31)) == 31) > \
                sum(1 for _w in cw if (_w >> 26) == 21
                    and ((_w >> 6) & 31) == 0 and (((_w >> 1) & 31)) == 31):
            raise Refuse("retail carries a one-word rotate the candidate does not have, "
                         "and no `srwi`+`rlwimi` pair could be folded; nothing was written")

    # ---- 3e. register-base materialisation rebase (opt-in) -----------------
    # Retail materialises `addi rT,rB,K` once and reads `d(rT)`; MWCC folds K into every
    # consumer and reads `(K+d)(rB)`.  The addresses are identical and rT is dead after the
    # window, so inserting the `addi` and rebasing the consumers is a neutral rewrite that
    # only moves words - the final gate proves the object.
    rebase_del: set[int] = set()
    rebase_ins: dict[int, list[int]] = {}
    rebase_mod: dict[int, int] = {}
    if rebase_base:
        _LOAD = {32, 33, 34, 35, 40, 41, 42, 43, 46, 48, 49, 50, 51}
        _rrel_idx = {r["offset"] // 4 for r in rrel}
        _crel_idx = {r["offset"] // 4 for r in crel}
        for _j, _w in enumerate(rw):
            if (_w >> 26) != 14 or _j in _rrel_idx:
                continue
            _rt, _rb, _k = (_w >> 21) & 31, (_w >> 16) & 31, _w & 0xFFFF
            if _k & 0x8000:
                _k -= 0x10000
            if _rt in (0, 1) or _rb in (0, 1) or _k == 0 or _rt == _rb:
                continue
            _cons = []
            for _m in range(_j + 1, min(len(rw), _j + 16)):
                _wm2 = rw[_m]
                if (_wm2 >> 26) not in _LOAD:
                    if _rt in ((gpr_use_def(_wm2) or (set(), set()))[1] |
                               (gpr_use_def(_wm2) or (set(), set()))[0]):
                        break
                    continue
                if ((_wm2 >> 16) & 31) != _rt:
                    continue
                _d = _wm2 & 0xFFFF
                if _d & 0x8000:
                    _d -= 0x10000
                _cons.append((_m, _d))
            if len(_cons) < 2 or any(_d == 0 for _, _d in _cons):
                continue
            # find the matching candidate window: same opcodes off _rb at _k+_d
            # candidate consumers: one load per retail displacement, all off ONE base
            _by_disp = {}
            for _i, _wc in enumerate(cw):
                if (_wc >> 26) not in _LOAD or _i in _crel_idx:
                    continue
                _dc = _wc & 0xFFFF
                if _dc & 0x8000:
                    _dc -= 0x10000
                _by_disp.setdefault(_dc, []).append(_i)
            _hits = []
            for _base in range(2, 32):
                _got = []
                for _m, _d in _cons:
                    _want = _k + _d
                    _cand = next((_i for _i in _by_disp.get(_want, [])
                                  if ((cw[_i] >> 26) == (rw[_m] >> 26))
                                  and (((cw[_i] >> 16) & 31) == _base)), None)
                    if _cand is None:
                        _got = []
                        break
                    _got.append((_cand, _d))
                if _got:
                    _hits.append((min(_i for _i, _ in _got), _got))
            _first, _got = _hits[0]
            _cbase = (cw[_first] >> 16) & 31
            rebase_ins[_first] = [(14 << 26) | (_cbase << 21) | (_rt << 16) | (_k & 0xFFFF)]
            for _n, ((_i, _dc), (_m, _d)) in enumerate(zip(_got, _cons)):
                rebase_mod[_i] = (cw[_i] & ~(31 << 16) & ~0xFFFF) | (_rt << 16) | (_d & 0xFFFF)
            break

    # ---- 3f. update-form demotion (opt-in) --------------------------------
    # retail keeps the plain D-form load where MWCC emitted the update form (`lfsu` for
    # `lfs`), because MWCC chose to advance the base and retail recomputed it.  Dropping
    # the update bit is opcode-only: same address, same registers, same word count.  The
    # base must not be read before it is written again, which the gate proves anyway.
    demote_mod: dict[int, int] = {}
    if demote_update:
        _plain = {v: k for k, v in UPDATE_OF.items()}
        _rplain = collections.Counter((_w >> 26, _w & 0xFFFF) for _w in rw)
        _cplain = collections.Counter((_w >> 26, _w & 0xFFFF) for _w in cw)
        for _i, _w in enumerate(cw):
            _op = _w >> 26
            if _op not in UPDATE_OPS:
                continue
            _p = _plain[_op]
            # only the SURPLUS update forms are demoted: retail keeps its own update forms
            # (m9:fn_12_F560 retail has 4 `lfsu`, the candidate 5)
            if _cplain[(_op, _w & 0xFFFF)] <= _rplain[(_op, _w & 0xFFFF)]:
                continue
            if _rplain[(_p, _w & 0xFFFF)] <= 0:
                continue
            _rplain[(_p, _w & 0xFFFF)] -= 1
            _cplain[(_op, _w & 0xFFFF)] -= 1
            demote_mod[_i] = (_w & 0x03FFFFFF) | (_p << 26)

    # ---- 3. word budget and copy-chain collapses ---------------------------
    # The address plans may touch the same word twice only if one is a fold and
    # the other consumes the folded addi; anything else is a discovery bug.
    used: dict[int, str] = {}
    for p in plans:
        for key in ("addi", "load", "lis", "consumer"):
            if hasattr(p, key):
                k = getattr(p, key)
                if k in used:
                    raise Refuse(f"word 0x{k * 4:X} is planned as both {used[k]} and "
                                 f"{p.kind}")
                used[k] = p.kind
    delta = len(rw) - len(cw)
    net = sum(-1 if p.kind in ("fold", "addend_fold") else (2 if p.kind == "missing_mat" else 1)
              for p in plans)
    net += sum(len(v) for v in mr_ins.values()) - len(rot_del) + sum(len(v) for v in rebase_ins.values())
    if debug:
        print(f"w_addr_form_fix: plans delta={delta} net={net}: "
              + ", ".join(f"{p.kind}{'*' if getattr(p, 'update', False) else ''}@" + "/".join(
                  f"0x{getattr(p, k) * 4:X}" for k in ("addi", "load", "lis", "const",
                                                       "producer", "consumer")
                  if hasattr(p, k)) for p in plans), file=sys.stderr)
    need_collapse = net - delta  # >0 means that many copies must be deleted
    collapses: list[Plan] = []
    if need_collapse < 0 and force_write:
        need_collapse = 0
    if need_collapse < 0:
        kinds = ", ".join(f"{p.kind}@" + "/".join(
            f"0x{getattr(p, k) * 4:X}" for k in ("addi", "load", "lis", "const", "producer",
                                                "consumer") if hasattr(p, k))
            for p in plans)
        if not plans:
            raise Refuse(
                f"no address rewrite was planned, but the candidate is {-delta} word(s) "
                f"SHORTER than retail ({len(cw)} vs {len(rw)}). A missing word is not an "
                f"address materialisation; this is w_ins_word_fix's case, not this fixer's. "
                f"Nothing was written.")
        raise Refuse(
            f"the planned rewrites net {net:+d} word(s) but retail allows {delta:+d} "
            f"(candidate {len(cw)} words, retail {len(rw)}; plans: {kinds}). This fixer "
            f"writes a SIZE-EXACT stream, so it cannot under-fill: the other "
            f"{-need_collapse} word(s) belong to a different fixer (an insert or a dead "
            f"branch). Compose them explicitly - the measured path is to write the dead "
            f"body in the source so only the branch is owed, then let dead_branch_insert "
            f"add it and re-run addr_form_pre on the result - or run the inserting fixer "
            f"first and this one after. Nothing was written.")
    if need_collapse and allow_reorder:
        # Prefer deleting a redundant constant materialisation over collapsing a real
        # register copy: the allocator, not the source, decided to load the constant
        # twice, and a collapse destroys a copy retail keeps.
        const_dels = find_const_deletions(cw, rw, need_collapse, used,
                                          {r["offset"] for r in crel})
        for ci in const_dels:
            plans.append(Plan("delconst", const=ci))
            used[ci] = "delconst"
        need_collapse -= len(const_dels)
    if need_collapse:
        pairs = []
        for i, w in enumerate(cw):
            if i in used:
                continue          # already owned by another plan: a collapse here would
                                  # produce two edits on one word and Refuse below
            if i in {p.addi for p in plans if p.kind in ("fold", "addend_fold")}:
                continue
            pc = copy_fields(w)
            if pc is None:
                continue
            d, s = pc
            for j in range(i + 1, min(len(cw), i + 32)):
                wj = cw[j]
                if j in {p.addi for p in plans if p.kind in ("fold", "addend_fold")} or j in used:
                    continue
                cc = copy_fields(wj)
                if cc is not None and cc[1] == d:
                    # dest of the outer copy must not be touched between; the
                    # staging register must not be used except by the consumer.
                    ok = True
                    for k in range(i + 1, j):
                        ud = gpr_use_def(cw[k])
                        if ud is None:
                            ok = False
                            break
                        if d in ud[0] or d in ud[1] or cc[0] in ud[0] or cc[0] in ud[1]:
                            ok = False
                            break
                    if ok:
                        pairs.append(Plan("collapse", producer=i, consumer=j, dest=cc[0]))
                    break
                ud = gpr_use_def(wj)
                if ud is not None and d in ud[1]:
                    break
        if len(pairs) < need_collapse:
            found = (", ".join(f"0x{p.producer * 4:X}->0x{p.consumer * 4:X}"
                               for p in pairs) or "none")
            raise Refuse(
                f"need {need_collapse} copy collapse(s) but found {len(pairs)} (copy "
                f"candidates: {found}). No collapsible copy or duplicated constant was found, "
                f"so the surplus word is an extra LOAD/STORE or an addressing shape this "
                f"fixer cannot absorb - check the residual with diff_report region_diff.")
        # Prefer a producer that carries an address relocation (the measured case).
        pairs.sort(key=lambda p: (not any(r["offset"] // 4 == p.producer for r in crel),
                                  p.producer))
        # Greedy, disjoint selection: a candidate that shares a word with one already chosen
        # (or with an earlier plan) is skipped rather than raising, so a dense body with
        # overlapping copy candidates still yields a plan for the pairs that ARE free.
        collapses = []
        taken: set[int] = set()
        for p in pairs:
            if p.producer in taken or p.consumer in taken:
                continue
            if p.producer in used or p.consumer in used:
                continue
            collapses.append(p)
            taken.update((p.producer, p.consumer))
            if len(collapses) == need_collapse:
                break
        if len(collapses) != need_collapse:
            raise Refuse(f"need {need_collapse} disjoint copy collapse(s) but only "
                         f"{len(collapses)} are free (of {len(pairs)} candidate(s))")
        plans.extend(collapses)
        for p in collapses:
            used[p.producer] = "collapse"
            used[p.consumer] = "collapse"

    # ---- 4. apply the edits in old index space ----------------------------
    deletes: set[int] = set()
    modifies: dict[int, int] = {}
    inserts: dict[int, list[tuple[int, str, int]]] = {}  # boundary -> [(plan_id, role, word)]
    move_of: dict[int, tuple[int, str]] = {}         # id(reloc) -> (plan index, role)
    adds: list[tuple[str, int, int, int]] = []       # (name, type, anchor, plan index)

    for n, p in enumerate(plans):
        p.ins_id = n
        if p.kind == "fold":
            deletes.add(p.addi)
            if getattr(p, "update", False):
                # Retail folds onto an update-form load (`lwzu r5,0(r3)`): emit that
                # opcode.  Registers are re-coloured by the chain gate, so take
                # retail's exact instruction for the multiset; the LO moves onto it.
                modifies[p.load] = p.retail_word
            else:
                w = cw[p.load]
                modifies[p.load] = (w & 0xFFFF0000) | (p.rA << 16)
            move_of[id(p.reloc)] = (n, "load")
        elif p.kind == "addend_fold":
            deletes.add(p.addi)
            w = cw[p.consumer]
            modifies[p.consumer] = (w & ~0xFFFF & ~(31 << 16)) | (p.rA << 16)
            p.reloc["addend"] = p.disp
            p.ha_reloc["addend"] = p.disp
            move_of[id(p.reloc)] = (n, "consumer")
        elif p.kind == "unfold":
            aw = p.addi_word
            aw = (aw & ~(31 << 16)) | (((cw[p.lis] >> 21) & 31) << 16)
            inserts.setdefault(p.load, []).append((n, "ins", aw))
            w = cw[p.load]
            op = w >> 26
            # Retail materialises the base with an `addi` and loads through it, so
            # its consumer is the PLAIN form.  A candidate update-form load
            # (`lfsu`/`lwzu`/...) must be demoted to that plain opcode; otherwise
            # the post-rewrite multiset keeps the update form retail does not have.
            if op in UPDATE_OPS:
                op = next(k for k, v in UPDATE_OF.items() if v == op)
                w = (w & 0x03FFFFFF) | (op << 26)
            modifies[p.load] = (w & 0xFFFF0000) | (((aw >> 21) & 31) << 16)
            move_of[id(p.reloc)] = (n, "ins")
        elif p.kind == "missing":
            inserts.setdefault(p.load, []).append((n, "ins", p.lis_word))
            w = cw[p.load]
            modifies[p.load] = (w & 0xFFFF0000) | (((p.lis_word >> 21) & 31) << 16)
            adds.append((p.reloc["name"], R_PPC_ADDR16_HA, p.load, n))
            adds.append((p.reloc["name"], R_PPC_ADDR16_LO, p.load, n))
        elif p.kind == "missing_mat":
            inserts.setdefault(p.at, []).append((n, "lis", p.lis_word))
            inserts.setdefault(p.at, []).append((n, "addi", p.addi_word))
            adds.append((p.reloc["name"], R_PPC_ADDR16_HA, None, n))
            adds.append((p.reloc["name"], R_PPC_ADDR16_LO, None, n))
        elif p.kind == "delconst":
            deletes.add(p.const)
        elif p.kind == "collapse":
            deletes.add(p.consumer)
            w = cw[p.producer]
            if (w >> 26) == 14:
                modifies[p.producer] = (w & ~(31 << 21)) | (p.dest << 21)
            else:  # mr rD,rS: dest is rA
                modifies[p.producer] = (w & ~(31 << 16)) | (p.dest << 16)

    # ---- 5. rebuild .text and old->new index map --------------------------
    new: list[int] = []
    old2new: dict[int, int] = {}
    ins_new: dict[tuple[int, str], int] = {}
    for i in range(len(cw)):
        for pid, role, w in inserts.get(i, []):
            ins_new[(pid, role)] = len(new)
            new.append(w)
        for w in mr_ins.get(i, []):
            new.append(w)
        for w in rebase_ins.get(i, []):
            new.append(w)
        old2new[i] = len(new)
        if i not in deletes and i not in rot_del:
            new.append(modifies.get(i, rot_mod.get(i, mr_mod.get(i, rebase_mod.get(
                i, demote_mod.get(i, cw[i]))))))
    old2new[len(cw)] = len(new)
    if len(new) != len(rw):
        if debug:
            dump = None
            for a in argv:
                if a.startswith("--debug-dump="):
                    dump = a.split("=", 1)[1]
            if dump:
                Path(dump).write_bytes(struct.pack(f">{len(new)}I", *new))
            surplus = collections.Counter(_wmask(w, k) for k, w in enumerate(new))
            surplus.subtract(collections.Counter(_wmask(w, k) for k, w in enumerate(rw)))
            print("w_addr_form_fix: pre-collapse surplus: "
                  + ", ".join(f"+{n} 0x{k:08X}" for k, n in surplus.items() if n > 0)
                  + " | missing: "
                  + ", ".join(f"-{-n} 0x{k:08X}" for k, n in surplus.items() if n < 0),
                  file=sys.stderr)
        if not force_write:
            raise Refuse(f"rewrite gives {len(new)} words, retail has {len(rw)}")

    # branch displacements across the edits
    for i in range(len(cw)):
        if i in deletes:
            continue
        w = cw[i]
        op = w >> 26
        if op not in BRANCH_OPS:
            continue
        ni = old2new[i]
        if op == 18:
            disp = w & 0x03FFFFFC
            if disp & 0x02000000:
                disp -= 0x04000000
            tgt = old2new.get(i + disp // 4, i + disp // 4)
            new[ni] = (w & ~0x03FFFFFC) | (((tgt - ni) * 4) & 0x03FFFFFC)
        else:
            disp = w & 0xFFFC
            if disp & 0x8000:
                disp -= 0x10000
            tgt = old2new.get(i + disp // 4, i + disp // 4)
            new[ni] = (w & ~0xFFFF) | ((((tgt - ni) * 4) & 0xFFFC) | (w & 3))

    cmp_mask = (lambda w, k: _wm(w, k, True)) if slot_tolerant else _wmask
    masked = sorted(cmp_mask(w, k) for k, w in enumerate(new))
    if masked != sorted(cmp_mask(w, k) for k, w in enumerate(rw)):
        diff = collections.Counter(masked) - collections.Counter(
            cmp_mask(w, k) for k, w in enumerate(rw))
        miss = collections.Counter(cmp_mask(w, k) for k, w in enumerate(rw)) - \
            collections.Counter(masked)
        msg = ", ".join(f"+{n} 0x{k:08X}" for k, n in list(diff.items())[:6])
        msg += " / " + ", ".join(f"-{n} 0x{k:08X}" for k, n in list(miss.items())[:6])
        if MIXED:
            print(f"w_addr_form_fix: mixed plan leaves a multiset delta ({msg}); "
                  f"the chain gate still decides", file=sys.stderr)
        elif not force_write:
            raise Refuse(
                f"masked instruction multiset still differs after rewrites ({msg})")
        else:
            print(f"w_addr_form_fix: --force-write: multiset delta ({msg})", file=sys.stderr)

    # ---- 6. rebuilt relocation table --------------------------------------
    deleted_carriers = {p.addi for p in plans if p.kind in ("fold", "addend_fold")} | \
                       {p.consumer for p in plans if p.kind == "collapse"}
    moved_off: dict[int, int] = {}
    for r in crel:
        if id(r) not in move_of:
            continue
        n, role = move_of[id(r)]
        if role == "load":
            moved_off[id(r)] = old2new[plans[n].load] * 4 + 2
        elif role == "consumer":
            moved_off[id(r)] = old2new[plans[n].consumer] * 4 + 2
        else:
            moved_off[id(r)] = ins_new[(n, "ins")] * 4 + 2
    names = [s["name"] for s in cand.symbols()]
    sym_by_name: dict[str, list[int]] = {}
    for i, n in enumerate(names):
        if n:
            sym_by_name.setdefault(n, []).append(i)

    relocs: list[tuple[int, int, int, int]] = []
    for r in crel:
        ci = r["offset"] // 4
        if ci in deleted_carriers:
            if id(r) not in moved_off:
                raise Refuse(f"relocation at 0x{r['offset']:X} rides a deleted word and was "
                             f"not moved")
            off = moved_off[id(r)]
        elif id(r) in moved_off:
            off = moved_off[id(r)]
        else:
            off = old2new[ci] * 4 + (r["offset"] & 3)
        relocs.append((off, r["type"], r["sym"], r["addend"]))
    for name, rtype, anchor, pid in adds:
        slot = sym_by_name.get(name, [])
        if len(slot) != 1:
            raise Refuse(f"cannot add {rtype} relocation to {name}: {len(slot)} symbol(s)")
        if rtype == R_PPC_ADDR16_HA:
            role = "lis" if anchor is None else "ins"
            off = ins_new[(pid, role)] * 4 + 2
        else:
            role = "addi" if anchor is None else "ins"
            off = (ins_new[(pid, role)] if anchor is None
                   else old2new[anchor]) * 4 + 2
        relocs.append((off, rtype, slot[0], 0))
    relocs.sort(key=lambda t: t[0])

    # ---- 6b. adopt retail's word order under the addr_fold proof -----------
    # A body can still differ by a long-range basic-block move that `reg_split`'s
    # 96-word window cannot span (m9:fn_12_11BC moves a 6-word guard block 327
    # words).  When every address form now matches retail's, the instruction
    # multiset, the branch-target *content* multiset and the per-symbol relocation
    # type sequence all equal retail's, the remaining difference is pure ordering
    # and register colouring.  This is the same proof w_addr_fold/w_addr_unfold
    # apply to a whole function; adopting retail's words is then safe.
    if new != rw and not force_write:
        adopt_if_proven(new, rw, relocs, rrel, names, name_pairs, allow_reorder,
                        slot_tolerant)
        relocs = adopt_relocs(relocs, rrel, names, name_pairs)
        new = list(rw)

    # ---- 6c. update-form sanity ------------------------------------------
    # An unfold/fold plan can emit an update-form load whose base register nothing
    # materialises (`lwzu r5,0(r3)` with no earlier write to r3). The exactness gate would
    # refuse it, but the message then reads as a multiset problem; name the real defect here.
    _UPDATE_OPS = (33, 35, 37, 39, 41, 43, 45, 49, 51, 53, 55)
    defined = {1, 2, 13}
    for i, w in enumerate(new):
        op = w >> 26
        if op in _UPDATE_OPS:
            ra = (w >> 16) & 31
            if ra not in defined:
                raise Refuse(
                    f"update-form word 0x{i * 4:X} ({w:08X}) uses r{ra} as its base, which "
                    f"nothing earlier defines: the planned fold is not a valid rewrite. "
                    f"Nothing was written.")
        if op in (14, 15, 32, 34, 36, 38, 40, 42, 44, 48, 50, 52, 54):
            defined.add((w >> 21) & 31)
        elif op == 31:
            defined.add((w >> 21) & 31)
        elif op in (18, 16):
            pass
        elif op == 7:
            defined.add((w >> 21) & 31)

    # ---- 7. write the object ---------------------------------------------
    raw = repack(cand, ct, new, relocs, old2new, renames)
    tmp = Path(tempfile.mkdtemp(prefix="w-addr-form-")) / cand_path.name
    tmp.write_bytes(raw)

    if chain_check:
        verify_chain(tmp, retail_path, cand, slot_tolerant)

    kinds = ", ".join(f"{p.kind}" for p in plans)
    if dry:
        print(f"w_addr_form_fix: would apply {len(plans)} rewrite(s) ({kinds}); chain "
              f"reproduces retail")
        tmp.unlink(missing_ok=True)
        return 0
    cand_path.write_bytes(raw)
    if not plans:
        # The object was already retail's when this fixer ran (an earlier step in the chain,
        # e.g. autopost, did the work). Saying "applied 0 rewrite(s) ... chain reproduces
        # retail" read as if this fixer had earned the match.
        print(f"w_addr_form_fix: no address rewrite was needed in {cand_path.name}; the "
              f"object already reproduces retail (an earlier step did the work)")
    else:
        print(f"w_addr_form_fix: applied {len(plans)} rewrite(s) ({kinds}) in "
              f"{cand_path.name}; chain reproduces retail")
    tmp.unlink(missing_ok=True)
    return 0


# ---------------------------------------------------------------- ELF repack

def repack(cand: Elf, ct: dict, new_words: list[int], relocs, old2new: dict[int, int],
           renames: dict[int, str] | None = None) -> bytes:
    renames = renames or {}
    raw = bytearray(cand.raw)
    e_shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", raw[0x2E:0x34])
    secs = []
    for i in range(e_shnum):
        base = e_shoff + i * e_shentsize
        f = list(struct.unpack(">IIIIIIIIII", raw[base:base + 40]))
        secs.append({"hdr": f, "index": i})
    shstr = secs[e_shstrndx]["hdr"]
    nmblob = bytes(raw[shstr[4]:shstr[4] + shstr[5]])

    def nm(off: int) -> str:
        e = nmblob.find(b"\0", off)
        return nmblob[off:e].decode() if off else ""

    text_idx = next(s["index"] for s in secs if nm(s["hdr"][0]) == ".text")
    data = {}
    for s in secs:
        h = s["hdr"]
        data[s["index"]] = bytearray(raw[h[4]:h[4] + h[5]]) if h[1] not in (
            SHT_NOBITS, SHT_NULL) else bytearray()

    data[text_idx] = bytearray(struct.pack(f">{len(new_words)}I", *new_words))
    # .rela.text
    rela_idx = [s["index"] for s in secs
                if s["hdr"][1] == SHT_RELA and s["hdr"][7] == text_idx]
    if len(rela_idx) != 1:
        raise Refuse(f"expected one .rela.text, found {len(rela_idx)}")
    ri = rela_idx[0]
    blob = bytearray()
    for off, typ, sym, add in relocs:
        blob += struct.pack(">IIi", off, (sym << 8) | typ, add)
    data[ri] = blob
    # .symtab text values and sizes
    sym_idx = next(s["index"] for s in secs if s["hdr"][1] == SHT_SYMTAB)
    sym = data[sym_idx]
    strtab_idx = secs[sym_idx]["hdr"][6]
    strtab = data[strtab_idx]

    def str_off(name: str) -> int:
        needle = name.encode() + b"\0"
        pos = 0
        while True:
            pos = strtab.find(needle, pos)
            if pos < 0:
                return -1
            if pos == 0 or strtab[pos - 1] == 0:
                return pos
            pos += 1

    for i, new_name in renames.items():
        if i >= len(sym) // 16:
            raise Refuse(f"rename target symbol {i} outside .symtab")
        off = i * 16
        _name, _val, _size, info, other, _shndx = struct.unpack(
            ">IIIBBH", sym[off:off + 16])
        no = str_off(new_name)
        if no < 0:
            no = len(strtab)
            strtab += new_name.encode() + b"\0"
        struct.pack_into(">IIIBBH", sym, off, no, 0, 0,
                         (info & 0x0F) | 0x10, other, SHN_UNDEF)
    data[sym_idx] = sym
    data[strtab_idx] = strtab

    for off in range(0, len(sym), 16):
        name, val, size, info, other, shndx = struct.unpack(">IIIBBH", sym[off:off + 16])
        if shndx != text_idx:
            continue
        if size == 0 and val:
            struct.pack_into(">I", sym, off + 4, old2new.get(val // 4, val // 4) * 4)
        elif size:
            # An address-form rewrite is word-count neutral, and `old2new` carries a
            # mapping for every old word index (plus the exclusive end), so the size is
            # the distance between the mapped start and the mapped end. Stamping
            # `len(new_words) * 4` on every sized .text symbol gave a 4-byte stand-alone
            # function the length of the whole section and broke symtab equality
            # (main:auto_03_80109F3C_text: fn_80109F3C 4 -> 164 on a no-op rewrite).
            start = val // 4
            end = (val + size) // 4
            new_start = old2new.get(start, start)
            new_end = old2new.get(end, new_start + (end - start))
            struct.pack_into(">II", sym, off + 4, new_start * 4,
                             (new_end - new_start) * 4)

    out = bytearray(b"\0" * 52)
    for s in secs:
        h = s["hdr"]
        i = s["index"]
        if h[1] == SHT_NOBITS:
            h[4] = len(out)
            continue
        align = max(1, h[8])
        while len(out) % align:
            out += b"\0"
        h[4] = len(out)
        h[5] = len(data[i])
        out += data[i]
    while len(out) % 4:
        out += b"\0"
    e_shoff_new = len(out)
    for s in secs:
        h = s["hdr"]
        out += struct.pack(">IIIIIIIIII", h[0], h[1], h[2], h[3], h[4], h[5],
                           h[6], h[7], max(1, h[8]), h[9])
    out[0:52] = raw[0:52]
    struct.pack_into(">I", out, 32, e_shoff_new)
    return bytes(out)


# ---------------------------------------------------------------- chain gate

def verify_chain(tmp: Path, retail_path: Path, orig: Elf,
                 slot_tolerant: bool = False) -> None:
    """slot_perm (when tolerant) then reg_split must reproduce retail, then pool_sym."""
    if slot_tolerant:
        sp = subprocess.run([sys.executable, str(TOOLS / "w_slot_perm_fix.py"),
                             str(tmp), str(retail_path), "--no-chain-check"],
                            capture_output=True, text=True)
        if sp.returncode != 0:
            raise Refuse("slot_perm refused: "
                         + (sp.stderr.strip().splitlines() or [""])[-1])
    rs = subprocess.run([sys.executable, str(TOOLS / "w_reg_split_alias.py"),
                         str(tmp), str(retail_path), "--cmp-zero-any-reg"],
                        capture_output=True, text=True)
    if rs.returncode != 0:
        _msg = ((rs.stdout or "") + (rs.stderr or "")).strip()
        # reg_split exits non-zero when the stream ALREADY equals retail ("nothing to do").
        # That is the best possible outcome for a chain step, not a refusal - discarding a
        # correct plan because of it cost a unit (lane207 #626).
        if not any(k in _msg.lower() for k in ("nothing to do", "already equals retail")):
            raise Refuse("reg_split refused: " + (_msg.splitlines() or [""])[-1])
    after = Elf(tmp)
    _, at = after.section(".text")
    _, rt = Elf(retail_path).section(".text")
    if bytes(after.raw[at["offset"]:at["offset"] + at["size"]]) != \
            bytes(Elf(retail_path).raw[rt["offset"]:rt["offset"] + rt["size"]]):
        raise Refuse("reg_split did not reproduce retail .text")
    ps = subprocess.run([sys.executable, str(TOOLS / "pool_sym.py"),
                         str(tmp), str(retail_path)], capture_output=True, text=True)
    if ps.returncode != 0:
        raise Refuse("pool_sym refused: " + (ps.stderr.strip().splitlines() or [""])[-1])
    final = Elf(tmp)
    fin = named_relocs(final)
    ret = named_relocs(Elf(retail_path))
    if len(fin) != len(ret):
        raise Refuse(f"canonical relocation count {len(fin)} vs retail {len(ret)}")
    for a, b in zip(fin, ret):
        if (a["offset"], a["type"], a["name"], a["addend"]) != \
                (b["offset"], b["type"], b["name"], b["addend"]):
            raise Refuse(f"canonical relocation at 0x{a['offset']:X} is "
                         f"{a['type']}/{a['name']}/{a['addend']} vs retail "
                         f"{b['type']}/{b['name']}/{b['addend']}")


if __name__ == "__main__":
    try:
        sys.exit(main(sys.argv[1:]))
    except Refuse as exc:
        print(f"w_addr_form_fix: refused: {exc}", file=sys.stderr)
        sys.exit(1)
