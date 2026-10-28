#include "types.h"

void fn_800E344C(u8* __restrict dst, u8* __restrict src) {
    s32 i;

    if (*(u32*) src == 0xFFFFFFFF) {
        return;
    }
    for (i = 0; i < 4; i++) {
        dst[i] = (u8) ((dst[i] * src[i]) >> 8);
    }
}
