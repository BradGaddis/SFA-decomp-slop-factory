import sys, struct
from pathlib import Path
sys.path.insert(0,"tools")
import match as M
from w_jt5_reg_alias import Elf
base=Path("scratch/work/w_lane140/9C_a.cp").read_text()
A="""    temp_f5 = M2C_FIELD(arg2, f32 *, 8);
    temp_f5 = temp_f5 + lbl_80388720;
    temp_f5 = temp_f5 + lbl_80388724;
    var_f4 = M2C_FIELD(arg2, f32 *, 0x10) + lbl_80388734;
    temp_f5 = temp_f5 * lbl_80388728;
"""

assert A in base
print("A" in base)
V={
"v1": """    var_f4 = M2C_FIELD(arg2, f32 *, 0x10) + lbl_80388734;
    temp_f5 = M2C_FIELD(arg2, f32 *, 8);
    temp_f5 = temp_f5 + lbl_80388720;
    temp_f5 = temp_f5 + lbl_80388724;
    temp_f5 = temp_f5 * lbl_80388728;
""",
"v2": """    temp_f5 = M2C_FIELD(arg2, f32 *, 8);
    temp_f5 = temp_f5 + lbl_80388720;
    temp_f5 = temp_f5 + lbl_80388724;
    temp_f5 = temp_f5 * lbl_80388728;
    var_f4 = M2C_FIELD(arg2, f32 *, 0x10) + lbl_80388734;
""",
}
def words(p):
    e=Elf(p); _,t=e.section(".text"); n=t["size"]//4
    return list(struct.unpack(f">{n}I",bytes(e.raw[t["offset"]:t["offset"]+t["size"]])))
rw=words(Path("build/GF7E01/obj/auto_fn_8009789C_text.o"))
out=Path("scratch/tmp/l140/x.o")
for k,v in V.items():
    f=Path(f"scratch/tmp/l140/x_{k}.cp"); f.write_text(base.replace(A,v))
    ok,log=M.build(f,out,"GC/2.6",["-O4,p","-Cpp_exceptions","on"])
    if not ok: print(k,"FAIL"); continue
    cw=words(out); print(k,len(cw),sum(1 for a,b in zip(cw,rw) if a!=b) if len(cw)==len(rw) else "size")
