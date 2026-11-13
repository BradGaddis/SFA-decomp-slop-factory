import os

PRE = open("/var/home/brad/Projects/starfox-decomp-v5/scratch/tmp/l119_pre.inc").read()

MIDDLES = {
    "m_memcpy": "    memcpy(&pos, arg0 + 0x90, sizeof(pos));",
    "m_castlvalue": "    *(S3 *) &pos = *(S3 *) (arg0 + 0x90);",
    "m_scalars": "    s32 a = M2C_FIELD(arg0, s32 *, 0x90);\n    s32 b = M2C_FIELD(arg0, s32 *, 0x94);\n    s32 c = M2C_FIELD(arg0, s32 *, 0x98);\n    pos.x = a;\n    pos.y = b;\n    pos.z = c;",
    "m_ptra": "    S3 *p = &pos;\n    *p = *(S3 *) (arg0 + 0x90);",
    "m_arr": "    *(S3 *) (void *) &pos = *(S3 *) (arg0 + 0x90);",
    "m_pair": "    pos.x = M2C_FIELD(arg0, s32 *, 0x90);\n    pos.y = M2C_FIELD(arg0, s32 *, 0x94);\n    pos.z = M2C_FIELD(arg0, s32 *, 0x98);\n    pos.x += 0;",
    "m_volptr": "    volatile S3 *vp = (volatile S3 *) (arg0 + 0x90);\n    pos.x = vp->x;\n    pos.y = vp->y;\n    pos.z = vp->z;",
    "m_union": "    union { S3 s; s32 a[3]; } u;\n    u.s = *(S3 *) (arg0 + 0x90);\n    pos = u.s;",
    "m_memcpysize": "    __builtin_memcpy(&pos, arg0 + 0x90, 12);",
}

d = "/var/home/brad/Projects/starfox-decomp-v5/scratch/work/w_lane119/vb2"
os.makedirs(d, exist_ok=True)
for k, v in MIDDLES.items():
    with open(os.path.join(d, k + ".cp"), "w") as f:
        f.write(PRE.replace("MIDDLE", v))
print("wrote", len(MIDDLES))
