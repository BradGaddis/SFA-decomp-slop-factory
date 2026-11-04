#!/usr/bin/env python3
"""w_s10y helper: apply `data_sym`-style symbol renames to a candidate object.

dtk names compiler-local strings/data `@74_80262EC4`, which is not a C identifier, so a
transcribed source references a safe alias and the relocation target has to be renamed
back before the object can be compared with (or linked against) retail.

    python3 tools/w_s10y_rename.py <obj> <renames.json>

renames.json: {"alias": "retail_name", ...} as written by w_s10y_asmblock.py --renames.
Exits non-zero if objcopy refuses any rename.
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
    renames = json.loads(spec.read_text())
    if not renames:
        return 0
    args = [str(OBJCOPY)]
    for alias, real in renames.items():
        args += ["--redefine-sym", f"{alias}={real}"]
    args.append(str(obj))
    r = subprocess.run(args, capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(r.stderr[-1000:])
        return r.returncode
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
