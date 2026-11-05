#!/usr/bin/env python3
"""Leave exactly one defined symbol in an object.

A whole-TU carve is not just "one function plus its data": mwcc also emits the
*symbol table* of every static the unit's file declared, and `trim_dead` keeps a
zero-sized marker for each body it cut (renamed by one leading character, so the
linker cannot resolve a stale reference by name). Two units carved from the same
translation unit therefore both define `_AI_SRC_INIT`, `bound_32KHz`, ... and the
installer's duplicate preflight drops all but one of them - the object claims
storage retail puts in another unit.

This removes every remaining defined symbol except the one the split unit owns,
after refusing if any of them is still referenced by a relocation (that would be
a retargeting bug, and stripping it silently would produce a nameless reloc).

    python3 tools/w_keep_only.py <obj> <symbol> [<symbol>...]
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BIN = ROOT / "build" / "tools" / "binutils"
NM, READELF, OBJCOPY = BIN / "powerpc-eabi-nm", BIN / "powerpc-eabi-readelf", BIN / "powerpc-eabi-objcopy"


def defined(obj: Path) -> list[str]:
    out = subprocess.run([str(NM), "--defined-only", str(obj)], capture_output=True,
                         text=True).stdout
    names = []
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[1].lower() not in ("u", "w", "v"):
            names.append(parts[2])
    return names


def relocated(obj: Path) -> set[str]:
    out = subprocess.run([str(READELF), "-rW", str(obj)], capture_output=True,
                         text=True).stdout
    syms = set()
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 5 and len(parts[0]) == 8 and parts[2] == "R_PPC":
            syms.add(parts[4].split("+")[0].split("@")[0])
    return syms


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print("usage: w_keep_only.py <obj> <symbol> [<symbol>...]", file=sys.stderr)
        return 1
    obj, keep = Path(argv[0]), set(argv[1:])
    have = defined(obj)
    extra = [n for n in have if n not in keep]
    if not extra:
        print(f"w_keep_only: {obj.name}: only {', '.join(sorted(keep))} defined")
        return 0
    live = relocated(obj)
    bad = [n for n in extra if n in live]
    if bad:
        print(f"w_keep_only: refusing: {', '.join(bad)} still referenced by a relocation "
              f"in {obj.name}; retarget it first", file=sys.stderr)
        return 1
    args = [str(OBJCOPY)]
    for name in extra:
        args += ["--strip-symbol", name]
    args.append(str(obj))
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"w_keep_only: {proc.stderr.strip()}", file=sys.stderr)
        return 1
    left = [n for n in defined(obj) if n not in keep]
    if left:
        print(f"w_keep_only: {obj.name}: still defined after strip: {', '.join(left)}",
              file=sys.stderr)
        return 1
    print(f"w_keep_only: {obj.name}: removed {len(extra)} symbol(s), kept "
          f"{', '.join(sorted(keep))}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
