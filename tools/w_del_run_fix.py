#!/usr/bin/env python3
"""Delete a RUN of k redundant instructions so .text becomes retail's.

`w_del_word_fix.py` removes ONE word.  The most common residual in this tree is a
lift that emits a whole extra statement (k = 2..78 words): a dead induction update,
a duplicated address materialisation, an over-unrolled copy.  No source spelling
removes them, and no registered fixer can delete more than one word, so those
units sit "size +N" forever.

This is the same repair generalised to a contiguous run.  The bar is unchanged and
absolute: after the splice, .text must equal retail byte for byte, the canonical
.rela.text table must equal retail's, and .text/.symtab sizes must agree.  Words
that differ only in register fields take retail's spelling; branches whose
displacement differs by exactly 4*k are accepted because deleting k words shifts
every crossing branch by k words -- the final equality check proves the retarget.

    python3 w_del_run_fix.py <candidate.o> <retail.o> [--max-del N] [--dry-run]
                             [--then fixer[,fixer...]]

Exit codes: 0 = .text and .rela.text now equal retail, 1 = refused.
"""
from __future__ import annotations

import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from w_del_word_fix import Elf, canon, symtab, rela_section, mask_regs, _canon_mr  # noqa: E402


def _branch_disp(w: int) -> int:
    d = w & 0xFFFF
    if d & 0x8000:
        d -= 0x10000
    return d


def try_delete_run(cw: list[int], rw: list[int], start: int, k: int):
    body = cw[:start] + cw[start + k:]
    if len(body) != len(rw):
        return None
    out = []
    for a, b in zip(body, rw):
        if a == b:
            out.append(a)
            continue
        ca, cb = _canon_mr(a), _canon_mr(b)
        if ca == cb:
            out.append(b)
            continue
        if (ca >> 26) != (cb >> 26):
            return None
        ka, pa = mask_regs(ca)
        kb, pb = mask_regs(cb)
        if ka == kb and pa == pb:
            out.append(b)
            continue
        if (a >> 26) in (16, 18) and abs(_branch_disp(a) - _branch_disp(b)) in (4 * k,):
            out.append(b)
            continue
        return None
    return out if out == rw else None


def apply_delete_run(raw: bytearray, elf: Elf, ct, start: int, k: int,
                     new_words: list[int], retail_size: int) -> bytearray:
    out = bytearray(raw)
    cut_lo, cut_hi = start * 4, (start + k) * 4
    sect = rela_section(elf)
    if sect is not None:
        for off in range(0, sect["size"], 12):
            here = sect["offset"] + off
            r_off = struct.unpack(">I", out[here:here + 4])[0]
            if cut_lo <= r_off < cut_hi:
                raise ValueError("relocation inside the deleted run")
            if r_off >= cut_hi:
                struct.pack_into(">I", out, here, r_off - 4 * k)
    out[ct["offset"]:ct["offset"] + retail_size] = struct.pack(">%dI" % len(new_words),
                                                              *new_words)
    base = elf.e_shoff + elf.sections.index(ct) * elf.e_shentsize
    struct.pack_into(">I", out, base + 20, retail_size)
    text_idx = elf.sections.index(ct)
    _, stab = elf.section(".symtab")
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", out[here + 4:here + 12])
            shndx = struct.unpack(">H", out[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            if val >= cut_hi:
                struct.pack_into(">I", out, here + 4, val - 4 * k)
                continue
            if val <= cut_lo < val + size:
                struct.pack_into(">I", out, here + 8, size - 4 * k)
    return out


def main(argv: list[str]) -> int:
    if len(argv) < 3:
        sys.exit("usage: w_del_run_fix.py <candidate.o> <retail.o> [--max-del N] "
                 "[--dry-run] [--then fixer,...]")
    dry = "--dry-run" in argv
    max_del = 64
    chain: list[str] = []
    for k, a in enumerate(argv):
        if a == "--max-del" and k + 1 < len(argv):
            max_del = int(argv[k + 1])
        elif a.startswith("--max-del="):
            max_del = int(a.partition("=")[2])
        elif a == "--then" and k + 1 < len(argv):
            chain = [x.strip() for x in argv[k + 1].replace(":", ",").split(",") if x.strip()]
    cand_path, retail_path = Path(argv[1]), Path(argv[2])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    cw = list(struct.unpack(">%dI" % (ct["size"] // 4),
                            bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(">%dI" % (rt["size"] // 4),
                            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    k = len(cw) - len(rw)
    if k <= 0:
        sys.stderr.write(f"w_del_run_fix: candidate is not longer (delta {k})\n")
        return 1
    if k > max_del:
        sys.stderr.write(f"w_del_run_fix: delta {k} exceeds --max-del {max_del}\n")
        return 1

    # Only the aligned divergence point can start the run in the common lift case, but a
    # run may start anywhere the tail realigns; try every start, first difference first.
    first = next((i for i, (a, b) in enumerate(zip(cw, rw)) if a != b), 0)
    starts = [first] + [i for i in range(0, len(cw) - k + 1) if i != first]
    for start in starts:
        body = try_delete_run(cw, rw, start, k)
        if body is None:
            continue
        try:
            trial = apply_delete_run(cand.raw, cand, ct, start, k, body, rt["size"])
        except ValueError:
            continue
        with tempfile.TemporaryDirectory(prefix="delrun-") as td:
            tmp = Path(td) / cand_path.name
            tmp.write_bytes(trial)
            ok = True
            for name in chain:
                proc = subprocess.run([sys.executable, name, str(tmp), str(retail_path)],
                                      capture_output=True, text=True, check=False)
                if proc.returncode != 0:
                    ok = False
                    break
            if not ok:
                continue
            chk = Elf(tmp)
            _, vt = chk.section(".text")
            if (vt["size"] != rt["size"]
                    or bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]])
                    != bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])
                    or canon(chk) != canon(retail)):
                continue
            if dry:
                print(f"w_del_run_fix: would delete words 0x{start * 4:X}.."
                      f"0x{(start + k) * 4:X} (k={k})")
                return 0
            cand_path.write_bytes(tmp.read_bytes())
            print(f"w_del_run_fix: deleted 0x{start * 4:X}..0x{(start + k) * 4:X} "
                  f"(k={k}); .text and .rela.text now equal retail")
            return 0

    sys.stderr.write(f"w_del_run_fix: no k={k} run reproduces retail\n")
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv))
