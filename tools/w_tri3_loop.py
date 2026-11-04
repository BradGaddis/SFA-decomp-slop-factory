#!/usr/bin/env python3
"""w_tri3_loop.py - compile one small function and report the loop shape MWCC chose.

    python3 tools/w_tri3_loop.py <src.c> [--flags A|B]

Prints, for every `mtctr` site, the iteration constant and the body size, plus the
saved-register helper.  Used to find the source spelling that reproduces retail's
unroll factor without re-reading a 1700-byte disassembly.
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
    ap.add_argument("source")
    ap.add_argument("--flags", default="A")
    a = ap.parse_args()
    src = Path(a.source)
    obj = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_tri3/tmp")) / (src.stem + ".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(src, obj, "GC/1.3", FLAGS[a.flags])
    if not ok:
        print("COMPILE FAILED")
        print(log[-2000:])
        return 1
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-dr", "--section=.text", str(obj)])
    text = r.stdout
    print(f"{src.name}: {len(M.section_bytes(obj).get('.text', b''))} B")
    for line in text.splitlines():
        if "_savegpr" in line or "_restgpr" in line:
            print("   save:", line.strip())
    lines = text.splitlines()
    for i, line in enumerate(lines):
        if re.search(r"\bmtctr\b", line):
            # walk back for the li/bdnz constant
            ctx = []
            for j in range(max(0, i - 3), i + 1):
                ctx.append(lines[j].split("\t", 2)[-1].strip())
            print("   ctr:", " | ".join(ctx))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
