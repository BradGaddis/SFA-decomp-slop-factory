#!/usr/bin/env python3
"""Sweep bodies x compilers x flags; report .text size and whether the OPCODE MULTISET equals retail."""
import sys, re, pathlib, collections, subprocess
ROOT = pathlib.Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools"))
import match as M

def ops(path):
    c = collections.Counter()
    for line in pathlib.Path(path).read_text().splitlines():
        m = re.match(r"\s*/\*\s*[0-9A-F]+\s+[0-9A-F]+\s+[0-9A-F ]+\*/\s+(\S+)", line)
        if m: c[m.group(1)] += 1
    return c

def disasm(obj, out):
    subprocess.run([str(ROOT/"tools/dtk"), "elf", "disasm", str(obj), str(out)],
                   capture_output=True, text=True)
    return out

args = sys.argv[1:]
retail_obj = pathlib.Path(args[0]); srcs=[]; ccs=[]; flagss=[]
i=1
while i < len(args):
    if args[i]=="--cc": ccs=args[i+1].split(); i+=2
    elif args[i]=="--flags": flagss=[f.split() for f in args[i+1].split("|")]; i+=2
    else: srcs.append(pathlib.Path(args[i])); i+=1
outdir = ROOT/"scratch"/"tmp"/"lane102"/"sw"; outdir.mkdir(parents=True, exist_ok=True)
retail_ops = ops(disasm(retail_obj, outdir/"__retail.s"))
retail_n = sum(retail_ops.values())
rows=[]
for src in srcs:
    for cc in ccs:
        for fl in flagss:
            tag = src.stem+"_"+cc.replace("/","_")+"_"+("".join(fl).replace("-","").replace(",","_"))
            obj = outdir/(tag+".o")
            ok, log = M.build(src, obj, cc, fl)
            if not ok:
                rows.append(([99,999], f"{src.name:26s} {cc:10s} {' '.join(fl):36s} BUILD-FAIL")); continue
            ct = M.section_bytes(obj).get(".text", b"")
            co = ops(disasm(obj, outdir/(tag+".s")))
            n = sum(co.values())
            same_mult = (co == retail_ops)
            delta = {k: co[k]-retail_ops[k] for k in set(co)|set(retail_ops) if co[k]!=retail_ops.get(k,0)}
            rank = [0 if same_mult else 1, abs(len(ct)-len(M.section_bytes(retail_obj).get(".text",b"")))]
            rows.append((rank, f"{src.name:26s} {cc:10s} {' '.join(fl):36s} {len(ct):4d}B/{retail_n*4}B w={n:3d} {'OPMULT-EXACT' if same_mult else str(delta)}"))
rows.sort(key=lambda r: r[0])
for _, line in rows[:30]: print(line)
print(f"... {len(rows)} cells")
