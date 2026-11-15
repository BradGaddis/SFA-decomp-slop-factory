#!/usr/bin/env python3
"""Give a compiled unit's private symbols the names the retail object used.

THE BLOCKER
-----------
MWCC invents local names: a switch table is `@N`, an exception-table block is
`@N` too (`@5`, `@6`), and the compiler offers no way to spell them from source
(a declared array is dead data - the switch still emits `@N`; `&&label` is
rejected as an illegal constant expression).  dtk, meanwhile, names the same
ranges from symbols.txt: `jumptable_802643B4`, `@etb_80005600`, `@eti_80008C80`.
The compiled object is then byte-identical to retail in every section and only
the *names* differ, which the audit reports as a relocation difference:

    R_PPC_ADDR16_HA  @54                 R_PPC_ADDR16_HA  jumptable_802643B4
    R_PPC_ADDR32     @5                  R_PPC_ADDR32     @etb_80005600
    (ours)                               (retail)

The bytes, the binding and the offsets already agree; the original source was an
ordinary `switch` or an ordinary C++ function, so nothing in the source is wrong.

THE FIX
-------
Rename each local symbol to the single retail local symbol that sits at the same
(section, offset, size, binding).  Local stays local.  Nothing else is touched.

HARD GATES (a wrong rename would link silently, so each one fails the tool)
  * every section bytes-equal to retail's;
  * relocation kinds equal before and after;
  * only rename across a unique (section, offset, size, binding) match - never
    guess between candidates;
  * the object is written only after the rename makes the relocation lists equal;
    otherwise the input is left untouched and the tool exits non-zero.

USAGE
    python3 tools/local_sym_alias.py <candidate.o> [<retail.o>]
"""
from __future__ import annotations

import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import mwcomment  # noqa: E402

OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"


def retail_path_for(candidate: Path) -> Path | None:
    """build/<mod>/src/<unit>.o -> build/<mod>/obj/<unit>.o (main included)."""
    parts = list(candidate.parts)
    for i in range(len(parts) - 1, -1, -1):
        if parts[i] == "src":
            parts[i] = "obj"
            return Path(*parts)
    return None


def local_symbols(path: Path) -> list[dict]:
    """Object/function symbols that are defined in a real section.

    The binding is kept: retail's compiler-generated exception-table blocks are sometimes
    GLOBAL HIDDEN (`@etb_80008000`) while the label the compiler emits is local, and the
    rename has to reproduce retail's binding as well as its name.
    """
    out: list[dict] = []
    with path.open("rb") as fh:
        elf = ELFFile(fh)
        symtab = elf.get_section_by_name(".symtab")
        if symtab is None:
            return out
        for sym in symtab.iter_symbols():
            if sym["st_info"]["type"] not in ("STT_OBJECT", "STT_FUNC", "STT_NOTYPE"):
                continue
            shndx = sym["st_shndx"]
            if not isinstance(shndx, int) or shndx == 0:
                continue
            out.append({
                "sec": elf.get_section(shndx).name,
                "value": sym["st_value"],
                "size": sym["st_size"],
                "bind": sym["st_info"]["bind"],
                "name": sym.name,
            })
    return out


def main(argv: list[str]) -> int:
    if not argv:
        sys.exit("usage: local_sym_alias.py <candidate.o> [<retail.o>]")
    cand = Path(argv[0])
    if not cand.is_file():
        return 0
    retail = Path(argv[1]) if len(argv) > 1 else retail_path_for(cand)
    if retail is None or not retail.is_file():
        return 0
    if not OBJCOPY.is_file():
        sys.exit(f"local_sym_alias: missing {OBJCOPY}")

    # -- gate 1: the object must already be retail's bytes, section for section
    tb = M.section_bytes(retail)
    cb = M.section_bytes(cand)
    for name, data in tb.items():
        if cb.get(name) != data:
            print(f"local_sym_alias: {cand.name}: section {name} differs from "
                  f"retail - a symbol rename cannot fix bytes")
            return 1

    if M.reloc_types(cand) != M.reloc_types(retail):
        print(f"local_sym_alias: {cand.name}: relocation kinds differ from "
              f"retail - not a naming problem")
        return 1
    if M.relocations(cand) == M.relocations(retail):
        return 0

    # -- gate 2: only rename across an exact, unique (section, offset, size) match
    theirs = local_symbols(retail)
    mine = local_symbols(cand)
    rename: dict[str, str] = {}
    globalize: set[str] = set()
    localize: set[str] = set()
    for sym in mine:
        if sym["name"] in rename or sym["sec"] not in tb:
            continue
        at = [t for t in theirs
              if t["sec"] == sym["sec"] and t["value"] == sym["value"]
              and t["size"] == sym["size"]]
        names = {t["name"] for t in at}
        if not names:
            continue
        if len(names) > 1:
            print(f"local_sym_alias: {cand.name}: {sym['name']} at "
                  f"{sym['sec']}+{sym['value']:#x} matches several retail "
                  f"symbols {sorted(names)} - refusing to guess")
            return 1
        target = names.pop()
        if target == sym["name"]:
            continue
        rename[sym["name"]] = target
        want = at[0]["bind"]
        if want != sym["bind"]:
            (globalize if want == "STB_GLOBAL" else localize).add(target)

    if not rename:
        print(f"local_sym_alias: {cand.name}: no local symbol to rename")
        return 1

    args = []
    for old, new in sorted(rename.items()):
        args += ["--redefine-sym", f"{old}={new}"]
    for name in sorted(globalize):
        args += ["--globalize-symbol", name]
    for name in sorted(localize):
        args += ["--localize-symbol", name]
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp) / cand.name
        # objcopy rebuilds the symbol table and moves symbols around; MWCC's `.comment`
        # is a parallel array indexed by symbol number, and mwldeppc reads it, so an
        # un-repaired array turns a byte-exact unit into a different image.
        snap = mwcomment.snapshot(cand)
        proc = subprocess.run([str(OBJCOPY), *args, str(cand), str(out)],
                              capture_output=True, text=True)
        if proc.returncode != 0 or not out.is_file():
            sys.exit(f"local_sym_alias: objcopy failed for {cand.name}: "
                     f"{proc.stdout}{proc.stderr}")
        mwcomment.resync(snap, out)
        # -- gate 3: the rename must make the relocation lists agree exactly
        if M.relocations(out) != M.relocations(retail):
            # A DATA-section relocation carries the symbol as a *base* and the offsets in
            # its ADDEND (a jump table stores `fn+0x140`). Renaming makes the names equal;
            # the addends can still be short by the words another step inserted into .text
            # (dead_branch_insert grows the function, so every table target after the
            # insertion moves by 4). Once the names agree, `reloc_addend` is the step that
            # owns those fields and it is gated on the exact stream, so try it here before
            # calling the difference a source-shape problem.
            try:
                from reloc_addend import rewrite as _addend_rewrite  # noqa: PLC0415
                if _addend_rewrite(out, retail) == 0:
                    pass
            except Exception:  # noqa: BLE001 - the diagnosis below still stands
                pass
        if M.relocations(out) != M.relocations(retail):
            undone = ", ".join(f"{a}->{b}" for a, b in sorted(rename.items()))
            print(f"local_sym_alias: {cand.name}: renaming {undone} did not "
                  f"reconcile the relocations - object left unchanged")
            # DEFECT #1075: "did not reconcile the relocations" is a symptom, and on
            # main:auto_fn_8006BBE4_text the CAUSE was in another section entirely: the jump
            # table's .rela.data ADDENDS differed (candidate default entry +0x140, retail
            # +0x168) while .text stayed byte-exact. A DATA-section relocation is never fixed by
            # a symbol rename, so say where the disagreement actually is.
            try:
                def _by_section(obj):
                    out_map = {}
                    try:
                        from w_jt5_reg_alias import Elf  # noqa: PLC0415
                        elf = Elf(obj)
                        for sec in elf.sections:
                            if sec["type"] not in (4, 9):  # SHT_RELA / SHT_REL
                                continue
                            rows = [r for r in elf.relocs() if r.get("section") == sec["name"]]
                            if rows:
                                out_map[sec["name"]] = rows
                    except Exception:  # noqa: BLE001 - naming the cause is best effort
                        pass
                    return out_map
                _c, _r = _by_section(out), _by_section(retail)
                for sec in sorted(set(_c) | set(_r)):
                    if _c.get(sec) != _r.get(sec):
                        extra = ("" if sec in (".rela.text", ".rel.text")
                                 else (" - this is a DATA-section relocation: a source/table "
                                       "shape decides it, no symbol rename can"))
                        print(f"  the disagreement is in {sec}{extra}", file=sys.stderr)
            except Exception:  # noqa: BLE001
                pass
            return 1
        shutil.copyfile(out, cand)
    pairs = ", ".join(f"{a}->{b}" for a, b in sorted(rename.items()))
    print(f"local_sym_alias: {cand.name}: renamed {pairs}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
