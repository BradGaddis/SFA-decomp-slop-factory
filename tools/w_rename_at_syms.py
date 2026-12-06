#!/usr/bin/env python3
"""Rename undefined externs whose retail spelling prefixes '@' (MWCC cannot spell it in C).

WHY THIS EXISTS
---------------
`w_rename_extern.py` (lane g5) renames undefined references between a candidate object and
the retail split by desanitising the candidate name (`_N_`->`$N_`, `__N_`->`@N_`,
`*_impl`->`*`).  It has no rule for MWCC's `@stringBase0_<addr>` pool-base symbols, which a
transcription must reference as a C identifier but retail spells with a leading '@'.  For
such a body `.text` is already byte-identical and only the symbol NAME in `.rela.text`
differs, so the fix is a pure symtab rename.

    python3 tools/w_rename_at_syms.py <candidate.o> <retail.o> [--dry-run]

Exit 0 when at least one reference was renamed (or every undefined reference already
matches), 1 when nothing could be paired.
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
READELF = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"


def undefined(obj: Path) -> set[str]:
    out = subprocess.run([str(READELF), "-sW", str(obj)], capture_output=True, text=True).stdout
    names = set()
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 8 and parts[6] == "UND":
            names.add(parts[7])
    return names


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) < 2:
        print(__doc__)
        return 2
    cand, retail = Path(args[0]), Path(args[1])
    cu, ru = undefined(cand), undefined(retail)
    mapping = {c: "@" + c for c in sorted(cu) if c not in ru and "@" + c in ru}
    if not mapping:
        if cu <= ru:
            print("w_rename_at_syms: every undefined reference already matches retail")
            return 0
        print("w_rename_at_syms: no undefined reference has an '@' spelling in retail")
        return 1
    if dry:
        print("w_rename_at_syms: would rename "
              + ", ".join(f"{a}->{b}" for a, b in mapping.items()))
        return 0
    cmd = [str(OBJCOPY)]
    for old, new in sorted(mapping.items()):
        cmd += ["--redefine-sym", f"{old}={new}"]
    tmp = cand.with_suffix(cand.suffix + ".at")
    cmd += [str(cand), str(tmp)]
    proc = subprocess.run(cmd, capture_output=True, text=True)
    if proc.returncode != 0:
        print(f"w_rename_at_syms: objcopy failed: {proc.stderr.strip()}")
        return 1
    tmp.replace(cand)
    print("w_rename_at_syms: renamed " + ", ".join(f"{a}->{b}" for a, b in mapping.items()))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
