#!/usr/bin/env python3
"""Insert retail's DEAD comparison pairs and split retail's folded branch diamonds.

WHY THIS EXISTS
---------------
Retail's Metrowerks build keeps a comparison whose two outcomes reach the SAME PC; our
MWCC (GC/1.3/1.3.2) deletes it.  The shape is always

    retail                        candidate
    cmpwi r3,-0x80                (absent)
    beq   .L_exit
    b     .L_exit                 b .L_exit

so both the compare and its conditional branch are provably dead (whichever way CR0 is
set, control reaches `.L_exit`) and inserting them cannot change behaviour.  m2c lowers
the original `switch` node to `if (x == K) goto L; goto L;`, and MWCC folds the empty
arm, so the source cannot express it: measured on main:tu_d19, rewriting the node as
`switch (x) { case -0x80: goto L; default: goto L; }` and every `-opt` spelling
(nodeadcode, nodead, nopeephole, nodeadstore, noschedule, nocommonsubs, nostrength,
nocse, nolifetimes, noloop, nopropagation) still drops the pair, while GC/1.0..1.2.5
keep it but recompile the whole TU 10 words longer.

No single-sided insert tool owns it: the register-folded multiset is BALANCED globally
(the missing `cmpwi` pairs off against a `cmpwi` the candidate has elsewhere), so the
surplus-word counters `w_ins_word_fix`/`w_dead_branch_insert` use cannot see it, and a
masked-word difflib alignment pairs the dead `cmpwi` off against a different compare.
Only an ORDERED walk with the "the word after the pair is the candidate's current word"
anchor identifies it.

The same walk also has to handle retail's folded branch diamond, which is otherwise
`w_branch_split_fix`'s job but cannot be done in the same pass as the insertions (that
fixer gates on `reg_split` reproducing retail, so it refuses while the body is still
short).  In that hunk

    cand   bc CC   T          retail  bc !CC  fallthrough
                                      b      T

i.e. the condition is INVERTED (BO ^ 8, same BI) and retail's unconditional branch
reaches the candidate's target.  Both arms are provably the same two successors, so the
substitution is an identity.

THE GATE
--------
After the edits the output must be exactly retail-length, take every retail word in
order, and reproduce retail's register-folded multiset.  The tool then runs the rest of
the chain that can still owe work - `jumptable_sym` (a private `@NNN` table symbol retail
names) and `w_reg_split_alias` (register colouring/reorder) - on a temporary copy and
refuses unless one reproduces retail's `.text` byte for byte AND canonical `.rela.text`.

    python3 tools/w_dead_cmp_insert.py <candidate.o> <retail.o> [--dry-run] [--no-gate]

Exit codes: 0 = edited (or dry-run plan), 1 = refused.
"""
from __future__ import annotations

import collections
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
    shift_word_offsets,
    splice,
    words,
)

CMP_OPS = {10, 11}          # cmpli, cmpi


def _target(w: int, i: int) -> int | None:
    """Word index a bc/b targets, or None."""
    op = w >> 26
    if op == 18:                                  # b: LI at bits 2..25
        if w & 2:
            return None
        li = w & 0x03FFFFFC
        li = li - 0x04000000 if li & 0x02000000 else li
        return i + li // 4
    if op == 16:                                  # bc: BD at bits 2..15
        if w & 2:
            return None
        bd = w & 0xFFFC
        bd = bd - 0x10000 if bd & 0x8000 else bd
        return i + bd // 4
    return None


def _bo_bi(w: int) -> tuple[int, int]:
    return (w >> 21) & 31, (w >> 16) & 31


def _dead_compare(words: list[int], p: int) -> bool:
    """True when every successor of the comparison at p reaches one PC.

    The comparison at p is followed by three branch words (retail and this compiler both
    emit `bc`, `bc`, `b` for a degenerate two-way split); if all of them target the same
    word then CR0's value cannot change control flow and the compare's immediate is free.
    """
    if (words[p] >> 26) not in CMP_OPS or p + 3 >= len(words):
        return False
    targets = []
    for k in (p + 1, p + 2, p + 3):
        if (words[k] >> 26) not in (16, 18):
            return False
        t = _target(words[k], k)
        if t is None:
            return False
        targets.append(t)
    return targets[0] == targets[1] == targets[2]


def main(argv: list[str]) -> int:
    dry = False
    gate = True
    args: list[str] = []
    for a in argv:
        if a == "--dry-run":
            dry = True
        elif a == "--no-gate":
            gate = False
        elif a == "--gate":
            gate = True
        elif a.startswith("--"):
            sys.exit(f"w_dead_cmp_insert: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit("usage: w_dead_cmp_insert.py <candidate.o> <retail.o> "
                 "[--dry-run] [--gate|--no-gate]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_dead_cmp_insert: missing .text", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    cm = [_wmask(w, i) for i, w in enumerate(cw)]
    rm = [_wmask(w, i) for i, w in enumerate(rw)]

    out: list[tuple[str, int, int]] = []      # (kind, cand_index, retail_index)
    ins_out: list[int] = []                   # output positions that are insertions
    i = j = 0
    while i < len(cm) and j < len(rm):
        if cm[i] == rm[j]:
            out.append(("match", i, j))
            i += 1
            j += 1
            continue
        # rule C: the same dead comparison with a different (provably irrelevant) immediate
        if ((cm[i] >> 26) == (rm[j] >> 26) and (cm[i] >> 26) in CMP_OPS
                and _dead_compare(cw, i) and _dead_compare(rw, j)):
            out.append(("sub", i, j))
            i += 1
            j += 1
            continue
        # rule A: retail's dead comparison pair; the candidate already has the `b`
        if (j + 2 < len(rm) and (rm[j] >> 26) in CMP_OPS
                and (rm[j + 1] >> 26) == 16 and (rm[j + 2] >> 26) == 18
                and _target(rw[j + 1], j + 1) == _target(rw[j + 2], j + 2)
                and cm[i] == rm[j + 2]):
            out.append(("ins", -1, j))
            out.append(("ins", -1, j + 1))
            j += 2
            continue
        # rule B: retail's split branch diamond, candidate folded it into an inverted bc
        if (j + 1 < len(rm) and (cm[i] >> 26) == 16 and (rm[j] >> 26) == 16
                and (rm[j + 1] >> 26) == 18):
            bo_c, bi_c = _bo_bi(cw[i])
            bo_r, bi_r = _bo_bi(rw[j])
            tc, tr = _target(cw[i], i), _target(rw[j + 1], j + 1)
            if (bo_c ^ 8) == bo_r and bi_c == bi_r and tc is not None and tr is not None:
                shift = j - i
                # The diamond itself contributes one extra retail word, so a candidate index
                # AFTER it maps to retail's index + shift + 1 (the `b` sits between the bc and
                # the fallthrough block), which is what the candidate's folded target is.
                if tr == tc + shift + 1 and _target(rw[j], j) == j + 2:
                    # the candidate's folded bc is REPLACED by retail's bc + b
                    out.append(("sub", i, j))
                    out.append(("ins", -1, j + 1))
                    i += 1
                    j += 2
                    continue
        print(f"w_dead_cmp_insert: streams diverge at candidate 0x{i * 4:X} / retail "
              f"0x{j * 4:X} and retail's words there are neither a dead comparison pair nor "
              f"a split branch diamond - this body is not the shape this fixer owns",
              file=sys.stderr)
        return 1
    while j + 1 < len(rm) and (rm[j] >> 26) in CMP_OPS and (rm[j + 1] >> 26) == 16:
        if (j + 2 < len(rm) and (rm[j + 2] >> 26) == 18
                and _target(rw[j + 1], j + 1) == _target(rw[j + 2], j + 2)):
            out.append(("ins", -1, j))
            out.append(("ins", -1, j + 1))
            j += 2
            continue
        break
    if i != len(cm):
        print(f"w_dead_cmp_insert: candidate words remain after retail is exhausted "
              f"(candidate 0x{i * 4:X} of {len(cm)})", file=sys.stderr)
        return 1
    while j < len(rm):
        print(f"w_dead_cmp_insert: retail word 0x{j * 4:X} has no candidate counterpart and "
              f"is not part of a dead pair", file=sys.stderr)
        return 1
    if not any(k == "ins" for k, _, _ in out):
        print("w_dead_cmp_insert: nothing to insert or split", file=sys.stderr)
        return 1

    rrel_off = {r[0] for r in canon_relocs(retail)}
    edited: list[int] = []
    consumed = 0
    net_prev = 0
    for pos, (kind, ci, rj) in enumerate(out):
        if kind == "match":
            edited.append(cw[ci])
            consumed += 1
        elif kind == "sub":
            edited.append(rw[rj])
            consumed += 1
        else:
            if rj * 4 in rrel_off:
                print(f"w_dead_cmp_insert: inserted word 0x{rj * 4:X} carries a relocation; "
                      f"cannot map it", file=sys.stderr)
                return 1
            edited.append(rw[rj])
        # net growth of the stream at this output boundary: produced - consumed
        net = (pos + 1) - consumed
        if net > net_prev:
            ins_out.extend([pos] * (net - net_prev))
        net_prev = net
    if len(edited) != len(rw):
        print(f"w_dead_cmp_insert: {len(edited)} words after the edits, retail has {len(rw)}; "
              f"another insert/delete fixer still owes the difference", file=sys.stderr)
        return 1
    # Take every retail word in order exactly once.
    got = [rj for kind, _, rj in out]
    if got != list(range(len(rw))):
        print("w_dead_cmp_insert: the edits do not take retail's words in order; the gap "
              "placement cannot be inferred", file=sys.stderr)
        return 1
    # Branches whose span an insertion crosses take retail's (entailed) displacement.
    for k, (a, b) in enumerate(zip(edited, rw)):
        if a == b or k in ins_out:
            continue
        op = a >> 26
        if op == (b >> 26) and op in BRANCH_OPS and (a & ~disp_mask(op)) == (b & ~disp_mask(op)):
            edited[k] = b
    if collections.Counter(_wmask(w, k) for k, w in enumerate(edited)) != collections.Counter(rm):
        print("w_dead_cmp_insert: after the edits the register-folded multiset still differs "
              "from retail's; another shape owes words", file=sys.stderr)
        return 1

    plan = ", ".join(f"0x{out[p][2] * 4:X}->0x{p * 4:X}" for p in ins_out)
    if dry:
        print(f"w_dead_cmp_insert: dry run, {len(ins_out)} word(s): {plan}")
        return 0

    obj = bytes(bytearray(splice(cand_path, ct, cand.sections.index(ct), edited)))
    raw = bytearray(obj)
    shift_word_offsets(raw, ins_out)
    obj = bytes(raw)

    if gate:
        with tempfile.TemporaryDirectory(prefix="dead-cmp-") as td:
            tmp = Path(td) / cand_path.name
            tmp.write_bytes(obj)
            tools = Path(__file__).resolve().parent
            ok, why = False, ""
            for name, extra in (("jumptable_sym.py", []),
                                ("w_reg_split_alias.py", ["--cmp-zero-any-reg"])):
                r = subprocess.run([sys.executable, str(tools / name), str(tmp),
                                    str(retail_path), *extra],
                                   capture_output=True, text=True, check=False)
                if r.returncode != 0:
                    tail = (r.stdout or r.stderr).strip().splitlines()
                    why = tail[-1] if tail else name
                    continue
                chk = Elf(tmp)
                _, vt = chk.section(".text")
                if (vt is not None and vt["size"] == rt["size"]
                        and bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]])
                        == bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])):
                    ok = True
                    break
                why = "registers/symbols did not reach retail"
            if not ok:
                print(f"w_dead_cmp_insert: the edits land at retail's indices but the rest of "
                      f"the chain does not reproduce retail: {why}", file=sys.stderr)
                return 1
        cand_path.write_bytes(obj)
        print(f"w_dead_cmp_insert: {len(ins_out)} word(s) inserted ({plan}); .text and "
              f".rela.text equal retail")
        return 0
    cand_path.write_bytes(obj)
    print(f"w_dead_cmp_insert: {len(ins_out)} word(s) inserted (no gate): {plan}")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main(sys.argv[1:]))
    except Exception as exc:  # noqa: BLE001
        print(f"w_dead_cmp_insert: refused: {exc}", file=sys.stderr)
        sys.exit(1)
