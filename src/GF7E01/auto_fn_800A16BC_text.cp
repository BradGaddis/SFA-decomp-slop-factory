#include "types.h"

extern "C" {
extern u8 lbl_802B2900[];
extern u8 lbl_802A2B60[];
extern f32 lbl_80248A90[];
extern f32 lbl_80388B34;
extern f32 lbl_80388B38;
extern f32 lbl_80388B5C;
extern f32 lbl_80388B60;
extern u32 lbl_80385FF8;

u8 *fn_8003D1D4(void *, u8 *, s32, u32);
u32 fn_800A18DC();
}

extern "C" u8 *fn_800A16BC(u8 *p) {
    
    u8 *q;
    f32 c;

    p = fn_8003D1D4(lbl_802B2900, p, -1, 0x38);
    if (p != 0) {
    p[4] = 0;
    switch (lbl_802A2B60[0x13E]) {
    case 1:
        c = lbl_80388B34;
        lbl_80248A90[0] = c;
        lbl_80248A90[1] = c;
        lbl_80248A90[2] = c;
        q = fn_8003D1D4(lbl_802B2900, p, -1, 0xE0);
        if (q != 0) {
            lbl_80385FF8 = (u32)q;
            *(f32 *)(q + 0xC8) = lbl_80388B34;
            *(u32 *)(q + 0x2C) = (u32)fn_800A18DC;
            q[4] = 0;
            *(u16 *)(q + 6) |= 1;
        }
        break;
    case 10:
        lbl_80248A90[0] = lbl_80388B38;
        lbl_80248A90[1] = lbl_80388B5C;
        lbl_80248A90[2] = lbl_80388B60;
        q = fn_8003D1D4(lbl_802B2900, p, -1, 0xE0);
        if (q != 0) {
            lbl_80385FF8 = (u32)q;
            *(f32 *)(q + 0xC8) = lbl_80388B34;
            *(u32 *)(q + 0x2C) = (u32)fn_800A18DC;
            q[4] = 0;
            *(u16 *)(q + 6) |= 1;
        }
        break;
    case 2:
    case 6:
    case 7:
    case 8:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 9:
    case 11:
    default:
        c = lbl_80388B38;
        lbl_80248A90[0] = c;
        lbl_80248A90[1] = c;
        lbl_80248A90[2] = c;
        q = fn_8003D1D4(lbl_802B2900, p, -1, 0xE0);
        if (q != 0) {
            lbl_80385FF8 = (u32)q;
            *(f32 *)(q + 0xC8) = lbl_80388B34;
            *(u32 *)(q + 0x2C) = (u32)fn_800A18DC;
            q[4] = 0;
            *(u16 *)(q + 6) |= 1;
        }
        break;
    }
    }
    return p;
}
