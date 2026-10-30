#include "types.h"

void fn_8_2938(u8* __restrict p, u32* __restrict q) {
    p[0x9a] = 1;
    *(u32*)(p+0x9c) = *q;
    p[0x99] = 0;
}
