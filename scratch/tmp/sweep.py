#!/usr/bin/env python3
"""Sweep compilers/flags for one source and rank by differing .text words vs retail,
reporting the prologue form and how many lwzu/lwz the scan uses."""
import sys, struct
from pathlib import Path
ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
from w_jt5_reg_alias import Elf  # noqa: E402

def words(blob):
    return list(struct.unpack(f">{len(blob)//4}I", blob))

def main():
    src = Path(sys.argv[1]); unit = sys.argv[2]
    comps = sys.argv[3].split(",")
    flagsets = sys.argv[4:] or ["-O4,p"]
    r = Elf(ROOT / "build/GF7E01/obj" / f"{unit}.o"); _, rt = r.section(".text")
    rw = words(bytes(r.raw[rt["offset"]:rt["offset"]+rt["size"]]))
    rows = []
    for comp in comps:
        for fs in flagsets:
            obj = ROOT / "scratch/tmp" / f"s_{comp.replace('/','_')}_{abs(hash(fs))%9999}.o"
            ok, log = M.build(src, obj, comp, fs.split())
            if not ok:
                rows.append((99, comp, fs, "FAIL " + log.strip().splitlines()[0][:40])); continue
            c = Elf(obj); _, ct = c.section(".text")
            cw = words(bytes(c.raw[ct["offset"]:ct["offset"]+ct["size"]]))
            n = min(len(cw), len(rw))
            d = sum(1 for i in range(n) if cw[i] != rw[i]) + abs(len(cw)-len(rw))
            lwzu = sum(1 for w in cw if (w >> 26) == 33)
            rows.append((d, comp, fs, f"size={len(cw)} lwzu={lwzu} pro={cw[0]:08x}"))
    for d, comp, fs, note in sorted(rows):
        print(f"{d:3d}  {comp:12s} {fs:22s} {note}")

main()
