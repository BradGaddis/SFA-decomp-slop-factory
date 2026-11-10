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

THE RETAIL OBJECT IS REQUIRED
    Every step compares against the retail split object. This used to be optional: with
    one argument the tool passed one argument on to pool_sym, whose own derivation could
    fail (a verify object is `build/scratch/verify/main__fn.o`, not `.../src/fn.o`), and
    the failure was swallowed. The unit was then scored without the retarget it needed and
    dropped at install time. Now a missing retail object is a hard error and any step that
    fails stops the chain with that step's own message.

    python3 tools/autopost.py build/GF7E01/m10/src/fn_13_3A2C.o [<retail.o>]
"""
from __future__ import annotations

import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def retail_for(obj: Path) -> Path | None:
    """build/<mod>/src/<unit>.o -> build/<mod>/obj/<unit>.o (main included).

    A unit whose NAME carries a source suffix produces `<unit>.cpp.o`, while its split object
    is `<stem>.o` (main:__init_cpp_exceptions.cpp). Deriving the path literally then failed
    with "no retail object" and the whole build stopped, so the unit could never be screened.
    Fall back to the name's first component when the literal path is missing.
    """
    parts = list(obj.parts)
    for i in range(len(parts) - 1, -1, -1):
        if parts[i] == "src":
            parts[i] = "obj"
            cand = Path(*parts)
            if cand.is_file():
                return cand
            stem = cand.stem.split(".")[0]
            alt = cand.with_name(f"{stem}.o")
            if alt.is_file():
                return alt
            return None
    return None


def main(argv: list[str]) -> int:
    if not argv:
        print("autopost: usage: autopost.py <candidate.o> <retail.o>", file=sys.stderr)
        return 2
    obj = Path(argv[0])
    if not obj.is_file():
        print(f"autopost: candidate object {obj} does not exist", file=sys.stderr)
        return 2
    retail = Path(argv[1]) if len(argv) > 1 else retail_for(obj)
    if retail is None or not retail.is_file():
        # Never run a retarget without the object it is proved against.
        print(f"autopost: {obj.name}: no retail object (pass it as the second argument; "
              f"a path outside .../src/... cannot be derived)", file=sys.stderr)
        return 2
    for tool in ("pool_sym.py", "jumptable_sym.py", "local_sym_alias.py"):
        path = ROOT / "tools" / tool
        if not path.is_file():
            continue
        # NOT marked as a post chain: autopost is a SPECULATIVE repair sweep with no proof
        # after it, so a fixer that cannot verify its own result must stay strict here.
        # (Marking it made autopost apply inserts it previously refused and changed matched
        # objects, turning the image red.)
        proc = subprocess.run([sys.executable, str(path), str(obj), str(retail)],
                              capture_output=True, text=True)
        if proc.returncode == 0:
            continue
        detail = (proc.stderr or proc.stdout).strip().splitlines()
        print(f"autopost: {obj.name}: {tool} rc={proc.returncode}: "
              f"{detail[-1] if detail else 'no diagnostic'}", file=sys.stderr)
        if proc.returncode == 2:
            # rc 2 is "this tool was invoked without the argument it needs", never "this
            # object does not apply". That is a caller bug and must not be swallowed.
            return 2
        # A plain refusal (rc 1: no .text, a public symbol already disagrees) means the
        # object is not that tool's business; the other steps still apply.
    sys.path.insert(0, str(ROOT / "tools"))
    import mwcomment
    n = mwcomment.sync_from_retail(obj, retail)
    if n:
        print(f"autopost: {obj.name}: {n} .comment record(s) taken from retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
