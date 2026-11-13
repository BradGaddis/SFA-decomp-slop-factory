import sys, struct
from pathlib import Path
sys.path.insert(0,"tools")
import match as M
from w_jt5_reg_alias import Elf

base = Path("scratch/work/w_lane140/9C.cp").read_text()
A = """    temp_f5 = M2C_FIELD(arg2, f32 *, 8) + lbl_80388720;
    temp_f5 = temp_f5 + lbl_80388724;
    var_f4 = M2C_FIELD(arg2, f32 *, 0x10) + lbl_80388734;
    temp_f5 = temp_f5 * lbl_80388728;
"""
assert A in base

STMT = {
 "ld_t": "    temp_f5 = M2C_FIELD(arg2, f32 *, 8);\n",
 "add20": "    temp_f5 = temp_f5 + lbl_80388720;\n",
 "add24": "    temp_f5 = temp_f5 + lbl_80388724;\n",
 "ld_v": "    var_f4 = M2C_FIELD(arg2, f32 *, 0x10) + lbl_80388734;\n",
 "mul28": "    temp_f5 = temp_f5 * lbl_80388728;\n",
}
STMT2 = dict(STMT)
STMT2["ld_v"] = "    var_f4 = lbl_80388734 + M2C_FIELD(arg2, f32 *, 0x10);\n"

out = Path("scratch/tmp/l140/var.o")
retail = Path("build/GF7E01/obj/auto_fn_8009789C_text.o")
def words(p):
    e=Elf(p); _,t=e.section(".text")
    n=t["size"]//4
    return list(struct.unpack(f">{n}I",bytes(e.raw[t["offset"]:t["offset"]+t["size"]])))
rw = words(retail)
def score(src):
    f=Path("scratch/tmp/l140/var.cp"); f.write_text(src)
    ok,log=M.build(f,out,"GC/2.6",["-O4,p","-Cpp_exceptions","on"])
    if not ok: return None
    cw=words(out)
    if len(cw)!=len(rw): return 900+abs(len(cw)-len(rw))
    return sum(1 for a,b in zip(cw,rw) if a!=b)

order=["ld_t","add20","add24","mul28"]
res=[]
for tbl,tname in ((STMT,"fwd"),(STMT2,"rev")):
    for pos in range(5):
        chain=list(order); chain.insert(pos,"ld_v")
        src = base.replace(A, "".join(tbl[k] for k in chain))
        d=score(src)
        res.append((d if d is not None else -1, tname, pos, "".join(k+"," for k in chain)))
for r in sorted(res,key=lambda x:-x[0]):
    print(r)
