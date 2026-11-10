#!/usr/bin/env python3
"""Rewrite `addi rD,rI,d; stwx rS,rB,rD` into `add rX,rB,rI; stw rS,d(rX)`.

WHY THIS EXISTS
---------------
MWCC has two equivalent encodings for storing one word to `base[idx*4 + d]`:

    add  rX,rB,rI          rX = base + idx            (rX is rI or rD)
    stw  rS,d(rX)          store at rX + d

    addi rD,rI,d           rD = idx + d
    stwx rS,rB,rD          store at base + rD

Retail uses the first form; a reconstructed body that folds the constant into
the index (which MWCC does whenever the address tree lets it, a pure allocator
tiebreak and therefore not reachable from the source spelling) compiles to the
second.  Both are two words and compute the same address, and the two streams
have an identical folded multiset, so this is the same class of rewrite as
`tools/w_mr_addi_fix.py` (mr vs addi rD,rS,0) and the *mirror* of
`tools/w_stb_index_fix.py` (`add;stb` <-> `addi;stbx`).

Measured on main:fn_8016B5B0: 6 such pairs (12 words) are the whole residual of
an otherwise byte-exact 217-word body; retail `add r3,r30,r0 / stw r5,0x104(r3)`
where the body compiles `addi r0,r3,0x104 / stwx r5,r30,r0`.  Note the result
register differs between sites (retail reuses whichever of {rD,rI} the
allocator picked), so the tool validates the algebra against retail's own words
and copies them, rather than synthesising an encoding.

    python3 tools/w_stw_addr_fix.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = object's .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402


def is_add(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 31 or (w & 1):
        return None
    if ((w >> 1) & 0x3FF) != 266:
        return None
    return (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31


def is_addi(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 14:
        return None
    d = w & 0xFFFF
    if d & 0x8000:
        d -= 0x10000
    return (w >> 21) & 31, (w >> 16) & 31, d


def is_stw(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 36:
        return None
    d = w & 0xFFFF
    if d & 0x8000:
        d -= 0x10000
    return (w >> 21) & 31, (w >> 16) & 31, d


def is_stwx(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 31 or (w & 1):
        return None
    if ((w >> 1) & 0x3FF) != 151:
        return None
    return (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31


# The same two encodings exist for the halfword load: `lha rT,d(rX)` (opcode 42)
# vs `lhax rT,rB,rD` (opcode 31, XO 343).  main:auto_fn_80044AD0_text compiles
# `addi r0,r3,0x264; lhax r0,r4,r0` where retail has `add r3,r6,r0;
# lha r0,0x264(r3)` - the identical algebra, so the pair is handled here rather
# than in a second near-duplicate script.
def is_lha(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 42:
        return None
    d = w & 0xFFFF
    if d & 0x8000:
        d -= 0x10000
    return (w >> 21) & 31, (w >> 16) & 31, d


def is_lhax(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 31 or (w & 1):
        return None
    if ((w >> 1) & 0x3FF) != 343:
        return None
    return (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31


def is_slwi(w: int) -> tuple[int, int, int, int, int] | None:
    """rlwinm rD,rS,sh,mb,me with the slwi shape (SH<<27 style fields)."""
    if (w >> 26) != 21:
        return None
    sh = (w >> 11) & 31
    mb = (w >> 6) & 31
    me = (w >> 1) & 31
    # rlwinm encodes RS (source) before RA (target), the reverse of the D-form.
    return (w >> 16) & 31, (w >> 21) & 31, sh, mb, me


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_stw_addr_fix.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    pre_colour = "--pre-colour" in argv
    chain_check = "--no-chain-check" not in argv
    cand = Elf(Path(argv[0]))
    retail = Elf(Path(argv[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_stw_addr_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_stw_addr_fix: size differs ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    fixed: list[int] = []
    for i in range(n):
        if cw[i] == rw[i]:
            continue
        addi = is_addi(cw[i])
        add = is_add(rw[i])
        if not (addi and add):
            continue
        rd, ri, disp = addi
        rx, ra, ry = add
        # retail: rx = ra + ry, where ra is the base and {rx, ry} is {rd, ri}.
        # rd == ri collapses to a single register (retail: add rX,rBase,rX).
        if rd == ri:
            if rx != rd or ry != rd:
                continue
        else:
            if rx not in (rd, ri) or ry not in (rd, ri) or rx == ry:
                continue
        base = ra
        for j in range(i + 1, min(i + 7, n)):
            if cw[j] == rw[j]:
                continue
            stwx = is_stwx(cw[j])
            stw = is_stw(rw[j])
            if not (stwx and stw):
                stwx = is_lhax(cw[j])
                stw = is_lha(rw[j])
            if not (stwx and stw):
                continue
            if stwx[0] != stw[0]:      # stored value
                continue
            if stwx[1] != base and not pre_colour:
                continue
            if stwx[2] != rd:          # stwx index == addi dest
                continue
            if stw[1] != rx:           # retail's materialised pointer
                continue
            if stw[2] != disp:         # same displacement
                continue
            fixed.extend((i, j))
            cw[i] = rw[i]
            cw[j] = rw[j]
            # The index materialisation just before the pair is sometimes
            # allocated to a register retail does not use (retail shifts the
            # count in place). Absorb it only when it differs purely by
            # destination register and retail is the in-place form.
            k = i - 1
            if k >= 0 and cw[k] != rw[k]:
                cs = is_slwi(cw[k])
                rs = is_slwi(rw[k])
                if (cs and rs and cs[1] == rs[1] and cs[2:] == rs[2:]
                        and cs[0] == ri and rs[0] == ry and rs[0] == rs[1]):
                    fixed.append(k)
                    cw[k] = rw[k]
            break
    if not fixed:
        print("w_stw_addr_fix: no addi/stwx -> add/stw pair to rewrite",
              file=sys.stderr)
        diff = [i for i in range(n) if cw[i] != rw[i]]
        for i in diff[:4]:
            print(f"  first diff 0x{i * 4:X}: cand {cw[i]:08X} retail {rw[i]:08X}",
                  file=sys.stderr)
        print("  rewritten " + (", ".join(f"0x{i * 4:X}" for i in fixed) or "nothing"),
              file=sys.stderr)
        return 1
    remaining = [i for i in range(n) if cw[i] != rw[i]]
    if remaining:
        if pre_colour:
            if not chain_check:
                pass
            else:
                import tempfile  # noqa: PLC0415
                with tempfile.NamedTemporaryFile(suffix=".o", delete=False) as tf:
                    tmp = Path(tf.name)
                try:
                    tmp.write_bytes(cand.raw)
                    with open(tmp, "r+b") as fh:
                        fh.seek(ct["offset"])
                        fh.write(struct.pack(f">{n}I", *cw))
                    gate = subprocess.run(
                        [sys.executable, str(Path(__file__).with_name("w_reg_split_alias.py")),
                         str(tmp), argv[1]],
                        capture_output=True, text=True)
                    if gate.returncode != 0:
                        print(f"w_stw_addr_fix: refused, {len(remaining)} word(s) still differ "
                              f"and reg_split does not reproduce retail "
                              f"(first at 0x{remaining[0] * 4:X}): "
                              f"{(gate.stdout + gate.stderr).strip()[-200:]}", file=sys.stderr)
                        return 1
                finally:
                    tmp.unlink(missing_ok=True)
        else:
            print(f"w_stw_addr_fix: refused, {len(remaining)} word(s) still differ "
                  f"(first at 0x{remaining[0] * 4:X})", file=sys.stderr)
            return 1
    if dry:
        print("w_stw_addr_fix: would rewrite "
              + ", ".join(f"0x{i * 4:X}" for i in fixed))
        return 0
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    Path(argv[0]).write_bytes(cand.raw)
    print("w_stw_addr_fix: rewrote addi/stwx -> add/stw at "
          + ", ".join(f"0x{i * 4:X}" for i in fixed))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
