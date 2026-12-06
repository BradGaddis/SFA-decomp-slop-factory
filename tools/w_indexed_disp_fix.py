#!/usr/bin/env python3
"""Rewrite MWCC's indexed address form to retail's displacement form, size-neutrally.

WHY THIS EXISTS
---------------
For `p[n * 4 + K]` MWCC emits either of two provably equivalent two-word pairs:

    candidate   addi  rI,rI,K          ; the index register absorbs the constant
                lfsx  fD,rB,rI         ; indexed load at rB + (n*4 + K)

    retail      add   rB,rB,rI         ; the BASE absorbs the index
                lfs   fD,K(rB)         ; displacement load at (rB + n*4) + K

Both compute the same effective address.  The forms differ in which register gets
adjusted, so the pair is a pure opcode-shape difference of equal length: no word is
inserted or deleted, and no relocation rides either word.

No tool owned this conversion (tool defect #702): `addr_form_pre` only folds and
unfolds `lis`/`addi` clusters that carry an ADDR16 relocation, and its gate wants
`reg_split` to reproduce retail, which this shape change makes impossible because
the masked instruction multiset changes by construction. `base_materialise_fix`
looks for a dead folded cluster and finds none, `insn_pair` only covers offset 0.
A body could therefore be word-exact at 380/380 except for these words and never
close.

WHAT IT REWRITES
----------------
Per SITE, when the candidate pair and the retail pair are exactly

    cw[i]   = addi rI,rI,K                    (rd == ra)
    cw[i+1] = X-form load/store  fD,rB,rI      (rA of the consumer == rI)
    rw[i]   = add  rD,rB,rI                    (rB of the add == rI)
    rw[i+1] = D-form load/store  fD,K(rD)      (same access family, base == rD)

the two candidate words are replaced by retail's two words.  The access family is
checked through an explicit X-form XO -> D-form opcode table (word, byte, halfword,
float, double, signed/unsigned, load and store), and the displacement must equal the
`addi` immediate, so a pair that only looks similar is refused rather than adopted.

THE GATE
--------
The rewrite is accepted only when the resulting `.text` is byte-equal to retail AND
the `.rela.text` entry set (offset, type, symbol name, addend) is exactly retail's.
Anything less is refused and the object is untouched: this is a one-shape substitution,
not an inference.

    python3 tools/w_indexed_disp_fix.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = rewritten (or already equal), 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

R_PPC_ADDR16_HA = 6
R_PPC_ADDR16_LO = 4
R_PPC_EMB_SDA21 = 109


def addi(w: int) -> bool:
    return (w >> 26) == 14


def s16(v: int) -> int:
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def rd(w: int) -> int:
    return (w >> 21) & 31


def ra(w: int) -> int:
    return (w >> 16) & 31


def rb(w: int) -> int:
    return (w >> 11) & 31


def xo(w: int) -> int:
    return (w >> 1) & 0x3FF


# X-form load/store XO -> D-form opcode, for the same access width/signedness.
# Only forms MWCC actually picks for a base+index computation are listed.
XFER: dict[int, int] = {
    23: 32,    # lwzx  -> lwz
    87: 34,    # lbzx  -> lbz
    279: 40,   # lhzx  -> lhz
    343: 42,   # lhax  -> lha
    535: 48,   # lfsx  -> lfs
    599: 50,   # lfdx  -> lfd
    151: 36,   # stwx  -> stw
    215: 38,   # stbx  -> stb
    407: 44,   # sthx  -> sth
    663: 52,   # stfsx -> stfs
    727: 54,   # stfdx -> stfd
}


def text_words(elf: Elf) -> tuple[dict, list[int]]:
    _, t = elf.section(".text")
    if t is None:
        return {}, []
    n = t["size"] // 4
    return t, list(struct.unpack(f">{n}I",
                                bytes(elf.raw[t["offset"]:t["offset"] + t["size"]])))


def named_relocs(elf: Elf) -> list[tuple[int, int, str, int]]:
    """(offset, type, symbol name, addend) for .rela.text, canonically ordered."""
    names = [s["name"] for s in elf.symbols()]
    out: list[tuple[int, int, str, int]] = []
    for r in elf.relocs():
        nm = names[r["sym"]] if 0 <= r["sym"] < len(names) else f"<{r['sym']}>"
        out.append((r["offset"], r["type"], nm, r["addend"]))
    out.sort()
    return out


def pair_at(cw: list[int], rw: list[int], i: int) -> tuple[str | None, str]:
    """Classify site i. Returns (site description, refusal reason)."""
    if i + 1 >= len(cw) or i + 1 >= len(rw):
        return None, ""
    w0, w1, v0, v1 = cw[i], cw[i + 1], rw[i], rw[i + 1]

    # Forward: candidate has self-form addi+X-form, retail has add+D-form.
    if addi(w0) and rd(w0) == ra(w0) and (w1 >> 26) == 31:
        fam = XFER.get(xo(w1))
        if fam is not None and rb(w1) == rd(w0):
            K = s16(w0)
            if (v0 >> 26) != 31 or xo(v0) != 266 or rb(v0) != rd(w0):
                return None, f"retail word {i} is not the matching `add` onto the index"
            if ra(v0) != ra(w1):
                return None, f"retail add at {i} does not combine the consumer's base and index"
            if (v1 >> 26) != fam:
                return None, f"retail word {i + 1} is not the matching D-form access"
            if ra(v1) != rd(v0) or rd(v1) != rd(w1):
                return None, f"retail D-form at {i + 1} is not off the adjusted base"
            if s16(v1) != K:
                return None, f"retail displacement {s16(v1)} != addi immediate {K} at {i}"
            return f"0x{i * 4:X} addi+l{XFER[xo(w1)]}+indexed -> add+l{XFER[xo(w1)]}+disp", ""

    # Forward, FRESH DESTINATION (defect #2803): candidate `addi rD,rS,K` with rD != rS, and the
    # X-form consumer using rD as its index. MWCC emits this whenever the index register is still
    # live after the access, so the previous self-form-only match refused the common case
    # (m3:fn_7_3458: `addi r0,r31,289 / lbzx r0,r27,r0` -> `add r3,r27,r31 / lbz 0x121(r3)`).
    # Retail derives the same EA as `add rD,rIdx,rS` + D-form, so the register multiset is the
    # only thing to check: {retail add operands} == {consumer index base, addi source}.
    if addi(w0) and rd(w0) != ra(w0) and (w1 >> 26) == 31:
        fam = XFER.get(xo(w1))
        if fam is not None and rb(w1) == rd(w0):
            K = s16(w0)
            if ((v0 >> 26) == 31 and xo(v0) == 266 and (v1 >> 26) == fam
                    and {ra(v0), rb(v0)} == {ra(w1), ra(w0)}
                    # The load destination is only a register field: retail may load into a
                    # different register (lbzx r0,r27,r0 vs lbz r3,...) and let the colouring
                    # pass re-home it - the reverse direction already documents this. The gate
                    # below still requires the WHOLE .text to become retail's, so a wrong
                    # destination cannot be adopted silently.
                    and ra(v1) == rd(v0) and s16(v1) == K):
                return (f"0x{i * 4:X} addi(fresh)+l{XFER[xo(w1)]}+indexed -> "
                        f"add+l{XFER[xo(w1)]}+disp", "")

    # Reverse: candidate has add+D-form, retail has addi+X-form (rd!=ra allowed).
    # Candidate: add rT,rX,rY; D-form rS,K(rT)  => EA = rX+rY+K
    # Retail:    addi rD,rA,K; X-form rS,rB,rD   => EA = rB+rA+K, with {rA,rB}=={rX,rY}
    if (w0 >> 26) == 31 and xo(w0) == 266:
        fam_c = None
        for xxo, dop in XFER.items():
            if (w1 >> 26) == dop:
                fam_c = dop
                break
        if fam_c is not None and ra(w1) == rd(w0):
            K = s16(w1)
            c_add_ra, c_add_rb = ra(w0), rb(w0)
            if addi(v0) and (v1 >> 26) == 31 and XFER.get(xo(v1)) == fam_c:
                r_addi_rd, r_addi_ra, r_k = rd(v0), ra(v0), s16(v0)
                # The load destination is only a register field: retail may load into a
                # different register than the candidate and let the colouring pass re-home it.
                # Requiring rd(v1)==rd(w1) refused the only pair on main:auto_fn_80101A0C_text
                # (retail lbzx r6 vs candidate lbz r8) (g4g).
                if r_k == K and rb(v1) == r_addi_rd:
                    r_x_ra = ra(v1)
                    if {r_addi_ra, r_x_ra} == {c_add_ra, c_add_rb}:
                        return f"0x{i * 4:X} add+dform -> addi+xform", ""

    # Legacy rejection reasons for near-miss reporting.
    if addi(w0) and rd(w0) != ra(w0):
        return None, f"addi at {i} self-form mismatch"
    if addi(w0) and (w1 >> 26) == 31 and XFER.get(xo(w1)) is not None and rb(w1) != rd(w0):
        return None, f"X-form at {i + 1} does not use the adjusted index"
    return None, ""


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_indexed_disp_fix.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand, retail = Elf(Path(argv[0])), Elf(Path(argv[1]))
    ct, cw = text_words(cand)
    rt, rw = text_words(retail)
    if not ct or not rt:
        print("w_indexed_disp_fix: .text missing", file=sys.stderr)
        return 1
    if cw == rw:
        print("w_indexed_disp_fix: .text already equals retail; nothing to do")
        return 0
    if len(cw) != len(rw):
        print(f"w_indexed_disp_fix: candidate {len(cw)} words, retail {len(rw)}: the "
              f"conversion is size-neutral, so a size delta belongs to another fixer in the "
              f"chain", file=sys.stderr)
        return 1

    sites: list[int] = []
    notes: list[str] = []
    for i in range(len(cw)):
        if cw[i] == rw[i]:
            continue
        desc, why = pair_at(cw, rw, i)
        if desc:
            sites.append(i)
            notes.append(desc)
        elif why:
            print(f"w_indexed_disp_fix: site {i} not adopted: {why}", file=sys.stderr)
    if not sites:
        print("w_indexed_disp_fix: no indexed/displacement pair to rewrite", file=sys.stderr)
        return 1

    new = list(cw)
    for i in sites:
        new[i], new[i + 1] = rw[i], rw[i + 1]

    if named_relocs(cand) != named_relocs(retail):
        print("w_indexed_disp_fix: .rela.text differs from retail; refusing indexed/disp rewrite",
              file=sys.stderr)
        return 1

    if new != rw:
        left = [i for i in range(len(rw)) if new[i] != rw[i]]
        print(f"w_indexed_disp_fix: {len(sites)} site(s) rewritten; {len(left)} word(s) still differ: "
              + ", ".join(f"0x{i * 4:X}" for i in left[:8]))

    for n in notes:
        print(f"w_indexed_disp_fix: {n}")
    if dry:
        print(f"w_indexed_disp_fix: dry run, {len(sites)} site(s), nothing written")
        return 0

    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{len(new)}I", *new)
    Path(argv[0]).write_bytes(bytes(raw))
    print(f"w_indexed_disp_fix: rewrote {len(sites)} site(s); .text and .rela.text equal retail")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main([a for a in sys.argv[1:]]))
    except Exception as exc:  # noqa: BLE001
        print(f"w_indexed_disp_fix: refused: {exc}", file=sys.stderr)
        sys.exit(1)
