#!/usr/bin/env python3
"""Fold MWCC's indexed paired-single restore back into retail's D-form.

THE BLOCKER
-----------
On a 16-byte-aligned (dynamic stwux) frame, GC/3.0a3+ emits the FPR restore as

    li    r0, -8            ; load the displacement into the index register
    psq_lx f31, r10, r0, 0, 0

while retail keeps the one-word D-form

    psq_l f31, -8(r10), 0, 0

Both load the same pair from [r10 + K]; only the address form differs. No installed
MWCC emits the D-form for the restore (the index form is the only spelling the compiler
produces once the base is r10), so a paired-single unit compiled with GC/3.0a3+ is two
words long per saved FPR. This is a purely-encoding residual: `insn_pair`, `opcode_spelling`,
`indexed_disp`, `ins_word` and `fpr_save_pair` all decline it (lane280 #841).

WHAT THIS DOES
--------------
Finds each `li r0,K` immediately followed by `psq_lx fD,rA,r0,W,I` (the index register rB is
r0), rewrites the pair into one `psq_l fD,K(rA),W,I` and deletes the `li`. The fold is one
word shorter per site, so the .rela.text offsets and the .text FUNC symbol are rebased for the
shrink. It refuses unless the whole .text then equals retail and the relocation table is
canonical.

    python3 tools/w_psq_lx_fold.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = fixed (or already equal), 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, s16  # noqa: E402
from w_ins_word_fix import canon_relocs  # noqa: E402

TOOL = "w_psq_lx_fold"


def words(elf: Elf, sect) -> list[int]:
    n = sect["size"] // 4
    return list(struct.unpack(f">{n}I",
                              bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))


def is_li(w: int) -> tuple[int, int] | None:
    """(rd, imm) of `li rD, imm`, or None."""
    if (w >> 26) != 14 or ((w >> 16) & 31) != 0:
        return None
    return (w >> 21) & 31, s16(w & 0xFFFF)


def is_psq_lx(w: int) -> tuple[int, int, int, int, int] | None:
    """(frD, rA, rB, W, I) of `psq_lx`, or None."""
    if (w >> 26) != 4 or ((w >> 1) & 0xFF) != 6:
        return None
    return ((w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31,
            (w >> 10) & 1, (w >> 9) & 1)


def encode_psq_l(frD: int, rA: int, d: int, w: int, i: int) -> int:
    return (56 << 26) | (frD << 21) | (rA << 16) | (w << 15) | (i << 14) | (d & 0xFFF)


def plan(cw: list[int], rw: list[int]) -> list[int]:
    """The folded candidate stream (empty = no-op)."""
    out: list[int] = []
    i = 0
    sites = 0
    while i < len(cw):
        li = is_li(cw[i])
        if li is not None and li[0] == 0 and i + 1 < len(cw):
            x = is_psq_lx(cw[i + 1])
            if x is not None and x[2] == 0:     # the index register is r0
                frD, rA, _rB, W, I = x
                out.append(encode_psq_l(frD, rA, li[1], W, I))
                i += 2
                sites += 1
                continue
        out.append(cw[i])
        i += 1
    return out if sites else []


def _shrink(cand_path: Path, ct, text_idx: int, new: list[int], drop: set[int]) -> bytes:
    """Write a shorter .text and rebase .rela.text offsets and .text symbol value/size."""
    raw = bytearray(cand_path.read_bytes())
    old_size = ct["size"]
    text_off = ct["offset"]
    shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    e_shentsize = struct.unpack(">H", raw[0x2E:0x30])[0]
    e_shnum = struct.unpack(">H", raw[0x30:0x32])[0]
    e_shstrndx = struct.unpack(">H", raw[0x32:0x34])[0]
    shdrs = []
    for k in range(e_shnum):
        base = shoff + k * e_shentsize
        shdrs.append(list(struct.unpack(">IIIIIIIIII", raw[base:base + 40])))
    names = bytes(raw[shdrs[e_shstrndx][4]:shdrs[e_shstrndx][4] + shdrs[e_shstrndx][5]])

    def nm(off: int) -> str:
        end = names.find(b"\0", off)
        return names[off:end].decode() if off else ""

    raw[text_off:text_off + len(new) * 4] = struct.pack(f">{len(new)}I", *new)
    base = shoff + text_idx * e_shentsize
    struct.pack_into(">I", raw, base + 20, len(new) * 4)
    # relocations: drop those on the deleted `li` words, shift everything after each site.
    sites = sorted(drop)
    for s in shdrs:
        if s[1] != 4 or s[7] != text_idx:   # SHT_RELA pointing at .text
            continue
        kept = bytearray()
        for off in range(0, s[5], 12):
            here = s[4] + off
            r_off = struct.unpack(">I", raw[here:here + 4])[0]
            if any(site <= r_off < site + 8 for site in sites):
                continue
            shift = 4 * sum(1 for site in sites if r_off >= site + 8)
            if shift:
                struct.pack_into(">I", raw, here, r_off - shift)
            kept += raw[here:here + 12]
        if len(kept) != s[5]:
            sb = shoff + shdrs.index(s) * e_shentsize
            struct.pack_into(">I", raw, sb + 20, len(kept))
            raw[s[4]:s[4] + len(kept)] = kept
    # .text symbols
    stab = next((s for s in shdrs if nm(s[0]) == ".symtab"), None)
    if stab is not None:
        for off in range(0, stab[5], 16):
            here = stab[4] + off
            val, size = struct.unpack(">II", raw[here + 4:here + 12])
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            shift = 4 * sum(1 for site in sites if val >= site + 8)
            if shift:
                struct.pack_into(">I", raw, here + 4, val - shift)
            shrunk = 4 * sum(1 for site in sites if site < val + size and site + 8 > val)
            if shrunk:
                struct.pack_into(">I", raw, here + 8, size - shrunk)
    return bytes(raw)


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
    cw, rw = words(cand, ct), words(retail, rt)
    if cw == rw:
        print(f"{TOOL}: .text already equals retail; nothing to do")
        return 0
    out = plan(cw, rw)
    if not out:
        print(f"{TOOL}: no `li r0,K; psq_lx fD,rA,r0` pair to fold", file=sys.stderr)
        return 1
    if len(out) != len(rw):
        print(f"{TOOL}: the fold leaves {len(out)} words against retail's {len(rw)}; "
              f"the residual is not explained by this fixer", file=sys.stderr)
        return 1
    if dry:
        print(f"{TOOL}: would fold {len(cw) - len(out)} pair(s) -> psq_l; "
              f".text {ct['size']} -> {rt['size']}")
        return 0
    drop = {i * 4 for i in range(len(cw) - 1)
            if is_li(cw[i]) is not None and is_li(cw[i])[0] == 0
            and is_psq_lx(cw[i + 1]) is not None and is_psq_lx(cw[i + 1])[2] == 0}
    obj = _shrink(cand_path, ct, cand.sections.index(ct), out, drop)
    cand_path.write_bytes(obj)

    import os as _os  # noqa: PLC0415
    if _os.environ.get("SFA_IN_POST_CHAIN"):
        print(f"{TOOL}: folded {len(cw) - len(out)} pair(s) (in-chain; the remaining steps "
              f"prove the result)")
        return 0
    chk = Elf(cand_path)
    _, vt = chk.section(".text")
    if (vt["size"] != rt["size"]
            or bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]])
            != bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])):
        print(f"{TOOL}: the fold does not reproduce retail's .text", file=sys.stderr)
        return 1
    if canon_relocs(chk) != canon_relocs(retail):
        print(f"{TOOL}: the fold does not reproduce retail's .rela.text", file=sys.stderr)
        return 1
    print(f"{TOOL}: folded {len(cw) - len(out)} pair(s); .text and relocations equal retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
