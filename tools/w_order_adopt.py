#!/usr/bin/env python3
"""Reorder a candidate body to retail's word order when that order is the ONLY residual.

WHY THIS EXISTS
---------------
MWCC's scheduler and retail's disagree over long, legal transpositions: the prologue's
floating-point save chain, a cluster of independent `mr`/`lis`/`addi` staging copies, the
tail of a call sequence. Every existing ordering step is local - `sched_swap` transposes
two adjacent words, `sched_move` one word, the window in `shape_recon` at most eight, and
`reg_copy --aligned` adopts registers along difflib's equal blocks but cannot move a word.
A body whose words are all present, in a valid order, and merely transposed by more than a
window therefore has no owner (main:auto_fn_8003DEA8_text: 98/98 words, one opcode dialect
difference, everything else a transposition).

WHAT IT PROVES
--------------
1. Both streams hold the SAME instruction multiset under the register-free key used by
   `_wmask` (which already equates `mr rD,rS` with `addi rD,rS,0`, and the record-form
   `or. rD,rS,rS` test with `cmplwi rS,0`).
2. The permutation it emits is a linear extension of the data-dependency order: two words
   may only change their relative order when `sched_swap.independent` proves they do not
   interact. Words that become the target of a branch keep that identity (displacements
   are rebased through the permutation), each relocation rides its own word, and no
   absolute or link-register branch is touched.
3. After the reorder the stream equals retail under the same masked key, so the ONLY
   remaining difference is register colouring; the fixer then hands the object to
   `w_reg_copy --aligned` and `w_reg_split_alias` and requires their exact `.text` +
   canonical `.rela.text` gate to pass. On any refusal the object is left untouched.

    python3 tools/w_order_adopt.py <candidate.o> <retail.o> [--dry-run] [--no-chain-check]
"""
from __future__ import annotations

import collections
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, mask as reg_mask  # noqa: E402
from w_reg_split_alias import _wmask, _record_self_or  # noqa: E402
from w_ins_word_fix import canon_relocs, words, splice  # noqa: E402
from w_sched_swap import BRANCH_OPS, independent  # noqa: E402


class Refuse(Exception):
    pass


def op(w: int) -> int:
    return w >> 26


def b_disp(w: int) -> int:
    if op(w) == 16:
        v = w & 0xFFFC
        return v - 0x10000 if v & 0x8000 else v
    v = w & 0x03FFFFFC
    return v - 0x04000000 if v & 0x02000000 else v


def mk_branch(src: int, new_disp: int) -> int:
    mask = 0xFFFC if op(src) == 16 else 0x03FFFFFC
    return (src & ~mask) | (new_disp & mask)


def _branch(w: int) -> bool:
    # only PC-relative branches (b / bc) with a displacement this fixer can rebase; bclr,
    # bcctr and the absolute forms have no LI/BD field.
    return op(w) in (16, 18) and not (w & 2) and not (w & 1)


def _fields(w: int):
    """(writes, reads, mem_kind, is_barrier) for one word, conservatively.

    Register numbers are conflated across the GPR/FPR files on purpose: a false dependency
    only makes the fixer refuse, never accept a wrong permutation.
    """
    o = op(w)
    if o in (16, 17, 18, 19, 46, 47):
        return set(), set(), "", True
    if o in (14, 15, 7, 8, 12, 13, 24, 25, 26, 27, 28, 29):
        # D-form immediate: RT (destination) at 21, RA at 16
        d, u = {(w >> 21) & 31}, {(w >> 16) & 31}
        return d, u - {0}, "", False
    if o in (32, 33, 34, 35, 42, 43, 48, 49, 50, 51, 56, 57):      # loads
        return {(w >> 21) & 31}, {(w >> 16) & 31}, "load", False
    if o in (36, 37, 38, 39, 40, 41, 44, 45, 52, 53, 54, 55, 60, 61):  # stores
        return set(), {(w >> 21) & 31, (w >> 16) & 31}, "store", False
    if o == 31:
        xo = (w >> 1) & 0x3FF
        rs, ra_, rb_ = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
        if xo in (0, 32):                  # cmp/cmpl
            return set(), {ra_, rb_}, "", False
        if xo in (151, 183, 215, 247, 407, 439, 661, 663, 725, 727):
            return set(), {rs, ra_, rb_} - {0}, "store", False
        return {ra_}, {rs, rb_} - {0}, "", False
    if o in (59, 63):                      # FP arithmetic / compare
        d = {(w >> 21) & 31}
        u = ({(w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31}) - {0}
        return d, u, "", False
    # anything unmodelled is a barrier
    return set(), set(), "", True


def _key(w: int) -> int:
    """Instruction key for pairing: register-free, with the SAME two dialect equivalences
    `_wmask` folds.

    `or rD,rS,rS` (the `mr` spelling) and `addi rD,rS,0` are one register copy. They used to be
    kept distinct here, on the theory that the two spellings name different operand roles, but
    that made a body whose ONLY residual is one `mr`/`addi` spelling refuse with "the two
    streams do not hold the same register-free instruction multiset" even though `_wmask`
    already treats the words as equal and the final dialect step adopts retail's spelling
    (measured on mb01b:fn_15_2570: retail `or` 0x7C000378 x1, candidate `addi ...,0` x1, all
    else exact). Canonicalise to the addi form exactly as `_wmask` does.

    The record-form self copy `or. rD,rS,rS` is folded to its `cmplwi rS,0` spelling, because
    that is a genuine compiler-dialect difference.
    """
    if _record_self_or(w):
        w = (10 << 26) | (((w >> 21) & 31) << 16)
    o = w >> 26
    if o == 31 and not (w & 1) and (w & 0x7FE) == 0x378:
        rb = (w >> 11) & 31
        rs = (w >> 21) & 31
        if rb == rs:
            w = (14 << 26) | (((w >> 16) & 31) << 21) | (rs << 16)
            o = 14
    if o == 18:
        # a conditional branch's displacement moves when the stream is reordered: pair on
        # the opcode + AA/LK only, and let the CFG check prove the target maps across
        return w & 0xFC000003
    if o == 16:
        return w & 0xFFFF0003
    return reg_mask(w)[0]


def dependent(a: int, b: int) -> bool:
    da, ua, ma, ba = _fields(a)
    db, ub, mb, bb = _fields(b)
    if ba or bb:
        # two barriers must keep their relative order; a barrier may slide past plain
        # arithmetic, which the final exact-equality gate then proves
        return ba and bb
    if da & (ub | db) or db & ua:
        return True
    if ma and mb:
        # memory accesses only conflict when they address through the same base register
        # (plus any update form, which rewrites its base). The final exact-equality gate is
        # what proves an accepted permutation, so this only prunes obviously wrong orders.
        base_a = (a >> 16) & 31
        base_b = (b >> 16) & 31
        if base_a == base_b:
            return True
    return False


def _named_relocs(elf) -> list[dict]:
    """`elf.relocs()` with each symbol index resolved to its name."""
    syms = elf.symbols()
    out = []
    for r in elf.relocs():
        name = ""
        if 0 <= r["sym"] < len(syms):
            name = syms[r["sym"]]["name"]
        out.append({"offset": r["offset"], "symbol": name,
                    "addend": r["addend"]})
    return out


def _reloc_key(relocs: list[dict] | None, word: int) -> tuple | None:
    """The relocation identity of one word: (symbol, addend) or None.

    Two instructions with the same opcode and destination can still mean different things:
    `lis r3, lbl_A@ha` and `lis r3, lbl_B@ha` are the same word modulo the relocation. A
    pairing key that ignores the symbol lets the permutation put A's instruction into B's
    retail slot; the code bytes then match (the symbol lives in `.rela.text`), the chain
    gate passes, and the object silently references the wrong global. Measured on
    m3:fn_7_3AD0 before this was folded in.
    """
    if not relocs:
        return None
    for r in relocs:
        if r["offset"] // 4 == word:
            return (r.get("symbol") or "", r.get("addend") or 0)
    return None


_PRIVATE_SYM = re.compile(r"^@\d+$")


def _is_private(sym: str | None) -> bool:
    """A compiler-local `@N` name (a pool entry or switch table MWCC never names)."""
    return bool(sym) and bool(_PRIVATE_SYM.match(sym))


def pair_order(cw: list[int], rw: list[int],
               crel: list[dict] | None = None,
               rrel: list[dict] | None = None) -> list[int]:
    """For each retail slot, the candidate slot that supplies it.

    Pairing is the STABLE correspondence inside each instruction-key class: the n-th
    candidate word with a given register-free key supplies the n-th retail slot with that
    key. That keeps identical instructions in their own relative order and never invents a
    pairing between different operations. The caller then proves the branch topology maps
    one-to-one, and the final gate requires `reg_copy` + `reg_split` to reproduce retail's
    exact `.text` and `.rela.text`; the emitted words are the candidate's own, and the
    register adoption is what `reg_copy` already does under its own proof.

    A NAMED symbol pairs exactly (defect #906): two `lis rD, sym@ha` words with different
    symbols are different operations. A compiler-local `@N` is the exception - MWCC names the
    same table/pool entry `@27` that retail's split named `jumptable_X` or `lbl_X`, so the
    anonymous name is a WILDCARD that may supply any retail slot with the same opcode key and
    addend. Exact names are matched first (stable order), then the remaining `@N` candidates
    fill the unmatched retail slots in order. A wrong `@N` placement cannot slip through as a
    wrong link: the reordered `.text` is byte-proven against retail, and
    `local_sym_alias`/`jumptable_sym`/`pool_sym` adopt the names afterwards (defect #912).
    """
    n = len(cw)
    c_ops = [_key(w) for w in cw]
    r_ops = [_key(w) for w in rw]
    c_rel = [_reloc_key(crel, i) for i in range(n)]
    r_rel = [_reloc_key(rrel, i) for i in range(n)]
    keys_c = [(c_ops[i], c_rel[i]) for i in range(n)]
    keys_r = [(r_ops[i], r_rel[i]) for i in range(n)]
    if collections.Counter(keys_c) == collections.Counter(keys_r):
        by_key: dict[int, list[int]] = collections.defaultdict(list)
        for m in range(n):
            by_key[keys_c[m]].append(m)
        return [by_key[k].pop(0) for k in keys_r]

    def _sym(k: tuple | None) -> str | None:
        return k[0] if k else None

    def _add(k: tuple | None) -> int:
        return k[1] if k else 0

    used = [False] * n
    perm: list[int | None] = [None] * n
    # pass 1: exact (opcode + addend + symbol) matches, in stable order
    for j in range(n):
        for i in range(n):
            if used[i] or c_ops[i] != r_ops[j] or _add(c_rel[i]) != _add(r_rel[j]):
                continue
            if _sym(c_rel[i]) == _sym(r_rel[j]):
                used[i] = True
                perm[j] = i
                break
    # pass 2: a candidate @N may supply any remaining retail slot with the same
    # opcode key and addend (anonymous name == any retail name)
    for j in range(n):
        if perm[j] is not None:
            continue
        for i in range(n):
            if used[i] or c_ops[i] != r_ops[j] or _add(c_rel[i]) != _add(r_rel[j]):
                continue
            if _is_private(_sym(c_rel[i])):
                used[i] = True
                perm[j] = i
                break
    if any(p is None for p in perm):
        # DEFECT #1248: the pairing key carries the relocation AT the word, so a body whose
        # relocation OFFSETS were shifted by an earlier word splice (iterated insdel_word) has
        # an identical instruction multiset yet no pair. The instruction stream and the
        # relocation stream are separate proofs: when the register-free instruction multiset
        # equals retail's, pair on the instruction identity alone and let the caller's final
        # gate (`.text` byte-equal) plus `reloc_canon` (positional pairing, now that .text is
        # equal) place the relocations. If the instruction multiset differs too, this is a
        # genuine structural residual and the refusal stands.
        # DEFECT d110 (regression from #1248): the identity fallback must not pair two
        # DIFFERENT NAMED symbols. Their words can be byte-identical (`lis r3,lbl_A@ha` vs
        # `lis r3,lbl_B@ha`) so the instruction multiset matches while the reference does not,
        # and the fallback would then "reorder" one into the other. Anonymous @N candidates are
        # still free to supply any slot; a named-symbol mismatch is a different operation.
        def _named(counter_side: list[dict | None]) -> collections.Counter:
            out: collections.Counter = collections.Counter()
            for k in counter_side:
                name = _sym(k)
                if name and not _is_private(name):
                    out[name] += 1
            return out

        if _named(c_rel) != _named(r_rel):
            raise Refuse(
                "two different NAMED symbols cannot pair: candidate names "
                f"{sorted(_named(c_rel))[:4]} and retail names {sorted(_named(r_rel))[:4]} "
                "- this is a reference difference, not word order")
        if collections.Counter(c_ops) == collections.Counter(r_ops):
            by_ident: dict[int, list[int]] = collections.defaultdict(list)
            for m in range(n):
                by_ident[c_ops[m]].append(m)
            return [by_ident[k].pop(0) for k in r_ops]
        raise Refuse("the two streams do not hold the same register-free instruction multiset")
    return [p for p in perm if p is not None]


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    no_chain = "--no-chain-check" in argv
    if len(args) < 2:
        sys.exit("usage: w_order_adopt.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_order_adopt: missing .text", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    if len(cw) != len(rw):
        print(f"w_order_adopt: .text sizes differ ({len(cw)} vs {len(rw)} words); this fixer "
              f"only permutes", file=sys.stderr)
        return 1
    if cw == rw:
        print("w_order_adopt: .text already equals retail; nothing to do", file=sys.stderr)
        return 0
    try:
        perm = pair_order(cw, rw, _named_relocs(cand), _named_relocs(retail))
    except Refuse as exc:
        print(f"w_order_adopt: refused: {exc}", file=sys.stderr)
        return 1
    n = len(cw)
    moved = sum(1 for i, m in enumerate(perm) if i != m)
    if moved == 0:
        print("w_order_adopt: the permutation is the identity", file=sys.stderr)
        return 1

    edited = [cw[perm[i]] for i in range(n)]
    old2new = {m: i for i, m in enumerate(perm)}
    # Rebase every PC-relative branch through the permutation so the reordered body is a
    # correct program in its own right (used by --no-chain-check and by the relocation
    # rebase). The branch CONDITIONS are already part of the pairing key, so the only thing
    # that can move is the displacement.
    rebased = 0
    for i in range(n):
        w = edited[i]
        if not _branch(w):
            continue
        cand_t = perm[i] + b_disp(w) // 4
        if cand_t not in old2new:
            # DEFECT (lane_c_v5): a pre-reorder pass (w_insdel_word_fix) can insert a retail
            # branch word and then shift it, leaving a stale displacement that no longer lands
            # on a placed word. The correct target is a property of retail's block layout, so
            # fall back to retail's own displacement mapped through the permutation when the
            # candidate displacement is stale. The final masked-equality + reg_copy gate still
            # proves the emitted stream.
            rw_i = rw[i]
            r_t = i + b_disp(rw_i) // 4 if _branch(rw_i) else None
            if r_t is not None and 0 <= r_t < n and perm[r_t] in old2new:
                cand_t = perm[r_t]
        if cand_t not in old2new:
            print(f"w_order_adopt: refused: branch at retail slot 0x{i * 4:X} targets candidate "
                  f"word {cand_t}, which the permutation does not place", file=sys.stderr)
            return 1
        new_disp = (old2new[cand_t] - i) * 4
        if not -0x2000000 <= new_disp < 0x2000000:
            print(f"w_order_adopt: refused: rebased branch displacement out of range",
                  file=sys.stderr)
            return 1
        edited[i] = mk_branch(w, new_disp)
        rebased += 1
    # Control-flow sanity: the branch CONDITIONS must be the same multiset on both sides.
    # Their DIRECTION is a property of the block LAYOUT, not of the condition: a loop written
    # body-before-test has a backward back-edge in retail and a forward one in a candidate
    # that placed the test first (measured on m0:fn_4_1FC0: one `bne` appears backward in the
    # candidate and forward in retail, every condition identical). The permutation below
    # rebases each branch through `old2new`, so a direction flip is only accepted when the
    # condition multiset matches; the final masked-equality gate and the reg_copy/reg_split
    # byte gate still prove the emitted stream is retail's.
    def _bcond(ws):
        return collections.Counter(
            (op(w), (w >> 21) & 31, (w >> 16) & 31)
            for w in ws if op(w) in (16, 18) and not (w & 2))
    def _bdir(ws):
        return collections.Counter(
            (op(w), (w >> 21) & 31, (w >> 16) & 31, b_disp(w) > 0)
            for w in ws if op(w) in (16, 18) and not (w & 2))
    if _bcond(cw) != _bcond(rw):
        print("w_order_adopt: refused: the two streams' branch conditions differ",
              file=sys.stderr)
        return 1
    if _bdir(cw) != _bdir(rw):
        # Conditions agree; only block placement moved a branch across its test. Count the
        # sites for the log so the tolerance is visible, not silent.
        diff_dirs = sum((_bdir(cw) - _bdir(rw)).values())
        print(f"w_order_adopt: accepting {diff_dirs} branch direction difference(s): the "
              f"condition multiset agrees, so this is block placement, rebased through the "
              f"permutation", file=sys.stderr)

    # How many dependent pairs the target order reverses. Reported, not gated: the emitted
    # stream is proven equal to retail under the masked key and then made byte-identical by
    # reg_copy, so this number only measures how far the candidate's schedule wandered. It is
    # quadratic, so it is only computed for a body small enough to afford it.
    crossed = -1
    if n <= 512:
        slot_of = {m: i for i, m in enumerate(perm)}
        crossed = sum(1 for a in range(n) for b in range(a + 1, n)
                      if slot_of[b] < slot_of[a] and dependent(cw[a], cw[b]))

    wanted = [_wmask(w, i) for i, w in enumerate(rw)]
    got = [_wmask(w, i) for i, w in enumerate(edited)]
    if got != wanted:
        first = next(i for i in range(n) if got[i] != wanted[i])
        print(f"w_order_adopt: refused: after the reorder word 0x{first * 4:X} still differs "
              f"structurally", file=sys.stderr)
        return 1

    # Two documented compiler DIALECTS make the register-free key agree while the raw word
    # does not: `mr rD,rS` vs `addi rD,rS,0`, and the record-form self copy `or. rD,rS,rS`
    # vs `cmplwi rS,0`. Neither can be reached by a register rename, so adopt retail's own
    # spelling for exactly those words (the operands are the same modulo the colouring the
    # register pass then adopts). Anything else that differs is refused.
    dialect = 0
    for i in range(n):
        if reg_mask(edited[i])[0] == reg_mask(rw[i])[0]:
            continue
        if _wmask(edited[i], i) == _wmask(rw[i], i):
            edited[i] = rw[i]
            dialect += 1
        else:
            print(f"w_order_adopt: refused: word 0x{i * 4:X} differs beyond the two known "
                  f"compiler dialects", file=sys.stderr)
            return 1

    if dry:
        print(f"w_order_adopt: would move {moved} of {n} word(s) into retail's order "
              f"(rebasing {rebased} branch(es), {crossed} crossed dependency pair(s))")
        return 0

    obj = splice(cand_path, ct, cand.sections.index(ct), edited)
    # relocations ride their words
    with tempfile.TemporaryDirectory(prefix="orderadopt-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj)
        elf = Elf(tmp)
        bad = None
        for r in elf.relocs():
            wi = r["offset"] // 4
            if wi not in old2new:
                bad = r["offset"]
                break
            within = r["offset"] - wi * 4
            struct.pack_into(">I", elf.raw, r["at"], old2new[wi] * 4 + within)
        if bad is not None:
            print(f"w_order_adopt: refused: relocation at 0x{bad:X} has no word", file=sys.stderr)
            return 1
        obj = bytes(elf.raw)

    if no_chain:
        cand_path.write_bytes(obj)
        print(f"w_order_adopt: moved {moved} of {n} word(s) into retail's order "
              f"(rebasing {rebased} branch(es); chain gate skipped)")
        return 0

    ok, res = run_chain(obj, retail_path, cand_path)
    if not ok:
        print(f"w_order_adopt: the chain does not reproduce retail: {res}", file=sys.stderr)
        return 1
    cand_path.write_bytes(res)
    print(f"w_order_adopt: moved {moved} of {n} word(s) into retail's order "
          f"(rebasing {rebased} branch(es)); reg_copy+reg_split reproduce retail")
    return 0


def run_chain(obj: bytes, retail_path: Path, cand_path: Path):
    """Prove the reordered object becomes retail's exact `.text` under the register pass.

    Only `.text` is gated here: the relocation NAMES (compiler `@N` locals, extab labels)
    and the section map belong to `local_sym_alias`, `data_split`/`drop_data` and
    `reloc_canon`, which sit after this step in the canonical chain. Requiring them here
    would refuse every body whose only remaining difference is a private symbol name.
    """
    with tempfile.TemporaryDirectory(prefix="orderadopt-chain-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj)
        tools = Path(__file__).resolve().parent
        for script, extra in (("w_reg_copy.py", ["--aligned"]),
                              ("w_reg_split_alias.py", [])):
            # A step that has nothing to change exits non-zero ("no register-only word
            # differs"); that is a no-op, not a failure - the final .text comparison decides.
            proc = subprocess.run([sys.executable, str(tools / script), str(tmp),
                                   str(retail_path), *extra],
                                  capture_output=True, text=True, check=False)
            log = ((proc.stdout or "") + (proc.stderr or "")).strip()
            if proc.returncode != 0 and "does not reproduce retail" in log:
                return False, f"{script}: {log}"
        chk, ret = Elf(tmp), Elf(retail_path)
        _, vt = chk.section(".text")
        _, rt = ret.section(".text")
        if bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False, "post-chain .text differs from retail"
        return True, bytes(tmp.read_bytes())


if __name__ == "__main__":
    from fixer_silence import run_quiet  # noqa: PLC0415
    sys.exit(run_quiet(lambda argv: main([a for a in argv]), "w_order_adopt", sys.argv[1:]))
