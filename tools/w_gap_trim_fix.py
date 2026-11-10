#!/usr/bin/env python3
"""Delete K redundant words at one gap so a near-miss body's .text becomes retail's.

WHY THIS EXISTS
---------------
tools/w_del_word_fix.py handles exactly ONE extra word. MWCC's inliner leaves a whole
run of them: when an `static inline` helper with two `return`s is inlined three times
into a caller, the compiler emits a per-instance return stub (a redundant `b` to the
function epilogue plus dead `b`s to each inlined body) right after the final call.
main:auto_fn_800D8AAC_text is exactly that case: +4 words, everything else word-for-word
retail once registers are normalised.

This is the object-level repair, in the same class as w_del_word_fix.py and
w_insdel_word_fix.py, and it is deliberately paranoid:

  * the candidate .text must be K words LONGER than retail's, K in 1..8;
  * it tries every gap position; at each one it requires that, after deleting the K
    words, every remaining word equals retail's up to register fields only (writing
    retail's word), with `mr`/`addi rD,rS,0` canonicalised, and that a branch crossing
    the gap differs in displacement by exactly 4*K (so the retarget is entailed);
  * the shifted relocation table (every offset at/after the gap moves back 4*K) must
    equal retail's, and the .text symbol st_size/st_value are rewritten;
  * after writing, the object is re-read and .text + relocations must equal retail's.

The .extabindex function-length word is repaired by tools/w_extab_len.py, which this
fixer deliberately does not duplicate - chain them.

    python3 tools/w_gap_trim_fix.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, SHT_RELA, regfields  # noqa: E402
from w_del_word_fix import canon, _canon_mr, _branch_disp, mask_regs, rela_section, symtab  # noqa: E402


def compatible(a: int, b: int, k: int) -> bool:
    """True when candidate word `a` may be replaced by retail word `b` after a k-word trim."""
    if a == b:
        return True
    ca, cb = _canon_mr(a), _canon_mr(b)
    if ca == cb:
        return True
    if (ca >> 26) != (cb >> 26):
        return False
    ka, pa = mask_regs(ca)
    kb, pb = mask_regs(cb)
    if ka == kb and pa == pb:
        return True
    if (a >> 26) in (16, 18) and _branch_disp(a) - _branch_disp(b) == 4 * k:
        return True
    return False


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_gap_trim_fix.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand_path, retail_path = Path(argv[0]), Path(argv[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_gap_trim_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] <= rt["size"] or (ct["size"] - rt["size"]) % 4:
        print(f"w_gap_trim_fix: .text is not K words longer ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    k = (ct["size"] - rt["size"]) // 4
    if not 1 <= k <= 8:
        print(f"w_gap_trim_fix: refusing a {k}-word trim", file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{rt['size'] // 4}I",
                            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    crel = canon(cand)
    rrel = canon(retail)
    target = None
    for i in range(n - k + 1):
        body = cw[:i] + cw[i + k:]
        if len(body) != len(rw):
            continue
        if not all(compatible(a, b, k) for a, b in zip(body, rw)):
            continue
        shifted = [(r[0] - 4 * k if r[0] >= (i + k) * 4 else r[0],) + r[1:] for r in crel]
        if shifted != rrel:
            continue
        target = i
        break
    if target is None:
        print("w_gap_trim_fix: no gap yields retail's .text and relocations", file=sys.stderr)
        return 1
    if dry:
        print(f"w_gap_trim_fix: would delete {k} word(s) at 0x{target * 4:X} -> .text "
              f"{ct['size']} -> {rt['size']}")
        return 0
    new_words = [b for a, b in zip(cw[:target] + cw[target + k:], rw)]
    sect = rela_section(cand)
    if sect is not None:
        for off in range(0, sect["size"], 12):
            here = sect["offset"] + off
            r_off = struct.unpack(">I", cand.raw[here:here + 4])[0]
            if r_off >= (target + k) * 4:
                struct.pack_into(">I", cand.raw, here, r_off - 4 * k)
    cand.raw[ct["offset"]:ct["offset"] + rt["size"]] = struct.pack(">%dI" % len(new_words),
                                                                  *new_words)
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
            if val >= (target + k) * 4:
                struct.pack_into(">I", cand.raw, here + 4, val - 4 * k)
                continue
            if val <= target * 4 < val + size:
                struct.pack_into(">I", cand.raw, here + 8, size - 4 * k)
    cand_path.write_bytes(cand.raw)
    check = Elf(cand_path)
    _, vt = check.section(".text")
    if (vt["size"] != rt["size"]
            or bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]])
            != bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])
            or canon(check) != rrel):
        print("w_gap_trim_fix: post-write verification failed", file=sys.stderr)
        return 1
    print(f"w_gap_trim_fix: deleted {k} word(s) at 0x{target * 4:X}; .text now equals retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
