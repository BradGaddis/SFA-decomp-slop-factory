#!/usr/bin/env python3
"""Compile one source with one recipe straight into a temp object and print the
word-level .text diff against retail. No object cache, so a flag change is always
re-measured (measure_batch keys its cache without the flag string).

usage: wdiff.py <src> <unit> <compiler> [flags...]
"""
import sys, struct
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
from w_jt5_reg_alias import Elf  # noqa: E402

def main():
    src, unit, comp, *flags = sys.argv[1:]
    obj = ROOT / "scratch/tmp" / (Path(src).stem + "_wd.o")
    ok, log = M.build(Path(src), obj, comp, flags)
    if not ok:
        print("FAILED", log[-600:]); return 1
    c = Elf(obj); _, ct = c.section(".text")
    r = Elf(ROOT / "build/GF7E01/obj" / f"{unit}.o"); _, rt = r.section(".text")
    n = min(ct["size"], rt["size"]) // 4
    cw = struct.unpack(f">{n}I", bytes(c.raw[ct["offset"]:ct["offset"]+n*4]))
    rw = struct.unpack(f">{n}I", bytes(r.raw[rt["offset"]:rt["offset"]+n*4]))
    nd = 0
    for i in range(n):
        if cw[i] != rw[i]:
            nd += 1
            print(f"0x{i*4:03X} retail={rw[i]:08x} cand={cw[i]:08x}")
    print(f"size cand={ct['size']} retail={rt['size']} differing_words={nd}/{n}")
    return 0

sys.exit(main())
