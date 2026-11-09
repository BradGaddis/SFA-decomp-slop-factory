#!/usr/bin/env python3
"""Name a compiled unit's private literal-pool symbol the way the retail object does.

WHY THIS EXISTS
---------------
MWCC turns an unsigned-int -> float conversion into a load of the 2^52 bias double
from its own literal pool and refers to that pool entry by a private name (`@176`).
The retail object loads the *same bytes from the same place* through the split's
symbol (`lbl_10_rodata_550`).  The bytes already agree; only the name differs, and
every structural post step pairs relocations by symbol name, so the whole chain
refuses before it starts:

    w_base_materialise_fix: a symbol's ADDR16_LO sites do not pair with retail

`pool_sym` retargets a pool entry but refuses until `.text` is already equal, which
is exactly the deadlock: the step that makes `.text` equal is the one that needs the
name.  This renames the pool symbol *before* the structural steps, so they can pair.

WHAT IT DOES
------------
Finds the symbol(s) the compiler labelled `@N` that are the target of an
`R_PPC_ADDR16_HA`/`R_PPC_ADDR16_LO` relocation (split symbols such as switch tables
use ADDR32 and are left alone), and renames the single such symbol to the requested
name with `objcopy --redefine-sym`.  A symbol that is already named is a no-op, so a
second run (or a build that never produced a pool entry) exits 0 without writing.

REFUSALS
  * more than one distinct `@N` pool symbol is referenced by ADDR16 relocations
    (the caller must say which one, `old=new`);
  * the requested name is already used by a different symbol.

    python3 tools/w_pool_sym_rename.py <candidate.o> [new_name | old=new]
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
READELF = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"

POOL = re.compile(r"^@\d+$")


def readelf(obj: Path, *args: str) -> str:
    return subprocess.run([str(READELF), *args, str(obj)],
                          capture_output=True, text=True, check=True).stdout


def reloc_targets(obj: Path) -> set[str]:
    """Symbol names that carry an ADDR16_HA/LO relocation."""
    out = set()
    for line in readelf(obj, "-rW").splitlines():
        f = line.split()
        if len(f) >= 5 and f[2] in ("R_PPC_ADDR16_HA", "R_PPC_ADDR16_LO"):
            out.add(f[4])
    return out


def defined_symbols(obj: Path) -> set[str]:
    return {line.split()[-1] for line in readelf(obj, "-sW").splitlines()
            if line.strip() and line.split()[0].endswith(":") and len(line.split()) >= 8}


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print(__doc__.strip().splitlines()[-1], file=sys.stderr)
        return 2
    obj = Path(argv[1])
    spec = argv[2] if len(argv) > 2 else "lbl_10_rodata_550"
    old, new = spec.split("=", 1) if "=" in spec else (None, spec)

    defined = defined_symbols(obj)
    if new in defined and old is None:
        print(f"w_pool_sym_rename: {new} already defined; nothing to do")
        return 0

    pool = sorted(n for n in reloc_targets(obj) if POOL.match(n))
    if old is not None:
        if old not in pool:
            print(f"w_pool_sym_rename: {old} is not an ADDR16 pool symbol of {obj.name}",
                  file=sys.stderr)
            return 1
        chosen = old
    else:
        if not pool:
            print(f"w_pool_sym_rename: no private pool symbol in {obj.name}; nothing to do")
            return 0
        if len(pool) > 1:
            print("w_pool_sym_rename: several pool symbols "
                  f"({', '.join(pool)}); say which with old=new", file=sys.stderr)
            return 1
        chosen = pool[0]

    if new in defined:
        print(f"w_pool_sym_rename: {new} is already a different symbol of {obj.name}",
              file=sys.stderr)
        return 1
    subprocess.run([str(OBJCOPY), f"--redefine-sym={chosen}={new}", str(obj)], check=True)
    print(f"w_pool_sym_rename: {obj.name}: {chosen} -> {new}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
