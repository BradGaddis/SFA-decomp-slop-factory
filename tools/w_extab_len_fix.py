#!/usr/bin/env python3
"""Repair `.extabindex` function-length fields after a size-changing fixer.

WHY THIS EXISTS
---------------
`del_word`, `ins_word`, `insdel_word`, `branch_split`, `base_mat`, `stack_subobj` and
`reg_subobj` all edit `.text` after the compiler has written the unwind metadata. They update
`.text` sizes, following section offsets, `.rela.text` offsets and the `.text` symbol
value/size - but **not** the function-length word inside `.extabindex`, which is a literal the
compiler computed from the body it emitted. The result is an object whose `.text` is
byte-identical to retail while a section differs by one data word:

    autocase  main:auto_fn_8009040C_text
      .text        100 == 100  (equal)
      extab          8 ==   8  (equal)
      extabindex    12 != 12   (retail length 0x64, candidate 0x68)

That unit reached "text 100%, relocations equal, every other section equal" and still could
not install. `unit_sections` reports `extabindex: differs` and the drain drops it.

WHAT IT DOES
------------
For each 12-byte `.extabindex` entry `{start, length, extab}` it sets `length` to the size of
the `.text` FUNC symbol whose value equals `start` - the same value retail's entry carries
once the body is correct. It is a data repair derived from the object's own symbol table, not
a guess.

REFUSALS
  * `.text` does not already equal retail's (run the chain first; this tool never hides a
    text difference);
  * no FUNC symbol in `.text` matches an entry's start;
  * after the repair an entry's length still differs from retail's (the body is not the one
    retail compiled, or retail's metadata says something else);
  * retail has no `.extabindex` but the candidate does (a different defect).

    python3 tools/w_extab_len_fix.py <candidate.o> <retail.o> [--dry-run]

Exit 0 = metadata now matches retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

ENTRY = 12


def _sections(elf: Elf) -> dict[str, tuple[int, dict]]:
    out: dict[str, tuple[int, dict]] = {}
    for i, s in enumerate(elf.sections):
        out[s["name"]] = (i, s)
    return out


def _func_symbols(elf: Elf, text_index: int) -> list[tuple[int, int, str]]:
    """(value, size, name) for every FUNC symbol defined in `.text`."""
    idx, tab = elf.section(".symtab")
    if tab is None:
        return []
    st = elf.sections[tab["link"]]
    blob = bytes(elf.raw[st["offset"]:st["offset"] + st["size"]])
    out = []
    for off in range(0, tab["size"], 16):
        name_off, value, size, info, _other, shndx = struct.unpack(
            ">IIIBBH", elf.raw[tab["offset"] + off:tab["offset"] + off + 16])
        if (info & 0xF) != 2 or shndx != text_index:      # STT_FUNC in .text
            continue
        end = blob.find(b"\0", name_off)
        out.append((value, size, blob[name_off:end].decode() if name_off else ""))
    return out


def _extabindex(elf: Elf) -> tuple[dict | None, list[int]]:
    # dtk's split names this section without the dot: `extabindex`, and Table B `.relaextabindex`.
    # Ask for the dotted spelling first, then the bare one.
    _, sec = elf.section(".extabindex")
    if sec is None:
        _, sec = elf.section("extabindex")
    if sec is None:
        return None, []
    entries = []
    for off in range(sec["offset"], sec["offset"] + sec["size"], ENTRY):
        entries.append(off)
    return sec, entries


def _patch_stale_func_sizes(cand: Elf, ret: Elf, cidx: int, ridx: int) -> int:
    """Copy retail's st_size onto a FUNC symbol left stale by a word fixer.

    `.extabindex`'s length is derived from this same symbol, so a stale `st_size`
    makes the length unreachable: `w_sym_size_fix` refuses while extabindex differs
    and this tool used to refuse while the size was stale - a deadlock on
    main:auto_fn_80040028_text.  Only reached when `.text` bytes already equal
    retail's, where retail's size is a fact about the same bytes.
    """
    def funcs(elf: Elf, text_index: int):
        idx, tab = elf.section(".symtab")
        if tab is None:
            return None, []
        st = elf.sections[tab["link"]]
        blob = bytes(elf.raw[st["offset"]:st["offset"] + st["size"]])
        out = []
        for off in range(0, tab["size"], 16):
            name_off, value, size, info, _other, shndx = struct.unpack(
                ">IIIBBH", elf.raw[tab["offset"] + off:tab["offset"] + off + 16])
            if (info & 0xF) != 2 or shndx != text_index:
                continue
            end = blob.find(b"\0", name_off)
            out.append((off, value, size,
                        blob[name_off:end].decode(errors="replace") if name_off else ""))
        return tab, out

    ctab, cf = funcs(cand, cidx)
    _rtab, rf = funcs(ret, ridx)
    if ctab is None:
        return 0
    rmap = {(v, n): s for (_o, v, s, n) in rf}
    patched = 0
    for off, value, size, name in cf:
        target = rmap.get((value, name))
        if target is not None and target != size:
            struct.pack_into(">I", cand.raw, ctab["offset"] + off + 8, target)
            patched += 1
    return patched


def fix(candidate: Path, retail: Path, dry_run: bool = False) -> int:
    cand = Elf(candidate)
    ret = Elf(retail)
    _, ctext = cand.section(".text")
    _, rtext = ret.section(".text")
    if ctext is None or rtext is None:
        print("extab_len: a missing .text section", file=sys.stderr)
        return 1
    cbytes = bytes(cand.raw[ctext["offset"]:ctext["offset"] + ctext["size"]])
    rbytes = bytes(ret.raw[rtext["offset"]:rtext["offset"] + rtext["size"]])
    if cbytes != rbytes:
        # Equal sizes with different bytes reported "608 vs 608 B", which reads as a no-op bug
        # and cost a lane a re-measure (lane102 #208). Name the fact that is true.
        if len(cbytes) == len(rbytes):
            where = next((i for i in range(0, len(cbytes), 4)
                          if cbytes[i:i + 4] != rbytes[i:i + 4]), 0)
            print(f"extab_len: refusing, .text CONTENT differs at 0x{where:X} "
                  f"(both {len(cbytes)} B) - run the chain that makes .text equal first",
                  file=sys.stderr)
        else:
            print(f"extab_len: refusing, .text size differs ({len(cbytes)} vs "
                  f"{len(rbytes)} B) - run the chain that makes .text equal first",
                  file=sys.stderr)
        return 1
    cidx, _ = cand.section(".text")
    ridx, _ = ret.section(".text")
    stale = _patch_stale_func_sizes(cand, ret, cidx, ridx)
    if stale:
        print(f"extab_len: repaired {stale} stale FUNC symbol size(s) from retail")
    csec, centries = _extabindex(cand)
    rsec, rentries = _extabindex(ret)
    if csec is None and rsec is None:
        if stale and not dry_run:
            candidate.write_bytes(bytes(cand.raw))
        print("extab_len: neither object carries .extabindex; nothing to do")
        return 0
    if csec is None or rsec is None:
        print("extab_len: refusing, only one object carries .extabindex", file=sys.stderr)
        return 1
    syms = _func_symbols(cand, cidx)
    changed = 0
    for off in centries:
        start = struct.unpack(">I", cand.raw[off:off + 4])[0]
        match = [s for s in syms if s[0] == start]
        if not match:
            print(f"extab_len: refusing, no FUNC symbol in .text starts at {start:#x}",
                  file=sys.stderr)
            return 1
        size = match[0][1]
        cur = struct.unpack(">I", cand.raw[off + 4:off + 8])[0]
        if cur != size:
            changed += 1
            if not dry_run:
                struct.pack_into(">I", cand.raw, off + 4, size)
    if (changed or stale) and not dry_run:
        candidate.write_bytes(bytes(cand.raw))
    # Gate on retail's own metadata: the repaired entries must now read the same.
    mismatched = []
    for coff, roff in zip(centries, rentries):
        if cand.raw[coff:coff + 4] != ret.raw[roff:roff + 4]:
            mismatched.append(("start", coff))
        if cand.raw[coff + 4:coff + 8] != ret.raw[roff + 4:roff + 8]:
            mismatched.append(("length", coff))
    if mismatched:
        print(f"extab_len: refusing, {len(mismatched)} field(s) still differ from retail: "
              + ", ".join(f"{k}@{o:#x}" for k, o in mismatched[:4]), file=sys.stderr)
        return 1
    print(f"extab_len: {'would update' if dry_run else 'updated'} {changed} "
          f"function-length field(s); metadata matches retail")
    return 0


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    if len(args) != 2:
        print(__doc__.strip().splitlines()[-1], file=sys.stderr)
        return 2
    return fix(Path(args[0]), Path(args[1]), dry_run="--dry-run" in argv)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
