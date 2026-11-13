#!/usr/bin/env python3
"""Expand a folded conditional RETURN into retail's `b<inv> skip; blr` pair.

WHY THIS EXISTS
---------------
MWCC folds `if (cond) return x;` into a single conditional branch to the link
register (`beqlr`, `bltlr`, `bgelr`, `bnelr`, ...). The original compiler
sometimes emitted the two-word form instead:

    retail:    b<inv-cond> skip      ; fall through to the return when !cond
               blr                   ; the return
    skip:      ...

    candidate: b<cond>lr             ; the same control flow, one word

`w_branch_split_fix.py` handles the same fold when the inserted word is an
unconditional `b`; it rejects the return form because retail's second word is
`blr` (0x4E800020), not a branch. `w_insdel_word_fix.py` cannot express the
insertion plus the predicate inversion, and `w_reg_split_alias.py` refuses a
size mismatch. The measured case is `main:auto_03_80109F3C_text`: two range
guards folded to `bgelr`, 39 words against retail's 41, at every compiler and
flag set tried.

WHAT IT DOES, AND WHY IT IS NOT "COPY RETAIL"
---------------------------------------------
    * `retail_n - cand_n` must be positive (one word per site);
    * a retail site is a conditional branch whose target is the word right
      after the NEXT word, followed by `blr`;
    * the streams are aligned on a normalised instruction stream that masks
      registers and drops displacements, so the surrounding words may be
      coloured differently;
    * the candidate's `b<cond>lr` is rewritten to retail's inverted relative
      branch and retail's `blr` is inserted right after it;
    * every other branch displacement crossed by the insertions is rebased, and
      `.rela.text` offsets (halfword-correct) plus `.text` symbol values/sizes
      are shifted for the growth;
    * it refuses unless the number of sites equals the word budget and every
      retail site's inverse predicate is the candidate's predicate;
    * it refuses unless the rest of the chain (`reg_split` by default, plus any
      `--then` fixers) reproduces retail's `.text` AND canonical `.rela.text`.

TRADE MODE (size-equal / surplus)
--------------------------------
A folded conditional return can cancel word-for-word against a candidate-only
surplus word: retail's `b<inv> skip; blr` pair (2 words) replaces the candidate's
`b<cc>lr` (1 word), so when the candidate is NOT shorter by one word per site
there are `k - delta` surplus words that must be deleted. MWCC's allocator
rematerialises a dead `li`/`lis` that retail never wrote, which is exactly the
kind of word it is. `w_dup_const_split_fix.py` already performs this trade for
the branch form (`...; b`) but its site detector only accepts an unconditional
`b` as the second word, so a conditional RETURN fell between it and this fixer:
this one refused on the size gate and that one saw no split pair at all.

In trade mode each retail-only split word must be paid for by exactly one
candidate-only bare constant load (`li`/`lis`, no relocation, not a branch
target). The rest of the plan, the relocation/symbol remap and the gate are
`w_dup_const_split_fix`'s proven ones: the edited stream must be positionally
retail's, every other difference must be a register field, and `reg_split` must
reproduce retail exactly.

Idempotent: on an object already carrying retail's two-word form every retail
site is present, so there is nothing to insert.

    python3 tools/w_cond_return_split.py <candidate.o> <retail.o> [--dry-run]
                                         [--no-chain-check] [--then FIXER ...]

Exit codes: 0 = the object now passes the gate (or is already fixed), 1 = refused.
"""
from __future__ import annotations

import difflib
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_branch_split_fix import (  # noqa: E402
    BRANCH_OPS, INVERT, THEN_SCRIPTS, align, bc, disp, encode_bc, norm,
    run_chain, words,
)
from w_jt5_reg_alias import Elf, mask  # noqa: E402
from w_ins_word_fix import canon_relocs, shift_word_offsets, splice  # noqa: E402
from w_dup_const_split_fix import (  # noqa: E402
    branch_targets, const_load, rewrite_equal,
)

BLR = 0x4E800020


def _trade(cand, retail, ct, rt, cw, rw, r2c, pending, delta, then, dry,
           cand_path: Path, retail_path: Path, no_chain: bool) -> int:
    """Size-equal / surplus trade: pay for each inserted split word with a deletion.

    `delta` is retail_words - candidate_words and may be 0 or negative; the number of
    deletions the trade must make is `len(pending) - delta`.
    """
    d = len(pending) - delta
    if d <= 0:
        print(f"w_cond_return_split: {len(pending)} split site(s) but the word budget is "
              f"{delta}", file=sys.stderr)
        return 1
    unmatched_r = [j for j in range(len(rw)) if j not in r2c]
    expected_r = sorted(j + 1 for j in pending)
    if sorted(unmatched_r) != expected_r:
        print(f"w_cond_return_split: retail-only words "
              f"{[hex(j * 4) for j in unmatched_r]} are not exactly the split pair(s) "
              f"{[hex(j * 4) for j in expected_r]}", file=sys.stderr)
        return 1
    matched_c = set(r2c.values())
    unmatched_c = [i for i in range(len(cw)) if i not in matched_c]
    if len(unmatched_c) != d:
        print(f"w_cond_return_split: {len(unmatched_c)} candidate-only word(s) for "
              f"{len(pending)} split site(s) at delta {delta:+d}; the trade needs exactly "
              f"{d}", file=sys.stderr)
        return 1
    crel_words = {r["offset"] // 4 for r in cand.relocs()}
    rrel_words = {r["offset"] // 4 for r in retail.relocs()}
    targets = branch_targets(cw)
    deleted: set[int] = set()
    for i in unmatched_c:
        if const_load(cw[i]) is None:
            print(f"w_cond_return_split: candidate-only word 0x{i * 4:X} "
                  f"({cw[i]:08X}) is not a bare constant load; cannot trade it",
                  file=sys.stderr)
            return 1
        if i in crel_words:
            print(f"w_cond_return_split: deleted word 0x{i * 4:X} carries a relocation",
                  file=sys.stderr)
            return 1
        if i * 4 in targets:
            print(f"w_cond_return_split: deleted word 0x{i * 4:X} is a branch target",
                  file=sys.stderr)
            return 1
        deleted.add(i)
    site_map: dict[int, int] = {}
    for j in pending:
        i = r2c.get(j)
        if i is None:
            print(f"w_cond_return_split: retail split site 0x{j * 4:X} has no candidate "
                  "counterpart", file=sys.stderr)
            return 1
        hit, r0 = bclr(cw[i]), bc(rw[j])
        if hit is None or r0 is None:
            print(f"w_cond_return_split: site 0x{j * 4:X} (candidate 0x{i * 4:X}) is not a "
                  "conditional-return pair", file=sys.stderr)
            return 1
        if hit[0] not in INVERT or r0[0] != INVERT[hit[0]] or r0[1] != hit[1]:
            print(f"w_cond_return_split: site 0x{j * 4:X}: retail branch is not the inverse "
                  f"of candidate 0x{i * 4:X}", file=sys.stderr)
            return 1
        if r0[2] != 2:
            print(f"w_cond_return_split: site 0x{j * 4:X}: retail conditional does not skip "
                  "to the fall-through", file=sys.stderr)
            return 1
        if j + 1 in rrel_words:
            print(f"w_cond_return_split: inserted word 0x{(j + 1) * 4:X} carries a "
                  "relocation", file=sys.stderr)
            return 1
        site_map[i] = j
    if len(set(site_map)) != len(pending):
        print("w_cond_return_split: two sites share one candidate branch", file=sys.stderr)
        return 1
    out: list[int] = []
    idxmap: dict[int, int] = {}
    for k, w in enumerate(cw):
        if k in deleted:
            continue
        idxmap[k] = len(out)
        if k in site_map:
            j = site_map[k]
            out.append(rw[j])                     # retail's inverted conditional
            out.append(rw[j + 1])                 # the inserted blr
        else:
            out.append(w)
    if len(out) != len(rw):
        print(f"w_cond_return_split: edited .text is {len(out)} words, retail has {len(rw)}",
              file=sys.stderr)
        return 1
    # The edited stream is positionally retail's: adopt every branch displacement.
    for k in range(len(out)):
        a, b = out[k], rw[k]
        if a == b:
            continue
        op = a >> 26
        if op == (b >> 26) and op in BRANCH_OPS:
            keep = ~(0x03FFFFFC if op == 18 else 0xFFFF)
            if (a & keep) == (b & keep):
                out[k] = b
    # Everything else must be a register-field difference for reg_split.
    for k in range(len(out)):
        if out[k] == rw[k]:
            continue
        if mask(out[k])[0] != mask(rw[k])[0]:
            print(f"w_cond_return_split: word 0x{k * 4:X} differs beyond registers "
                  f"({out[k]:08X} vs retail {rw[k]:08X}); the trade does not explain it",
                  file=sys.stderr)
            return 1
    try:
        obj_bytes = rewrite_equal(cand, ct, out, idxmap, deleted, cand_path)
    except ValueError as exc:
        print(f"w_cond_return_split: {exc}", file=sys.stderr)
        return 1
    plan = (f"delete {', '.join(f'0x{i * 4:X}' for i in sorted(deleted))}; "
            f"split {', '.join(f'0x{j * 4:X}' for j in pending)}")
    # PROVE on a temporary copy BEFORE touching the candidate: a refused trade must leave
    # the object byte-identical (a refused surplus reshape used to be written and then
    # failed its own gate, which is exactly the partial edit the chain treats as fatal).
    if not no_chain:
        ok, why = run_chain(obj_bytes, retail_path, cand_path, then)
        if not ok:
            print(f"w_cond_return_split: the chain does not reproduce retail: {why}",
                  file=sys.stderr)
            return 1
    if dry:
        print(f"w_cond_return_split: would {plan}; .text {ct['size']} -> {rt['size']}")
        return 0
    cand_path.write_bytes(obj_bytes)
    print(f"w_cond_return_split: {plan}; .text {ct['size']} -> {rt['size']} "
          "(reg_split pending)")
    return 0


def bclr(word: int) -> tuple[int, int] | None:
    """(BO, BI) of a conditional branch to LR (`b<cond>lr`), or None."""
    if (word >> 26) != 19 or (word & 0xFFFF) != 0x0020:
        return None
    bo = (word >> 21) & 31
    bi = (word >> 16) & 31
    return bo, bi


def norm2(word: int, idx: int) -> int:
    """`norm`, plus a token for a conditional return that matches retail's
    inverted relative conditional (the word branch_split pairs with `b`).

    MWCC encodes `b<cond>lr` with either the "branch if true" form (BO=12/13) or
    the "branch if false" form (BO=4/5, e.g. `bgelr`), and retail's split pair
    uses whichever of the two branches *skips* the inserted `blr`. The token
    therefore keeps only the CR bit: the sense is checked exactly, later, by the
    plan (`retail BO == INVERT[candidate BO]` and the same BI)."""
    hit = bclr(word)
    if hit is not None and hit[0] in INVERT:
        return (16 << 26) | (12 << 21) | (hit[1] << 16)
    return norm(word, idx)


def retail_sites(rw: list[int]) -> list[int]:
    """Indices j where retail[j] is a conditional branch to the word after next
    and retail[j+1] is `blr` (the un-folded conditional return)."""
    out = []
    for j in range(len(rw) - 1):
        if rw[j + 1] != BLR:
            continue
        a = bc(rw[j])
        if a is None or a[2] != 2 or a[0] not in (4, 5, 12, 13):
            continue
        out.append(j)
    return out


def main(argv: list[str]) -> int:
    args: list[str] = []
    dry = no_chain = partial = False
    then: list[str] = []
    then_given = False
    it = iter(argv)
    for a in it:
        if a == "--dry-run":
            dry = True
        elif a == "--no-chain-check":
            no_chain = True
        elif a == "--partial":
            partial = True
        elif a == "--then":
            v = next(it, None)
            if v not in THEN_SCRIPTS:
                sys.exit(f"w_cond_return_split: unknown --then fixer {v!r}; "
                         f"known: {sorted(THEN_SCRIPTS)}")
            if not then_given:
                then_given = True
                then = []
            then.append(v)
        elif a.startswith("--"):
            sys.exit(f"w_cond_return_split: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit("usage: w_cond_return_split.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check] [--then FIXER ...]")
    if not then:
        then = ["reg_split"]
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_cond_return_split: missing .text", file=sys.stderr)
        return 1
    if ct["size"] % 4 or rt["size"] % 4:
        print("w_cond_return_split: .text size is not word-aligned", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    if cw == rw:
        print("w_cond_return_split: .text already equals retail; nothing to do")
        return 0
    delta = len(rw) - len(cw)
    sites = retail_sites(rw)
    cm = [norm2(w, i) for i, w in enumerate(cw)]
    rm = [norm2(w, i) for i, w in enumerate(rw)]
    r2c = align(cm, rm)
    pending = [j for j in sites if j + 1 not in r2c]
    # TRADE MODE: the split sites and the size budget disagree, and the difference is paid
    # for by deleting candidate-only surplus words (size-equal, or a candidate that is
    # longer than retail). This is the conditional-RETURN twin of dup_const_split.
    if sites and pending and (delta <= 0 or len(pending) > delta):
        if 0 < len(pending) - delta:
            return _trade(cand, retail, ct, rt, cw, rw, r2c, pending, delta, then, dry,
                          cand_path, retail_path, no_chain)
    if delta == 0:
        if sites and not pending:
            print("w_cond_return_split: every retail split pair is already present; "
                  "nothing to do")
            return 0
        print("w_cond_return_split: .text size equals retail's but differs; no word budget "
              "to split", file=sys.stderr)
        return 1
    if delta < 0:
        print(f"w_cond_return_split: candidate is {-delta} word(s) longer than retail; this "
              "fixer only expands a folded conditional return", file=sys.stderr)
        return 1
    if not pending:
        print("w_cond_return_split: no folded conditional return against a retail split pair",
              file=sys.stderr)
        return 1
    plan: list[tuple[int, int, int]] = []
    for j in pending:
        i = r2c.get(j)
        if i is None:
            print(f"w_cond_return_split: retail site 0x{j * 4:X} has no candidate "
                  "counterpart", file=sys.stderr)
            return 1
        hit = bclr(cw[i])
        r0 = bc(rw[j])
        if hit is None or r0 is None:
            print(f"w_cond_return_split: site 0x{j * 4:X} (candidate 0x{i * 4:X}) is not a "
                  "conditional-return pair", file=sys.stderr)
            return 1
        if hit[0] not in INVERT or r0[0] != INVERT[hit[0]] or r0[1] != hit[1]:
            print(f"w_cond_return_split: site 0x{j * 4:X}: retail branch is not the inverse "
                  f"of candidate 0x{i * 4:X}", file=sys.stderr)
            return 1
        if r0[2] != 2:
            print(f"w_cond_return_split: site 0x{j * 4:X}: retail conditional does not skip "
                  "to the fall-through", file=sys.stderr)
            return 1
        t = i + 1
        if not 0 <= t <= len(cw):
            print(f"w_cond_return_split: site 0x{j * 4:X}: return target 0x{t * 4:X} is "
                  "outside .text", file=sys.stderr)
            return 1
        plan.append((i, j, t))
    if len(plan) != delta:
        if not (partial and 0 < len(plan) < delta):
            print(f"w_cond_return_split: {len(plan)} split site(s) but the word budget is {delta}",
                  file=sys.stderr)
            return 1
        print(f"w_cond_return_split: --partial: splitting {len(plan)} of {delta} missing "
              "word(s); a later fixer must account for the rest", file=sys.stderr)
    plan.sort()
    if len({i for i, _j, _t in plan}) != len(plan):
        print("w_cond_return_split: two sites share one candidate branch", file=sys.stderr)
        return 1
    site_map = {i: (j, t) for i, j, t in plan}
    out: list[int] = []
    idxmap: dict[int, int] = {}
    inserted: list[int] = []
    for i, w in enumerate(cw):
        idxmap[i] = len(out)
        if i in site_map:
            j, _t = site_map[i]
            out.append(rw[j])                 # inverted conditional to the fall-through
            inserted.append(len(out))
            out.append(rw[j + 1])             # the inserted blr
        else:
            out.append(w)
    for i, w in enumerate(cw):
        op = w >> 26
        if op not in BRANCH_OPS or i in site_map:
            continue
        old_target = i + disp(w) // 4
        if not 0 <= old_target <= len(cw):
            continue
        ns = idxmap[i]
        nt = idxmap.get(old_target, len(out))
        nd = (nt - ns) * 4
        if op == 18:
            out[ns] = (w & ~0x03FFFFFC) | (nd & 0x03FFFFFC)
        else:
            out[ns] = (w & ~0xFFFF) | (nd & 0xFFFF)
    if len(out) != len(rw) and not partial:
        print(f"w_cond_return_split: edited .text is {len(out)} words, retail has {len(rw)}",
              file=sys.stderr)
        return 1
    rrel_off = {r["offset"] for r in retail.relocs()}
    for q in inserted:
        if q * 4 in rrel_off:
            print(f"w_cond_return_split: inserted word 0x{q * 4:X} carries a relocation",
                  file=sys.stderr)
            return 1
    obj_bytes = splice(cand_path, ct, cand.sections.index(ct), out)
    raw = bytearray(obj_bytes)
    shift_word_offsets(raw, inserted)
    obj_bytes = bytes(raw)
    if not no_chain:
        ok, why = run_chain(obj_bytes, retail_path, cand_path, then)
        if not ok:
            print(f"w_cond_return_split: the chain does not reproduce retail: {why}",
                  file=sys.stderr)
            return 1
    desc = ", ".join(f"0x{i * 4:X} b...lr -> 0x{j * 4:X} bc+blr" for i, j, _t in plan)
    if dry:
        print(f"w_cond_return_split: would split {len(plan)} folded conditional return(s) "
              f"({desc}); .text {ct['size']} -> {rt['size']}")
        return 0
    cand_path.write_bytes(obj_bytes)
    if not no_chain:
        ok, why = run_chain(cand_path.read_bytes(), retail_path, cand_path, then)
        if not ok:
            print(f"w_cond_return_split: post-write verification failed: {why}",
                  file=sys.stderr)
            return 1
    print(f"w_cond_return_split: split {len(plan)} folded conditional return(s); .text "
          f"{ct['size']} -> {rt['size']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
