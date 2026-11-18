#!/usr/bin/env python3
"""Make a byte-exact body reference what retail referenced, and give back the data it owns.

Two residues are invisible to every offset-level fixer because they are about *names and
section ownership*, not instructions:

  * a surplus section. `main:__OSUnhandledException` compiles a 64-byte jump table into
    `.data`; the retail object has no `.data` at all, because the shipped TU referenced a
    table that a *different* object owns (`@87_802631C4` in `auto_07_802624C0_data`). The
    candidate's `.text` is already byte-exact, so the retail object's relocation stream names,
    at the same section and offset, the symbol the shipped build used.
  * a reference spelled with a name nothing defines. The SDK source says
    `lbl_80262EE8`; the split knows that object as `@13_80262EE8` and that is what the linker
    resolves. Renaming the object symbol changes no byte.

Both are derived from retail, never guessed:

  1. pair candidate/retail relocations on (section, offset&~3, type, addend);
  2. for a candidate symbol that is UNDEFINED and whose name is not a split/declared name,
     rename it to the retail name at that slot, if the split owns that name;
  3. for a symbol DEFINED in a section retail does not own, externalise it to the retail
     name at that slot (`data_extern`) and drop the section (`w_repair2_drop_sections`).
     A local with no surviving reference is simply stripped with its section.

    python3 tools/surplus_section.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import argparse
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import data_extern  # noqa: E402

SHF_ALLOC = 0x2
SHT_RELA = 4
SHN_UNDEF = 0
KEEP = {".text", ".comment", ".shstrtab", ".symtab", ".strtab"}
# The names a split object gives an object the compiler left local: `@13_80262EE8`.
RETAIL_LOCAL_RX = re.compile(r"^@\d+_[0-9A-Fa-f]+$")
PLAIN_RX = re.compile(r"^(?:__)?[A-Za-z_]\w*$")


def module_of(path: Path) -> str:
    """`build/GF7E01/m9/obj/x.o` -> 'm9'; `build/GF7E01/obj/x.o` -> 'main'."""
    parts = path.resolve().parts
    if "GF7E01" in parts:
        i = parts.index("GF7E01")
        if i + 1 < len(parts) and parts[i + 1] != "obj":
            return parts[i + 1]
    return "main"


def _sections(o: data_extern.Obj) -> dict[str, dict]:
    return {o.name_of(s): s for s in o.sections()}


def _defined(o: data_extern.Obj) -> dict[str, dict]:
    out = {}
    for s in o.symbols():
        if not s["name"] or s["shndx"] in (SHN_UNDEF, 0xFFF1, 0xFFF2) or s["shndx"] >= o.shnum:
            continue
        out[s["name"]] = s
    return out


def _relocs(o: data_extern.Obj) -> dict[str, list[tuple[int, int, int, str]]]:
    """section name -> [(offset, type, addend, target symbol name)] in file order."""
    names = {s["i"]: s["name"] for s in o.symbols()}
    out: dict[str, list[tuple[int, int, int, str]]] = {}
    for sh in o.sections():
        if sh["type"] != SHT_RELA:
            continue
        target = o.name_of(o.sh(sh["info"])) if sh["info"] < o.shnum else ""
        rows = []
        for k in range(sh["size"] // sh["entsize"]):
            off, info, add = struct.unpack_from(">IIi", o.d, sh["off"] + k * sh["entsize"])
            rows.append((off, info & 0xFF, add, names.get(info >> 8, "")))
        out[target] = rows
    return out


def _owner_names(path: Path) -> tuple[set[str], set[str]]:
    """(names the split's retail objects define, names symbols.txt declares)."""
    import install_units as IU  # noqa: PLC0415 - heavy
    import link_alias  # noqa: PLC0415
    # `split_owners` reads the retail objects that exist now; a data unit that has not been
    # built yet is still *declared* by symbols.txt, and its `@NN` entry is what the linker
    # script resolves. Both spellings are accepted (`@87` and `@87_802631C4`).
    return set(IU.split_owners(module_of(path))), link_alias.tree_symbols()


def plan(path: Path, retail: Path) -> tuple[dict[str, str], dict[str, str], list[str]]:
    """(undefined renames, surplus-section local -> retail, surplus sections)."""
    a = data_extern.Obj(path.read_bytes())
    b = data_extern.Obj(retail.read_bytes())
    secs_a, secs_b = _sections(a), _sections(b)
    surplus = [n for n, s in secs_a.items()
               if n not in secs_b and n not in KEEP and (s["flags"] & SHF_ALLOC)]
    defs = _defined(a)
    owner, declared = _owner_names(path)
    holder = {n: a.name_of(a.sh(s["shndx"])) for n, s in defs.items() if s["shndx"] < a.shnum}
    rel_a, rel_b = _relocs(a), _relocs(b)
    # Retail names `@87_802631C4`; symbols.txt also declares the short `@87`. A reference is
    # resolvable if the split object or the linker script knows either spelling.
    def resolvable(name: str) -> bool:
        return name in owner or name in declared or name.startswith("_")
    slot = {}
    for sec, rows in rel_b.items():
        if len(rel_a.get(sec, ())) != len(rows):
            continue
        for off, typ, add, name in rows:
            slot[(sec, off & ~3, typ, add)] = name
    renames: dict[str, str] = {}
    externals: dict[str, str] = {}
    for sec, rows in rel_a.items():
        if sec in surplus:
            continue
        for off, typ, add, name in rows:
            if not name:
                continue
            want = slot.get((sec, off & ~3, typ, add))
            if not want or want == name:
                continue
            if not (RETAIL_LOCAL_RX.match(want) or PLAIN_RX.match(want)):
                continue
            if not resolvable(want):
                # The split does not define the retail name yet (its data unit has not
                # landed); redirecting there would only move the undefined symbol.
                print(f"surplus_section: {name} -> {want} skipped: retail name is not in the "
                      f"split", file=sys.stderr)
                continue
            if name in holder:
                if holder[name] not in surplus:
                    continue
                externals[name] = want
            elif not resolvable(name):
                renames[name] = want
    # One local referenced as two different retail names cannot be one symbol; keep it local
    # and let the section drop fail loudly rather than pick a wrong address.
    by_local: dict[str, set[str]] = {}
    for local, want in externals.items():
        by_local.setdefault(local, set()).add(want)
    for local, wants in by_local.items():
        if len(wants) > 1:
            print(f"surplus_section: {local} is referenced as {', '.join(sorted(wants))}; "
                  f"leaving it local", file=sys.stderr)
            externals.pop(local, None)
    return renames, externals, surplus


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cand")
    ap.add_argument("retail")
    ap.add_argument("--dry-run", dest="dry_run", action="store_true")
    a = ap.parse_args(argv)
    cand, retail = Path(a.cand), Path(a.retail)
    if not cand.is_file() or not retail.is_file():
        return 0
    renames, externals, surplus = plan(cand, retail)
    if not (renames or externals or surplus):
        print(f"surplus_section: {cand.name}: nothing to redirect")
        return 0
    if a.dry_run:
        print(f"surplus_section: {cand.name}: would rename "
              f"{', '.join(f'{k}->{v}' for k, v in sorted(renames.items())) or '-'}; "
              f"externalise {', '.join(f'{k}->{v}' for k, v in sorted(externals.items())) or '-'}; "
              f"drop {', '.join(surplus) or '-'}")
        return 0
    if renames:
        args = [str(ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy")]
        for old, new in sorted(renames.items()):
            args += ["--redefine-sym", f"{old}={new}"]
        args += [str(cand)]
        proc = subprocess.run(args, capture_output=True, text=True)
        if proc.returncode:
            print(f"surplus_section: {cand.name}: rename refused: {proc.stderr.strip()}",
                  file=sys.stderr)
            return 1
        print(f"surplus_section: {cand.name}: renamed "
              f"{', '.join(f'{k}->{v}' for k, v in sorted(renames.items()))}", file=sys.stderr)
    if externals:
        args = [sys.executable, str(ROOT / "tools" / "data_extern.py"), str(cand)]
        for local, want in sorted(externals.items()):
            args += ["--sym", f"{local}={want}"]
        proc = subprocess.run(args, capture_output=True, text=True)
        if proc.returncode:
            print(f"surplus_section: {cand.name}: data_extern refused: "
                  f"{(proc.stderr or proc.stdout).strip()}", file=sys.stderr)
            return 1
        print(f"surplus_section: {cand.name}: externalised "
              f"{', '.join(f'{k}->{v}' for k, v in sorted(externals.items()))}", file=sys.stderr)
    if surplus:
        proc = subprocess.run([sys.executable, str(ROOT / "tools" / "w_repair2_drop_sections.py"),
                               str(cand), *surplus], capture_output=True, text=True)
        if proc.returncode:
            # A reference that survives in a kept section is a real refusal: removing the
            # section would dangle it. Report it; post_step surfaces the message.
            print(f"surplus_section: {cand.name}: section drop refused: "
                  f"{(proc.stderr or proc.stdout).strip()}", file=sys.stderr)
            return 1
        print(f"surplus_section: {cand.name}: dropped {', '.join(surplus)}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
