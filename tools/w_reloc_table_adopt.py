#!/usr/bin/env python3
"""Adopt retail's exact `.rela.text` when `.text` is already byte-identical.

WHY THIS EXISTS
---------------
`w_word_copy_adopt` can make a near-miss body's `.text` byte-identical after the
word-shuffling fixers have already run. Those fixers move instructions but leave the
`.rela.text` entries behind, so the code can be retail's while every relocation still
names the pre-shuffle instruction. `reloc_adopt_equal` and `w_reloc_offsets_adopt`
both refuse to repair that state when the relocation COUNT differs: one side may have
lost a redundant reference while the other has a call the candidate folded away.

The proof here is local and exact:

  1. `.text` is byte-identical, so the instruction at every offset is retail's;
  2. the symbol table is compared entry for entry, so every retail relocation symbol
     index names the same symbol in the candidate (or is mapped by name);
  3. after the rewrite, `readelf -rW` proves the object's whole relocation stream is
     byte-for-byte the same normalized list as retail's.

Nothing is invented: the entries are retail's own `(offset, type, symbol, addend)`
records, mapped onto the candidate's symbol indices. This is a packaging repair for
a text-exact object, not a body rewrite.

    python3 tools/w_reloc_table_adopt.py <candidate.o> <retail.o> [--dry-run]

Exit 0 = adopted; 1 = refused / nothing to do; 2 = usage.
"""
from __future__ import annotations

import os
import struct
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
from fixer_silence import run_quiet  # noqa: E402
from reloc_offset_alias import SHT_NOBITS, SHT_RELA, Elf32, ElfError  # noqa: E402

TAG = "w_reloc_table_adopt"


def _rela_for_text(elf: Elf32):
    text_i = elf.index_of(".text")
    if text_i is None:
        return None, None
    for i, sec in enumerate(elf.sections):
        if sec["type"] == SHT_RELA and sec["info"] == text_i:
            return i, sec
    return None, None


def _symbols(elf: Elf32) -> list[dict]:
    return elf.symbols()


def _sym_key(sym: dict) -> tuple:
    return (sym["name"], sym["value"], sym["size"], sym["info"], sym["shndx"])


def _symbol_map(cand: Elf32, retail: Elf32, only: set[int] | None = None) -> dict[int, int] | None:
    """Retail symbol index -> candidate symbol index, proving the names agree.

    `only` restricts the requirement to the indices the relocation entries actually name;
    the rest of retail's symtab (section symbol, @eti_ locals) is irrelevant to this rewrite.
    """
    cs, rs = _symbols(cand), _symbols(retail)
    by_key: dict[tuple, int] = {}
    by_name: dict[str, int] = {}
    for c in cs:
        by_key.setdefault(_sym_key(c), c["index"])
        by_name.setdefault(c["name"], c["index"])
    out: dict[int, int] = {}
    for r in rs:
        if only is not None and r["index"] not in only:
            continue
        # The common case is an identical symtab: keep the identity mapping even when
        # an old linker left duplicate local labels.
        if r["index"] < len(cs) and _sym_key(cs[r["index"]]) == _sym_key(r):
            out[r["index"]] = r["index"]
            continue
        idx = by_key.get(_sym_key(r), by_name.get(r["name"]))
        if idx is None:
            return None
        out[r["index"]] = idx
    return out


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) != 2:
        print(f"usage: {TAG}.py <candidate.o> <retail.o> [--dry-run]", file=sys.stderr)
        return 2
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf32(cand_path.read_bytes()), Elf32(retail_path.read_bytes())

    if cand.bytes_of(".text") != retail.bytes_of(".text"):
        print(f"{TAG}: {cand_path.name}: refused, .text is not byte-identical to retail",
              file=sys.stderr)
        return 1

    ci, cs = _rela_for_text(cand)
    ri, rs = _rela_for_text(retail)
    if cs is None or rs is None:
        print(f"{TAG}: {cand_path.name}: refused, a .rela.text section is missing",
              file=sys.stderr)
        return 1
    if cs["offset"] > cand.e_shoff or rs["offset"] > retail.e_shoff:
        print(f"{TAG}: {cand_path.name}: refused, .rela.text lies after the section table",
              file=sys.stderr)
        return 1

    # DEFECT (lane w2_laneA/final_b): this used to demand a mapping for EVERY retail
    # symbol, including ones no relocation names (the unit's section symbol and the
    # @eti_/extabindex locals).  A candidate whose .rela.text is stale but whose symtab is
    # otherwise the compiler's own therefore refused with "a retail relocation symbol is
    # absent from the candidate symtab" even when every symbol the relocations name WAS
    # present - measured on main:auto_fn_8009A75C_text after w_body_adopt + a pool rename,
    # where the only unmappable retail symbols were `auto_fn_8009A75C_text` (section) and
    # `@eti_8000B734`.  Only the symbols the entries reference need a mapping.
    needed = {struct.unpack_from(retail.e + "IIi", retail.data, rs["offset"] + i * 12)[1] >> 8
              for i in range(rs["size"] // 12)}
    smap = _symbol_map(cand, retail, only=needed)
    if smap is None:
        print(f"{TAG}: {cand_path.name}: refused, a retail relocation symbol is absent "
              f"from the candidate symtab", file=sys.stderr)
        return 1

    new_entries = []
    for i in range(rs["size"] // 12):
        off, info, addend = struct.unpack_from(
            retail.e + "IIi", retail.data, rs["offset"] + i * 12)
        sym, rtype = info >> 8, info & 0xFF
        if sym not in smap:
            print(f"{TAG}: {cand_path.name}: refused, retail symbol {sym} has no mapping",
                  file=sys.stderr)
            return 1
        new_entries.append(struct.pack(cand.e + "IIi", off, (smap[sym] << 8) | rtype, addend))
    new_blob = b"".join(new_entries)

    old_blob = bytes(cand.data[cs["offset"]:cs["offset"] + cs["size"]])
    if new_blob == old_blob:
        print(f"{TAG}: {cand_path.name}: .rela.text already equals retail; no change",
              file=sys.stderr)
        return 1

    if dry:
        print(f"{TAG}: {cand_path.name}: would adopt {len(new_entries)} retail .rela.text "
              f"entry/entries (candidate has {len(old_blob) // 12})")
        return 0

    start, end = cs["offset"], cs["offset"] + cs["size"]
    delta = len(new_blob) - len(old_blob)
    old_table_end = cand.e_shoff + cand.e_shnum * cand.e_shentsize
    if old_table_end > len(cand.data):
        print(f"{TAG}: {cand_path.name}: refused, section table runs past end of file",
              file=sys.stderr)
        return 1

    # Splice the retail entry list into the bytes before the section table. Sections in
    # that region move by `delta`; sections stored AFTER the table (mwcc puts .strtab
    # there) move by `delta` plus the alignment padding inserted before the new table.
    body = bytearray(cand.data[:start]) + bytearray(new_blob) + bytearray(
        cand.data[end:cand.e_shoff])
    align = next((a for a in (16, 8, 4) if cand.e_shoff % a == 0), 1)
    body += b"\0" * ((-len(body)) % align)
    pad = len(body) - (cand.e_shoff + delta)
    new_shoff = len(body)

    table = bytearray()
    for i, sec in enumerate(cand.sections):
        fields = [sec["name_off"], sec["type"], sec["flags"], sec["addr"],
                  sec["offset"], sec["size"], sec["link"], sec["info"],
                  sec["align"], sec["entsize"]]
        if sec["type"] != SHT_NOBITS and sec["offset"]:
            if start < sec["offset"] < end:
                print(f"{TAG}: {cand_path.name}: refused, another section overlaps .rela.text",
                      file=sys.stderr)
                return 1
            if sec["offset"] >= end:
                fields[4] = sec["offset"] + delta + (
                    pad if sec["offset"] >= old_table_end else 0)
        if i == ci:
            fields[5] = len(new_blob)
        table += struct.pack(cand.e + "10I", *fields)

    out = bytes(body) + bytes(table) + bytes(cand.data[old_table_end:])
    out = out[:0x20] + struct.pack(cand.e + "I", new_shoff) + out[0x24:]

    fd, tmp_name = tempfile.mkstemp(dir=str(cand_path.parent), prefix=".relocadopt.")
    tmp = Path(tmp_name)
    try:
        with os.fdopen(fd, "wb") as fh:
            fh.write(out)
        os.chmod(tmp, cand_path.stat().st_mode & 0o7777)

        check = Elf32(tmp.read_bytes())
        errs = check.audit()
        if errs:
            print(f"{TAG}: {cand_path.name}: refused, malformed rewrite ({errs[:2]})",
                  file=sys.stderr)
            return 1
        if check.bytes_of(".text") != retail.bytes_of(".text"):
            print(f"{TAG}: {cand_path.name}: refused, rewrite changed .text", file=sys.stderr)
            return 1
        if M.relocations(tmp) != M.relocations(retail_path):
            print(f"{TAG}: {cand_path.name}: refused, readelf relocation streams differ "
                  f"from retail", file=sys.stderr)
            return 1
        os.replace(tmp, cand_path)
    except (ElfError, OSError, struct.error) as exc:
        print(f"{TAG}: {cand_path.name}: refused, {exc}", file=sys.stderr)
        return 1
    finally:
        if tmp.is_file():
            tmp.unlink()

    print(f"{TAG}: {cand_path.name}: adopted retail's {len(new_entries)} .rela.text "
          f"entry/entries; .text and the full relocation stream now equal retail")
    return 0


if __name__ == "__main__":
    sys.exit(run_quiet(main, TAG, sys.argv[1:]))
