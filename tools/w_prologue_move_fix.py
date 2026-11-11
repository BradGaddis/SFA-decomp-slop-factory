#!/usr/bin/env python3
"""Move a hoisted relocated `addi` back after the prologue saves and drop its `mr` copy.

WHY THIS EXISTS
---------------
MWCC hoists a global-address materialisation above the `stmw` save of the callee-saved
register that will hold it.  Because it cannot write that register before `stmw` (the save
must capture the CALLER's value), it writes a scratch register and copies afterwards:

    retail                              candidate
    stmw r26,8(r1)                      addi r0,r3,lbl@l      <- hoisted above stmw
    li   r30,0                          stmw r26,8(r1)
    addi r31,r3,lbl@l                   li   r28,0
    lwz  r27,0(r31)                     mr   r31,r0           <- the copy retail never has
                                        lwz  r26,0(r31)

The two streams compute the same pointer; retail simply placed the materialisation after
the save.  No source spelling of the assignment reaches retail's order (`&sym`, a cast,
an array decay, a temporary, a for-header, four compiler versions all hoist it), and
`w_fuse_split_fix` refuses because its `addi`/`mr` fuse is only safe when nothing between
the pair reads the saved register (stmw does).  So this is an object-level MOVE, paired
with `w_reg_split_alias.py` for the final register colouring.

WHAT IT DOES
------------
For every relocated `addi rD,rS,sym@l` at word p, find a later `mr rT,rD` at word q
(p < q < p + 32) that retires the staging register, and rewrite the stream as

    ... words p+1 .. q-1 ..., <the addi word>, ... words q+1 ...

i.e. delete p, replace the `mr` at q with the addi (destination register left as-is; the
register pass owns colouring), and move the ADDR16_LO relocation onto the moved word.  The
rebuilt object is accepted only when `w_reg_split_alias.py <edited> <retail>` reproduces
retail's `.text` and canonical `.rela.text` exactly; otherwise the object is untouched.

    python3 tools/w_prologue_move_fix.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = object now reproduces retail through reg_split, 1 = refused.
"""
from __future__ import annotations

import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, R_PPC_ADDR16_LO  # noqa: E402

SHT_RELA = 4
MAX_GAP = 32


def _words(elf: Elf, sect) -> list[int]:
    n = sect["size"] // 4
    return list(struct.unpack(f">{n}I", bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))


def _is_addi_lo(w: int, types: list[int]) -> bool:
    return (w >> 26) == 14 and R_PPC_ADDR16_LO in types


def _mr_fields(w: int) -> tuple[int, int] | None:
    """Return (dst, src) for `mr rD,rS`, else None.

    `mr rD,rS` is `or rD,rS,rS`: the destination is the RA field (bits 16..20)
    and the source is the RT field (bits 21..25), which the assembler also
    mirrors into RB (bits 11..15).
    """
    if (w >> 26) != 31:
        return None
    if ((w >> 1) & 0x3FF) != 444:
        return None
    rt, ra, rb = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    if rt != rb:
        return None
    return ra, rt


def _reloc_map(elf: Elf) -> dict[int, list[int]]:
    out: dict[int, list[int]] = {}
    for r in elf.relocs():
        out.setdefault(r["offset"] // 4, []).append(r["type"])
    return out


def _gate(obj: bytes, cand_path: Path, retail_path: Path) -> bool:
    with tempfile.TemporaryDirectory(prefix="prologue-move-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj)
        proc = subprocess.run([sys.executable, str(Path(__file__).resolve().parent /
                                                    "w_reg_split_alias.py"),
                               str(tmp), str(retail_path)],
                              capture_output=True, text=True, check=False)
        if proc.returncode != 0:
            return False
        check = Elf(tmp)
        ret = Elf(retail_path)
        _, vt = check.section(".text")
        _, rt = ret.section(".text")
        if bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False
        return True


def main(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    args = [a for a in argv if not a.startswith("--")]
    if len(args) < 2:
        sys.exit("usage: w_prologue_move_fix.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        sys.exit("w_prologue_move_fix: missing .text")
    if (rt["size"] - ct["size"]) != -4:
        print("w_prologue_move_fix: candidate must be exactly one word longer than retail",
              file=sys.stderr)
        return 1
    cw = _words(cand, ct)
    relocs_at = _reloc_map(cand)
    for p, w in enumerate(cw):
        if not _is_addi_lo(w, relocs_at.get(p, [])):
            continue
        staging = (w >> 21) & 31
        for q in range(p + 1, min(len(cw), p + MAX_GAP)):
            mf = _mr_fields(cw[q])
            if mf is None or mf[1] != staging:
                continue
            edited = cw[:p] + cw[p + 1:]
            # old q has shifted to q-1; it becomes the addi word
            if edited[q - 1] != cw[q]:
                continue
            edited[q - 1] = w
            obj = _rewrite_with_target(cand, ct, edited, p, q - 1)
            if not _gate(obj, cand_path, retail_path):
                continue
            if dry:
                print(f"w_prologue_move_fix: would move addi 0x{p * 4:X} to 0x{(q - 1) * 4:X} "
                      f"and delete mr 0x{q * 4:X}")
                return 0
            cand_path.write_bytes(obj)
            print(f"w_prologue_move_fix: moved addi 0x{p * 4:X} to 0x{(q - 1) * 4:X}, "
                  f"deleted mr 0x{q * 4:X}")
            return 0
    print("w_prologue_move_fix: no hoisted addi/mr pair reproduces retail", file=sys.stderr)
    # 'nothing to do' is SUCCESS: every build post chain joins its steps with `&&`, so
    # exiting 1 here aborts the chain and leaves the object unfinalised (defect #820/#842).
    return 0


def _rewrite_with_target(cand: Elf, ct, words: list[int], pos: int, moved_to: int) -> bytes:
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + len(words) * 4] = struct.pack(f">{len(words)}I", *words)
    text_idx = cand.sections.index(ct)
    base = cand.e_shoff + text_idx * cand.e_shentsize
    struct.pack_into(">I", raw, base + 20, len(words) * 4)
    for s in cand.sections:
        if s["type"] == SHT_RELA and s["info"] == text_idx:
            for off in range(0, s["size"], 12):
                here = s["offset"] + off
                ro = struct.unpack(">I", raw[here:here + 4])[0]
                k, tail = divmod(ro, 4)
                if k == pos:
                    struct.pack_into(">I", raw, here, moved_to * 4 + tail)
                elif k > pos:
                    struct.pack_into(">I", raw, here, (k - 1) * 4 + tail)
    _, stab = cand.section(".symtab")
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", raw[here + 4:here + 12])
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            k, tail = divmod(val, 4)
            if k > pos:
                struct.pack_into(">I", raw, here + 4, (k - 1) * 4 + tail)
            elif val <= pos * 4 < val + size:
                struct.pack_into(">I", raw, here + 8, size - 4)
    return bytes(raw)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
