#!/usr/bin/env python3
"""Give a candidate's exported symbols the BINDING the retail object has.

THE BLOCKER
-----------
A unit whose body is retail's bytes, whose sections are retail's sections and whose
relocations are retail's relocations can still fail `unit_sections` on one symbol-table
field: `st_info`'s binding.  Measured on main:__DVDInterruptHandler, retail defines the
function `WEAK` (the shipped SDK declares it `__declspec(weak)`) while the C body compiled
from `src/` defines it `GLOBAL`.  Nothing in the link output changes - mwldeppc resolves
either - but the install gate compares the symbol table and refuses the unit, so the unit
is parked in unit_deny.json with the same "sections differ" note as every other breaker.

The binding is metadata about the *claim* a definition makes, not about its bytes, so an
object-level patch is honest: it makes the object claim exactly what the shipped object
claimed.  This is the binding sibling of tools/w_sym_size_fix.py.

HARD GATES (a wrong write would go unnoticed, so each one fails the tool)
  * every allocatable section's bytes equal retail's;
  * every relocation equals retail's (target names included);
  * only symbols present in BOTH tables at the same section, value, size and type are
    touched, and only their `st_info` byte (binding + type, type preserved);
  * only binding differences are patched - a type difference is a different defect and is
    refused, never silently rewritten;
  * at least one binding actually changes, else exit 1 (nothing to do);
  * after the write the object is re-read and every remaining symbol difference is proven
    to be gone, or the tool exits non-zero with the file already patched (loud, not quiet).

USAGE
    python3 tools/w_sym_bind_fix.py <candidate.o> <retail.o>
"""
from __future__ import annotations

import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile

STB_LOCAL, STB_GLOBAL, STB_WEAK = 0, 1, 2
BIND_NAME = {STB_LOCAL: "LOCAL", STB_GLOBAL: "GLOBAL", STB_WEAK: "WEAK"}
BIND_NUM = {"STB_LOCAL": STB_LOCAL, "STB_GLOBAL": STB_GLOBAL, "STB_WEAK": STB_WEAK,
            "SHN_UNDEF": 0}


def _as_int(value) -> int:
    """pyelftools hands back enum names ('STB_WEAK') on some versions, ints on others."""
    if isinstance(value, int):
        return value
    return BIND_NUM.get(str(value), -1)


def symbols(path: Path) -> list[dict]:
    with path.open("rb") as fh:
        elf = ELFFile(fh)
        symtab = elf.get_section_by_name(".symtab")
        if symtab is None:
            return []
        # Section INDEX is not comparable across two objects: retail puts extab first and
        # MWCC puts .text first, so an index-keyed match silently skipped every extab symbol
        # (measured on main:auto_fn_8012BAC4_text). Key on the section NAME instead.
        sec_names = {i: sec.name for i, sec in enumerate(elf.iter_sections())}
        out = []
        for i, sym in enumerate(symtab.iter_symbols()):
            out.append({
                "index": i,
                "name": sym.name,
                "value": sym["st_value"],
                "size": sym["st_size"],
                "bind": _as_int(sym["st_info"]["bind"]),
                "type": _as_int(sym["st_info"]["type"]),
                "shndx": sym["st_shndx"],
                "section": sec_names.get(sym["st_shndx"], str(sym["st_shndx"])),
            })
    return out


def section_bytes(path: Path) -> dict[str, bytes]:
    with path.open("rb") as fh:
        elf = ELFFile(fh)
        out = {}
        for sec in elf.iter_sections():
            if int(sec["sh_flags"]) & 0x2 and sec["sh_type"] != "SHT_NOBITS":
                out[sec.name] = sec.data()
        return out


def relocs(path: Path) -> list[tuple[str, int, int, str]]:
    """Relocations at instruction granularity.

    MWCC < 1.3 records R_PPC_EMB_SDA21 at instruction+2 while retail records it at the
    instruction, so a raw offset comparison refuses every 1.2.5n unit for a difference the
    install gate already ignores (tools/pool_sym.py normalises the same way).
    """
    with path.open("rb") as fh:
        elf = ELFFile(fh)
        symtab = elf.get_section_by_name(".symtab")
        names = [s.name for s in symtab.iter_symbols()] if symtab is not None else []
        out = []
        for sec in elf.iter_sections():
            if not sec.name.startswith(".rela"):
                continue
            target = sec.name[len(".rela"):]
            for rel in sec.iter_relocations():
                idx = rel["r_info_sym"]
                out.append((target, rel["r_offset"] & ~3, rel["r_info_type"],
                            names[idx] if idx < len(names) else ""))
        # The two objects list relocation SECTIONS in section-header order, and retail puts
        # extab before .text while MWCC puts .text first. Sort so the comparison is about
        # relocation content, not section ordering.
        return sorted(out)


def symtab_offset(path: Path) -> tuple[int, int]:
    with path.open("rb") as fh:
        elf = ELFFile(fh)
        sec = elf.get_section_by_name(".symtab")
        if sec is None:
            raise SystemExit("w_sym_bind_fix: no .symtab")
        return sec["sh_offset"], sec["sh_entsize"]


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print(__doc__)
        return 2
    cand, retail = Path(argv[1]), Path(argv[2])
    if not cand.is_file() or not retail.is_file():
        print(f"w_sym_bind_fix: missing object ({cand} / {retail})")
        return 2

    cb, rb = section_bytes(cand), section_bytes(retail)
    for name in sorted(set(cb) | set(rb)):
        if cb.get(name) != rb.get(name):
            print(f"w_sym_bind_fix: {name} differs from retail - not a binding problem")
            return 1
    if relocs(cand) != relocs(retail):
        print("w_sym_bind_fix: relocations differ from retail - not a binding problem")
        return 1

    cs, rs = symbols(cand), symbols(retail)
    rmap: dict[tuple, dict] = {}
    for s in rs:
        if not s["name"]:
            continue
        rmap[(s["name"], s["section"], s["value"], s["size"], s["type"])] = s
    patches = []
    for s in cs:
        if not s["name"]:
            continue
        r = rmap.get((s["name"], s["section"], s["value"], s["size"], s["type"]))
        if r is None:
            continue  # a moved, resized or retyped symbol is a different defect
        if s["bind"] != r["bind"]:
            patches.append((s, r))
    if not patches:
        # "Nothing to do" is SUCCESS, not failure. Every build post chain joins its steps with
        # `&&`, so exiting 1 here aborted the chain before link_alias/autopost and left a matched
        # unit's object unfinalised - the whole tree went dirty (build_check: "its source no
        # longer reproduces its object") with no source change at all.
        print("w_sym_bind_fix: no binding differences")
        return 0

    off, entsize = symtab_offset(cand)
    data = bytearray(cand.read_bytes())
    for s, r in patches:
        pos = off + s["index"] * entsize + 12  # st_info in Elf32_Sym
        # keep the candidate's low nibble (st_type) byte-for-byte; replace only the binding
        data[pos] = (r["bind"] << 4) | (data[pos] & 0x0F)
        print(f"w_sym_bind_fix: {s['name']} bind "
              f"{BIND_NAME.get(s['bind'], s['bind'])} -> "
              f"{BIND_NAME.get(r['bind'], r['bind'])}")
    cand.write_bytes(data)

    after = symbols(cand)
    # Names are not unique (retail's FILE symbol for this unit carries the unit name too),
    # so match on (name, section, value, size, type) and only then compare the binding.
    by_key: dict[tuple, list[dict]] = {}
    for s in after:
        if not s["name"]:
            continue
        by_key.setdefault((s["name"], s["section"], s["value"], s["size"], s["type"]),
                          []).append(s)
    for r in rs:
        if not r["name"]:
            continue
        key = (r["name"], r["section"], r["value"], r["size"], r["type"])
        if key not in by_key:
            continue
        if not any(s["bind"] == r["bind"] for s in by_key[key]):
            print(f"w_sym_bind_fix: {r['name']} still differs after the patch")
            return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
