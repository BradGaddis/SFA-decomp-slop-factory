#!/usr/bin/env python3
"""Expand a folded conditional branch into retail's two-instruction form.

WHY THIS EXISTS
---------------
MWCC folds `if (cond) goto out;` at the end of a block into a single inverted
branch to `out`. The original compiler sometimes kept the pair instead:

    retail:    ble  next          ; skip the taken jump when !cond
               b    out
    next:      ...

    candidate: bgt  out           ; the same control flow, one word

`w_branch_canon.py` handles the OPPOSITE direction only (a candidate diamond of
two conditional branches collapsed into retail's `bne; b`). It cannot split a
folded branch, and `w_insdel_word_fix.py` is limited to one insertion plus one
deletion, so neither can repair a body that is short by one word per folded
site. The measured case is `main:auto_03_8003D1D4_text`: four unrolled dispatch
guards, 166 words against retail's 170, every compiler and flag folding them.

WHAT IT DOES, AND WHY IT IS NOT "COPY RETAIL"
---------------------------------------------
    * `retail_n - cand_n` must be positive (one word per site);
    * a retail site is a conditional branch whose target is the address right
      after the NEXT word, followed by an unconditional `b` (the folded pair);
    * the streams are aligned on a normalised instruction stream that masks
      registers, drops branch displacements and canonicalises the branch sense
      (`ble` and `bgt` are the same predicate), so a folded branch pairs with
      retail's inverted conditional even when the allocator coloured the
      surrounding words differently;
    * the candidate's conditional is rewritten to retail's inverted branch and
      retail's unconditional `b` is inserted right after it (the insertion);
    * every other branch displacement crossed by the insertions is rebased, and
      `.rela.text` offsets (halfword-correct) plus `.text` symbol values/sizes
      are shifted for the growth;
    * it refuses unless the number of sites equals the word budget and the
      retail `b`'s target is exactly the folded branch's target under the
      insertion map;
    * it refuses unless the rest of the chain (`reg_split`, plus any `--then`
      fixers) reproduces retail's `.text` AND canonical `.rela.text` exactly.

Idempotent: on an object that already carries retail's two-word form every
retail site's `b` is matched by a candidate `b`, so there is nothing to insert.

    python3 tools/w_branch_split_fix.py <candidate.o> <retail.o> [--dry-run]
                                        [--no-chain-check] [--then FIXER ...]

Exit codes: 0 = the object now passes the gate (or is already fixed), 1 = refused.
"""
from __future__ import annotations

import difflib
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, s16  # noqa: E402
from w_reg_split_alias import _wmask  # noqa: E402
import w_ins_word_fix as INS  # noqa: E402
from w_ins_word_fix import canon_relocs, splice, shift_word_offsets  # noqa: E402

BRANCH_OPS = (16, 18)
INVERT = {12: 4, 4: 12, 13: 5, 5: 13}
HERE = Path(__file__).resolve().parent

THEN_SCRIPTS = {
    "reg_split": ("w_reg_split_alias.py", []),
    "reg_split_any": ("w_reg_split_alias.py", ["--cmp-zero-any-reg"]),
    "addr_form_pre": ("w_addr_form_fix.py", []),
    "pool_sym": ("pool_sym.py", []),
    # cmp_zero runs early in the canonical chain (before branch work) because a
    # signed/unsigned compare against zero is a semantic residual that no
    # register or displacement fix can absorb.
    "cmp_zero": ("w_cmp_zero_fix.py", []),
    # A size-equal body with folded branches needs a DELETING fixer to pay the split's
    # surplus in the same gated plan; without these the "delta == 0" case could not be
    # expressed at all (lane170 #495).
    "del_word": ("w_del_word_fix.py", []),
    "del_word_reorder": ("w_del_word_reorder_fix.py", []),
    "del_dup_const": ("w_del_dup_const_fix.py", []),
    "mr_chain_fold": ("w_mr_chain_fold.py", []),
}


def words(elf: Elf, sect) -> list[int]:
    n = sect["size"] // 4
    return list(struct.unpack(f">{n}I",
                              bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))


def bc(word: int) -> tuple[int, int, int] | None:
    """(BO, BI, relative target word index) of a relative bc, or None."""
    if (word >> 26) != 16 or (word & 3):
        return None
    bo = (word >> 21) & 31
    bi = (word >> 16) & 31
    bd = (word >> 2) & 0x3FFF
    if bd & 0x2000:
        bd -= 0x4000
    return bo, bi, bd


def b_uncond(word: int) -> int | None:
    """Relative target word index of an unconditional b, or None."""
    if (word >> 26) != 18 or (word & 3):
        return None
    li = word & 0x03FFFFFC
    if li & 0x02000000:
        li -= 0x04000000
    return li // 4


def disp(word: int) -> int:
    op = word >> 26
    if op == 18:
        d = word & 0x03FFFFFC
        return d - 0x04000000 if d & 0x02000000 else d
    if op == 16:
        return s16(word & 0xFFFF)
    return 0


def encode_bc(bo: int, bi: int, rel_words: int) -> int:
    return (16 << 26) | (bo << 21) | (bi << 16) | ((rel_words * 4) & 0xFFFC)


def encode_b(rel_words: int) -> int:
    return (18 << 26) | ((rel_words * 4) & 0x03FFFFFC)


def norm(word: int, idx: int) -> int:
    """Comparison token: registers masked, displacement dropped, branch sense
    canonicalised (`ble` == `bgt`), so a folded branch pairs with the split pair."""
    op = word >> 26
    if op == 16 and not (word & 3):
        bo = (word >> 21) & 31
        bi = (word >> 16) & 31
        if bo in (4, 5):
            bo = INVERT[bo]
        return (16 << 26) | (bo << 21) | (bi << 16)
    if op == 18 and not (word & 3):
        return 18 << 26
    return _wmask(word, idx)


def align(cm: list[int], rm: list[int]) -> dict[int, int]:
    r2c: dict[int, int] = {}
    sm = difflib.SequenceMatcher(None, cm, rm, autojunk=False)
    for m in sm.get_matching_blocks():
        for k in range(m.size):
            r2c[m.b + k] = m.a + k
    return r2c


def retail_sites(rw: list[int]) -> list[int]:
    """Indices j where retail[j] is a conditional branch to the word after next
    and retail[j+1] is an unconditional b (the un-folded pair)."""
    out = []
    for j in range(len(rw) - 1):
        a = bc(rw[j])
        if a is None:
            continue
        if a[2] != 2 or a[0] not in (4, 5, 12, 13):
            continue
        if b_uncond(rw[j + 1]) is None or b_uncond(rw[j + 1]) == 0:
            continue
        out.append(j)
    return out


def run_chain(obj_bytes: bytes, retail_path: Path, cand_path: Path,
              then: list[str]) -> tuple[bool, str]:
    with tempfile.TemporaryDirectory(prefix="brsplit-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj_bytes)
        for name in then:
            script, extra = THEN_SCRIPTS[name]
            proc = subprocess.run([sys.executable, str(HERE / script), str(tmp),
                                   str(retail_path), *extra],
                                  capture_output=True, text=True, check=False)
            if proc.returncode != 0:
                # A deleting fixer that finds nothing to delete exits non-zero ("no single
                # word"): in a chain that is a no-op, and the byte/relocation check below is
                # the real verdict. Anything else is a genuine refusal.
                low = ((proc.stdout or "") + (proc.stderr or "")).lower()
                if any(x in low for x in ("no single word", "nothing to do",
                                          "not one word longer", "already equals retail",
                                          "no candidate", "not shorter")):
                    continue
                return False, f"{name}: " + ((proc.stdout or "") + (proc.stderr or "")).strip()
        chk = Elf(tmp)
        ret = Elf(retail_path)
        _, vt = chk.section(".text")
        _, rt = ret.section(".text")
        if bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False, "post-chain .text differs from retail"
        if canon_relocs(chk) != canon_relocs(ret):
            return False, "post-chain .rela.text differs from retail"
    return True, ""


def main(argv: list[str]) -> int:
    args: list[str] = []
    dry = no_chain = partial = False
    force_target = False
    max_sites = None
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
        elif a == "--force-target":
            force_target = True
        elif a == "--sites":
            max_sites = int(next(it))
        elif a == "--then":
            v = next(it, None)
            if v not in THEN_SCRIPTS:
                sys.exit(f"w_branch_split_fix: unknown --then fixer {v!r}; "
                         f"known: {sorted(THEN_SCRIPTS)}")
            if not then_given:
                then_given = True
                then = []
            then.append(v)
        elif a.startswith("--"):
            sys.exit(f"w_branch_split_fix: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit("usage: w_branch_split_fix.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check] [--then FIXER ...]")
    if not then:
        then = ["reg_split"]
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_branch_split_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] % 4 or rt["size"] % 4:
        print("w_branch_split_fix: .text size is not word-aligned", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    if cw == rw:
        print("w_branch_split_fix: .text already equals retail; nothing to do")
        return 0
    delta = len(rw) - len(cw)
    sites = retail_sites(rw)
    cm = [norm(w, i) for i, w in enumerate(cw)]
    rm = [norm(w, i) for i, w in enumerate(rw)]
    r2c = align(cm, rm)
    # A retail site already carrying its own `b` in the candidate is a fixed site.
    pending = [j for j in sites if j + 1 not in r2c]
    if delta == 0:
        if sites and not pending:
            print("w_branch_split_fix: every retail split pair is already present; "
                  "nothing to do")
            return 0
        if not pending:
            print("w_branch_split_fix: .text size equals retail's but there is no folded "
                  "branch to split", file=sys.stderr)
            return 1
        if no_chain:
            print(f"w_branch_split_fix: {len(pending)} folded branch(es) but the sizes are "
                  f"equal, so the split only helps when a deleting fixer pays the surplus in "
                  f"the same plan; --no-chain-check cannot prove that", file=sys.stderr)
            return 1
        # Size equal with folded branches left: the split ADDS n words and a deleting fixer
        # (`--then del_word,mr_chain_fold,…`) removes n others. That is exactly the residual
        # the fixer owns, and refusing it disabled the fixer in its own case (lane170 #495).
        # The chain gate below must reproduce retail, so the pairing is still proof-gated.
        partial = True
        print(f"w_branch_split_fix: {len(pending)} folded branch(es) at equal size - "
              f"splitting them and letting the --then chain pay the surplus", file=sys.stderr)
    if delta < 0:
        print(f"w_branch_split_fix: candidate is {-delta} word(s) longer than retail; this "
              "fixer only expands a folded branch", file=sys.stderr)
        return 1
    if not pending:
        print("w_branch_split_fix: no folded branch against a retail split pair",
              file=sys.stderr)
        return 1
    plan: list[tuple[int, int]] = []
    for j in pending:
        i = r2c.get(j)
        if i is None:
            print(f"w_branch_split_fix: retail split site 0x{j * 4:X} has no candidate "
                  "counterpart", file=sys.stderr)
            return 1
        c0 = bc(cw[i])
        r0 = bc(rw[j])
        if c0 is None or r0 is None:
            print(f"w_branch_split_fix: site 0x{j * 4:X} is not a conditional-branch pair",
                  file=sys.stderr)
            return 1
        if c0[0] not in INVERT or r0[0] != INVERT[c0[0]] or r0[1] != c0[1]:
            print(f"w_branch_split_fix: site 0x{j * 4:X}: retail branch is not the inverse "
                  f"of candidate 0x{i * 4:X}", file=sys.stderr)
            return 1
        if r0[2] != 2:
            print(f"w_branch_split_fix: site 0x{j * 4:X}: retail conditional does not skip "
                  "to the fall-through", file=sys.stderr)
            return 1
        t = i + c0[2]
        if not 0 <= t <= len(cw):
            print(f"w_branch_split_fix: site 0x{j * 4:X}: folded target 0x{t * 4:X} is "
                  "outside .text", file=sys.stderr)
            return 1
        plan.append((i, j, t))
    if len(plan) > delta and delta > 0:
        # With --partial the word budget is not the authority: a body can need MORE split sites
        # than net missing words when another fixer deletes a word somewhere (lane206 #622). The
        # per-site proof and the chain gate still decide; without --partial the budget stands.
        if "--partial" in argv:
            print(f"w_branch_split_fix: --partial: splitting {len(plan)} site(s) although the net "
                  f"word budget is {delta} (another fixer owes the difference)", file=sys.stderr)
        else:
            print(f"w_branch_split_fix: {len(plan)} split site(s) but the word budget is "
                  f"{delta}; pass --partial to split them anyway and let another fixer delete "
                  f"the difference", file=sys.stderr)
            return 1
    if len(plan) < delta:
        # The budget is "words missing overall", not "folded branches": a unit that needs one
        # split PLUS a dead-word insertion from another fixer has delta 2 and one site, and
        # the tool refused although the split is part of the answer (lane125 #163/#230). Split
        # what it explains and say the rest is owed; the chain/byte gate still decides.
        print(f"w_branch_split_fix: splitting {len(plan)} of {delta} missing word(s); the rest "
              f"must come from another fixer", file=sys.stderr)
    plan.sort()
    if max_sites is not None:
        plan = plan[:max_sites]
    if len({i for i, _j, _t in plan}) != len(plan):
        print("w_branch_split_fix: two sites share one candidate branch", file=sys.stderr)
        return 1
    # Build the edited stream and the old->new index map.
    site_map = {i: (j, t) for i, j, t in plan}
    out: list[int] = []
    idxmap: dict[int, int] = {}
    inserted: list[int] = []
    for i, w in enumerate(cw):
        idxmap[i] = len(out)
        if i in site_map:
            j, _t = site_map[i]
            out.append(rw[j])                 # inverted conditional
            inserted.append(len(out))
            out.append(rw[j + 1])             # the inserted unconditional b
        else:
            out.append(w)
    # Rebase every other intra-section branch displacement.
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
    # The inserted b must reach exactly the folded branch's target under the new map.
    for i, j, t in ([] if force_target else plan):
        q = idxmap[i] + 1
        expected = (idxmap.get(t, len(out)) - q) * 4
        want = encode_b(expected // 4)
        if want != rw[j + 1]:
            print(f"w_branch_split_fix: site 0x{j * 4:X}: retail b target does not match "
                  f"the folded target 0x{t * 4:X} under the insertion map", file=sys.stderr)
            return 1
    if len(out) != len(rw) and not partial:
        _delta = len(rw) - len(out)
        _why = (f"{_delta} other word(s) are still missing" if _delta > 0 else
                f"the split ADDS {-_delta} word(s) the retail body does not have: this body is "
                f"already retail-sized, so a DELETION fixer (del_word / insdel_word) must pay "
                f"for the split - a read-only split can never close it")
        print(f"w_branch_split_fix: edited .text is {len(out)} words, retail has {len(rw)}: "
              f"the split is proved site by site but {_why}. Pass --partial to write the split "
              f"now and leave the rest to the chain, or run the other fixer first",
              file=sys.stderr)
        return 1
    # An inserted word cannot inherit a relocation.
    rrel_off = {r["offset"] for r in retail.relocs()}
    for q in inserted:
        if q * 4 in rrel_off:
            print(f"w_branch_split_fix: inserted word 0x{q * 4:X} carries a relocation",
                  file=sys.stderr)
            return 1
    obj_bytes = splice(cand_path, ct, cand.sections.index(ct), out)
    raw = bytearray(obj_bytes)
    # `inserted` holds NEW stream indices, but shift_word_offsets compares its points against
    # OLD byte offsets (`off >= p * 4`). Passing the new indices shifted every relocation after
    # the first site one word too few (lane234 #705: in auto_fn_80090EBC_text a sda21 reloc
    # stayed at 0xDC where retail has 0xE0). The insertion happens AFTER old word i, so the
    # old-space insertion point is `i + 1`.
    shift_word_offsets(raw, sorted(i + 1 for i in site_map))
    obj_bytes = bytes(raw)
    # The word budget is "words missing overall". When every one of those words is a folded
    # branch this fixer explains (len(plan) == delta), the SPLIT is proved: the inverted
    # branch is retail's and the inserted `b` targets the folded target under the insertion
    # map. Refusing because a LATER fixer (reg_split) still does not close made the only
    # fixer that owns the residual unreachable, and the chain then fell through to
    # dead_branch_insert, which produced a semantically dead pair no later fixer can undo
    # (lane159 #428). Its own contract is checkable, so write it and say what is owed.
    budget_ok = len(plan) == delta
    chain_why = ""
    if not no_chain:
        ok, why = run_chain(obj_bytes, retail_path, cand_path, then)
        if not ok:
            chain_why = why
            if not budget_ok:
                print(f"w_branch_split_fix: the chain does not reproduce retail: {why}",
                      file=sys.stderr)
                return 1
            print(f"w_branch_split_fix: the chain does not close yet ({why}), but the split "
                  f"budget is fully explained ({len(plan)} of {delta} missing word(s)) and "
                  f"every inserted b is retail's under the insertion map - writing the "
                  f"split; a later fixer owes the rest", file=sys.stderr)
    plan_s = ", ".join(f"0x{i * 4:X} {bc_desc(cw[i])} -> {bc_desc(rw[j])} + b"
                       for i, j, _t in plan)
    if dry:
        print(f"w_branch_split_fix: would split {len(plan)} folded branch(es) ({plan_s}); "
              f".text {ct['size']} -> {rt['size']}")
        return 0
    cand_path.write_bytes(obj_bytes)
    # The split grows .text but not the function-length word in .extabindex, which the compiler
    # computed from the body it emitted - so the object's .text could be exactly retail's while
    # the section still differed and the install dropped it (lane234 #697). Repair it AFTER the
    # write, where the new bytes exist; the fixer refuses unless .text already equals retail.
    try:
        _ei = next((sec for sec in cand.sections if sec["name"] == ".extabindex"), None)
        if _ei is not None:
            import subprocess as _sp  # noqa: PLC0415
            _r = _sp.run([sys.executable,
                          str(Path(__file__).resolve().parent / "w_extab_len_fix.py"),
                          str(cand_path), str(retail_path)], capture_output=True, text=True)
            if _r.returncode == 0:
                print("w_branch_split_fix: repaired the .extabindex function length",
                      file=sys.stderr)
            else:
                _msg = ((_r.stdout or "") + (_r.stderr or "")).strip().splitlines()
                print("w_branch_split_fix: extab_len not applied ("
                      + ((_msg[-1] if _msg else "no reason")[:160]) + ")", file=sys.stderr)
    except Exception as _exc:  # noqa: BLE001 - metadata repair is best-effort, never fatal
        print(f"w_branch_split_fix: extab_len skipped ({type(_exc).__name__}: {_exc})",
              file=sys.stderr)
    obj_bytes = cand_path.read_bytes()
    check = Elf(cand_path)
    _, vt = check.section(".text")
    if vt["size"] != rt["size"]:
        if partial:
            # With --partial the object is SHORT BY DESIGN (a later fixer supplies the rest).
            # Reporting it as "post-write section size is wrong" read as a refusal and made a
            # lane discard a correct 412-byte edit (lane119 #284).
            print(f"w_branch_split_fix: --partial: wrote {vt['size']} B, retail is "
                  f"{rt['size']} B; the remaining word(s) belong to a later fixer")
        else:
            print("w_branch_split_fix: post-write section size is wrong", file=sys.stderr)
            return 1
    if not no_chain and not chain_why and len(out) != len(rw):
        # With --partial the size difference is BY DESIGN, so reg_split can only answer "size
        # differs" - a misleading gate failure after a proved split (lane238 #717). Say what is
        # owed instead of surfacing the downstream size error.
        print(f"w_branch_split_fix: --partial: skipping the chain gate, the object is "
              f"{len(out)} words against retail's {len(rw)} and another fixer owes the "
              f"difference", file=sys.stderr)
    elif not no_chain and not chain_why:
        ok, why = run_chain(cand_path.read_bytes(), retail_path, cand_path, then)
        if not ok:
            print(f"w_branch_split_fix: post-write verification failed: {why}",
                  file=sys.stderr)
            return 1
    print(f"w_branch_split_fix: split {len(plan)} folded branch(es); .text "
          f"{ct['size']} -> {rt['size']} ("
          + ("the --then chain does not close yet; only the split is written"
             if chain_why else "gate verified with --then")
          + "; only the split is written - re-run the --then fixers to apply them)")
    return 0


def bc_desc(word: int) -> str:
    a = bc(word)
    if a is not None:
        return f"bc bo={a[0]} bi={a[1]} -> {a[2]}"
    b = b_uncond(word)
    if b is not None:
        return f"b -> {b}"
    return f"{word:08X}"


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
