#include "types.h"

extern void memcpy(void *, void *, u32);

u32 fn_8019DCD4(u8 * __restrict arg0, s32 arg1, u32 * __restrict arg2, void * __restrict arg3, s16 * __restrict arg4, s16 * __restrict arg5) {
    u8 *self = arg0;
    s32 err = 0;
    u8 tag;
    s32 n;
    u8 *p;
    s32 off;

    *arg2 = 0;
    if ((arg1 < 0x14) != 0) {
        err = -1;
    } else if (*(u16 *)self != 0x8000) {
        err = -2;
    } else if (*(s16 *)(self + 2) < 0x10) {
        err = -1;
    } else {
        tag = *(u8 *)(self + 0x12);
    }
    if (err != 0) {
        return (u32)err;
    }
    if (tag == 4) {
        n = 0x48;
    } else {
        n = 0x3C;
    }
    if (arg1 < n) {
        return -1U;
    }
    if (*(u16 *)self != 0x8000) {
        return -2U;
    }
    if (*(s16 *)(self + 2) < n - 4) {
        return -1U;
    }
    if (tag == 4) {
        off = 0x20;
    } else {
        off = 0x14;
    }
    p = self + off;
    off += 4;
    if (*(s16 *)(p + 2) != 0) {
        off += 0x14;
    }
    p = self + off;
    if ((((p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3])) != 0x41494E46) {
        return -2U;
    }
    *arg2 = *(u32 *)(p + 4);
    memcpy(arg3, p + 8, 0x10);
    p = self + off;
    *arg4 = *(s16 *)(p + 0x18);
    arg5[0] = *(s16 *)(p + 0x1C);
    arg5[1] = *(s16 *)(p + 0x1E);
    return 0;
}
