import re
p='scratch/work/w_lane190/brief/11876ab8a8.c'
t=open(p).read()
t=t.replace("void fn_801A6380(u32 arg0, u32 arg1, u32 arg2) {","s32 fn_801A6380(u32 arg0, u32 arg1, u32 arg2) {")
# specific return sites in declaration order
pairs=[
 ("        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x26C));\n        return;","        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x26C));\n        return -3;"),
 ("        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x294));\n        return;","        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x294));\n        return -3;"),
 ("        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x2C0));\n        return;","        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x2C0));\n        return -3;"),
 ("    if ((s32) M2C_FIELD(arg0, u8 *, 1) == 2) {\n        return;","    if ((s32) M2C_FIELD(arg0, u8 *, 1) == 2) {\n        return 0;"),
 ("        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x2E8));\n        return;","        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x2E8));\n        return -1;"),
 ("    if (temp_r3_2 == 0) {\n        return;","    if (temp_r3_2 == 0) {\n        return -2;"),
 ("    lbl_80358C08 = temp_r8_3 + 1;\n}","    lbl_80358C08 = temp_r8_3 + 1;\n    return var_r30;\n}"),
]
for a,b in pairs:
    if a not in t: print("MISS:",a[:50])
    t=t.replace(a,b)
open('scratch/work/w_lane190/aA6380.c','w').write(t)
print("returns:",t.count("return"))
