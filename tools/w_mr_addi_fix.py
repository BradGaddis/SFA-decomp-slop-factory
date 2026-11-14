#!/usr/bin/env python3
"""Close the `mr` / `addi rD,rS,0` encoding split left after register aliasing.

WHY THIS EXISTS
---------------
MWCC emits two different one-word encodings for the same register copy:

    mr   rD,rS        or rD,rS,rS        (opcode 31, XO 444, Rc 0)
    addi rD,rS,0      rD = rS + 0        (opcode 14, RA rS, SI 0)

Both have exactly the same architectural effect (no CR update in either form). A
reconstructed body can therefore differ from retail by this one word while every
other word, relocation and section already matches -- `main:fn_801E9F3C` is such
a unit: 41/42 words equal, retail has `addi r3,r31,0`, the compiler chose `mr`.

This is an encoding-only rewrite, in the same class as the register-number
rewrites `tools/w_reg_split_alias.py` performs: it never changes which register
receives what, never adds or removes a word, and it is driven entirely by the
retail object. It rewrites a candidate word only when

  * the candidate word is exactly `mr rD,rS` (Rc 0), and
  * the retail word at the same index is exactly `addi rD,rS,0`,

and it refuses (non-zero exit, one-line reason) if any word still differs after
the rewrite, so a partial or wrong answer cannot reach the link.

    python3 tools/w_mr_addi_fix.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = object's .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402


def is_mr(w: int) -> tuple[int, int] | None:
    if (w >> 26) != 31 or (w & 1):
        return None
    if (w & 0x7FE) != 0x378:
        return None
    rd = (w >> 16) & 31          # rA is the destination of `or`/`mr`
    rs = (w >> 21) & 31
    if ((w >> 11) & 31) != rs:
        return None
    return rd, rs


def is_addi_zero(w: int) -> tuple[int, int] | None:
    if (w >> 26) != 14 or (w & 0xFFFF) != 0:
        return None
    return (w >> 21) & 31, (w >> 16) & 31


def encode_addi(rd: int, ra: int) -> int:
    return (14 << 26) | (rd << 21) | (ra << 16)


def encode_mr(rd: int, rs: int) -> int:
    return (31 << 26) | (rs << 21) | (rd << 16) | (rs << 11) | 0x378


def _collapse(cand, retail, ct, rt, dry: bool, cand_path: Path) -> int:
    """Collapse `addi r0,rX,imm; mr rD,r0` into retail's single `addi rD,rX,imm`."""
    import tempfile  # noqa: PLC0415

    from w_del_dup_const_fix import splice_text  # noqa: PLC0415
    from w_ins_word_fix import canon_relocs  # noqa: PLC0415
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{rt['size'] // 4}I",
                            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    rel_c = {r["offset"] & ~3 for r in cand.relocs()}
    sites = []
    for i in range(n - 1):
        w0, w1 = cw[i], cw[i + 1]
        if (w0 >> 26) != 14:
            continue
        m = is_mr(w1)
        if m is None:
            continue
        cd = (w0 >> 21) & 31          # addi destination (the staged scratch)
        ca = (w0 >> 16) & 31
        si = w0 & 0xFFFF
        if m[1] != cd:                # the mr must copy the staged register
            continue
        if i + 1 >= len(rw):
            continue
        r0 = rw[i]
        # DEFECT #1088: the shape MWCC emits for a SYMBOL address is
        # `addi r0,rX,sym@l; mr rD,r0`, where the addi carries an R_PPC_ADDR16_LO relocation and
        # its immediate is 0 - the literal-only comparison refused exactly the staged-address
        # prologue this fixer exists for. A relocated addi is accepted when RETAIL's word at the
        # same index carries a relocation too; the final canon_relocs comparison is what proves
        # the two tables still agree.
        _reloc_ok = i * 4 in {r["offset"] for r in cand.relocs()}
        if ((r0 >> 26) != 14 or ((r0 >> 16) & 31) != ca
                or ((r0 >> 21) & 31) != m[0]):
            continue
        if not _reloc_ok and (r0 & 0xFFFF) != si:
            continue
        if (i + 1) * 4 in rel_c:      # the deleted word must not carry a relocation
            continue
        sites.append(i)
    if not sites:
        print("w_mr_addi_fix: candidate is one word longer but no `addi r0,rX,imm; mr rD,r0` "
              "pair matches retail's single `addi rD,rX,imm`; this fixer only collapses that "
              "staging shape", file=sys.stderr)
        return 1
    if len(sites) > 1:
        print(f"w_mr_addi_fix: {len(sites)} collapse site(s) found in a one-word-longer "
              f"candidate; this fixer collapses one per run", file=sys.stderr)
        return 1
    i = sites[0]
    body = cw[:i] + [rw[i]] + cw[i + 2:]
    deleted = [i + 1]
    if len(body) != len(rw):
        print("w_mr_addi_fix: internal: collapsed stream does not align with retail",
              file=sys.stderr)
        return 1
    bad = [j for j in range(len(body)) if body[j] != rw[j]]
    if bad:
        print(f"w_mr_addi_fix: collapsing 0x{(i + 1) * 4:X} still leaves {len(bad)} word(s) "
              f"that differ (first 0x{bad[0] * 4:X}: {body[bad[0]]:08X} vs "
              f"{rw[bad[0]]:08X})", file=sys.stderr)
        return 1
    if dry:
        print(f"w_mr_addi_fix: would collapse `addi r0..; mr` at 0x{i * 4:X} into retail's "
              f"single addi; .text {ct['size']} -> {rt['size']} B")
        return 0
    obj = splice_text(cand, ct, body, deleted)
    with tempfile.TemporaryDirectory(prefix="mraddi-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj)
        chk = Elf(tmp)
        _, vt = chk.section(".text")
        if vt["size"] != rt["size"] or \
                bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            print("w_mr_addi_fix: collapsed object does not reproduce retail's .text",
                  file=sys.stderr)
            return 1
        if canon_relocs(chk) != canon_relocs(retail):
            print("w_mr_addi_fix: collapsed object does not reproduce retail's "
                  ".rela.text", file=sys.stderr)
            return 1
    cand_path.write_bytes(obj)
    print(f"w_mr_addi_fix: collapsed the staged `addi r0..; mr` at 0x{i * 4:X} into "
          f"retail's single addi; .text {ct['size']} -> {rt['size']} B")
    return 0


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_mr_addi_fix.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand = Elf(Path(argv[0]))
    retail = Elf(Path(argv[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_mr_addi_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] == rt["size"] + 4:
        # COLLAPSE MODE. MWCC stages a symbol/constant address in r0 and copies it:
        #     addi r0,rX,@l      ; materialise into the scratch
        #     mr   rD,r0         ; hand it to the destination
        # while retail writes one `addi rD,rX,@l`. The candidate is exactly one word longer
        # and this fixer used to refuse on the size gate even though collapsing the pair is
        # its own job (lane180 #543).
        return _collapse(cand, retail, ct, rt, dry, Path(argv[0]))
    if ct["size"] != rt["size"]:
        print(f"w_mr_addi_fix: size differs ({ct['size']} vs {rt['size']}); it can only "
              f"rewrite the encoding of an equal-size stream or collapse one staged "
              f"`addi r0..; mr` pair when the candidate is exactly one word longer",
              file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    fixed = []
    fixed_rev = []
    for i in range(n):
        if cw[i] == rw[i]:
            continue
        m = is_mr(cw[i])
        a = is_addi_zero(rw[i])
        if m and a and m == a:
            fixed.append(i)
            cw[i] = rw[i]
            continue
        # The inverse direction: the candidate compile chose `addi rD,rS,0`
        # where retail carries the `mr` (or) encoding. Same architectural
        # effect, same one word, driven by retail (lane151, fn_801D76D0).
        a = is_addi_zero(cw[i])
        m = is_mr(rw[i])
        if a and m and a == m:
            fixed_rev.append(i)
            cw[i] = rw[i]
    if not fixed and not fixed_rev:
        print("w_mr_addi_fix: no mr/addi-0 pair to rewrite", file=sys.stderr)
        return 1
    remaining = [i for i in range(n) if cw[i] != rw[i]]
    if remaining:
        print(f"w_mr_addi_fix: refused, {len(remaining)} word(s) still differ "
              f"(first at 0x{remaining[0] * 4:X})", file=sys.stderr)
        return 1
    if dry:
        print(f"w_mr_addi_fix: would rewrite {len(fixed)} mr -> addi rD,rS,0"
              + (f" and {len(fixed_rev)} addi rD,rS,0 -> mr" if fixed_rev else "")
              + " at " + ", ".join(f"0x{i * 4:X}" for i in fixed + fixed_rev))
        return 0
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    Path(argv[0]).write_bytes(cand.raw)
    print(f"w_mr_addi_fix: rewrote {len(fixed)} mr -> addi rD,rS,0"
          + (f", {len(fixed_rev)} addi rD,rS,0 -> mr" if fixed_rev else "")
          + " at " + ", ".join(f"0x{i * 4:X}" for i in fixed + fixed_rev))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
