#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_80169320(u32 arg0);

u32 fn_80160E14(u32 arg0, s32 arg1, f32 *arg2) {
    u8 *p;
    u8 *q;
    u16 n;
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
        {
            q = *(u8 **)(p + 0xC);
            n = *(u16 *)(q + 0xA);
            src = (f32 *)(q + 0x20);
            if (arg1 == -1) {
                arg1 = 0;
            }
            if (arg1 >= (s32)n) {
                return 0;
            }
            if (arg2 != NULL) {
                i = arg1 * 32;
                arg2[0] = src[i];
                s = src + i;
                arg2[1] = s[1];
                arg2[2] = s[2];
                arg2[3] = s[3];
            }
            return n;
        }
    }
    n = *(u16 *)(p + 0xA);
    src = (f32 *)(p + 0x20);
    if (arg1 >= (s32)n) {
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
            s = src + i;
            arg2[0] = s[0];
            arg2[1] = s[1];
            arg2[2] = s[2];
            arg2[3] = s[3];
        }
    }
    return n;
}
