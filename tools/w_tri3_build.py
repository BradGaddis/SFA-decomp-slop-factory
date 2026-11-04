#!/usr/bin/env python3
"""w_tri3_build.py - compile one candidate the way an install does and dump its .text.

    python3 tools/w_tri3_build.py mbg0:fn_19_1A0 <src.c> [--compiler GC/1.3] [--flags A|B]
                                    [--asm file] [--words] [-n N]

Prints the byte/word delta against retail, and optionally a side-by-side aligned
diff with retail word indices (same normalisation as w_tri_large_diff.py).
Registered post chain runs, so a pool rename is already applied.
"""
from __future__ import annotations

import argparse
import os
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
    ap.add_argument("--asm", default="")
    ap.add_argument("-n", type=int, default=4000)
    a = ap.parse_args()
    module, _, name = a.unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    obj = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_tri3/tmp")) / f"{name}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log, used = M.build_like_install(Path(a.source), obj, a.compiler, FLAGS[a.flags], retail)
    if not ok:
        print("COMPILE FAILED")
        print(log[-3000:])
        return 1
    rb = M.section_bytes(retail)
    cb = M.section_bytes(obj)
    print(f"{a.unit}: retail {len(rb.get('.text', b''))} B  candidate {len(cb.get('.text', b''))} B")
    for k in sorted(set(rb) | set(cb)):
        if rb.get(k) != cb.get(k):
            print(f"  section {k}: retail {len(rb.get(k) or b'')} candidate {len(cb.get(k) or b'')}")
    print(f"  reloc equal: {M.relocations(retail) == M.relocations(obj)}")
    if a.asm:
        r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-dr", "--section=.text", str(obj)])
        Path(a.asm).write_text(r.stdout)
        print(f"  asm -> {a.asm}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
