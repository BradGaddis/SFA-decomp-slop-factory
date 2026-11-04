#!/usr/bin/env python3
"""w_s10y helper: add mid-function global symbols to a candidate object.

dtk lists a global label in the middle of a function as `.sym name, global`. An mwcc asm
block cannot export a label, so the transcribed source records the offset and this step
adds the symbol with objcopy --add-symbol, which is exactly what the split object has.

    python3 tools/w_s10y_addsym.py <obj> <syms.json>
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
        sys.exit("usage: w_s10y_addsym.py <obj> <syms.json>")
    obj, spec = Path(argv[0]), Path(argv[1])
    syms = json.loads(spec.read_text())
    if not syms:
        return 0
    args = [str(OBJCOPY)]
    for s in syms:
        args += ["--add-symbol", f"{s['name']}=.text:0x{s['offset']:X},global,function"]
    args.append(str(obj))
    r = subprocess.run(args, capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(r.stderr[-800:])
        return r.returncode
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
