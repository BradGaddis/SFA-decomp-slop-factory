#include "types.h"

extern s32 fn_8019E0D8();

s32 fn_801A21B4(u8 *p, s32 n, u32 *out) {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    s16 v;
    u32 w0;
    u32 w1;
    u32 w2;

    if (n < 2) {
        return 0;
    }
    if (*(u16 *)p != 0x8000) {
        return 0;
    }
    if (fn_8019E0D8(p, n, &v, &b0, &b1, &b2, &b3, &w0, &w1, &w2) < 0) {
        return 0;
    }
    *out = v;
    return 1;
}
