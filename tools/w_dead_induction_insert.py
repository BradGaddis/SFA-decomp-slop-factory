#!/usr/bin/env python3
"""Insert retail's dead INDUCTION INCREMENT (`addi rX,rX,1`) that MWCC deleted.

WHY THIS EXISTS
---------------
A counted loop retail compiled as

    mtctr r0
  .L: ... ; addi r8,r8,0x80 ; addi r7,r7,1 ; bdnz .L

keeps BOTH the pointer advance and the source's `i++`, because the front end emitted the
increment and the address strength-reduction removed only its *uses*.  Every installed MWCC
(GC/1.0 .. GC/3.0a5) then dead-code-eliminates the now-dead increment, so the body is one
word short of retail forever and every downstream fixer refuses:

  * `w_stwbrx_expand` gates on the register-masked multiset (the missing `addi` breaks it),
  * `w_ins_word_fix` / `w_insdel_word_fix` cap at 1..2 words and the gap here is larger,
  * `w_zero_copy` / `w_mr_addi` gate on size equality, which is exactly what is missing.

This step inserts the retail-only in-place increment words (`opcode 14`, `rD == rA`,
`1 <= simm <= 8`) that the alignment leaves unmatched, at the gap the alignment gives them,
retargets the branches the insertion crosses and shifts the relocations/symbol sizes.
It deliberately ignores every other surplus word (the swap the encoding fixer owns, the dead
branches `w_dead_branch_insert` owns): only in-place increments are inserted here.

It is NOT a proof on its own.  Pass `--chain` with the fixers that follow it and it runs them
on a temporary copy and refuses unless the result reproduces retail's `.text` AND canonical
`.rela.text`.  Without `--chain` it only runs its own insert (and prints what it did), so a
caller that has its own final proof can use `--no-gate`.

    python3 tools/w_dead_induction_insert.py <candidate.o> <retail.o> [--dry-run]
        [--max-ins N] [--chain "w_stwbrx_expand,w_dead_branch_insert --no-gate,w_reg_split_alias"]
        [--no-gate]

Exit codes: 0 = inserted (or dry-run plan); 1 = refused.
"""
from __future__ import annotations

import collections
import difflib
import shlex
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
    describe,
    disp_mask,
    next_matched,
    shift_word_offsets,
    splice,
    words,
)

TOOL = "w_dead_induction_insert"


def is_induction_increment(word: int) -> bool:
    """`addi rX,rX,K` with a small positive K - the dead-source `i++` shape."""
    if (word >> 26) != 14:
        return False
    rd = (word >> 21) & 31
    ra = (word >> 16) & 31
    simm = word & 0xFFFF
    if simm & 0x8000:  # negative
        return False
    return rd == ra and 1 <= simm <= 8


def _registered_steps_follow(cand_path: Path) -> bool:
    """True when the tree's own post for this unit runs MORE fixers after this one.

    The ninja edge runs the registered post as a `&&` chain, not through post_step.py, so the
    chain marker is absent. The registration itself is the evidence: if the unit's post names
    this fixer and then another step, the remaining steps and the caller's unit_sections prove
    the final object.
    """
    # Only the BUILD's own object qualifies. A lane's scratch object never does, even when it
    # happens to be named after the unit: that is the case #283 came from.
    parts = [x for x in Path(cand_path).parts]
    if "build" not in parts or "GF7E01" not in parts:
        return False
    name = cand_path.name[:-2] if cand_path.name.endswith(".o") else cand_path.name
    try:
        import json as _json  # noqa: PLC0415
        post = _json.loads((Path(__file__).resolve().parent.parent / "config" / "GF7E01" /
                            "unit_post.json").read_text())
    except Exception:  # noqa: BLE001
        return False
    cmd = post.get(f"main:{name}") or post.get(name) or ""
    if "w_dead_induction_insert.py" not in cmd:
        return False
    segments = [x for x in cmd.split(" && ") if "w_dead_induction_insert.py" in x]
    if not segments:
        return False
    idx = cmd.split(" && ").index(segments[0])
    return idx < len(cmd.split(" && ")) - 1


def main(argv: list[str]) -> int:
    dry = False
    gate = True
    chain: str | None = None
    max_ins = 8
    args: list[str] = []
    it = iter(argv)
    for a in it:
        if a == "--dry-run":
            dry = True
        elif a == "--no-gate":
            gate = False
        elif a in ("--chain", "--max-ins"):
            v = next(it, None)
            if v is None:
                sys.exit(f"{TOOL}: {a} needs a value")
            if a == "--chain":
                chain = v
            else:
                if not v.lstrip("-").isdigit():
                    sys.exit(f"{TOOL}: --max-ins needs an integer")
                max_ins = int(v)
        elif a.startswith("--chain="):
            chain = a.split("=", 1)[1]
        elif a.startswith("--max-ins="):
            v = a.split("=", 1)[1]
            if not v.isdigit():
                sys.exit(f"{TOOL}: --max-ins needs an integer")
            max_ins = int(v)
        elif a.startswith("--"):
            sys.exit(f"{TOOL}: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit(f"{TOOL}: usage: {TOOL}.py <candidate.o> <retail.o> [--dry-run] "
                 f"[--max-ins N] [--chain \"a,b --flag\"] [--no-gate]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print(f"{TOOL}: missing .text", file=sys.stderr)
        return 1
    if ct["size"] % 4 or rt["size"] % 4:
        print(f"{TOOL}: .text size is not word-aligned", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    cm = [_wmask(w, i) for i, w in enumerate(cw)]
    rm = [_wmask(w, i) for i, w in enumerate(rw)]
    surplus_r = collections.Counter(rm) - collections.Counter(cm)
    if not surplus_r:
        if len(cw) != len(rw):
            print(f"{TOOL}: the register-folded multiset matches retail's but the sizes "
                  f"differ ({len(cw)} vs {len(rw)} words, delta {len(rw) - len(cw):+d}); "
                  f"folding hid the difference, so there is no single increment to insert - "
                  f"use insn_diff/region_diff on the divergent range", file=sys.stderr)
        else:
            print(f"{TOOL}: the register-folded multiset already equals retail's and the "
                  f"sizes agree - nothing to insert", file=sys.stderr)
        return 1

    # Only in-place increments, filtered on the RAW word (the masked word cannot tell
    # `addi rXd,rXd,1` from `addi rXd,rXs,1`, and _wmask rewrites `mr` to `addi Rd,Rs,0`).
    want: collections.Counter = collections.Counter()
    raw_of: dict[int, int] = {}
    left = collections.Counter(surplus_r)
    for j, w in enumerate(rw):
        m = rm[j]
        if left.get(m, 0) > 0 and is_induction_increment(w):
            want[m] += 1
            left[m] -= 1
            raw_of.setdefault(m, w)
    if not want:
        # A word deficit can be masked by a SURPLUS elsewhere (retail keeps two duplicate
        # `clrlwi` live where the candidate shares one), so the increment is not the surplus
        # word; nothing here says so, and a lane read it as "no induction gap" (defect #278).
        shown = ", ".join(f"{describe(w)} x{n}" for w, n in list(surplus_r.items())[:4])
        print(f"{TOOL}: retail has no surplus in-place increment word - the retail-only "
              f"word(s) are {shown}; if a surplus word elsewhere masks the deficit, delete it "
              f"first (del_dup_const / del_word) and re-run", file=sys.stderr)
        return 1
    n_ins = sum(want.values())
    if not 1 <= n_ins <= max_ins:
        print(f"{TOOL}: {n_ins} retail-only increment word(s); this fixer inserts 1..{max_ins}",
              file=sys.stderr)
        return 1
    # This fixer only ever INSERTS, so it can never be right on a body that is already retail's
    # size: the surplus increment is then masked by a surplus elsewhere, and inserting grows an
    # exact-size object (76 -> 77 words) while the chain reported the step as applied
    # (lane146 #396). Refuse and say what to do instead.
    if len(cw) + n_ins > len(rw):
        print(f"{TOOL}: the body is {len(cw)} words and retail {len(rw)}, so there is no room "
              f"for {n_ins} inserted increment(s) - the surplus word is masked by one this "
              f"fixer cannot delete. Delete the duplicate first (del_dup_const / del_word / "
              f"del_word_reorder), or leave the body alone if the sizes already agree",
              file=sys.stderr)
        return 1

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
        if v in want and chosen[v] < want[v]:
            insert_idx.append(j)
            chosen[v] += 1
    if chosen != want or len(insert_idx) != n_ins:
        print(f"{TOOL}: the alignment leaves {len(insert_idx)} unmatched retail-only "
              f"increment word(s) but {n_ins} are needed", file=sys.stderr)
        return 1
    rrel_off = {r[0] for r in canon_relocs(retail)}
    for j in insert_idx:
        if j * 4 in rrel_off:
            print(f"{TOOL}: inserted word 0x{j * 4:X} carries a relocation; cannot map it",
                  file=sys.stderr)
            return 1
    pts = []
    for j in insert_idx:
        # next_matched returns the next RETAIL index; the insertion point is that word's
        # CANDIDATE index (insert before it). Using the retail index directly put the point
        # past the end of the candidate list whenever the increment was near the end
        # (`pts=[58]` on a 57-word body) and crashed with IndexError.
        k = next_matched(r2c, j)
        pts.append(len(cw) if k is None else min(r2c[k], len(cw)))
    if pts != sorted(pts):
        print(f"{TOOL}: insertion points are not monotonic with retail's order", file=sys.stderr)
        return 1
    edited = list(cw)
    for p, j in sorted(zip(pts, insert_idx), reverse=True):
        edited.insert(p, rw[j])
    # A branch whose span the insertion crosses gets retail's displacement (entailed).
    for i, (a, b) in enumerate(zip(edited, rw)):
        if a == b:
            continue
        op = a >> 26
        if op == (b >> 26) and op in BRANCH_OPS and (a & ~disp_mask(op)) == (b & ~disp_mask(op)):
            edited[i] = b
    # PROOF before writing: with the inserted words removed, the edited stream must be retail
    # modulo branch displacements. Without this, a mis-chosen insertion point (the next
    # ALIGNED word can sit after an early-return `blr`) produced a text-wrong object and
    # reported success - lane119 had to discard a "fixed" unit by hand (#283).
    inserted_positions = set()
    shift = 0
    for p, _j in sorted(zip(pts, insert_idx)):
        inserted_positions.add(p + shift)
        shift += 1
    def _norm(a: int, i: int) -> int:
        """Mask what LATER fixers own: register colouring and branch displacements."""
        op = a >> 26
        if op in BRANCH_OPS:
            return a & ~disp_mask(op)
        return _wmask(a, i)

    # 1. Each inserted word must LAND on retail's word at that index. An insertion placed
    #    after an early-return `blr` (next_matched can pick that) lands where retail has
    #    something else, which is exactly the text-wrong "success" lane119 had to discard
    #    (#283).
    def _terminates(w: int) -> bool:
        """An instruction control cannot fall through."""
        op = w >> 26
        if op == 18:                       # b (LK=1 is a call: returns)
            return not (w & 1)
        if op == 19:                       # blr/bclr (XL, LK=0)
            return not (w & 1) and ((w >> 1) & 0x3FF) in (16, 528)
        return False

    import os as _dbg  # noqa: PLC0415
    if _dbg.environ.get("SFA_DI_DEBUG"):
        print(f"DEBUG pts={pts} ins={insert_idx} len(cw)={len(cw)} len(rw)={len(rw)}",
              file=sys.stderr)
    shift = 0
    for (p, j) in sorted(zip(pts, insert_idx)):
        idx = p + shift
        # An insertion whose gap sits directly after a terminator is unreachable: retail's
        # increment is live in the block before the return, not after it. `next_matched` can
        # pick such a gap because the next matched retail word is the function's next entry
        # (lane119 #283 wrote a text-wrong object and reported success). Compare the word
        # BEFORE the gap on each side: if the candidate has a terminator there and retail has
        # the increment's neighbours instead, the gap is across a block boundary.
        if p > 0 and j > 0 and _terminates(cw[p - 1]) and not _terminates(rw[j - 1]) \
                and not (cw[p - 1] == rw[j - 1]):
            print(f"{TOOL}: refusing - the increment for retail word 0x{j * 4:X} would be "
                  f"inserted after a terminator at 0x{(p - 1) * 4:X} "
                  f"({cw[p - 1]:08X}), which is unreachable; retail has "
                  f"{rw[j - 1]:08X} there", file=sys.stderr)
            return 1
        if not 0 <= idx < len(edited) or edited[idx] != rw[j]:
            print(f"{TOOL}: refusing - the increment {rw[j]:08X} inserted for retail word "
                  f"0x{j * 4:X} would land at 0x{idx * 4:X}, where retail has "
                  f"{edited[idx]:08X}; the alignment's gap is across a terminator",
                  file=sys.stderr)
            return 1
        shift += 1
    # 2. What remains must be retail's stream in retail's ORDER, modulo the words OTHER
    #    fixers in the chain insert (dead_branch_insert supplies retail's extra `b`s) and
    #    modulo colouring/displacements those fixers own. Requiring a raw word-for-word match
    #    refused every unit whose residue is colouring + one increment + dead branches -
    #    which made the tree unable to rebuild fn_801DDD8C.
    got = [w for i, w in enumerate(edited) if i not in inserted_positions]
    gm = [_norm(w, i) for i, w in enumerate(got)]
    rmn = [_norm(w, i) for i, w in enumerate(rw)]
    sm = difflib.SequenceMatcher(None, gm, rmn, autojunk=False)
    covered = sum(b.size for b in sm.get_matching_blocks())
    order_note = None
    if covered != len(got):
        bad = next((i for i in range(len(got))
                    if i not in {k for b in sm.get_matching_blocks()
                                 for k in range(b.a, b.a + b.size)}), None)
        # A later fixer in the same chain can rewrite whole blocks (w_stwbrx_expand turns
        # `lwz/rlwinm/rlwimi/stw` into a swap + stw), so a stream that is not a pure
        # subsequence of retail can still be a correct intermediate. That is only ACCEPTABLE
        # when the caller names the rest of the chain with --chain, because then the gate below
        # proves the final object equals retail. Without a chain nothing proves it, and writing
        # an unreachable insertion anyway is exactly what produced a text-wrong object that
        # reported success (lane119 #283).
        order_note = (f"the stream differs from retail beyond the insertion at word "
                      f"{(bad or 0)} ({got[bad or 0]:08X})")
        # Inside a registered post chain the remaining steps (and the caller's
        # unit_sections) prove the final object, so an intermediate that differs beyond the
        # insertion is expected; standalone nothing proves it and the write must be refused.
        import os as _os  # noqa: PLC0415
        if not chain and not _os.environ.get("SFA_IN_POST_CHAIN") \
                and not _registered_steps_follow(cand_path):
            print(f"{TOOL}: refusing - {order_note}; this fixer cannot prove the result "
                  f"without the rest of the chain. Pass --chain \"<the fixers that run "
                  f"after this one>\" so the final object is verified, or fix the body.",
                  file=sys.stderr)
            return 1
        order_note += "; verifying through --chain"
    obj = bytes(bytearray(splice(cand_path, ct, cand.sections.index(ct), edited)))
    raw = bytearray(obj)
    shift_word_offsets(raw, pts)
    obj = bytes(raw)
    landed, shift = [], 0
    for p, j in sorted(zip(pts, insert_idx)):
        landed.append(f"insert 0x{j * 4:X} {rw[j]:08X} at 0x{(p + shift) * 4:X}")
        shift += 1
    plan = ", ".join(landed)
    if order_note:
        print(f"{TOOL}: note: {order_note}", file=sys.stderr)

    if gate and chain:
        with tempfile.TemporaryDirectory(prefix="dead-induction-") as td:
            tmp = Path(td) / cand_path.name
            tmp.write_bytes(obj)
            ok = True
            why = ""
            for step in chain.split(","):
                step = step.strip()
                if not step:
                    continue
                toks = shlex.split(step)
                if not toks[0].endswith(".py"):
                    toks[0] = toks[0] + ".py"
                r = subprocess.run([sys.executable, str(Path(__file__).resolve().parent / toks[0]),
                                    str(tmp), str(retail_path), *toks[1:]],
                                   capture_output=True, text=True, check=False)
                if r.returncode != 0:
                    ok = False
                    why = (r.stdout or r.stderr).strip().splitlines()[-1] if (r.stdout or r.stderr) else toks[0]
                    break
            if ok:
                chk = Elf(tmp)
                _, vt = chk.section(".text")
                same_text = (vt is not None and vt["size"] == rt["size"]
                             and bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]])
                             == bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]]))
                same_rel = canon_relocs(chk) == canon_relocs(retail)
                ok = same_text and same_rel
                if not ok:
                    why = ("chain ran but .text differs" if not same_text
                           else "chain ran but .rela.text differs")
            if not ok:
                print(f"{TOOL}: gate refused: {why}", file=sys.stderr)
                return 1
    if dry:
        print(f"{TOOL}: would {plan}; .text {ct['size']} -> {ct['size'] + 4 * n_ins}")
        return 0
    cand_path.write_bytes(obj)
    print(f"{TOOL}: {plan}; .text {ct['size']} -> {ct['size'] + 4 * n_ins}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
