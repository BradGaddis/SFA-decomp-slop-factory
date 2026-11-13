#include "types.h"

extern M2C_UNK lbl_802B25B0;
extern const f32 lbl_80385AF8;
extern const f32 lbl_8038736C;

s32 fn_8003711C(u32 arg0, u8 arg1, u32 arg2, u8 arg3) {
    u16 s0;
    s32 i;
    u8 *p;

    if (arg1 >= 4) {
        return -1;
    }
    if (arg3 >= 4) {
        return -1;
    }
    p = (u8 *) &lbl_802B25B0;
    for (i = 0; i < 0x10; i++) {
        if (*(u32 *) p != 0) {
            p += 0x20;
            continue;
        }
        *(u32 *) (p + 0) = arg2;
        *(u32 *) (p + 8) = *(u32 *) arg2;
        *(u32 *) (p + 4) = arg0;
        *(u32 *) (p + 0xC) = *(u32 *) arg0;
        *(s16 *) (p + 0x12) = (s16) (s32) (lbl_8038736C * -lbl_80385AF8);
        *(s16 *) (p + 0x16) = 0;
        *(s16 *) (p + 0x14) = 0;
        p[0x10] = arg3;
        p[0x11] = arg1;
        p[0x1C] = 0;
        return i;
    }
    return -1;
}
