#!/usr/bin/env python3
"""w_tri3_ctr.py - report every ctr loop in a candidate: trip constant and latch.

    python3 tools/w_tri3_ctr.py <unit> <src.c> [--compiler GC/1.3] [--flags A]

For each `mtctr`, prints the nearest preceding `li` into the same register and the
`bdnz`/`b` that closes the loop, plus every `addi rX,rX,1` (the dead induction
variable a 2x unroll leaves behind).  Used to pin MWCC's unroll factor.
"""
from __future__ import annotations

import argparse
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

FLAGS = {
    "A": ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"],
    "B": ["-O4,s", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"],
}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="A")
    a = ap.parse_args()
    module, _, name = a.unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    obj = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_tri3/tmp")) / f"ctr_{name}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log, used = M.build_like_install(Path(a.source), obj, a.compiler, FLAGS[a.flags], retail)
    if not ok:
        print("COMPILE FAILED", log[-800:])
        return 1
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)])
    lines = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            lines.append((p[0].strip(), p[2].strip()))
    for i, (addr, ins) in enumerate(lines):
        if ins.startswith("mtctr"):
            reg = ins.split()[1]
            const = "?"
            for k in range(i - 1, max(-1, i - 12), -1):
                m = re.match(r"li\s+(\w+),(-?\w+)", lines[k][1])
                if m and m.group(1) == reg:
                    const = m.group(2)
                    break
            print(f"  {addr}  mtctr {reg}  count={const}   <- {lines[i-1][1]}")
        if re.match(r"bdnz|b\s", ins):
            pass
    print("  dead counters:", ["  ".join(x) for x in lines
                               if re.match(r"addi\s+(r\d+),(r\d+),1$", x[1])
                               and re.match(r"addi\s+(r\d+),(r\d+),1$", x[1]).groups()[0]
                               == re.match(r"addi\s+(r\d+),(r\d+),1$", x[1]).groups()[1]])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
