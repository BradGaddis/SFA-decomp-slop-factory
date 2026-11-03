#!/usr/bin/env python3
"""w_repair: remove defined-but-unreferenced symbols from a candidate object.

A whole-TU carve keeps statics the shipped build placed in a *different* unit, but
`trim_dead.py` removed every function that used them. `data_extern.py` can zero the
section they occupied, yet the symbols stay in the symbol table, so the section is
gone but the names are still defined and a second unit that kept the same static
collides.

Removing a symbol whose name no relocation mentions changes neither section bytes
nor relocations; it only stops the object claiming an owner it does not deserve.

    python3 tools/w_repair_strip.py <obj> Sym [Sym...]
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
NM = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print("usage: w_repair_strip.py <obj> Sym [Sym...]", file=sys.stderr)
        return 1
    obj, names = Path(argv[0]), argv[1:]
    out = subprocess.run([str(NM), str(obj)], capture_output=True, text=True).stdout
    rel = subprocess.run([str(ROOT / "build" / "tools" / "binutils" /
                              "powerpc-eabi-readelf"), "-rW", str(obj)],
                         capture_output=True, text=True).stdout
    reloc_syms = {line.split()[4].split("+")[0] for line in rel.splitlines()
                  if len(line.split()) >= 5 and len(line.split()[0]) == 8}
    present = set()
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 2 and parts[0] == "U":
            present.add(parts[1])
        elif len(parts) >= 3:
            present.add(parts[2])
    missing = [n for n in names if n not in present]
    if missing:
        # A post step runs on every build, so it must be idempotent: once a symbol has been
        # stripped, a later run finds it absent. Failing here turned a harmless no-op into a
        # link-breaking build failure ('fn_8015983C.o: nothing to redirect in [.sdata2]' plus
        # 'not in fn_8015983C.o: _half, _three'). Nothing left to strip is success; some present
        # and some missing still fails, because that is a stale post that no longer matches the
        # source.
        present_names = [n for n in names if n in present]
        if not present_names:
            print(f"w_repair_strip: nothing to strip in {obj.name} "
                  f"({len(missing)} already absent)", file=sys.stderr)
            return 0
        print(f"w_repair_strip: not in {obj.name}: {', '.join(missing)}", file=sys.stderr)
        return 1
    live = [n for n in names if n in reloc_syms]
    if live:
        print(f"w_repair_strip: refusing to strip relocated symbol(s): {', '.join(live)}",
              file=sys.stderr)
        return 1
    args = [str(OBJCOPY)]
    for name in names:
        args += ["--strip-symbol", name]
    args.append(str(obj))
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"w_repair_strip: {proc.stderr.strip()}", file=sys.stderr)
        return 1
    print(f"w_repair_strip: {obj.name}: {len(names)} symbol(s) removed")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
