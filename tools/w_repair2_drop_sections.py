#!/usr/bin/env python3
"""w_repair2: delete allocatable sections the retail object does not have.

`data_extern.py` zeroes a section (SHF_ALLOC off, size 0) which satisfies the
installer's preflight - it ignores zero-size extras - but `unit_sections.py`
compares section *names* too, so a zero-size `.sbss` left behind prints
"candidate 0 B, retail 0 B" and fails the acceptance the operator reads. The
retail object for a text-only unit has no such section at all, so the honest fix is
to remove it once its symbols have been externalised or stripped.

    python3 tools/w_repair2_drop_sections.py <obj> <sec> [<sec>...]
"""
from __future__ import annotations

import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
READELF = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"

sys.path.insert(0, str(ROOT / "tools"))
import mwcomment  # noqa: E402


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print("usage: w_repair2_drop_sections.py <obj> <sec> [...]", file=sys.stderr)
        return 1
    obj, names = Path(argv[0]), argv[1:]
    hdr = subprocess.run([str(READELF), "-SW", str(obj)], capture_output=True,
                         text=True).stdout
    have = set()
    for line in hdr.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)", line)
        if m:
            have.add(m.group(1))
    drop = [n for n in names if n in have]
    skip = [n for n in names if n not in have]
    if skip:
        print(f"w_repair2_drop_sections: not present: {', '.join(skip)}", file=sys.stderr)
    if not drop:
        return 0
    with tempfile.NamedTemporaryFile(delete=False, dir=str(obj.parent)) as tmp:
        out = tmp.name
    snap = mwcomment.snapshot(obj)
    args = [str(OBJCOPY)]
    for n in drop:
        args += ["--remove-section", n]
    args += [str(obj), out]
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"w_repair2_drop_sections: {proc.stderr.strip()}", file=sys.stderr)
        return 1
    Path(out).replace(obj)
    if mwcomment.realign(snap, obj):
        print(f"w_repair2_drop_sections: {obj.name}: .comment realigned to the "
              f"{len(mwcomment.symbols(obj))}-symbol table")
    print(f"w_repair2_drop_sections: {obj.name}: removed {', '.join(drop)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
