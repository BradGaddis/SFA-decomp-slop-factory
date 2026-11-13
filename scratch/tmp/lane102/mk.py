#!/usr/bin/env python3
"""Lane102 probe helper: compile a body and print its .text disasm.
Usage: mk.py <src> [--cc GC/2.6] [--flags "-O4,p -Cpp_exceptions on"] [--tag name]
"""
import sys, os, subprocess, pathlib
ROOT = pathlib.Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools"))
import match as M

args = sys.argv[1:]
src = pathlib.Path(args[0])
cc = "GC/2.6"
flags = []
tag = src.stem
i = 1
while i < len(args):
    if args[i] == "--cc":
        cc = args[i+1]; i += 2
    elif args[i] == "--flags":
        flags = args[i+1].split(); i += 2
    elif args[i] == "--tag":
        tag = args[i+1]; i += 2
    else:
        i += 1

outdir = ROOT / "scratch" / "tmp" / "lane102"
outdir.mkdir(parents=True, exist_ok=True)
obj = outdir / (tag + ".o")
ok, log = M.build(src, obj, cc, flags)
print(f"build ok={ok} cc={cc} flags={flags}")
if not ok:
    print(log)
    sys.exit(1)
s = outdir / (tag + ".s")
r = subprocess.run([str(ROOT/"tools/dtk"), "elf", "disasm", str(obj), str(s)],
                   capture_output=True, text=True)
if r.returncode != 0:
    print("dtk fail", r.stdout, r.stderr); sys.exit(1)
print(s)
