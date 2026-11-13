#!/usr/bin/env python3
"""Lane102 probe: compile each body and byte-compare .text against retail.
Usage: cmp.py <retail.o> <src...> [--cc GC/2.6] [--flags "-O4,p -Cpp_exceptions on"]
"""
import sys, subprocess, pathlib
ROOT = pathlib.Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools"))
import match as M

args = sys.argv[1:]
retail = pathlib.Path(args[0])
cc = "GC/2.6"
flags = []
srcs = []
i = 1
while i < len(args):
    if args[i] == "--cc":
        cc = args[i+1]; i += 2
    elif args[i] == "--flags":
        flags = args[i+1].split(); i += 2
    else:
        srcs.append(pathlib.Path(args[i])); i += 1

outdir = ROOT / "scratch" / "tmp" / "lane102"
outdir.mkdir(parents=True, exist_ok=True)
rb = M.section_bytes(retail)
rtext = rb.get(".text", b"")
for src in srcs:
    obj = outdir / (src.stem + ".o")
    ok, log = M.build(src, obj, cc, flags)
    if not ok:
        print(f"{src.name:28s} BUILD-FAIL {log[-300:]}")
        continue
    cb = M.section_bytes(obj)
    ctext = cb.get(".text", b"")
    nmis = 0
    first = None
    for w in range(0, max(len(rtext), len(ctext)), 4):
        a = rtext[w:w+4]; b = ctext[w:w+4]
        if a != b:
            nmis += 1
            if first is None:
                first = w
    status = "EXACT" if (rtext == ctext) else f"size {len(rtext)}/{len(ctext)} mism={nmis} first=0x{first:x}"
    # other sections
    extra = []
    for k in sorted(set(cb) | set(rb)):
        if k == ".text": continue
        if cb.get(k) != rb.get(k):
            extra.append(f"{k}:{len(cb.get(k,b''))}/{len(rb.get(k,b''))}")
    print(f"{src.name:28s} {status}  other[{','.join(extra)}]")
