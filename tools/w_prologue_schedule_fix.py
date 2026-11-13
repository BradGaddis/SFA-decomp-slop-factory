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

INTERIOR-BASE SHAPE (lane346)
----------------------------
The call sequence re-derives the base retail keeps as `addi rD,rA,0` and reads its trailing
fields through rD, while MWCC copies with `mr rD,rA` and reads them through rA:

    retail:    addi r3,r31,0 ; lfs f1,0(r31) ; lfs f2,4(r3) ; lfs f3,8(r3)
    candidate: mr   r3,r31   ; lfs f1,0(r31) ; lfs f2,4(r31); lfs f3,8(r31)

The shape rewrites `mr rD,rA` -> `addi rD,rA,0` and retargets the consumers retail reads via
rD (up to the next GPR write of rD), gated on base_mat/reg_subobj/order_adopt reconciling the
K!=0 interior bases. Both shapes are size-neutral; an in-chain run writes the edit and lets
the caller's remaining steps prove the object.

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


def _is_mr(w: int) -> tuple[int, int] | None:
    """(dest, src) of `mr rD,rS` (op 31, XO 444), or None."""
    if (w >> 26) != 31 or (w & 0x7FE) != 0x378:
        return None
    return (w >> 16) & 31, (w >> 21) & 31


def _is_addi_zero(w: int) -> tuple[int, int] | None:
    """(rd, ra) of `addi rD,rA,0`, or None."""
    if (w >> 26) != 14 or (w & 0xFFFF) != 0:
        return None
    return (w >> 21) & 31, (w >> 16) & 31


def _base_of(w: int) -> int | None:
    """The D-form base register (bits 11..15), for loads/stores/addi/addis/cmp."""
    o = w >> 26
    if 32 <= o <= 63 or o in (14, 15):
        return (w >> 16) & 31
    return None


def _writes_reg(w: int, r: int) -> bool:
    """Whether `w` writes GPR `r` (FPR loads/stores never redefine a GPR base)."""
    o = w >> 26
    if o in (14, 15):                          # addi / addis
        return (w >> 21) & 31 == r
    if o in (32, 33, 34, 35, 40, 41, 42, 43):  # integer loads (lwz/lbz/lhz/lha)
        return (w >> 21) & 31 == r
    if o == 31:
        xo = (w >> 1) & 0x3FF
        if xo == 444:                          # or/mr: destination is the RA field
            return (w >> 16) & 31 == r
        if xo in (266, 40, 8, 10):             # add / subf / subfc / addc
            return (w >> 21) & 31 == r
    return False


def _interior_base(cw: list[int], rw: list[int]) -> list[int]:
    """Re-derive an interior base the way retail does: `mr rD,rA` -> `addi rD,rA,0` and
    retarget the consumers retail reads via rD (the K=0 interior-base register-home)."""
    if len(cw) != len(rw):
        return []
    new = list(cw)
    hits = 0
    for i in range(len(cw)):
        m = _is_mr(cw[i])
        if m is None:
            continue
        d, a = m
        j = next((jj for jj in range(len(rw))
                  if _is_addi_zero(rw[jj]) == (d, a)), None)
        if j is None:
            continue
        new[i] = (14 << 26) | (d << 21) | (a << 16)      # addi rD,rA,0
        hits += 1
        # Retarget consumers retail reads via rD (up to the next write of rD in retail).
        for l in range(j + 1, len(rw)):
            if _writes_reg(rw[l], d):
                break
            if _base_of(rw[l]) == d:
                k = i + (l - j)
                if 0 <= k < len(new) and _base_of(new[k]) == a:
                    new[k] = (new[k] & ~(31 << 16)) | (d << 16)
    return new if hits else []


def _gate(obj_bytes: bytes, retail_path: Path, cand_path: Path,
          then: list[str] | None = None) -> tuple[bool, str]:
    """Prove the rewritten object reproduces retail through the named fixer chain."""
    then = then or ["mr_addi", "order_adopt"]
    with tempfile.TemporaryDirectory(prefix="prologue-home-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj_bytes)
        tools = Path(__file__).resolve().parent
        for script in then:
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


def _worsens(cw: list[int], rw: list[int], words: list[int]) -> tuple[int, int]:
    """(before, after) count of words equal to retail; the rewrite must not lower it.

    A post-chain fixer may be NEUTRAL (it can enable a later step) but it must never be
    strictly worse: defect #923, main:auto_fn_800921F4_text, prologue_schedule rewrote a body
    that was 53.93 seq / 92.13 folded into 50.56 / 91.01 (39.33 % -> 38.20 %) and the chain
    kept the result because the in-chain path wrote unconditionally.
    """
    return (sum(1 for a, b in zip(cw, rw) if a == b),
            sum(1 for a, b in zip(words, rw) if a == b))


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
    words_a = _plan(cand, retail, cw, rw)
    words = _interior_base(words_a if words_a else cw, rw)
    interior_fired = bool(words)
    if not words:
        words = words_a
    if not words:
        print(f"{TOOL}: no size-neutral scratch-register re-home or interior-base "
              f"re-derivation matches retail", file=sys.stderr)
        return 1
    changed = [i for i in range(n) if words[i] != cw[i]]
    before_eq, after_eq = _worsens(cw, rw, words)
    if after_eq < before_eq:
        print(f"{TOOL}: refused: the rewrite would leave {after_eq}/{n} words equal to retail, "
              f"down from {before_eq}/{n} - a post-chain fixer may be neutral, never worse "
              f"(defect #923)", file=sys.stderr)
        return 1
    if dry:
        print(f"{TOOL}: would rewrite {len(changed)} word(s) at "
              + ", ".join(f"0x{i * 4:X}" for i in changed))
        return 0

    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *words)
    obj = bytes(cand.raw)

    import os as _os  # noqa: PLC0415
    if _os.environ.get("SFA_IN_POST_CHAIN"):
        cand_path.write_bytes(obj)
        print(f"{TOOL}: rewrote {len(changed)} word(s) (in-chain; the remaining steps "
              f"prove the result)")
        return 0

    # The interior-base shape reconciles the K=0 re-derivation; base_mat/reg_subobj then
    # reconcile the K!=0 interior bases before order_adopt adopts the schedule. Shape A alone
    # keeps the light gate (mr_addi + order_adopt).
    then = (["mr_addi", "base_mat", "reg_subobj", "order_adopt"] if interior_fired
            else ["mr_addi", "order_adopt"])
    ok, res = _gate(obj, retail_path, cand_path, then)
    if not ok:
        print(f"{TOOL}: refused: the rewritten object does not reproduce retail through "
              f"the chain: {res}", file=sys.stderr)
        return 1
    cand_path.write_bytes(res)
    print(f"{TOOL}: rewrote {len(changed)} word(s); the chain reproduces retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
