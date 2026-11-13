#!/usr/bin/env python3
"""Compare candidate vs retail .text at mnemonic level (branch targets neutralised)."""
import sys, re, difflib, pathlib
def load(p):
    out = []
    for line in pathlib.Path(p).read_text().splitlines():
        m = re.match(r"\s*/\*\s*([0-9A-F]+)\s+[0-9A-F]+\s+[0-9A-F ]+\*/\s+(\S+)\s*(.*)", line)
        if not m: continue
        off = int(m.group(1), 16)
        op = m.group(2)
        args = m.group(3).strip()
        # neutralise branch targets and registers
        if op in ("b","bl","beq","bne","blt","bge","bgt","ble","bso","bns","bdnz","bdz",
                  "beq-","bne-","blt-","bge-","bgt-","ble-"):
            args = "T"
        out.append((off, op, args))
    return out
a = load(sys.argv[1]); b = load(sys.argv[2])
sa = [f"{o} {a_}" for _,o,a_ in a]
sb = [f"{o} {a_}" for _,o,a_ in b]
sm = difflib.SequenceMatcher(a=sa, b=sb, autojunk=False)
for tag,i1,i2,j1,j2 in sm.get_opcodes():
    if tag == "equal": continue
    print(f"--- {tag} cand[a {i1}:{i2}] retail[b {j1}:{j2}]")
    for k in range(i1,i2): print(f"  C {sa[k]}")
    for k in range(j1,j2): print(f"  R {sb[k]}")
