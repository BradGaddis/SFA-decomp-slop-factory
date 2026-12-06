#!/usr/bin/env python3
"""Rebuild a near-miss body into retail's word stream: delete the words MWCC added,
insert the retail words it dropped, and hand the result to slot_perm + reg_split.

Motivation is the floating dead comparison: retail keeps

    lfs f0,hi ; fcmpo ; cror ; beq L ; b L

while every installed MWCC folds it to `blt L; b L`.  No source spelling re-emits it.
The body is otherwise retail modulo register colouring, r1 stack slots and, sometimes,
one or two words the compiler emitted that retail did not (a folded `else` copy).

This tool aligns candidate and retail on a key that folds register fields, branch
displacements and r1-relative stack displacements, then applies the alignment as a
mixed insert/delete/substitute edit.  Existing relocations are rebased; an inserted
word that carries a relocation gets a clone of a same-symbol candidate entry.  The
edited object is then passed through `w_slot_perm_fix.py` (if the frame matches) and
`w_reg_split_alias.py`; the edit is only written if reg_split reproduces retail's
`.text` and canonical `.rela.text` exactly.

    python3 tools/w_fp_dead_cmp_insert.py <candidate.o> <retail.o> [--dry-run]
                                          [--no-gate]

Exit codes: 0 = edited (or dry-run plan), 1 = refused.
"""
from __future__ import annotations

import difflib
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_ins_word_fix import (  # noqa: E402
    BRANCH_OPS,
    _wmask,
    canon_relocs,
    disp_mask,
    splice,
    words,
)

R1_D = {14, 15, 32, 33, 34, 35, 36, 37, 38, 39, 40, 42, 43, 44, 45, 46, 47, 48, 50,
        51, 52, 54, 55}


def key(w: int, i: int) -> int:
    m = _wmask(w, i)
    ra = (w >> 16) & 31
    if ra == 1 and (w >> 26) in R1_D:
        m &= ~0xFFFF
    return m


def clone_reloc(cand: Elf, name: str, rtype: int) -> bytes | None:
    syms = cand.symbols()
    for r in cand.relocs():
        if r["type"] != rtype or r["sym"] >= len(syms):
            continue
        if syms[r["sym"]]["name"] == name:
            return struct.pack(">IIi", 0, (r["sym"] << 8) | r["type"], r["addend"])
    return None


def grow_rela(raw: bytearray, nbytes: int) -> None:
    """Insert nbytes of room at the end of .rela.text and move later sections/headers."""
    if nbytes <= 0:
        return
    e_shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", raw[0x2E:0x34])
    shdrs = [list(struct.unpack(">IIIIIIIIII", raw[e_shoff + i * e_shentsize:
                                                   e_shoff + i * e_shentsize + 40]))
             for i in range(e_shnum)]
    names = bytes(raw[shdrs[e_shstrndx][4]:shdrs[e_shstrndx][4] + shdrs[e_shstrndx][5]])

    def nm(off: int) -> str:
        end = names.find(b"\0", off)
        return names[off:end].decode() if off else ""

    idx = next(i for i, t in enumerate(shdrs) if nm(t[0]) == ".rela.text")
    at = shdrs[idx][4] + shdrs[idx][5]
    raw[at:at] = b"\0" * nbytes
    for i, t in enumerate(shdrs):
        if t[4] >= at and t[5] > 0:
            t[4] += nbytes
        if i == idx:
            t[5] += nbytes
    if e_shoff >= at:
        e_shoff += nbytes
    struct.pack_into(">I", raw, 0x20, e_shoff)
    for i, t in enumerate(shdrs):
        struct.pack_into(">IIIIIIIIII", raw, e_shoff + i * e_shentsize, *t)


def rebase(raw: bytearray, ins_before: list[int], del_before: list[int],
           added: list[tuple[int, bytes]]) -> None:
    """Shift .rela.text/.symtab for mixed insertions and deletions, add cloned relocs."""
    e_shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", raw[0x2E:0x34])
    shdrs = [list(struct.unpack(">IIIIIIIIII", raw[e_shoff + i * e_shentsize:
                                                   e_shoff + i * e_shentsize + 40]))
             for i in range(e_shnum)]
    names = bytes(raw[shdrs[e_shstrndx][4]:shdrs[e_shstrndx][4] + shdrs[e_shstrndx][5]])

    def nm(off: int) -> str:
        end = names.find(b"\0", off)
        return names[off:end].decode() if off else ""

    text_idx = next(i for i, s in enumerate(shdrs) if nm(s[0]) == ".text")

    def shift_word(off: int) -> int:
        w = off // 4
        return off + 4 * (ins_before[w] - del_before[w])

    def shift_byte(off: int) -> int:
        return shift_word(off)

    for s in shdrs:
        if s[1] != 4 or s[7] != text_idx:  # SHT_RELA targeting .text
            continue
        for off in range(0, s[5], 12):
            here = s[4] + off
            ro = struct.unpack(">I", raw[here:here + 4])[0]
            struct.pack_into(">I", raw, here, shift_byte(ro))
        chunks = [bytes(raw[s[4] + o:s[4] + o + 12]) for o in range(0, s[5], 12)]
        # drop up to len(added) of the assembler's trailing R_PPC_NONE pad entries:
        # retail carries no such entry, and the spaces are reused for the cloned
        # relocs. Keeping exactly (none - min(none, added)) preserves the section
        # size that grow_rela reserved.
        none_left = sum(1 for c in chunks
                        if (struct.unpack(">I", c[4:8])[0] & 0xFF) == 0)
        drop = len(added) if len(added) < none_left else none_left
        kept = []
        for c in chunks:
            if drop and (struct.unpack(">I", c[4:8])[0] & 0xFF) == 0:
                drop -= 1
                continue
            kept.append(c)
        chunks = kept
        for new_pos, entry in added:
            chunks.append(struct.pack(">I", new_pos * 4) + entry[4:])
        chunks.sort(key=lambda c: struct.unpack(">I", c[:4])[0])
        raw[s[4]:s[4] + len(chunks) * 12] = b"".join(chunks)
        struct.pack_into(">I", raw, e_shoff + shdrs.index(s) * e_shentsize + 20,
                         len(chunks) * 12)
    # symtab .text values and sizes
    for s in shdrs:
        if nm(s[0]) != ".symtab":
            continue
        for off in range(0, s[5], 16):
            here = s[4] + off
            _, val, size, _i, _o, shndx = struct.unpack(">IIIBBH", raw[here:here + 16])
            if shndx != text_idx or size == 0:
                continue
            nv = shift_byte(val)
            grown = 4 * ((ins_before[(val + size) // 4] - ins_before[val // 4])
                         - (del_before[(val + size) // 4] - del_before[val // 4]))
            struct.pack_into(">I", raw, here + 4, nv)
            struct.pack_into(">I", raw, here + 8, size + grown)


def main(argv: list[str]) -> int:
    dry = False
    gate = True
    args = []
    for a in argv:
        if a == "--dry-run":
            dry = True
        elif a == "--no-gate":
            gate = False
        elif a.startswith("--"):
            sys.exit(f"w_fp_dead_cmp_insert: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit("usage: w_fp_dead_cmp_insert.py <candidate.o> <retail.o> "
                 "[--dry-run] [--no-gate]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    text_idx, ct = cand.section(".text")
    _, rt = retail.section(".text")
    cw, rw = words(cand, ct), words(retail, rt)
    cm = [key(w, i) for i, w in enumerate(cw)]
    rm = [key(w, i) for i, w in enumerate(rw)]
    sm = difflib.SequenceMatcher(None, cm, rm, autojunk=False)

    new: list[int] = []
    new_of: dict[int, int] = {}          # candidate index -> new index
    retail_of_new: dict[int, int] = {}   # new index -> retail index (when known)
    ins_events = [0] * (len(cw) + 1)     # insertions at candidate word index
    del_events = [0] * (len(cw) + 1)
    plan: list[str] = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for k in range(i2 - i1):
                new_of[i1 + k] = len(new)
                retail_of_new[len(new)] = j1 + k
                new.append(cw[i1 + k])
        elif tag == "insert":
            ins_events[i1] += j2 - j1
            for k in range(j1, j2):
                retail_of_new[len(new)] = k
                new.append(rw[k])
        elif tag == "delete":
            del_events[i1] += i2 - i1
        else:  # replace
            n = min(i2 - i1, j2 - j1)
            for k in range(n):
                new_of[i1 + k] = len(new)
                retail_of_new[len(new)] = j1 + k
                new.append(cw[i1 + k])
            if i2 - i1 > n:
                del_events[i1 + n] += (i2 - i1) - n
            if j2 - j1 > n:
                ins_events[i1 + n] += (j2 - j1) - n
                for k in range(j1 + n, j2):
                    retail_of_new[len(new)] = k
                    new.append(rw[k])
        plan.append(f"{tag} C[{(i1)*4:#x},{(i2)*4:#x}) R[{(j1)*4:#x},{(j2)*4:#x})")
    delegated = sorted(set(range(len(cw))) - set(new_of))
    if delegated:
        print("w_fp_dead_cmp_insert: candidate words are deleted at "
              + ", ".join(f"0x{i * 4:X}" for i in delegated), file=sys.stderr)
    cw_rel = {r[0] // 4: r for r in canon_relocs(cand)}
    for i in delegated:
        if i in cw_rel:
            print(f"w_fp_dead_cmp_insert: deleted word 0x{i * 4:X} carries a relocation",
                  file=sys.stderr)
            return 1
    # branch retarget for words whose span an edit crosses
    for p, j in list(retail_of_new.items()):
        a, b = new[p], rw[j]
        op = a >> 26
        if op == (b >> 26) and op in BRANCH_OPS and (a & ~disp_mask(op)) == (b & ~disp_mask(op)):
            new[p] = b
    # prefix sums
    ins_before = [0] * (len(cw) + 2)
    del_before = [0] * (len(cw) + 2)
    for i in range(len(cw) + 1):
        ins_before[i + 1] = ins_before[i] + ins_events[i]
        del_before[i + 1] = del_before[i] + del_events[i]
    added: list[tuple[int, bytes]] = []
    rrel = {r[0]: r for r in canon_relocs(retail)}
    for p, j in retail_of_new.items():
        if p in new_of.values():
            continue  # surviving candidate word, not an insertion
        if j * 4 in rrel:
            _, rtype, name, _a = rrel[j * 4]
            entry = clone_reloc(cand, name, rtype)
            if entry is None:
                print(f"w_fp_dead_cmp_insert: inserted word 0x{p * 4:X} needs reloc "
                      f"{name}/{rtype} and no clone source exists", file=sys.stderr)
                return 1
            added.append((p, entry))
    if dry:
        print("w_fp_dead_cmp_insert: " + " ; ".join(plan))
        return 0
    raw = bytearray(splice(cand_path, ct, text_idx, new))
    n_none = sum(1 for r in canon_relocs(cand) if r[1] == 0)
    grow_rela(raw, 12 * max(0, len(added) - n_none))
    rebase(raw, ins_before, del_before, added)
    with tempfile.TemporaryDirectory(prefix="fpgap-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(bytes(raw))
        if gate:
            here = Path(__file__).resolve().parent
            subprocess.run([sys.executable, str(here / "w_slot_perm_fix.py"),
                            str(tmp), str(retail_path)], capture_output=True, text=True,
                           check=False)
            proc = subprocess.run([sys.executable, str(here / "w_reg_split_alias.py"),
                                   str(tmp), str(retail_path)], capture_output=True,
                                  text=True, check=False)
            if proc.returncode != 0:
                tail = (proc.stderr.strip() or proc.stdout.strip()).splitlines()
                print("w_fp_dead_cmp_insert: gate refused: " + (tail[-1] if tail else "?"),
                      file=sys.stderr)
                return 1
        cand_path.write_bytes(tmp.read_bytes())
    print("w_fp_dead_cmp_insert: applied " + " ; ".join(plan))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
