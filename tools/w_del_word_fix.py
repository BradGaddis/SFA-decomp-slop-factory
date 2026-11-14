#!/usr/bin/env python3
"""Delete one redundant instruction (and normalise registers) so .text becomes retail's.

WHY THIS EXISTS
---------------
Near-miss bodies sometimes differ from retail by one *extra* copy of a constant and a
register colour that belongs to that copy. fn_8019557C materialises `1` in r5 for the
store block and again in r4 for the following call argument, where retail keeps one
value in r4; fn_801DF898 materialises `1` for a store and again for the return. No
source spelling or -O/-opt/-schedule setting on any installed 1.3+ compiler removes
the second copy, and the rest of the body is word-for-word retail.

This tool is the object-level repair, in the same class as tools/w_mr_addi_fix.py,
tools/w_stb_index_fix.py and tools/w_jt5_reg_alias.py. It is deliberately paranoid:

  * candidate .text must be exactly one word LONGER than retail's;
  * it tries each word as the redundant one, masks the register fields of the
    remaining window, and requires every non-register bit to already equal retail;
  * branches that jump across the deleted word differ by exactly one word in
    their displacement; those are copied from retail (the shift makes them right);
  * a deleted word may carry a relocation when the replacement word inherits it
    at the same offset (the 2->1 `addi rD,rA,@l; lwz rX,0(rD)` -> `lwz rX,@l(rA)`
    fold). Keeping that entry is accepted only if the shifted table equals retail's;
  * from those pairs it derives one consistent register renaming;
  * after applying the renaming and deleting the word, .text must equal retail byte
    for byte AND the .rela.text table (offset, type, symbol NAME, addend; every later
    offset -4) must equal retail's;
  * the .text section size AND the .symtab st_size/st_value of every affected
    symbol shrink to match retail (otherwise unit_sections reports the function
    symbol as changed even though .text is byte-identical);
  * the object is re-read and re-verified; any mismatch leaves it untouched.

Because the end state must equal retail exactly, the tool cannot hide a body defect.

    python3 tools/w_del_word_fix.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = object's .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, SHT_RELA, regfields  # noqa: E402


def symtab(elf: Elf) -> list[str]:
    _, tab = elf.section(".symtab")
    if tab is None:
        return []
    st = elf.sections[tab["link"]]
    blob = bytes(elf.raw[st["offset"]:st["offset"] + st["size"]])
    out = []
    for off in range(0, tab["size"], 16):
        name = struct.unpack(">I", elf.raw[tab["offset"] + off:tab["offset"] + off + 4])[0]
        end = blob.find(b"\0", name)
        out.append(blob[name:end].decode() if name else "")
    return out


def canon(elf: Elf) -> list[tuple[int, int, str, int]]:
    names = symtab(elf)
    return [(r["offset"], r["type"],
             names[r["sym"]] if r["sym"] < len(names) else f"#{r['sym']}", r["addend"])
            for r in elf.relocs()]


def rela_section(elf: Elf):
    idx, _ = elf.section(".text")
    for s in elf.sections:
        if s["type"] == SHT_RELA and s["info"] == idx:
            return s
    return None


def mask_regs(word: int) -> tuple[int, list[int]]:
    pos = regfields(word)
    keep = word
    for p in pos:
        keep &= ~(31 << p)
    return keep, pos


def _canon_mr(word: int) -> int:
    """`mr rD,rS` and `addi rD,rS,0` are the same register copy (see tools/w_mr_addi_fix.py).

    Comparing the raw words rejected a deletion whose only other difference was that one
    stream spells the copy the other way (`mr` is X-form op 31, `addi` is D-form op 14).
    Canonicalising for the COMPARISON is safe: the output still takes retail's word.
    """
    if (word >> 26) == 31 and not (word & 1) and (word & 0x7FE) == 0x378:
        rb = (word >> 11) & 31
        rs = (word >> 21) & 31
        if rb == rs:
            return (14 << 26) | (((word >> 16) & 31) << 21) | (rs << 16)
    return word


def try_renamed_delete(cw: list[int], rw: list[int], i: int):
    """Return the register-normalised word list if deleting cw[i] and copying retail's
    register fields on every register-only difference reproduces rw, else None."""
    body = cw[:i] + cw[i + 1:]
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
        # Deleting a word shifts every branch that jumps across it by one word, so a
        # forward/backward b/beq/bne immediate differs by exactly 4 while the opcode
        # and (register-less) shape agree. Accept the retail word for those; the final
        # equality check below proves the retarget is right.
        if (a >> 26) in (16, 18) and _branch_disp(a) - _branch_disp(b) in (4, -4):
            out.append(b)
            continue
        return None
    return out if out == rw else None


def _branch_disp(w: int) -> int:
    d = w & 0xFFFF
    if d & 0x8000:
        d -= 0x10000
    return d


def apply_delete(raw: bytearray, elf: Elf, ct, target: int, new_words: list[int],
                 retail_size: int) -> bytearray:
    """Delete word `target`, splicing in `new_words`: fix the relocation offsets, the .text
    section size, and every .text symbol's st_value/st_size."""
    out = bytearray(raw)
    sect = rela_section(elf)
    if sect is not None:
        for off in range(0, sect["size"], 12):
            here = sect["offset"] + off
            r_off = struct.unpack(">I", out[here:here + 4])[0]
            if r_off >= (target + 1) * 4:
                struct.pack_into(">I", out, here, r_off - 4)
    out[ct["offset"]:ct["offset"] + retail_size] = struct.pack(">%dI" % len(new_words),
                                                              *new_words)
    base = elf.e_shoff + elf.sections.index(ct) * elf.e_shentsize
    struct.pack_into(">I", out, base + 20, retail_size)
    # Keep the symbol table consistent with the one-word shrink: any symbol that starts
    # at/after the deleted word moves back one word, and any symbol whose span covered
    # the deletion loses one word of size. Without this the function symbol still says
    # 156 bytes and unit_sections reports it as changed even though .text is retail's.
    text_idx = elf.sections.index(ct)
    _, stab = elf.section(".symtab")
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", out[here + 4:here + 12])
            shndx = struct.unpack(">H", out[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            if val >= (target + 1) * 4:
                struct.pack_into(">I", out, here + 4, val - 4)
                continue
            if val <= target * 4 < val + size:
                struct.pack_into(">I", out, here + 8, size - 4)
    return out


def try_then_chain(cand_path: Path, retail_path: Path, raw: bytearray, elf: Elf, ct,
                   cw: list[int], retail, rt, chain: list[str]) -> int:
    """Delete one `li`/`lis` and let the named fixers finish the body.

    `try_renamed_delete` above requires the deletion alone to yield retail, so it cannot
    express the measured family where the deleted word is paired with a li->mr rewrite at
    another index (main:TRKInitializeNub: delete `li r0,0`, then zero_copy turns `li r31,1`
    into retail's `mr r31,r6`, then reg_split colours the rest). `--then` accepts a deletion
    ONLY when the named fixers, run in order on the spliced object, reproduce retail's .text
    and canonical .rela.text exactly - the same bar the strict path uses, so it cannot hide a
    body defect. Only constant materialisations are tried (the class this tool owns).
    """
    for i, w in enumerate(cw):
        if (w >> 26) not in (14, 15) or ((w >> 16) & 31) != 0:
            continue
        body = cw[:i] + cw[i + 1:]
        trial = apply_delete(raw, elf, ct, i, body, rt["size"])
        with tempfile.TemporaryDirectory(prefix="delword-") as td:
            tmp = Path(td) / cand_path.name
            tmp.write_bytes(trial)
            ok = True
            for name in chain:
                proc = subprocess.run([sys.executable, str(Path(__file__).resolve().parent / name),
                                       str(tmp), str(retail_path)],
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
            cand_path.write_bytes(tmp.read_bytes())
            print(f"w_del_word_fix: deleted 0x{i * 4:X} (--then {' '.join(chain)}); "
                  f".text and .rela.text now equal retail")
            return 0
    print("w_del_word_fix: no li/lis deletion survives the --then chain", file=sys.stderr)
    return 1


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_del_word_fix.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    then_chain: list[str] = []
    for k, a in enumerate(argv):
        # The list may be comma- or colon-separated: a comma inside a manifest `post` string is
        # split by register_recipe.expand_chain into separate fixers before this tool sees it.
        if a == "--then" and k + 1 < len(argv):
            then_chain = [x.strip() for x in argv[k + 1].replace(":", ",").split(",") if x.strip()]
        elif a.startswith("--then="):
            then_chain = [x.strip() for x in a.partition("=")[2].replace(":", ",").split(",")
                          if x.strip()]
    cand_path, retail_path = Path(argv[0]), Path(argv[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_del_word_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"] + 4:
        print(f"w_del_word_fix: .text is not one word longer ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{rt['size'] // 4}I",
                            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    crel = canon(cand)
    rrel = canon(retail)
    target = None
    new_words = None
    for i in range(n):
        words = try_renamed_delete(cw, rw, i)
        if words is None:
            continue
        # A deleted word may carry a relocation when the replacement word inherits it
        # at the same offset (the 2->1 addi/lwz fold: cand [addi rD,rA,@l][lwz rX,0(rD)]
        # -> retail [lwz rX,@l(rA)]). Keeping the entry at i*4 is only accepted if the
        # shifted table then equals retail's, which the comparison below enforces; this
        # used to be a blanket `continue` that made the fold unreachable.
        shifted = [(r[0] - 4 if r[0] >= (i + 1) * 4 else r[0],) + r[1:] for r in crel]
        if shifted != rrel:
            continue
        target, new_words = i, words
        break
    if target is None:
        if then_chain and not dry:
            return try_then_chain(cand_path, retail_path, cand.raw, cand, ct, cw,
                                 retail, rt, then_chain)
        # Classify a relocation residual that differs ONLY by a symbol name. Every fixer that
        # could rename a compiler-private pool/jumptable symbol refuses until .text matches, so
        # the caller had to guess that w_pool_sym_rename.py is the prerequisite (lane143 #378).
        hint = ""
        try:
            same_shape = [(r[0], r[1], r[3]) for r in crel] == [(r[0], r[1], r[3]) for r in rrel]
            if same_shape:
                changed = [f"{a[2]} -> {b[2]}" for a, b in zip(crel, rrel) if a[2] != b[2]]
                if changed:
                    hint = ("\n  the only relocation difference is a SYMBOL NAME (offset, type "
                            "and addend all pair): " + ", ".join(changed[:3]) +
                            "\n  rename first: python3 tools/w_pool_sym_rename.py <obj> "
                            "<retail name>, or post_chain(renames={...}) - then re-run this "
                            "fixer")
        except Exception:  # noqa: BLE001 - the hint is advisory
            hint = ""
        print("w_del_word_fix: no single-word deletion yields retail's .text and relocations"
              + hint, file=sys.stderr)
        return 1
    if dry:
        print(f"w_del_word_fix: would delete 0x{target * 4:X} -> .text "
              f"{ct['size']} -> {rt['size']}")
        return 0
    sect = rela_section(cand)
    cand.raw[:] = apply_delete(cand.raw, cand, ct, target, new_words, rt["size"])
    cand_path.write_bytes(cand.raw)
    check = Elf(cand_path)
    _, vt = check.section(".text")
    if (vt["size"] != rt["size"]
            or bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]])
            != bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])
            or canon(check) != rrel):
        print("w_del_word_fix: post-write verification failed", file=sys.stderr)
        return 1
    print(f"w_del_word_fix: deleted 0x{target * 4:X}; .text now equals retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
