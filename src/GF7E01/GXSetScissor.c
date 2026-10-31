#include "types.h"

extern u32* __GXData;

#define WG8 (*(volatile u8*) 0xCC008000)
#define WG32 (*(volatile u32*) 0xCC008000)

#define SET_REG_FIELD(reg, size, shift, val) \
    do { \
        (reg) = ((u32) __rlwimi((u32) (reg), (val), (shift), 32 - (shift) - (size), 31 - (shift))); \
    } while (0)

void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht) {
    u32* gx = __GXData;
    u32 tp;
    u32 lf;
    u32 bm;
    u32 rt;

    tp = top + 342;
    lf = left + 342;
    bm = tp + ht - 1;
    rt = lf + wd - 1;

    SET_REG_FIELD(gx[0x3E], 11, 0, tp);
    SET_REG_FIELD(gx[0x3E], 11, 12, lf);
    SET_REG_FIELD(gx[0x3F], 11, 0, bm);
    SET_REG_FIELD(gx[0x3F], 11, 12, rt);

    WG8 = 0x61;
    WG32 = gx[0x3E];
    WG8 = 0x61;
    WG32 = gx[0x3F];
    *(u16*) ((u8*) gx + 2) = 0;
}
