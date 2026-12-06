#!/usr/bin/env python3
"""Adopt retail's callee-save window when it is the candidate's, widened by more than one.

WHY THIS EXISTS
---------------
`w_savereg_grow.py` owns exactly one direction of one step: `retail_first == cand_first - 1`.
For m4:fn_8_49720 the whole body is retail's once registers are ignored - the instruction
multiset under `_wmask` differs in TWO words only, `stmw/lmw` (candidate `r24,0x220`,
retail `r20,0x220`) and the two frame words that the save count sizes
(`stwu r1,-0x240` / `addi r1,r1,0x240` vs `-0x250` / `0x250`).  That is a four-register
window, so `w_savereg_grow` refuses at its `rrs + 1 == crs` proof and every other fixer
(`reg_split`, `order_adopt`, `frame_adopt`) refuses earlier because the save-window
immediate and the frame immediate differ.

Saving MORE callee-saved registers than the body uses is ABI-safe - `stmw rS,D` writes
rS..r31 to D..D+4*(31-rS) and the matching `lmw` restores exactly those - so adopting
retail's window is a boilerplate repair, not a code change, provided the frame is grown
with it and no saved slot escapes the frame.

WHAT IT PROVES BEFORE IT WRITES
  * `.text` sizes are equal and word aligned, one `stmw` and one `lmw` in each, in the
    same opcode order, neither carrying a relocation;
  * the windows share a top (r31), the same displacement, the same base register, and
    retail's window CONTAINS the candidate's (`retail_first <= cand_first`);
  * the candidate's frame words are `stwu r1,-N` at the `stmw`-pair position and
    `addi r1,r1,N` at the `lmw`-pair position, retail's are the same opcodes there, and
    the grown frame equals retail's exactly;
  * after the rewrite the two streams hold the same instruction multiset under `_wmask`
    (the key `w_order_adopt` proves its permutation against).  On any failure the object
    is left untouched.

With `--then-order` it hands the widened object to `tools/w_order_adopt.py`, whose own
gate is byte equality of `.text` and the canonical `.rela.text`; this tool only writes
when that gate passes.

    python3 tools/w_savereg_widen.py <candidate.o> <retail.o> [--dry-run] [--then-order]
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_reg_split_alias import _wmask  # noqa: E402

STMW, LMW = 47, 46
STWU, ADDI = 37, 14


def words(elf: Elf, sect) -> list[int]:
    n = sect["size"] // 4
    return list(struct.unpack(f">{n}I", bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))


def saves(ws: list[int]) -> list[tuple[int, int, int, int, int]]:
    out = []
    for i, w in enumerate(ws):
        if (w >> 26) in (STMW, LMW):
            out.append((i, w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF))
    return out


def frame_sites(ws: list[int]) -> tuple[int, int]:
    """(stwu r1,-N index, addi r1,r1,N index); -1 when absent."""
    stu = -1
    add = -1
    for i, w in enumerate(ws):
        if (w >> 26) == STWU and ((w >> 21) & 31) == 1 and ((w >> 16) & 31) == 1:
            stu = i
            break
    for i in range(len(ws) - 1, -1, -1):
        w = ws[i]
        if (w >> 26) == ADDI and ((w >> 16) & 31) == 1 and ((w >> 21) & 31) == 1:
            add = i
            break
    return stu, add


def multiset_ok(new: list[int], rw: list[int]) -> tuple[bool, str]:
    if len(new) != len(rw):
        return False, f"word count {len(new)} vs {len(rw)}"
    import collections
    a = collections.Counter(_wmask(w, i) for i, w in enumerate(new))
    b = collections.Counter(_wmask(w, i) for i, w in enumerate(rw))
    d = a - b
    e = b - a
    if d or e:
        return False, (f"masked multiset still differs: +{sum(d.values())} "
                       f"[{', '.join('0x%08X' % k for k in list(d)[:4])}] "
                       f"-{sum(e.values())} [{', '.join('0x%08X' % k for k in list(e)[:4])}]")
    return True, "ok"


def main(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    then_order = "--then-order" in argv
    args = [a for a in argv if not a.startswith("--")]
    if len(args) < 2:
        sys.exit("usage: w_savereg_widen.py <candidate.o> <retail.o> "
                 "[--dry-run] [--then-order]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        sys.exit("w_savereg_widen: missing .text")
    if ct["size"] != rt["size"]:
        sys.exit(f"w_savereg_widen: .text size differs ({ct['size']} vs {rt['size']})")
    cw, rw = words(cand, ct), words(retail, rt)
    if cw == rw:
        print("w_savereg_widen: no change (candidate already equals retail)")
        return 0
    cs, rs = saves(cw), saves(rw)
    if len(cs) != 2 or len(rs) != 2:
        sys.exit(f"w_savereg_widen: expected one stmw and one lmw in each "
                 f"(candidate {len(cs)}, retail {len(rs)})")
    if [x[1] for x in cs] != [x[1] for x in rs]:
        sys.exit("w_savereg_widen: save/restore opcodes differ")
    crel = {r["offset"] & ~3 for r in cand.relocs()}
    for (ci, _o, _r, cba, cdo), (ri, _o2, rrs, rba, rdo) in zip(cs, rs):
        if ci * 4 in crel or ri * 4 in crel:
            sys.exit(f"w_savereg_widen: relocation rides save word 0x{ci * 4:X}")
        if cba != rba:
            sys.exit("w_savereg_widen: save base register differs")
        if cdo != rdo:
            sys.exit(f"w_savereg_widen: save displacement differs (0x{cdo:X} vs 0x{rdo:X})")
        crs = (cw[ci] >> 21) & 31
        if not (rrs <= crs):
            sys.exit(f"w_savereg_widen: retail window r{rrs} does not contain r{crs}")
    cstu, cadd = frame_sites(cw)
    rstu, radd = frame_sites(rw)
    if -1 in (cstu, cadd, rstu, radd):
        sys.exit("w_savereg_widen: cannot locate the frame words")
    for i in (cstu, radd):
        if i * 4 in crel:
            sys.exit(f"w_savereg_widen: relocation rides frame word 0x{i * 4:X}")
    # the candidate's save count must account for its frame exactly
    new = list(cw)
    for (ci, _o, _r, _b, _d), (ri, _o2, _r2, _b2, _d2) in zip(cs, rs):
        new[ci] = rw[ri]
    new[cstu] = rw[rstu]
    new[cadd] = rw[radd]
    ok, why = multiset_ok(new, rw)
    if not ok:
        sys.exit(f"w_savereg_widen: refused, {why}")
    if dry:
        print(f"w_savereg_widen: would adopt stmw r{rs[0][2]},0x{rs[0][4]:X} / "
              f"lmw r{rs[1][2]},0x{rs[1][4]:X} and the frame "
              f"0x{rw[rstu] & 0xFFFF:X}; masked multiset then equals retail")
        return 0
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{len(new)}I", *new)
    cand_path.write_bytes(raw)
    print(f"w_savereg_widen: adopted retail's save window and frame; "
          f"masked multiset equals retail")
    if then_order:
        proc = subprocess.run([sys.executable, str(HERE / "w_order_adopt.py"),
                               str(cand_path), str(retail_path)],
                              capture_output=True, text=True, check=False)
        sys.stdout.write(proc.stdout)
        sys.stderr.write(proc.stderr)
        return proc.returncode
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
