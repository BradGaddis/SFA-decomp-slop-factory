import sys,difflib,subprocess,re
sys.path.insert(0,"tools")
import match as M
from pathlib import Path
from capstone import Cs, CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN
def dis(p):
    b=M.section_bytes(Path(p)) or {}
    t=b.get(".text",b"")
    md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.skipdata=True
    out=[]
    for i in md.disasm(t,0):
        out.append(i.mnemonic+" "+i.op_str)
    return out
a=dis(sys.argv[1]); b=dis(sys.argv[2])
sm=difflib.SequenceMatcher(None,a,b,autojunk=False)
for tag,i1,i2,j1,j2 in sm.get_opcodes():
    if tag!="equal":
        print(f"--- {tag} cand[{i1}:{i2}] retail[{j1}:{j2}]  0x{i1*4:x}")
        for x in a[i1:i2]: print("   C",x)
        for x in b[j1:j2]: print("   R",x)
