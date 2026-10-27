#!/usr/bin/env python3
"""Rename a compiled object's local extab label to the retail symbol name.

When a split unit is replaced by C, the compiler names the extab block it emits
`@N`, but other split objects reference the retail name `@etb_<address>`. The
bytes and the relocation kinds are identical; only the label differs. This tool
renames (and globalizes) the label with objcopy so the reference resolves.

    python3 tools/extab_rename.py <object> @5=@etb_80005990 [more...]
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: extab_rename.py <object> old=new [...]")
    obj = argv[0]
    cmd = [str(OBJCOPY)]
    for pair in argv[1:]:
        old, _, new = pair.partition("=")
        cmd += ["--redefine-sym", f"{old}={new}", "--globalize-symbol", new]
    cmd.append(obj)
    proc = subprocess.run(cmd, capture_output=True, text=True)
    if proc.returncode != 0:
        print((proc.stderr or proc.stdout)[-800:], file=sys.stderr)
    return proc.returncode


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
