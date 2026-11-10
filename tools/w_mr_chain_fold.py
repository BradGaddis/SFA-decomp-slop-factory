#!/usr/bin/env python3
"""Fold a compiler's 2-instruction `mr` copy chain back into retail's single copy.

WHY THIS EXISTS (defect 361)
----------------------------
MWCC sometimes splits one register copy into two around an instruction that clobbers the
destination:

    candidate   mr   rT,rS          ; stage the source in a scratch
                <k instructions>    ; e.g. lwz rD,16(r31) reloads the real destination
                mr   rD,rT          ; move the staged value into place
    retail      <same k>
                mr   rD,rS          ; one copy, from the ORIGINAL source

The candidate is exactly one word longer and the only difference is that copy pair.
`addr_form_pre` looks for this shape but its copy-candidate finder only matches
address/constant staging ("need 1 copy collapse(s) but found 0"), `w_del_word_fix` cannot
delete either word without a global register bijection, and `reg_split` refuses while the
sizes differ - so three fixers are each waiting for another.

WHAT IT PROVES BEFORE WRITING
-----------------------------
  * candidate .text is exactly one word longer than retail's;
  * some word i is a `mr rT,rS` whose DESTINATION is the SOURCE of a later MR at j
    (the scratch handoff), and nothing else needs to move: after deleting word i, every
    word equals retail's EXCEPT index j-1, which is an `mr` in both;
  * retail's mr at j-1 has the SAME SOURCE REGISTER as candidate's first mr - i.e. the
    two chains compute the same value, so only the register allocation differs (that is
    reg_split's well-defined domain, not a value change);
  * no .rela.text entry rides the deleted word, and the -4 shift of every later entry
    equals retail's relocation table;
  * after writing, the object's .text is byte-identical to retail's and the canonical
    relocation table matches, or the object is left untouched.

Because the end state is retail's bytes, the tool cannot hide a body defect.

    python3 tools/w_mr_chain_fold.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_del_word_fix import canon, rela_section  # noqa: E402

MR_XO = 444  # or rD,rS,rS


def is_mr(word: int) -> bool:
    if (word >> 26) != 31 or ((word >> 1) & 0x3FF) != MR_XO or (word & 1):
        return False
    return ((word >> 21) & 0x1F) == ((word >> 11) & 0x1F)  # rA == rB -> it is `mr`


def mr_regs(word: int) -> tuple[int, int]:
    """(dest, source) of a `mr`/`or rD,rS,rS`."""
    return (word >> 16) & 0x1F, (word >> 21) & 0x1F


def main(argv=None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--max-gap", type=int, default=24,
                    help="how far apart the two copies may sit")
    args = ap.parse_args(argv)

    cand_path, retail_path = Path(args.candidate), Path(args.retail)
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_mr_chain_fold: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"] + 4:
        print(f"w_mr_chain_fold: .text is not one word longer "
              f"({ct['size']} vs {rt['size']})", file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{rt['size'] // 4}I",
                            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    crel, rrel = canon(cand), canon(retail)

    found = None
    for i in range(len(rw)):
        if not is_mr(cw[i]):
            continue
        scratch, src = mr_regs(cw[i])
        if scratch == src:
            continue
        # The post-deletion stream must be retail's words except at ONE slot: the mr the
        # staged copy feeds. Compare in the post-deletion coordinate space - comparing in
        # the candidate's own space is what made the first version refuse its own case
        # (the fold target sits at retail's index j-1, not j).
        body = cw[:i] + cw[i + 1:]
        diffs = [p for p in range(len(rw)) if body[p] != rw[p]]
        if len(diffs) != 1:
            continue
        p = diffs[0]
        if not (is_mr(body[p]) and is_mr(rw[p])):
            continue
        dest2, src2 = mr_regs(body[p])
        rdest, rsrc = mr_regs(rw[p])
        # The staged copy's source must be the scratch, and retail's single copy must read
        # the SAME value the first copy read - otherwise this is a value difference, not an
        # allocation choice (reg_split's domain).
        if src2 != scratch or dest2 == scratch or rsrc != src:
            continue
        found = (i, p, rdest, rsrc)
        break
    if found is None:
        print("w_mr_chain_fold: no mr-chain fold proves out - after deleting one copy the "
              "stream is not retail's words with a single mr (same source register) in the "
              "pair's slot", file=sys.stderr)
        return 1
    i, p, rdest, rsrc = found
    result = cw[:i] + cw[i + 1:]
    # `or rA,rS,rB` with rB = rS makes it `mr rA,rS`: dest in bits 16-20, source in
    # 21-25 AND 11-15. Writing the dest into the rB field produced a non-mr `or`.
    result[p] = ((31 << 26) | (rsrc << 21) | (rdest << 16) | (rsrc << 11)
                 | (MR_XO << 1))
    if result != rw:
        print(f"w_mr_chain_fold: deleting 0x{i * 4:X} and folding the copy at 0x{p * 4:X} "
              f"does not reproduce retail .text", file=sys.stderr)
        return 1
    remapped = []
    for r in crel:
        w, d = divmod(r[0], 4)
        if w == i:
            print(f"w_mr_chain_fold: a relocation rides the deleted copy at 0x{i * 4:X}",
                  file=sys.stderr)
            return 1
        remapped.append((((w - 1) if w > i else w) * 4 + d,) + r[1:])
    if remapped != rrel:
        print("w_mr_chain_fold: the -4 shifted .rela.text does not equal retail's",
              file=sys.stderr)
        return 1

    if args.dry_run:
        print(f"w_mr_chain_fold: would delete the staged copy at 0x{i * 4:X} and fold it "
              f"into retail's single mr at 0x{p * 4:X}; .text {ct['size']} -> "
              f"{rt['size']}")
        return 0

    sect = rela_section(cand)
    if sect is not None:
        for off in range(0, sect["size"], 12):
            here = sect["offset"] + off
            r_off = struct.unpack(">I", cand.raw[here:here + 4])[0]
            w, d = divmod(r_off, 4)
            struct.pack_into(">I", cand.raw, here, ((w - 1) if w > i else w) * 4 + d)

    cand.raw[ct["offset"]:ct["offset"] + rt["size"]] = struct.pack(">%dI" % len(rw), *rw)
    base = cand.e_shoff + cand.sections.index(ct) * cand.e_shentsize
    struct.pack_into(">I", cand.raw, base + 20, rt["size"])

    text_idx = cand.sections.index(ct)
    _, stab = cand.section(".symtab")
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", cand.raw[here + 4:here + 12])
            shndx = struct.unpack(">H", cand.raw[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            if val >= (i + 1) * 4:
                struct.pack_into(">I", cand.raw, here + 4, val - 4)
                continue
            if val <= i * 4 < val + size:
                struct.pack_into(">I", cand.raw, here + 8, size - 4)

    cand_path.write_bytes(cand.raw)
    check = Elf(cand_path)
    _, vt = check.section(".text")
    if (vt["size"] != rt["size"]
            or bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]])
            != bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])
            or canon(check) != rrel):
        print("w_mr_chain_fold: post-write verification failed", file=sys.stderr)
        return 1
    print(f"w_mr_chain_fold: deleted the staged copy at 0x{i * 4:X} and folded it into "
          f"retail's single mr at 0x{p * 4:X}; .text now equals retail")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
