#!/usr/bin/env python3
"""Make a compiled data unit link at its retail address.

Two mwcc artefacts push a reconstructed data unit off its address:

* mwcc attaches a `.comment` section to every object. When it is present mwldeppc
  drops data symbols nothing references and repacks the survivors, so a table
  emitted as several arrays shrinks and every following symbol moves.
* `.data` always comes out with sh_addralign 8, while retail's split unit is often
  4-aligned, so the fragment gets rounded up by another 4 bytes.

Removing `.comment` and lowering the alignment to the retail value fixes both.
The hash gate then proves the placement.

    python3 tools/data_fix.py build/GF7E01/src/<unit>.o <unit>
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
sys.path.insert(0, str(ROOT / "tools"))

import data_align  # noqa: E402


def retail_align(unit: str, obj: Path | None = None) -> int | None:
    """Retail's section alignment for a unit, from the split asm's `.balign`.

    The asm lives beside the unit's module (`build/<ver>/m4/asm/x.s`) or, for the executable,
    in `build/<ver>/asm/`. A scoring pass compiles into `build/scratch/...`, where the module is
    not in the path, and the same unit name exists in many modules (`auto_05_00000000_bss` is in
    eighteen of them), so the fallback is to require that every module which owns the name
    agrees. Returning None (instead of silently defaulting to 4) is what made this unit fail:
    `auto_05_00000000_bss` really is 8-aligned, and asking for 4 made data_fix report a mismatch
    that stopped the rest of the post chain, including the symbol restore.
    """
    def balign(path: Path) -> int | None:
        if not path.is_file():
            return None
        m = re.search(r"^\s*\.balign\s+(\d+)", path.read_text(errors="replace"), re.M)
        return int(m.group(1)) if m else None

    if obj is not None:
        # build/<ver>/<module>/src/<unit>.o -> build/<ver>/<module>/asm/<unit>.s
        got = balign(obj.parent.parent / "asm" / f"{unit}.s")
        if got is not None:
            return got
    got = balign(ROOT / "build" / "GF7E01" / "asm" / f"{unit}.s")
    if got is not None:
        return got
    found = {a for d in (ROOT / "build" / "GF7E01").iterdir() if d.is_dir()
             for a in [balign(d / "asm" / f"{unit}.s")] if a is not None}
    if len(found) == 1:
        return found.pop()
    return None


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print(__doc__)
        return 2
    obj, unit = Path(argv[0]), argv[1]
    # --force lets a scoring pass (install_units.verify, data_solve, audit_tree) patch the copy
    # it compiled under its own name; the build's own call keeps the guard, so a stale renamed
    # path still cannot leave the linked object at sh_addralign 8 unnoticed.
    force = "--force" in argv
    expected = ROOT / "build" / "GF7E01" / "src" / f"{unit}.o"
    if not obj.is_file():
        print(f"{obj}: does not exist (unit {unit})", file=sys.stderr)
        return 1
    if not force and obj.name != expected.name and expected.is_file():
        print(f"{obj}: is not {unit}'s object ({expected})", file=sys.stderr)
        return 1
    subprocess.run([str(OBJCOPY), "--remove-section=.comment", str(obj)], check=False)
    align = retail_align(unit, obj)
    if align is None:
        print(f"{obj.name}: no split asm for {unit}; cannot take retail's alignment",
              file=sys.stderr)
        return 1
    changed = data_align.patch(obj, align)
    # A patch that did not reach the section header is the silent failure this step exists to
    # prevent, so read the object back instead of trusting the write. A unit that has no
    # section of a kind (a pool-only .sdata2 unit has no .data) has nothing to check.
    for section in data_align.SECTIONS:
        got = data_align.alignment(obj, section)
        if got is not None and got != align:
            print(f"{obj.name}: {section} alignment is {got}, expected {align}", file=sys.stderr)
            return 1
    print(f"{obj.name}: comment removed, align {align} {' '.join(changed)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
