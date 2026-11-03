#!/usr/bin/env python3
"""w_repair: put named symbols back to local binding in a candidate object.

A `data_extern.py` step that names a section (`--section .sdata2=__wf_unused_sdata2`)
without a `--sym` for every symbol leaves the section's real symbols DEFINED and
GLOBAL: they carry no bytes any more, so the sections match, but two units that
both emit the same compiler-local constant (`_half$localstatic0$sqrt__Ff`) then
collide at link with `multiply-defined`.

For such a symbol the split's rule is link_dup_fix's: no retail object defines it,
so it was TU-local in the shipped build, and every definer must keep it local.

    python3 tools/w_repair_localize.py <obj> Sym [Sym...]
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print("usage: w_repair_localize.py <obj> Sym [Sym...]", file=sys.stderr)
        return 1
    obj, names = argv[0], argv[1:]
    args = [str(OBJCOPY)]
    for name in names:
        args += ["--localize-symbol", name]
    args.append(obj)
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"w_repair_localize: {proc.stderr.strip()}", file=sys.stderr)
        return 1
    print(f"w_repair_localize: {Path(obj).name}: {len(names)} symbol(s) local")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
