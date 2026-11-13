import os

PRE = open("/var/home/brad/Projects/starfox-decomp-v5/scratch/tmp/l119_pre.inc").read()

MIDDLES = {
    "n_u64": "    *(u64 *) &pos = *(u64 *) (arg0 + 0x90);\n    pos.z = M2C_FIELD(arg0, s32 *, 0x98);",
    "n_s2": "    *(S2 *) &pos = *(S2 *) (arg0 + 0x90);\n    pos.z = M2C_FIELD(arg0, s32 *, 0x98);",
    "n_u64_field": "    S3 t;\n    *(u64 *) &t = *(u64 *) (arg0 + 0x90);\n    t.z = M2C_FIELD(arg0, s32 *, 0x98);\n    pos = t;",
    "n_s2_p3": "    pos.x = M2C_FIELD(arg0, s32 *, 0x90);\n    *(S2 *) &pos.x = *(S2 *) (arg0 + 0x90);\n    pos.z = M2C_FIELD(arg0, s32 *, 0x98);",
    "n_double_read": "    pos = *(S3 *) (arg0 + 0x90);\n    pos.x = M2C_FIELD(arg0, s32 *, 0x90);",
    "n_u64_ptr": "    u32 *q = (u32 *) &pos;\n    *(u64 *) q = *(u64 *) (arg0 + 0x90);\n    q[2] = M2C_FIELD(arg0, s32 *, 0x98);",
    "n_seq_u32": "    u32 *q = (u32 *) &pos;\n    q[0] = M2C_FIELD(arg0, u32 *, 0x90);\n    q[1] = M2C_FIELD(arg0, u32 *, 0x94);\n    q[2] = M2C_FIELD(arg0, u32 *, 0x98);",
}

d = "/var/home/brad/Projects/starfox-decomp-v5/scratch/work/w_lane119/vb3"
os.makedirs(d, exist_ok=True)
extra = "typedef struct { s32 x, y; } S2;\n"
for k, v in MIDDLES.items():
    txt = PRE.replace("MIDDLE", v).replace("typedef struct { s32 x, y, z; } S3;", "typedef struct { s32 x, y, z; } S3;\n" + extra)
    with open(os.path.join(d, k + ".cp"), "w") as f:
        f.write(txt)
print("wrote", len(MIDDLES))
