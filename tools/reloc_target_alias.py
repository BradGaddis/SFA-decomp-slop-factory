#!/usr/bin/env python3
"""Give a compiled unit's call relocations the *target* the retail object names.

THE CASE
--------
A REL's import table can point into the middle of a function in the executable
instead of at its head, and dtk names such an import ``fn_ADDR+OFFSET``. Retail
then carries ``R_PPC_REL24 fn_80167BC0 + 0x8E8`` where our source can only ever
write ``OSReport + 0``: mwcc emits a call relocation with addend 0 and no C
spelling makes it emit a non-zero addend, because a call target is a symbol, not
an address expression. The .text is nevertheless byte-identical - the encoded
branch is the same instruction and only the ELF-level target differs - so the
unit scores 100% on text and is dropped by the relocation comparison alone.

``reloc_offset_alias.py`` does not cover it: that tool repairs a *same-section*
split (``lbl_A+4`` vs ``lbl_B``) and proves the rewrite by equal addresses in the
split's symbol table, which an import has no entry for.

THE RULE
--------
Pair the two relocation streams positionally, exactly as the other alias tools do:
the bytes already agree, so slot k of the candidate is slot k of retail. Retarget
slot k to retail's symbol *and retail's addend*. This is legal only when

  * every section the object defines is byte-identical to retail's, so the
    instruction that carries the relocation is the same instruction;
  * the relocation kinds and offsets pair one-to-one;
  * retail's target is undefined in retail (an import) - a target that retail
    defines inside the object means our source is wrong, not its name;
  * our target is undefined too - renaming onto an import can never shadow a
    definition.

Anything else is refused and the input object is left untouched (exit non-zero),
because a post step must never hand a wrong object to the linker.

This is a *name* rewrite only: no byte of code or data moves, and the linked
image is unchanged because the symbol resolves to the same address it already did.

USAGE (as a unit's registered post step, or by hand)
    python3 tools/reloc_target_alias.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import os
import struct
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))

import reloc_offset_alias as A  # noqa: E402

# Sections whose bytes must agree: everything the object actually carries. The
# relocation, symbol, string and comment sections are bookkeeping and are
# expected to differ.
BOOKKEEPING = {".symtab", ".strtab", ".shstrtab", ".comment"}
# dtk stamps `.note.split` onto the retail objects it writes; it is build metadata,
# not payload, and a compiled candidate never carries it.
SHT_NOTE = 7


def payload_sections(elf: A.Elf32) -> dict[str, bytes]:
    out = {}
    for sec in elf.sections:
        name = sec["name"]
        if not name or name in BOOKKEEPING or name.startswith(".note") or sec["type"] in (
                A.SHT_SYMTAB, A.SHT_STRTAB, A.SHT_RELA, A.SHT_NULL, SHT_NOTE):
            continue
        out[name] = elf.bytes_of(name)
    return out


def main(argv: list[str]) -> int:
    dry_run = False
    positional = []
    for arg in argv:
        if arg in ("--dry-run", "-n"):
            dry_run = True
        else:
            positional.append(arg)
    if len(positional) < 2:
        print("usage: reloc_target_alias.py <candidate.o> <retail.o> [--dry-run]",
              file=sys.stderr)
        return 1
    cand, retail = Path(positional[0]), Path(positional[1])
    if not cand.is_file() or not retail.is_file():
        print(f"reloc_target_alias: missing object ({cand} / {retail})", file=sys.stderr)
        return 1
    before = cand.read_bytes()
    try:
        celf = A.Elf32(before)
        relf = A.Elf32(retail.read_bytes())
        csyms, rsyms = celf.symbols(), relf.symbols()
    except (A.ElfError, struct.error) as exc:
        print(f"reloc_target_alias: {cand.name}: {exc}", file=sys.stderr)
        return 1

    # Fail fast: the rewrite is only a rename, so the payload must already agree.
    cpay, rpay = payload_sections(celf), payload_sections(relf)
    for name, blob in rpay.items():
        if name not in cpay:
            print(f"reloc_target_alias: {cand.name}: retail owns {name}, candidate does "
                  f"not", file=sys.stderr)
            return 1
        if cpay[name] != blob:
            print(f"reloc_target_alias: {cand.name}: {name} differs from retail; this "
                  f"tool only renames relocations", file=sys.stderr)
            return 1
    for name in cpay:
        if name not in rpay:
            print(f"reloc_target_alias: {cand.name}: candidate has extra {name}",
                  file=sys.stderr)
            return 1

    ctext = [r for r in celf.relocs() if r["section"] == ".text"]
    rtext = [r for r in relf.relocs() if r["section"] == ".text"]
    if len(ctext) != len(rtext) or not ctext:
        print(f"reloc_target_alias: {cand.name}: {len(ctext)} vs {len(rtext)} .text "
              f"relocations: streams do not pair", file=sys.stderr)
        return 1

    plans = []
    for a, b in zip(ctext, rtext):
        a["sym"] = csyms[a["sym_index"]]["name"] if a["sym_index"] < len(csyms) else ""
        b["sym"] = rsyms[b["sym_index"]]["name"] if b["sym_index"] < len(rsyms) else ""
        if (a["offset"] & ~3) != (b["offset"] & ~3) or a["type"] != b["type"]:
            continue
        if a["sym"] == b["sym"] and a["addend"] == b["addend"]:
            continue
        cs = csyms[a["sym_index"]] if a["sym_index"] < len(csyms) else None
        rs = rsyms[b["sym_index"]] if b["sym_index"] < len(rsyms) else None
        if not b["sym"] or rs is None or rs["shndx"] != A.SHN_UNDEF:
            print(f"reloc_target_alias: {cand.name}: slot {a['offset']:#x}: retail names "
                  f"{b['sym']!r}, which retail defines itself - refusing", file=sys.stderr)
            return 1
        if cs is None or cs["shndx"] != A.SHN_UNDEF:
            print(f"reloc_target_alias: {cand.name}: slot {a['offset']:#x}: our target "
                  f"{a['sym']!r} is defined here; retargeting would shadow it",
                  file=sys.stderr)
            return 1
        plans.append((a, b))

    if not plans:
        print(f"reloc_target_alias: {cand.name}: .text relocations already name retail's "
              f"targets", file=sys.stderr)
        return 0

    index = {}
    for s in csyms:
        if s["name"] and s["name"] not in index:
            index[s["name"]] = s["index"]
    add_names = []
    for _a, b in plans:
        if b["sym"] not in index and b["sym"] not in add_names:
            add_names.append(b["sym"])

    retail_by_name: dict[str, bytes] = {}
    try:
        records = relf.comment_records()
    except A.ElfError:
        records = None
    if records is not None:
        for s in rsyms:
            if s["name"] and s["index"] < len(records):
                retail_by_name.setdefault(s["name"], records[s["index"]])
    add_syms = [(name, retail_by_name.get(name, b"\0" * A.COMMENT_SYM_SIZE))
                for name in add_names]

    base = len(csyms)
    for n, name in enumerate(add_names):
        index[name] = base + n
    rela_index = {sec["name"]: i for i, sec in enumerate(celf.sections)
                  if sec["type"] == A.SHT_RELA}
    text_rela = rela_index.get(".rela.text")
    if text_rela is None:
        print(f"reloc_target_alias: {cand.name}: no .rela.text", file=sys.stderr)
        return 1
    patches: dict[int, dict[int, bytes]] = {text_rela: {}}
    for a, b in plans:
        patches[text_rela][a["index"]] = struct.pack(
            celf.e + "IIi", a["offset"], (index[b["sym"]] << 8) | a["type"], b["addend"])

    try:
        new = celf.rewrite(patches, add_syms)
    except (A.ElfError, struct.error) as exc:
        print(f"reloc_target_alias: {cand.name}: rewrite failed: {exc}", file=sys.stderr)
        return 1

    made = ", ".join(f"{a['sym']}{A.signed(a['addend']):+d}->{b['sym']}"
                     f"{A.signed(b['addend']):+d}" for a, b in plans)
    fd, tmp_name = tempfile.mkstemp(dir=str(cand.parent), prefix=".targetalias.")
    tmp = Path(tmp_name)
    try:
        with os.fdopen(fd, "wb") as fh:
            fh.write(new)
        os.chmod(tmp, cand.stat().st_mode & 0o7777)
        errs = A.validate(tmp, before, retail)
        if errs:
            print(f"reloc_target_alias: {cand.name}: refused, object left in place "
                  f"({'; '.join(errs[:3])})", file=sys.stderr)
            return 1
        if dry_run:
            print(f"reloc_target_alias: {cand.name}: would retarget {len(plans)} "
                  f"({made})", file=sys.stderr)
            return 0
        os.replace(tmp, cand)
    except OSError as exc:
        print(f"reloc_target_alias: {cand.name}: cannot replace object: {exc}",
              file=sys.stderr)
        return 1
    finally:
        if tmp.is_file():
            tmp.unlink()
    print(f"reloc_target_alias: {cand.name}: {len(plans)} target(s) rewritten ({made})",
          file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
