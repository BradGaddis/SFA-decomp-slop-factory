#!/usr/bin/env python3
"""Lane102 probe: sweep compilers x flags over bodies, report best .text match.
Usage: sweep.py <retail.o> <src...> --cc "GC/1.3 GC/2.6" --flags "-O4,p|-O3,p|-O4,s|-O2,p"
"""
import sys, pathlib, itertools
ROOT = pathlib.Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools"))
import match as M

args = sys.argv[1:]
retail = pathlib.Path(args[0]); srcs=[]; ccs=[]; flagss=[]
i=1
while i < len(args):
    if args[i]=="--cc": ccs=args[i+1].split(); i+=2
    elif args[i]=="--flags": flagss=[f.split() for f in args[i+1].split("|")]; i+=2
    else: srcs.append(pathlib.Path(args[i])); i+=1
outdir = ROOT/"scratch"/"tmp"/"lane102"/"sw"; outdir.mkdir(parents=True, exist_ok=True)
rb = M.section_bytes(retail); rtext = rb.get(".text", b"")
rows=[]
for src in srcs:
    for cc in ccs:
        for fl in flagss:
            tag = src.stem+"_"+cc.replace("/","_")+"_"+("".join(fl).replace("-","").replace(",","_"))
            obj = outdir/(tag+".o")
            ok, log = M.build(src, obj, cc, fl)
            if not ok:
                rows.append((-1, f"{src.name:24s} {cc:12s} {' '.join(fl):34s} BUILD-FAIL")); continue
            ct = M.section_bytes(obj).get(".text", b"")
            mism = sum(1 for w in range(0, max(len(rtext),len(ct)),4) if rtext[w:w+4]!=ct[w:w+4])
            exact = (rtext==ct)
            rows.append((0 if exact else mism, f"{src.name:24s} {cc:12s} {' '.join(fl):34s} {'EXACT' if exact else f'{len(ct)}B mism={mism}'}"))
rows.sort()
for _, line in rows[:40]: print(line)
print(f"... {len(rows)} cells")
