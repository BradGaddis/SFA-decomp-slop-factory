#!/usr/bin/env python3
"""Sweep (src x compiler x flags) for one unit: size, exact, seq-aligned word agreement.

Usage: sweep143.py <unit> <compiler[,compiler...]> <flags1> [flags2 ...] -- src1 src2 ...
  flags strings may contain commas for separate flag argv entries; use spaces to split.
"""
import sys, os, json, struct, difflib, hashlib, tempfile
from pathlib import Path
ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))
import match as M

def words(b):
    return [struct.unpack(">I", b[i:i+4])[0] for i in range(0, len(b) - len(b) % 4, 4)]

def main(argv):
    unit = argv[1]
    comps = argv[2].split(",")
    rest = argv[3:]
    if "--" in rest:
        i = rest.index("--")
        flagsets = rest[:i]
        srcs = rest[i+1:]
    else:
        flagsets, srcs = rest, []
    module, _, name = unit.partition(":")
    robj = ROOT / "build" / "GF7E01" / ("obj" if module in ("", "main") else f"{module}/obj") / f"{name}.o"
    rbytes = M.section_bytes(robj).get(".text", b"")
    rw = words(rbytes)
    tmpd = Path(tempfile.mkdtemp(dir=str(ROOT / "scratch" / "tmp")))
    rows = []
    for src in srcs:
        for comp in comps:
            for fs in flagsets:
                fl = [part for part in fs.split("|") if part]
                obj = tmpd / (Path(src).stem + "-" + comp.replace("/", "_") + "-" + hashlib.sha1(fs.encode()).hexdigest()[:6] + ".o")
                try:
                    ok, log = M.build(Path(src), obj, mw_version=comp, extra=fl)
                    if not ok: raise RuntimeError(log[-200:])
                except Exception as e:
                    rows.append((0, 0, 0, None, src, comp, fs, "ERR " + str(e)[:60]))
                    continue
                cb = M.section_bytes(obj).get(".text", b"")
                cw = words(cb)
                exact = cb == rbytes
                sm = difflib.SequenceMatcher(None, cw, rw, autojunk=False)
                same = sum(b.size for b in sm.get_matching_blocks())
                rows.append((1 if exact else 0, same, sm.ratio(), len(cw), src, comp, fs, ""))
    rows.sort(key=lambda r: (-r[0], -r[1], -r[2]))
    print(f"retail words={len(rw)}  tmp={tmpd}")
    for r in rows[:40]:
        print(f"exact={r[0]} same={r[1]:3d} ratio={r[2]:.3f} cand={r[3]}  {Path(r[4]).name:24s} {r[5]:8s} {r[6]} {r[7]}")

main(sys.argv)
