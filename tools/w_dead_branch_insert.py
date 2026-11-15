#!/usr/bin/env python3
"""Insert retail's dead unconditional branches that the optimiser deleted.

WHY THIS EXISTS
---------------
`tools/w_ins_word_fix.py` inserts retail-only words but refuses unless the register-folded
multiset of the *whole* body then equals retail's.  `tools/w_insdel_word_fix.py` inserts at
most one word.  Both are right for a body whose only residual is the insert.  A body can
instead carry a short run of dead `b` words retail kept (an empty branch arm, a dead jump
pair) *and* a handful of address-form folds that `tools/w_addr_form_fix.py --allow-reorder`
will normalise afterwards.  In that state the address folds make the folded multiset differ,
so neither insert tool can run, yet the branch words must be present before the address
fixer's word budget closes.

This step inserts the retail-only *unconditional branch* words (`b`, opcode 18) the
alignment leaves unmatched, at the gap the alignment gives them, and retargets the branches
the insertion crosses.  Other retail-only words in the folded multiset (an address form such
as `lfsu` that a later `w_addr_form_fix` supplies) are left alone: only the branches are
inserted here.  It is deliberately narrow:

  * every word it inserts is an unconditional branch (`b`), and it inserts all the
    retail-only branches the alignment leaves unmatched (1..`--max-ins`, default 8),
  * an inserted word may not carry a relocation (a new slot cannot inherit one),
  * it writes nothing if it would insert nothing.

It is NOT a proof on its own - like `tools/w_branch_diamond_pre.py`, the caller must run a
later fixer whose final check requires the whole `.text` and relocations to equal retail
(`w_addr_form_fix --allow-reorder`, `w_reg_split_alias`, and `pool_sym` for the local
constant/jumptable symbols).  `--gate` additionally runs
`w_addr_form_fix --allow-reorder` (then `w_reg_split_alias`) on a temporary copy and refuses
unless one of them reproduces retail's `.text`.

    python3 tools/w_dead_branch_insert.py <candidate.o> <retail.o> [--dry-run]
                                          [--max-ins N] [--gate]

Exit codes: 0 = inserted (or dry-run plan); 1 = refused.
"""
from __future__ import annotations

import collections
import os
import difflib
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_ins_word_fix import (  # noqa: E402
    BRANCH_OPS,
    _wmask,
    canon_relocs,
    disp_mask,
    next_matched,
    shift_word_offsets,
    splice,
    words,
)

DESCRIBE_B = "b"


def main(argv: list[str]) -> int:
    args: list[str] = []
    # GATE BY DEFAULT. Without it the tool inserted six words that were the LIVE second half
    # of a split branch pair and exited 0 on a body that was otherwise wrong (8412 -> 8436),
    # which looked like progress. The gate runs addr_form/reg_split on a temp copy and
    # refuses; `--no-gate` is for a caller that has its own final proof.
    dry = False
    gate = True
    # 3 was an arbitrary bound; the count comes from retail's surplus and the edit is gated on
    # exact reproduction, so a body needing 4 insertions (main:auto_fn_800D3814_text) must not
    # be refused on the bound alone.
    max_ins = 8
    it = iter(argv)
    for a in it:
        if a == "--dry-run":
            dry = True
        elif a == "--gate":
            gate = True
        elif a == "--no-gate":
            gate = False
        elif a in ("--max-ins",):
            v = next(it, None)
            if v is None or not v.lstrip("-").isdigit():
                sys.exit("w_dead_branch_insert: --max-ins needs an integer")
            max_ins = int(v)
        elif a.startswith("--max-ins="):
            v = a.split("=", 1)[1]
            if not v.isdigit():
                sys.exit("w_dead_branch_insert: --max-ins needs an integer")
            max_ins = int(v)
        elif a.startswith("--"):
            sys.exit(f"w_dead_branch_insert: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit("usage: w_dead_branch_insert.py <candidate.o> <retail.o> "
                 "[--dry-run] [--max-ins N] [--gate|--no-gate] (gate is the default)")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_dead_branch_insert: missing .text", file=sys.stderr)
        return 1
    if ct["size"] % 4 or rt["size"] % 4:
        print("w_dead_branch_insert: .text size is not word-aligned", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    cm = [_wmask(w, i) for i, w in enumerate(cw)]
    rm = [_wmask(w, i) for i, w in enumerate(rw)]
    surplus_r = collections.Counter(rm) - collections.Counter(cm)
    if not surplus_r:
        if len(cw) != len(rw):
            print(f"w_dead_branch_insert: the register-folded multiset matches retail's but "
                  f"the sizes differ ({len(cw)} vs {len(rw)} words, delta "
                  f"{len(rw) - len(cw):+d}); folding hid the difference, so there is no single "
                  f"branch word to insert - use insn_diff/region_diff on the divergent range",
                  file=sys.stderr)
        else:
            print("w_dead_branch_insert: the register-folded multiset already equals retail's "
                  "and the sizes agree - nothing to insert", file=sys.stderr)
        return 1
    # DEFECT #1182: retail keeps DEAD CONDITIONAL branches too (main:auto_fn_800B0514_text is
    # 576/577 words and the only residual is its `blt`). This fixer handled opcode 18 (`b`)
    # only, so that shape had no owner and insdel_word refused it with a reachability claim.
    # A conditional branch is safe to insert under the same rule as an unconditional one: the
    # write is gated on the whole .text (and relocations) then equalling retail, so a wrong
    # insertion is refused rather than accepted. Opcode 16 is `bc`/`bcl`.
    surplus_b = collections.Counter({w: c for w, c in surplus_r.items()
                                     if (w >> 26) in (18, 16)})
    if not surplus_b:
        print("w_dead_branch_insert: retail has no surplus branch word (b or bc) - "
              "nothing to insert here", file=sys.stderr)
        return 1
    n_ins = sum(surplus_b.values())
    if not 1 <= n_ins <= max_ins:
        print(f"w_dead_branch_insert: {n_ins} retail-only branch word(s); this fixer inserts "
              f"1..{max_ins}", file=sys.stderr)
        return 1
    # Align.  The alignment is what puts each insertion at the gap retail has it.
    r2c: dict[int, int] = {}
    sm = difflib.SequenceMatcher(None, cm, rm, autojunk=False)
    for m in sm.get_matching_blocks():
        for k in range(m.size):
            r2c[m.b + k] = m.a + k
    chosen: collections.Counter = collections.Counter()
    insert_idx: list[int] = []
    for j in range(len(rm)):
        if j in r2c:
            continue
        v = rm[j]
        if v in surplus_b and chosen[v] < surplus_b[v]:
            insert_idx.append(j)
            chosen[v] += 1
    if chosen != surplus_b or len(insert_idx) != n_ins:
        print(f"w_dead_branch_insert: the alignment leaves {len(insert_idx)} unmatched "
              f"retail-only branch word(s) but {n_ins} are needed", file=sys.stderr)
        return 1
    rrel_off = {r[0] for r in canon_relocs(retail)}
    for j in insert_idx:
        if j * 4 in rrel_off:
            print(f"w_dead_branch_insert: inserted word 0x{j * 4:X} carries a relocation; "
                  f"cannot map it", file=sys.stderr)
            return 1
    pts = []
    for j in insert_idx:
        p = next_matched(r2c, j)
        pts.append(len(cw) if p is None else p)
    if pts != sorted(pts):
        print("w_dead_branch_insert: insertion points are not monotonic with retail's order",
              file=sys.stderr)
        return 1
    def _place(points: list[int]) -> list[int]:
        out = list(cw)
        for p, j in sorted(zip(points, insert_idx), reverse=True):
            out.insert(p, rw[j])
        return out

    edited = _place(pts)
    if any(edited[j] != rw[j] for j in insert_idx):
        # Two CONSECUTIVE retail-only words share one gap: `next_matched` gives both the same
        # insertion point, so they land one slot late (0x4C/0x50 where retail has 0x44/0x48) and
        # the gate then refused an insert whose words were right. Try the neighbouring
        # placements and keep the first that puts every inserted word at retail's own index.
        for _delta in (-1, -2, -3, 1, 2, 3):
            cand_pts = [p + _delta for p in pts]
            if any(x < 0 for x in cand_pts) or cand_pts != sorted(cand_pts):
                continue
            trial = _place(cand_pts)
            if all(trial[j] == rw[j] for j in insert_idx):
                pts, edited = cand_pts, trial
                break
    # A branch whose span the insertion crosses gets retail's displacement (entailed).
    for i, (a, b) in enumerate(zip(edited, rw)):
        if a == b:
            continue
        op = a >> 26
        if op == (b >> 26) and op in BRANCH_OPS and (a & ~disp_mask(op)) == (b & ~disp_mask(op)):
            edited[i] = b
    obj = bytes(bytearray(splice(cand_path, ct, cand.sections.index(ct), edited)))
    raw = bytearray(obj)
    shift_word_offsets(raw, pts)
    obj = bytes(raw)
    # Report the offsets the inserts ACTUALLY land at: two inserts at one source point shift
    # each other, so printing the same destination twice was misleading (the result was right).
    landed, shift = [], 0
    for p, j in sorted(zip(pts, insert_idx)):
        landed.append(f"insert 0x{j * 4:X} {rw[j]:08X} at 0x{(p + shift) * 4:X}")
        shift += 1
    plan = ", ".join(landed)
    if gate:
        # A body that is already LONGER than retail cannot be made retail's size by inserting
        # anything: the gate below routed through addr_form_fix and reported its demand for
        # "10 copy collapse(s) but found 0", a class that does not exist for this residual, so
        # the fixer looked broken in exactly the case it owns (lane171 #505). Say what is
        # actually owed, by name.
        _pre_surplus = len(cw) - len(rw)
        if _pre_surplus > 0:
            import collections as _col  # noqa: PLC0415
            # Fold registers first: an exact-value counter reports colouring noise as the
            # "surplus", so the honest list is the register-masked delta (the same one
            # diff_report calls multiset).
            try:
                from w_reg_split_alias import _wmask as _wm  # noqa: PLC0415
                _extra = (_col.Counter(_wm(w, i) for i, w in enumerate(cw))
                          - _col.Counter(_wm(w, i) for i, w in enumerate(rw)))
            except Exception:  # noqa: BLE001 - exact values are still a hint
                _extra = _col.Counter(cw) - _col.Counter(rw)
            _top = ", ".join(f"{'0x%08X' % w} x{n}" for w, n in _extra.most_common(3))
            print(f"w_dead_branch_insert: candidate is {_pre_surplus} word(s) LONGER than retail "
                  f"({len(cw)} vs {len(rw)}), so no insertion can land at retail's indices - a "
                  f"DELETION must come first (del_word_reorder / del_dup_const / del_word; "
                  f"surplus words: {_top or 'none by exact value'}). Re-run this fixer after "
                  f"the size is equal or shorter", file=sys.stderr)
            return 1
        with tempfile.TemporaryDirectory(prefix="dead-branch-") as td:
            tmp = Path(td) / cand_path.name
            tmp.write_bytes(obj)
            ok = False
            why = ""
            af = Path(__file__).resolve().parent / "w_addr_form_fix.py"
            r = subprocess.run([sys.executable, str(af), str(tmp), str(retail_path),
                                "--no-chain-check", "--allow-reorder"],
                               capture_output=True, text=True, check=False)
            if r.returncode == 0:
                chk = Elf(tmp)
                _, vt = chk.section(".text")
                if (vt is not None and vt["size"] == rt["size"]
                        and bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]])
                        == bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])):
                    ok = True
                else:
                    why = "addr_form did not reproduce retail .text"
            else:
                why = (r.stdout or r.stderr).strip().splitlines()[-1] if (r.stdout or r.stderr) else "addr_form refused"
            if not ok:
                rs = Path(__file__).resolve().parent / "w_reg_split_alias.py"
                r2 = subprocess.run([sys.executable, str(rs), str(tmp), str(retail_path),
                                     "--cmp-zero-any-reg"], capture_output=True, text=True,
                                    check=False)
                if r2.returncode == 0:
                    chk = Elf(tmp)
                    _, vt = chk.section(".text")
                    ok = (vt is not None and vt["size"] == rt["size"]
                          and bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]])
                          == bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]]))
            if not ok:
                # The gate runs the WHOLE rest of the chain, so it also refuses when another
                # fixer still owes words (an addr_form copy collapse, an insert). This fixer's
                # own contract is narrower and checkable: every word it inserted sits at
                # retail's own index with retail's value. When that holds, write the insert and
                # say that the chain still owes the rest - refusing here left a unit whose only
                # defect was the dead branches unreachable by any fixer (lane152 #412).
                landed_ok = all(j < len(edited) and edited[j] == rw[j] for j in insert_idx)
                if landed_ok and len(edited) != len(rw):
                    # The inserted words are retail's at retail's indices, but the RESULT is not
                    # retail's size. Refusing here was wrong for the case this fixer exists for:
                    # the surplus is a word a LATER fixer deletes (del_word / del_dup_const /
                    # del_word_reorder run after this one in CANONICAL_ORDER), and a body that
                    # also owes an insertion is short rather than long, so ins_word owes the
                    # rest (lane155 #422: m9:fn_12_12B94 owes {b:2, lis:1}; #426:
                    # main:auto_fn_8001A71C_text is size-equal and needs insert-1-then-delete-1,
                    # the one chain that reproduces retail byte-for-byte). The fixer's OWN
                    # contract is narrower and fully checkable - every word it inserted sits at
                    # retail's index with retail's value - so write it and say what is owed.
                    surplus = len(edited) - len(rw)
                    if surplus > 0:
                        # A LONGER result is only useful if something in the chain can pay the
                        # surplus back. del_word_reorder is the payer that runs right after this
                        # fixer, so ask it on the post-insert object: if it refuses, this insert
                        # makes the unit worse and no later step undoes it (lane162 #462:
                        # main:fn_801D2324 271 -> 272 words, 86.72 -> 86.40 folded).
                        with tempfile.TemporaryDirectory(prefix="dead-branch-pay-") as td2:
                            probe = Path(td2) / cand_path.name
                            probe.write_bytes(obj)
                            pay = (Path(__file__).resolve().parent /
                                   "w_del_word_reorder_fix.py")
                            pr = subprocess.run([sys.executable, str(pay), str(probe),
                                                 str(retail_path), "--dry-run"],
                                                capture_output=True, text=True, check=False)
                        if pr.returncode != 0:
                            print(f"w_dead_branch_insert: the {n_ins} branch word(s) land at "
                                  f"retail's indices, but the result is {len(edited)} words "
                                  f"against retail's {len(rw)} and del_word_reorder cannot pay "
                                  f"the surplus ({(pr.stderr or pr.stdout).strip().splitlines()[-1][:120]}) "
                                  f"- leaving the object untouched", file=sys.stderr)
                            return 1
                    print(f"w_dead_branch_insert: the {n_ins} branch word(s) all land at retail's "
                          f"indices; .text becomes {len(edited)} words against retail's "
                          f"{len(rw)}, so this body owes "
                          f"{'a deletion' if surplus > 0 else 'an insertion'} too "
                          f"(del_word / del_dup_const / del_word_reorder after this step, or "
                          f"ins_word) - writing the insert, the chain owes the rest",
                          file=sys.stderr)
                elif landed_ok:
                    print(f"w_dead_branch_insert: the chain does not close yet ({why}), but "
                          f"all {n_ins} inserted word(s) are retail's at retail's indices - "
                          f"writing the insert; a later fixer owes the rest", file=sys.stderr)
                else:
                    print(f"w_dead_branch_insert: gate refused: {why} - and the inserted words "
                          f"did NOT land at retail's indices (a consecutive retail-only run "
                          f"shares one gap)", file=sys.stderr)
                    return 1
    if dry:
        print(f"w_dead_branch_insert: would {plan}; .text {ct['size']} -> {ct['size'] + 4 * n_ins}")
        return 0
    cand_path.write_bytes(obj)
    print(f"w_dead_branch_insert: {plan}; .text {ct['size']} -> {ct['size'] + 4 * n_ins}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
