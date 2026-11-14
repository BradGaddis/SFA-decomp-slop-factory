#!/usr/bin/env python3
"""Retarget a compiler-generated 2^52 bias pool blob at retail's module extern.

THE BLOCKER
-----------
When C converts an int to float (`(f32)(s32)x` / `(f32)(u32)x`), MWCC allocates its
own private `.sdata2` entry for the 2^52 bias double (`@N` = 0x4330000080000000 or
0x4330000000000000) and reaches it with a single `SDA21` relocation.  Retail's split
object owns no `.sdata2` at all: it loads the SAME bias from a shared module symbol
(`lbl_803870C0`, `lbl_80389ED8`, `lbl_8038ADC0`, ...) that lives in another unit's
data.  The candidate therefore always carries `extra sections [.sdata2]` and a reloc
`@N`, so it can never be promoted even when every instruction word matches
(main:auto_fn_80026670_text #385, main:auto_fn_80104118_text #430,
main:fn_80174A94 #703).

`pool_sym` refuses this shape (it requires the relocations to pair by offset/type, and
these units' `.text` still differs by a few words), and `data_extern` / `pool_rename`
only act when a caller spells out the exact `--section .sdata2=lbl_XXX --sym @N=lbl_XXX`.
This fixer is the automatic step: it detects the private 2^52 constant, finds the
retail extern that holds the same bytes, and applies the `data_extern` retarget.  The
FULL CHAIN then reproduces retail (reg_split --allow-symbol-swap, or the canonical
chain) - externalising the constant is necessary-but-not-sufficient, and this step is
what unblocks the rest.

WHAT THIS DOES
--------------
  1. finds every candidate section retail does not own (`.sdata2`, `.rodata`) that holds
     a private compiler pool symbol (`@N`);
  2. reads that symbol's bytes and finds the retail extern (a non-`@` symbol retail's
     relocations reference, of the same relocation type) whose module bytes match;
  3. retargets the private symbol to the extern (rename + undefine) and drops the
     candidate-only section, via `data_extern`.

It refuses (non-zero, one-line reason) unless every private 2^52 constant has a
unique, byte-matching retail extern - a wrong answer here is a wrong link.

    python3 tools/pool_externalize.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = retargeted (or nothing to do), 1 = refused.
"""
from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import data_extern  # noqa: E402
from pool_sym import Elf, module_def, SHN_UNDEF, SHT_PROGBITS, SHT_NOBITS, SHF_ALLOC  # noqa: E402

TOOL = "pool_externalize"


def private_pool_symbols(cand: Elf, retail_sections: set[str]) -> list[dict]:
    """Every private pool symbol the candidate defines in a section retail does not own.

    Only SHF_ALLOC PROGBITS/NOBITS sections (not `.text`) are considered, and a symbol is
    "private" when its section is candidate-only.  A section pseudo-symbol (`...sdata2.0`)
    is skipped: data_extern owns the block-start rename for those.
    """
    cand_names = {s.name for s in cand.sections}
    out: list[dict] = []
    strtab = cand.sections[cand.sections[cand.symtab_index()].link].data
    for sym in cand.symbols():
        if not sym["name"] or sym["shndx"] in (SHN_UNDEF, 0xFFF1, 0xFFF2):
            continue
        if sym["shndx"] >= len(cand.sections):
            continue
        sec = cand.sections[sym["shndx"]]
        if sec.name not in (cand_names - retail_sections):
            continue
        if sec.type not in (SHT_PROGBITS, SHT_NOBITS) or not (sec.flags & SHF_ALLOC):
            continue
        if sec.name == ".text":
            continue
        name = cand.sym_name(sym, strtab)
        if name.startswith("..."):
            continue
        out.append({"sym": sym, "name": name, "section": sec.name,
                    "bytes": bytes(sec.data[sym["value"]:sym["value"] + (sym["size"] or 8)])})
    return out


def retail_extern_targets(retail: Elf) -> dict[str, list[int]]:
    """{symbol name: relocation types} for retail's `.text` relocations to UND symbols."""
    r_syms = retail.symbols()
    r_strtab = retail.sections[retail.sections[retail.symtab_index()].link].data
    out: dict[str, set[int]] = {}
    for off, typ, sym_idx in retail.relocs(".text"):
        if sym_idx >= len(r_syms):
            continue
        sym = r_syms[sym_idx]
        name = retail.sym_name(sym, r_strtab)
        if not name or name.startswith("@"):
            continue
        if sym["shndx"] != SHN_UNDEF:
            continue
        out.setdefault(name, set()).add(typ)
    return {k: sorted(v) for k, v in out.items()}


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) < 2:
        sys.exit(f"usage: {TOOL}.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    try:
        cand = Elf(cand_path)
        retail = Elf(retail_path)
    except Exception as exc:  # noqa: BLE001
        print(f"{TOOL}: {exc}", file=sys.stderr)
        return 1
    retail_sections = {s.name for s in retail.sections}
    privates = private_pool_symbols(cand, retail_sections)
    if not privates:
        print(f"{TOOL}: no candidate-only pool constant to externalise", file=sys.stderr)
        return 1

    externs = retail_extern_targets(retail)

    # a candidate relocation referencing a private symbol tells us the addressing type
    c_syms = cand.symbols()
    c_strtab = cand.sections[cand.sections[cand.symtab_index()].link].data
    reloc_type_of: dict[int, set[int]] = {}
    for off, typ, sym_idx in cand.relocs(".text"):
        if sym_idx < len(c_syms):
            reloc_type_of.setdefault(sym_idx, set()).add(typ)

    plan: list[tuple[str, str, str]] = []   # (section, private name, extern)
    for p in privates:
        sym = p["sym"]
        # pool_sym's symbol list is positional; recover the index by the symtab byte offset
        idx = next((i for i, s in enumerate(c_syms) if s["off"] == sym["off"]), None)
        types = reloc_type_of.get(idx, set()) if idx is not None else set()
        candidates: list[str] = []
        for name, tlist in externs.items():
            if types and not (set(tlist) & types):
                continue
            found = module_def(retail_path, name)
            if found is None:
                continue
            rdata, rvalue, rsize = found
            if len(p["bytes"]) > rsize or rvalue + len(p["bytes"]) > len(rdata):
                continue
            if bytes(rdata[rvalue:rvalue + len(p["bytes"])]) == p["bytes"]:
                candidates.append(name)
        if not candidates:
            print(f"{TOOL}: private pool {p['name']} in {p['section']} "
                  f"({p['bytes'].hex()}) has no byte-matching retail extern; nothing "
                  f"retargeted", file=sys.stderr)
            return 1
        if len(candidates) > 1:
            print(f"{TOOL}: private pool {p['name']} matches {len(candidates)} externs "
                  f"({', '.join(sorted(candidates))}); ambiguous, nothing retargeted",
                  file=sys.stderr)
            return 1
        plan.append((p["section"], p["name"], candidates[0]))

    if dry:
        for section, private, extern in plan:
            print(f"{TOOL}: would retarget {private} in {section} -> {extern}")
        return 0

    # Apply via data_extern.  DEFECT #1095: `--section NAME=EXTERN` only works when the
    # section holds a single local pool symbol; a section with two (`.sdata2` = @225 + @227)
    # made the dry run promise a retarget and the real run refuse with "name the one to
    # retarget with --sym".  The fix is to name every symbol the plan covers, and to use the
    # section spelling only when the section has exactly one - data_extern accepts a section
    # whose locals are ALL named via --sym, and rejects a partial naming.
    by_section: dict[str, list[tuple[str, str]]] = {}
    for section, private, extern in plan:
        by_section.setdefault(section, []).append((private, extern))
    argv = [str(cand_path)]
    for section, pairs in by_section.items():
        if len(pairs) == 1:
            argv += ["--section", f"{section}={pairs[0][1]}"]
        for private, extern in pairs:
            argv += ["--sym", f"{private}={extern}"]
    rc = data_extern.main(argv)
    if rc != 0:
        return rc
    for section, private, extern in plan:
        print(f"{TOOL}: {cand_path.name}: {private} in {section} -> {extern}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
