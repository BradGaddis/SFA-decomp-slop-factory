import sys, struct
from pathlib import Path
sys.path.insert(0,"tools")
import match as M
from w_jt5_reg_alias import Elf
base=Path("scratch/work/w_lane140/FA4C_w.cp").read_text()
OLD="            temp_f0 = (f32) M2C_FIELD(arg0 + (var_r27 + 0xD8), f32 *, 0);"
assert OLD in base
vars={
 "A": OLD,
 "B": "            temp_f0 = (f32) M2C_FIELD(arg0 + var_r27, f32 *, 0xD8);",
 "C": "            temp_f0 = *((f32 *) ((u8 *) arg0 + (var_r27 + 0xD8)));",
 "D": "            temp_f0 = ((f32 *) ((u8 *) arg0 + var_r27))[0x36];",
 "E": "            temp_f0 = *((f32 *) ((u8 *) arg0 + var_r27) + 0x36);",
 "F": "            { u8 *q = (u8 *) arg0 + (var_r27 + 0xD8); temp_f0 = *(f32 *) q; }",
}
rw=None
def words(p):
    e=Elf(p); _,t=e.section(".text"); n=t["size"]//4
    return list(struct.unpack(f">{n}I",bytes(e.raw[t["offset"]:t["offset"]+t["size"]])))
retail=Path("build/GF7E01/obj/auto_fn_8011FA4C_text.o")
rw=words(retail)
out=Path("scratch/tmp/l140/v.o")
for k,v in vars.items():
    f=Path(f"scratch/tmp/l140/v_{k}.cp"); f.write_text(base.replace(OLD,v))
    ok,log=M.build(f,out,"GC/2.6",["-O4,p","-Cpp_exceptions","on"])
    if not ok: print(k,"FAIL",log[:100]); continue
    cw=words(out)
    # count diff words and whether the specific opcode shapes match at 0x74-0x7c
    d=sum(1 for a,b in zip(cw,rw) if a!=b) if len(cw)==len(rw) else -1
    seg=[f"{x:08X}" for x in cw[29:32]]
    print(k,len(cw),d,seg)
