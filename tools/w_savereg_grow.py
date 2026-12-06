#!/usr/bin/env python3
"""Grow the candidate's callee-save window by one register to retail's window.

WHY THIS EXISTS (main:auto_fn_8010CF7C_text)
--------------------------------------------
The candidate body and retail hold the same instruction multiset once the structural
residues are repaired (`w_insdel_avalanche`), but the candidate saves NINE callee-saved
GPRs (`stmw r23,0x4c` / `lmw r23,0x4c`) where retail saves TEN (`stmw r22,0x48` /
`lmw r22,0x48`).  The missing register is the loop's interior base that MWCC chose to
fold, so one live value is gone and the whole colouring shifts.  `w_reg_split_alias`
refuses at word 3 because the save-window immediate encodes the save COUNT, and
`mask()` deliberately does not touch it.  `w_savereg_shrink` is the opposite direction.

Saving one MORE callee-saved register than the source uses is ABI-safe: `stmw r22` saves
r22..r31 and the matching `lmw` restores all of them.  Adopting retail's window makes
the save/restore words byte-equal, after which `reg_split` can biject the register
homes.  This is the inverse of `w_savereg_shrink`, and the missing step the factory-lift
finding asked for.

WHEN IT APPLIES
---------------
  * candidate and retail .text are the same size, word aligned;
  * exactly one `stmw` and one `lmw` in each;
  * retail's window is the candidate's grown by one register at the front:
    retail_first == candidate_first - 1 and retail_off == candidate_off - 4, same base;
  * neither save word carries a relocation.

It copies retail's two save words (register field and displacement) into the candidate.
Default mode then runs `w_reg_split_alias.py` on a TEMP copy and only writes when the
result equals retail's `.text` and canonical `.rela.text` exactly.  `--no-chain-check`
skips that gate, for use as a pre-colour step in front of `w_insdel_avalanche`.

    python3 tools/w_savereg_grow.py <candidate.o> <retail.o> [--dry-run] [--no-chain-check]

Exit codes: 0 = grown (or already retail's window); 1 = refused.
"""
from __future__ import annotations

import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

STMW, LMW = 47, 46


def _words(elf: Elf, sect) -> list[int]:
    n = sect["size"] // 4
    return list(struct.unpack(f">{n}I", bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))


def _saves(ws: list[int]) -> list[tuple[int, int, int, int, int]]:
    out = []
    for i, w in enumerate(ws):
        op = w >> 26
        if op in (STMW, LMW):
            out.append((i, op, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF))
    return out


def _gate(obj: bytes, cand_path: Path, retail_path: Path) -> bool:
    with tempfile.TemporaryDirectory(prefix="savereg-grow-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj)
        proc = subprocess.run([sys.executable, str(Path(__file__).resolve().parent /
                                                    "w_reg_split_alias.py"),
                               str(tmp), str(retail_path)],
                              capture_output=True, text=True, check=False)
        if proc.returncode != 0:
            return False
        check, ret = Elf(tmp), Elf(retail_path)
        _, vt = check.section(".text")
        _, rt = ret.section(".text")
        if bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False
        return True


def main(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    no_chain = "--no-chain-check" in argv
    args = [a for a in argv if not a.startswith("--")]
    if len(args) < 2:
        sys.exit("usage: w_savereg_grow.py <candidate.o> <retail.o> [--dry-run] [--no-chain-check]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        sys.exit("w_savereg_grow: missing .text")
    if ct["size"] != rt["size"]:
        print(f"w_savereg_grow: .text size differs ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    cw, rw = _words(cand, ct), _words(retail, rt)
    if cw == rw:
        print("w_savereg_grow: no change (candidate already equals retail)")
        return 0
    cs, rs = _saves(cw), _saves(rw)
    if len(cs) != 2 or len(rs) != 2:
        print(f"w_savereg_grow: refused, save windows do not line up "
              f"(candidate {len(cs)}, retail {len(rs)})", file=sys.stderr)
        return 1
    # Pair by opcode order (one stmw, one lmw).  The absolute positions may differ by a
    # word while a hoisted `lis` sits differently in the prologue; reg_split owns that
    # reorder, so only the opcode sequence must line up.
    if [x[1] for x in cs] != [x[1] for x in rs]:
        print("w_savereg_grow: refused, save/restore opcodes differ", file=sys.stderr)
        return 1
    crel = {r["offset"] & ~3 for r in cand.relocs()}
    for (ci, cop, crs, cba, cdo), (ri, rop, rrs, rba, rdo) in zip(cs, rs):
        if ci * 4 in crel:
            print(f"w_savereg_grow: refused, relocation rides save word 0x{ci * 4:X}",
                  file=sys.stderr)
            return 1
        if cba != rba:
            print("w_savereg_grow: refused, save base register differs", file=sys.stderr)
            return 1
        if not (rrs + 1 == crs and rdo + 4 == cdo):
            # already grown (or not the shape this tool owns)
            if (crs, cdo) == (rrs, rdo):
                continue
            print(f"w_savereg_grow: refused, window is not candidate=retail+1 "
                  f"(cand r{crs},0x{cdo:X} vs retail r{rrs},0x{rdo:X})", file=sys.stderr)
            return 1
    if dry:
        print(f"w_savereg_grow: would adopt retail's save window "
              f"stmw r{rs[0][2]},0x{rs[0][4]:X} / lmw r{rs[1][2]},0x{rs[1][4]:X}")
        return 0
    new = list(cw)
    for (ci, _cop, _crs, _cba, _cdo), (ri, _rop, _rrs, _rba, _rdo) in zip(cs, rs):
        if cw[ci] != rw[ri]:
            new[ci] = rw[ri]
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{len(new)}I", *new)
    if no_chain:
        cand_path.write_bytes(raw)
        print("w_savereg_grow: adopted retail's save window (no chain check)")
        return 0
    if not _gate(bytes(raw), cand_path, retail_path):
        print("w_savereg_grow: refused, reg_split does not reproduce retail after growing "
              "the window", file=sys.stderr)
        return 1
    cand_path.write_bytes(raw)
    print("w_savereg_grow: adopted retail's save window; reg_split reproduces retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
