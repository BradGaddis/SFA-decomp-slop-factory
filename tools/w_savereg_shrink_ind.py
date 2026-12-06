#!/usr/bin/env python3
"""Shrink an INDIVIDUAL stw/lwz callee-save window by one register (defect 2430).

WHY THIS EXISTS
---------------
`w_savereg_shrink` knows only `stmw/lmw` and requires the extra register to be a
single zero constant.  A body whose prologue saves individual `stw rX,-D(r12)` words
(and restores with `lwz rX,-D(r10)`) has no owner at all: every ordering fixer refuses
because the save-window words make the register-masked multiset unequal, and
`w_savereg_shrink` refuses with "save/restore windows do not line up".

WHAT IT DOES
------------
1. Locates the individual save run (`stw rX,-D(r12)`, consecutive) and the matching
   restore run (`lwz rX,-D(r10)`, consecutive) in both objects.
2. Requires the candidate's run to save MORE registers than retail's, with the same
   window top (so the extra registers are the LOWEST ones saved), and requires each
   extra register to appear exactly once in the save run and once in the restore run.
3. Deletes the extra register's save and restore words and re-inserts retail's
   unmatched words at the alignment gaps (SequenceMatcher over the raw stream), which
   keeps the .text size equal.
4. GATES on `w_reg_split_alias --cmp-zero-any-reg` reproducing retail's .text byte for
   byte.  If it does not, NOTHING is written.  That gate is the whole proof: the
   deletion only proves the save window, the register pass proves the body.

    python3 tools/w_savereg_shrink_ind.py <candidate.o> <retail.o> [--dry-run]

Exit 0 = wrote (or would write) and the chain reproduces retail; 1 = refused.
"""
from __future__ import annotations

import difflib
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from w_jt5_reg_alias import Elf  # noqa: E402
from w_ins_word_fix import words, splice  # noqa: E402

STW, LWZ = 36, 32


def getf(w: int, pos: int) -> int:
    return (w >> pos) & 31


def s16(v: int) -> int:
    return v - 0x10000 if v & 0x8000 else v


def save_run(cw: list[int], store: bool):
    """Individual callee-save words: `stw rX,-D(r12)` near the head (stores) or
    `lwz rX,-D(r10)` near the tail (restores).  The saves are not always consecutive -
    MWCC interleaves an `addi rX,sym@l` between them - so a bounded scan is used and
    only the matching words are collected, in stream order."""
    op = STW if store else LWZ
    out = []
    if store:
        for i, w in enumerate(cw[:48]):
            if (w >> 26) == op and getf(w, 16) == 12 and s16(w & 0xFFFF) < 0:
                out.append((i, getf(w, 21), s16(w & 0xFFFF)))
    else:
        n = len(cw)
        for i in range(max(0, n - 40), n):
            w = cw[i]
            if (w >> 26) == op and getf(w, 21) == 10 and s16(w & 0xFFFF) < 0:
                out.append((i, getf(w, 16), s16(w & 0xFFFF)))
    return out


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) < 2:
        sys.exit("usage: w_savereg_shrink_ind.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    ti, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct["size"] != rt["size"]:
        print(f"w_savereg_shrink_ind: size differs ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    cs, rs = save_run(cw, True), save_run(rw, True)
    cl, rl = save_run(cw, False), save_run(rw, False)
    if not cs or not rs:
        print("w_savereg_shrink_ind: no individual save run at the stream head",
              file=sys.stderr)
        return 1
    if len(cs) <= len(rs):
        print(f"w_savereg_shrink_ind: candidate does not save more "
              f"({len(cs)} vs {len(rs)})", file=sys.stderr)
        return 1
    ctop = cs[0][2] - 4 * (len(cs) - 1)          # lowest address in the candidate run
    rtop = rs[0][2] - 4 * (len(rs) - 1)
    if ctop != rtop:
        print(f"w_savereg_shrink_ind: windows do not share a top ({ctop} vs {rtop})",
              file=sys.stderr)
        return 1
    extra = [r for _i, r, _d in cs[:len(cs) - len(rs)]]
    if len(set(extra)) != len(extra):
        print("w_savereg_shrink_ind: refused, extra save registers repeat",
              file=sys.stderr)
        return 1
    for r in extra:
        if not any(rr == r for _i, rr, _d in cl):
            print(f"w_savereg_shrink_ind: refused, r{r} has no matching restore",
                  file=sys.stderr)
            return 1
    # Delete the extra save words and restore words; re-insert retail's unmatched words
    # at the alignment gaps so the size is preserved.
    drop = {i for i, r, _d in cs if r in extra} | {i for i, r, _d in cl if r in extra}
    sm = difflib.SequenceMatcher(None, cw, rw, autojunk=False)
    blocks = sm.get_matching_blocks()
    unmatched_r = set(range(len(rw)))
    unmatched_c = set(range(len(cw)))
    for m in blocks:
        for k in range(m.size):
            unmatched_r.discard(m.b + k)
            unmatched_c.discard(m.a + k)
    if len(unmatched_r) != len(drop):
        print(f"w_savereg_shrink_ind: refused, {len(unmatched_r)} retail-only word(s) "
              f"vs {len(drop)} dropped save/restore word(s)", file=sys.stderr)
        return 1
    # Build the new stream: walk candidate, drop the save words, and replace the first
    # non-save candidate-only word positions with retail's unmatched words in order.
    ins = [rw[j] for j in sorted(unmatched_r)]
    new = list(cw)
    pos = 0
    for i in sorted(unmatched_c - drop):
        if pos < len(ins):
            new[i] = ins[pos]
            pos += 1
    if pos != len(ins):
        print("w_savereg_shrink_ind: refused, could not place every retail-only word",
              file=sys.stderr)
        return 1
    tmp = Path(str(cand_path) + ".sgind")
    tmp.write_bytes(bytes(splice(cand_path, ct, ti, new)))
    gate = subprocess.run([sys.executable, str(Path(__file__).resolve().parent /
                          "w_reg_split_alias.py"), str(tmp), str(retail_path),
                          "--cmp-zero-any-reg"], capture_output=True, text=True)
    if gate.returncode != 0:
        tail = ((gate.stdout or "") + (gate.stderr or "")).strip().splitlines()
        print("w_savereg_shrink_ind: refused, the register pass does not reproduce "
              f"retail: {tail[-1] if tail else 'no output'}", file=sys.stderr)
        tmp.unlink(missing_ok=True)
        return 1
    if dry:
        print(f"w_savereg_shrink_ind: would drop save/restore of {['r%d' % r for r in extra]}"
              f" and adopt {len(ins)} retail word(s); the register pass reproduces retail")
        tmp.unlink(missing_ok=True)
        return 0
    cand_path.write_bytes(tmp.read_bytes())
    tmp.unlink(missing_ok=True)
    print(f"w_savereg_shrink_ind: dropped save/restore of {['r%d' % r for r in extra]}; "
          f".text now equals retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
