#include "types.h"

extern u8 lbl_8021AC10;

typedef struct {
    s32 f0, f1, f2, f3, f4, f5;
} Out6;

u32 fn_801E0538(u8 *, ...);
void fn_801DFD5C(u32, u32, u32, Out6 *);
void fn_801AD560(void *, s32 *, s32 *);

void fn_801E0F04(u8 *arg0, u8 *arg1, u8 *arg2) {
    register u8 *src = arg1;
    register s32 fieldC;
    register u8 *base = &lbl_8021AC10;
    register u8 *self = arg0;
    register u8 *dst = arg2;
    s32 lo[2];
    Out6 out;
    s32 val;
    s32 field8;
    s32 t0,t1,t2,t3,t4,t5;

    val = *(s32 *)(src + 4);
    if (val == 2) goto m2;
    if (val >= 2) goto m4;
    if (val >= 1) goto m1;
    goto mdef;
m4:
    if (val >= 4) goto mdef;
    goto m3;
m1:
    val = 1;
    goto mdone;
m2:
    val = 2;
    goto mdone;
m3:
    val = 3;
    goto mdone;
mdef:
    fn_801E0538(base + 0x514);
    val = 3;
mdone:
    *(s32 *)(dst + 0) = val;
    field8 = *(s32 *)(src + 8);
    fieldC = *(s32 *)(src + 0xC);
    *(s32 *)(dst + 0x44) = field8;
    *(s32 *)(dst + 0x48) = fieldC;
    if (*(s32 *)(src + 4) == 3) goto sp3;
    *(s32 *)(dst + 4) = *(s32 *)(src + 0);
    *(s32 *)(dst + 8) = field8;
    *(s32 *)(dst + 0xC) = fieldC;
    goto common;
sp3:
    fn_801DFD5C(*(u32 *)(src + 0), field8, fieldC, &out);
    t3 = out.f3;
    t0 = out.f0;
    *(s32 *)(dst + 4) = t0;
    *(s32 *)(dst + 8) = t3;
    *(s32 *)(dst + 0xC) = fieldC;
    t1 = *(volatile s32 *)((u8 *)&out + 0x4);
    t4 = *(volatile s32 *)((u8 *)&out + 0x10);
    *(s32 *)(dst + 0x14) = t1;
    *(s32 *)(dst + 0x18) = t4;
    *(s32 *)(dst + 0x1C) = fieldC;
    t5 = out.f5;
    t2 = out.f2;
    *(s32 *)(dst + 0x24) = t2;
    *(s32 *)(dst + 0x28) = t5;
    *(s32 *)(dst + 0x2C) = fieldC;
common:
    *(s32 *)(dst + 0x4C) = *(s32 *)(src + 0x30);
    fn_801AD560(*(void **)(self + 0xAC), &lo[0], &lo[1]);
    fieldC = 3;
    *(s32 *)(dst + 0x50) = lo[0];
    *(s32 *)(dst + 0x54) = lo[1];
    *(s32 *)(dst + 0x58) = 0;
    *(s32 *)(dst + 0x5C) = 0;

    val = *(s32 *)(self + 0x8C);
    if (val == 2) goto d2_2;
    if (val >= 2) goto d2_4;
    if (val >= 1) goto d2_1;
    goto d2_def;
d2_4:
    if (val >= 4) goto d2_def;
    goto d2_3;
d2_1:
    fieldC = 1;
    goto d2_done;
d2_2:
    fieldC = 2;
    goto d2_done;
d2_3:
    fieldC = 3;
    goto d2_done;
d2_def:
    fn_801E0538(base + 0x4EC);
d2_done:
    *(s32 *)(dst + 0x60) = fieldC;

    fieldC = 1;
    val = *(s32 *)(self + 0x90);
    if (val == 2) goto d3_2;
    if (val >= 2) goto d3_4;
    if (val >= 1) goto d3_1;
    goto d3_def;
d3_4:
    if (val >= 4) goto d3_def;
    goto d3_3;
d3_1:
    fieldC = 1;
    goto d3_done;
d3_2:
    fieldC = 2;
    goto d3_done;
d3_3:
    fieldC = 3;
    goto d3_done;
d3_def:
    fn_801E0538(base + 0x4C8);
d3_done:
    *(s32 *)(dst + 0x64) = fieldC;

    *(s32 *)(dst + 0x68) = *(s32 *)(self + 0x94);
    *(s32 *)(dst + 0x6C) = *(s32 *)(self + 0x98);
    *(s32 *)(dst + 0x70) = *(s32 *)(self + 0x9C);

    fieldC = 1;
    val = *(s32 *)(self + 0xA0);
    switch (val) {
    case 0:
        fieldC = 0;
        break;
    case 1:
        fieldC = 1;
        break;
    default:
        fn_801E0538(base + 0x4A8);
        break;
    }
    *(s32 *)(dst + 0x74) = fieldC;

    fieldC = 1;
    val = *(s32 *)(self + 0xA4);
    switch (val) {
    case 0:
        fieldC = 0;
        break;
    case 1:
        fieldC = 1;
        break;
    default:
        fn_801E0538(base + 0x4A8);
        break;
    }
    *(s32 *)(dst + 0x78) = fieldC;
}
