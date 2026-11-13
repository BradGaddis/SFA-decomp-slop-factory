import sys
from pathlib import Path
sys.path.insert(0,'tools')
import match as M
a=Path(sys.argv[1]); b=Path(sys.argv[2])
print("object_equivalent:", M.object_equivalent(a,b))
sa=M.section_bytes(a); sb=M.section_bytes(b)
for k in sorted(set(sa)|set(sb)):
    x,y=sa.get(k),sb.get(k)
    if x!=y: print("  section differs:",k,"cand",len(x) if x else None,"retail",len(y) if y else None)
print("relocs equal:", M.reloc_list(a)==M.reloc_list(b))
if M.reloc_list(a)!=M.reloc_list(b):
    for r in M.reloc_list(a):
        if r not in M.reloc_list(b): print("  cand-only",r)
    for r in M.reloc_list(b):
        if r not in M.reloc_list(a): print("  retail-only",r)
sya=M.obj_symbol_table(a); syb=M.obj_symbol_table(b)
if sya!=syb:
    print("symtab differs")
    for r in sorted(sya-syb)[:10]: print("  cand-only",r)
    for r in sorted(syb-sya)[:10]: print("  retail-only",r)
