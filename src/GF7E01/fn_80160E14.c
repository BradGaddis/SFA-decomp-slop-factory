#include "types.h"

u32 fn_80169320(u32 arg0);

u32 fn_80160E14(u32 arg0, s32 arg1, f32 *arg2) {
    u8 *p;
    u8 *q;
    u32 n;
    f32 *src;
    f32 *s;
    s32 i;

    p = (u8 *)fn_80169320(arg0);
    if (p == NULL) {
        return 0;
    }
    switch (*(u8 *)(p + 8)) {
    case 1:
    case 2:
    case 3:
        q = *(u8 **)(p + 0xC);
        n = *(u16 *)(q + 0xA);
        src = (f32 *)(q + 0x20);
        if (arg1 == -1) {
            arg1 = 0;
        }
        if (arg1 >= (s32) n) {
            return 0;
        }
        if (arg2 != NULL) {
            i = arg1 * 32;
            arg2[0] = src[i];
            arg2[1] = src[i + 1];
            arg2[2] = src[i + 2];
            arg2[3] = src[i + 3];
        }
        break;
    default:
        n = *(u16 *)(p + 0xA);
        src = (f32 *)(p + 0x20);
        if (arg1 >= (s32) n) {
            return 0;
        }
        if (arg2 != NULL) {
            if (arg1 == -1) {
                arg2[0] = *(f32 *)(p + 0x10);
                arg2[1] = *(f32 *)(p + 0x14);
                arg2[2] = *(f32 *)(p + 0x18);
                arg2[3] = *(f32 *)(p + 0x1C);
            } else {
                i = arg1 * 32;
                src = src + i;
                arg2[0] = src[0];
                arg2[1] = src[1];
                arg2[2] = src[2];
                arg2[3] = src[3];
            }
        }
        break;
    }
    return n;
}
