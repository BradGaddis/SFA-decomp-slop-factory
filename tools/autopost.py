#!/usr/bin/env python3
"""Run every structural retarget a compiled unit may need, in one idempotent step.

Two classes of object defect recur across the whole project and both are mechanical:

  * a private jump table that retail keeps in a sibling data unit (mwcc names it @N);
  * a private .rodata/.sdata2 copy of a compiler pool constant that retail references
    by name at the module level.

tools/jumptable_sym.py and tools/pool_sym.py fix those one object at a time, and both
are already no-ops when there is nothing to do, so wiring them into the build means a
newly written unit gets the retarget for free instead of waiting for someone to notice
its extra section.

    python3 tools/autopost.py build/GF7E01/m10/src/fn_13_3A2C.o
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def main(argv: list[str]) -> int:
    if not argv:
        return 0
    obj = Path(argv[0])
    if not obj.is_file():
        return 0
    # A unit's own switch table first: naming it after the retail symbol is enough when the
    # retail object keeps those bytes itself, and jumptable_sym refuses that case.
    for tool in ("local_table_alias.py", "jumptable_sym.py", "pool_sym.py"):
        path = ROOT / "tools" / tool
        if not path.is_file():
            continue
        subprocess.run([sys.executable, str(path), str(obj)],
                       capture_output=True, check=False)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
