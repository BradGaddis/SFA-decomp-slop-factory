#!/usr/bin/env python3
"""w_s10y helper: rename object symbols from a generated rename map.

The s10y transcription fallback stores the retail symbol names that MWCC cannot emit
directly in a JSON map:

    {"s10y_d_lbl_11_rodata_7B0": "lbl_11_rodata_7B0", ...}

`post_step` calls this fixer before `w_s10y_sda.py`. A missing map is a legal no-op: most
units have no s10y labels, and old recipes kept the step in their chain.

    python3 tools/w_s10y_rename.py <obj> <renames.json>
"""
from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build/tools/binutils/powerpc-eabi-objcopy"


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_s10y_rename.py <obj> <renames.json>")
    obj, spec = Path(argv[0]), Path(argv[1])
    if not obj.exists() or not spec.exists():
        return 0
    try:
        renames = json.loads(spec.read_text())
    except (OSError, ValueError):
        return 0
    if not isinstance(renames, dict) or not renames:
        return 0
    args = [str(OBJCOPY)]
    for old, new in renames.items():
        if old == new:
            continue
        args += ["--redefine-sym", f"{old}={new}"]
    if len(args) == 1:
        return 0
    args.append(str(obj))
    r = subprocess.run(args, capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(r.stderr[-1200:])
        return r.returncode
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
