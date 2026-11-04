#!/usr/bin/env python3
"""w_tri3_words.py - print every differing .text word for a candidate, with text.

    python3 tools/w_tri3_words.py <unit> <src.c> [--compiler GC/1.3]

Also prints a one-line summary grouped by opcode, so a register-allocation-only
residual (same mnemonics, different register fields) is obvious at a glance.
"""
from __future__ import annotations

import argparse
import os
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

FLAGS = {
    "A": ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"],
}


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def txt(p: Path) -> list[str]:
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-dr", "--section=.text", str(p)])
    return [l.split("\t", 2)[-1].strip() for l in r.stdout.splitlines()
            if re.match(r"\s+[0-9a-f]+:\t", l)]


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--asm", action="store_true")
    a = ap.parse_args()
    module, _, name = a.unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    obj = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_tri3/tmp")) / f"w_{name}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log, used = M.build_like_install(Path(a.source), obj, a.compiler, FLAGS["A"], retail)
    if not ok:
        print("COMPILE FAILED", log[-1000:])
        return 1
    rw = words(M.section_bytes(retail)[" .text".strip()])
    cw = words(M.section_bytes(obj)[".text"])
    ra, ca = txt(retail), txt(obj)
    print(f"retail {len(rw)} words, cand {len(cw)} words")
    diff = [i for i in range(min(len(rw), len(cw))) if rw[i] != cw[i]]
    print(f"{len(diff)} differing words")
    for i in diff:
        print(f"{i:4d} R {ra[i]:34s} C {ca[i]}")
    if a.asm:
        print(f"asm: {obj}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
