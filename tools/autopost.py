#!/usr/bin/env python3
"""Run every structural retarget a compiled unit may need, in one idempotent step.

Three classes of object defect recur across the whole project and all are mechanical:

  * a private jump table whose bytes retail keeps in *this* object, under the name dtk
    carved for them (mwcc calls it @N and has no pragma to rename it);
  * a private jump table that retail keeps in a sibling data unit;
  * a private .rodata/.sdata2 copy of a compiler pool constant that retail references
    by name at the module level.

tools/local_sym_alias.py, tools/jumptable_sym.py and tools/pool_sym.py fix those one
object at a time, and all are already no-ops when there is nothing to do, so wiring them
into the build means a newly written unit gets the retarget for free instead of waiting
for someone to notice its extra section or its @N relocation target.

Order matters: the tools that DELETE private data run first (a private .sdata2/.rodata
constant, then a private switch table), and the rename runs last so it sees the object
with every extra section already gone. A unit can need all three.


    python3 tools/autopost.py build/GF7E01/m10/src/fn_13_3A2C.o [<retail.o>]
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def retail_for(obj: Path) -> Path | None:
    """build/<mod>/src/<unit>.o -> build/<mod>/obj/<unit>.o (main included)."""
    parts = list(obj.parts)
    for i in range(len(parts) - 1, -1, -1):
        if parts[i] == "src":
            parts[i] = "obj"
            cand = Path(*parts)
            return cand if cand.is_file() else None
    return None


def main(argv: list[str]) -> int:
    if not argv:
        return 0
    obj = Path(argv[0])
    if not obj.is_file():
        return 0
    retail = Path(argv[1]) if len(argv) > 1 else retail_for(obj)
    extra = [str(retail)] if retail is not None and retail.is_file() else []
    for tool in ("pool_sym.py", "jumptable_sym.py", "local_sym_alias.py"):
        path = ROOT / "tools" / tool
        if not path.is_file():
            continue
        subprocess.run([sys.executable, str(path), str(obj), *extra],
                       capture_output=True, check=False)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
