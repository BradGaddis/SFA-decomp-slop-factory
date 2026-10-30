#include "types.h"

extern s32 fn_13_2ECC(s32, void *, s32);

s32 fn_13_2A80(s32 a, u8 *p) {
    s32 n = *(s16 *)(p + 0x1A);
    s32 i;
    s32 r = 0;
    for (i = 0; i < n; i++) {
        r = fn_13_2ECC(a, p, 1);
    }
    return r;
}
