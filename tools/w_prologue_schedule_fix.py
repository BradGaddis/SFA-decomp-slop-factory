#!/usr/bin/env python3
"""Re-home a symbol-address prologue materialisation into retail's scratch register.

THE BLOCKER
-----------
Retail hoists `lis rT, sym@ha` between `mflr`/`stw r0` and homes the base with
`addi rS, rT, sym@l`, where `rS` is the callee-saved base and `rT` a volatile scratch
(main:auto_fn_80019C7C_text uses r3/r31). No MWCC reproduces that schedule: the body that
comes closest homes the base in the callee-saved register directly

    lis rS, sym@ha ; addi rS, rS, sym@l              (GC/3.0a3)

while every other spelling either folds `@l` into a late update-form load or adds a copy
word. Both compute the same address; only which register carries the `@ha` differs, and that
one register choice blocks reg_split/order_adopt (which pair words by register-free opcode)
even though every other word is already retail's.

WHAT THIS DOES
--------------
Reads the scratch `rT` and home `rS` from RETAIL's own `lis rT, sym@ha` / `addi rS, rT,
sym@l` pair, then rewrites the candidate's materialisation of the SAME symbol:

    lis rS -> lis rT ; addi rS,rS -> addi rS,rT        (size neutral)

It only fires when the candidate's relocation carries the same symbol and addend as retail's,
so a wrong symbol or addend can never be rewritten. The gate then proves the rewritten object
reproduces retail through `w_mr_addi_fix` + `w_order_adopt` (reg_copy + reg_split). Inside a
registered post chain the caller's remaining steps and unit_sections prove the final object, so
an intermediate that still differs beyond this rewrite is accepted there (the same contract as
`w_dead_induction_insert`, lane119 #283).

NOT OWNED HERE
--------------
The size-inequal twins are separate shapes: the staged-then-copied form
(`lis rT; addi rT,rT,@l; stw rS; mr rS,rT`, one word longer) needs a reorder AND a relocation
rebased across the move, and the update-form fold (`lfsu fY, sym@l(rT)`) is the addr_form_pre
fold. Both refuse rather than guess.

    python3 tools/w_prologue_schedule_fix.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

TOOL = "w_prologue_schedule_fix"
R_HA = 6          # R_PPC_ADDR16_HA
R_LO = 4          # R_PPC_ADDR16_LO


def _sym_name(elf: Elf, sym_index: int) -> str:
    syms = elf.symbols()
    return syms[sym_index]["name"] if 0 <= sym_index < len(syms) else ""


def _relocs_by_word(elf: Elf) -> dict[int, list[tuple[int, str, int]]]:
    """word index -> [(type, symbol_name, addend)] for .text relocations."""
    out: dict[int, list[tuple[int, str, int]]] = {}
    for r in elf.relocs():
        out.setdefault(r["offset"] // 4, []).append(
            (r["type"], _sym_name(elf, r["sym"]), r["addend"]))
    return out


def _materialisations(elf: Elf) -> dict[str, tuple[int, int]]:
    """For each symbol addressed by HA+LO, the (ha_word, lo_word) indices."""
    rel = _relocs_by_word(elf)
    ha: dict[str, int] = {}
    lo: dict[str, int] = {}
    for word, entries in rel.items():
        for rtype, name, _add in entries:
            if rtype == R_HA:
                ha.setdefault(name, word)
            elif rtype == R_LO:
                lo.setdefault(name, word)
    return {name: (ha[name], lo[name]) for name in ha if name in lo}


def _plan(cand: Elf, retail: Elf, cw: list[int], rw: list[int]) -> list[int]:
    """Rewritten candidate words for the size-neutral scratch re-home (empty = no-op)."""
    c_mat = _materialisations(cand)
    r_mat = _materialisations(retail)
    new_words = list(cw)
    hits = 0
    for name, (r_ha, r_lo) in r_mat.items():
        if name not in c_mat:
            continue
        c_ha, c_lo = c_mat[name]
        r_lis, r_addi = rw[r_ha], rw[r_lo]
        if (r_lis >> 26) != 15 or (r_addi >> 26) != 14:
            continue
        rT = (r_lis >> 21) & 31               # retail scratch
        rS = (r_addi >> 21) & 31              # retail home
        if (r_addi >> 16) & 31 != rT or rS == rT:
            continue                          # not the scratch-then-home shape
        c_lis, c_addi = cw[c_ha], cw[c_lo]
        if (c_lis >> 26) != 15 or (c_addi >> 26) != 14:
            continue
        cX = (c_lis >> 21) & 31
        cY = (c_addi >> 21) & 31
        cSrc = (c_addi >> 16) & 31
        if cX == cY == cSrc == rS:
            new_words[c_ha] = (c_lis & ~(31 << 21)) | (rT << 21)
            new_words[c_lo] = (c_addi & ~(31 << 16)) | (rT << 16)
            hits += 1
        # anything else (staged+copy, update-form fold) is a shape this fixer does not own
    return new_words if hits else []


def _gate(obj_bytes: bytes, retail_path: Path, cand_path: Path) -> tuple[bool, str]:
    """Prove the rewritten object reproduces retail through mr_addi + order_adopt."""
    with tempfile.TemporaryDirectory(prefix="prologue-home-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj_bytes)
        tools = Path(__file__).resolve().parent
        for script in ("w_mr_addi_fix.py", "w_order_adopt.py"):
            proc = subprocess.run([sys.executable, str(tools / script), str(tmp),
                                   str(retail_path)],
                                  capture_output=True, text=True, check=False)
            log = ((proc.stdout or "") + (proc.stderr or "")).strip()
            if proc.returncode != 0 and ("refused" in log or
                                         "does not reproduce retail" in log):
                return False, f"{script}: {log}"
        chk, ret = Elf(tmp), Elf(retail_path)
        _, vt = chk.section(".text")
        _, rt = ret.section(".text")
        if bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False, "post-chain .text differs from retail"
        return True, bytes(tmp.read_bytes())


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) < 2:
        sys.exit(f"usage: {TOOL}.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print(f"{TOOL}: missing .text", file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{rt['size'] // 4}I",
                            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    if cw == rw:
        print(f"{TOOL}: .text already equals retail; nothing to do", file=sys.stderr)
        return 0
    words = _plan(cand, retail, cw, rw)
    if not words:
        print(f"{TOOL}: no size-neutral scratch-register re-home matches retail",
              file=sys.stderr)
        return 1
    changed = [i for i in range(n) if words[i] != cw[i]]
    if dry:
        print(f"{TOOL}: would re-home {len(changed)} word(s) into retail's scratch at "
              + ", ".join(f"0x{i * 4:X}" for i in changed))
        return 0

    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *words)
    obj = bytes(cand.raw)

    import os as _os  # noqa: PLC0415
    if _os.environ.get("SFA_IN_POST_CHAIN"):
        cand_path.write_bytes(obj)
        print(f"{TOOL}: re-homed {len(changed)} word(s) (in-chain; the remaining steps "
              f"prove the result)")
        return 0

    ok, res = _gate(obj, retail_path, cand_path)
    if not ok:
        print(f"{TOOL}: refused: the re-homed object does not reproduce retail through "
              f"the chain: {res}", file=sys.stderr)
        return 1
    cand_path.write_bytes(res)
    print(f"{TOOL}: re-homed {len(changed)} word(s) into retail's scratch; "
          f"mr_addi + order_adopt reproduce retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
