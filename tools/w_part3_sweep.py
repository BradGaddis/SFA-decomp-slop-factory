#!/usr/bin/env python3
"""Compiler x flag sweep for one candidate source against its retail unit.

Prints one line per recipe whose .text bytes EQUAL retail's, plus a compact
ranking of near misses by differing-word count. Exits 0 when at least one recipe
is byte-exact.
"""
from __future__ import annotations
import argparse, itertools, sys, shutil
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M

COMPILERS = ["GC/2.6", "GC/1.3", "GC/1.3.2", "GC/1.2.5n"]
FLAGSETS = [
    ["-O4,p"], ["-O4,s"], ["-O3,p"], ["-O2,p"], ["-O1,p"],
    ["-O4,p", "-opt", "off"], ["-O4,p", "-opt", "nopropagation"],
    ["-O4,p", "-opt", "nocse"], ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0"],
]

def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--extra", default="", help="comma-joined extra flags appended")
    a = ap.parse_args(argv)
    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem = "main", a.unit
    retail = M.unit_paths(module, stem)["retail"]
    want = M.section_bytes(retail)
    src = Path(a.source)
    obj = ROOT / "build" / "scratch" / "w_part3_sweep" / (stem + ".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    extra = [x for x in a.extra.split(",") if x]
    rows = []
    for comp, flags in itertools.product(COMPILERS, FLAGSETS):
        f = M.with_module_flags(module, flags) + extra
        ok, log = M.build(src, obj, comp, f)
        if not ok:
            rows.append((99, comp, f, f"compile-fail {log.strip().splitlines()[-1][:60] if log.strip() else ''}"))
            continue
        got = M.section_bytes(obj)
        if got == want:
            print("EXACT", comp, " ".join(f))
            return 0
        a_t, b_t = got.get(".text", b""), want.get(".text", b"")
        words = min(len(a_t), len(b_t)) // 4
        bad = sum(1 for i in range(words) if a_t[i*4:i*4+4] != b_t[i*4:i*4+4])
        rows.append((bad + abs(len(a_t) - len(b_t)) // 4, comp, f, f"{len(a_t)}/{len(b_t)} B, {bad} word(s) differ"))
    rows.sort(key=lambda r: r[0])
    for r in rows[:6]:
        print(f"  {r[0]:4d}  {r[1]:10s} {' '.join(r[2]):40s} {r[3]}")
    return 1

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
