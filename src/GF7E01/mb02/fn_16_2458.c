#include "types.h"

extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_16_433C(void *, void *);
extern u32 lbl_16_rodata_134[3];
extern u8 lbl_802B2900[0x80];

u8 *fn_16_2458(void *arg) {
    u8 *p;
    u32 tmp[3];

    p = fn_8003D1D4(lbl_802B2900, arg, -1, 0x400);
    if (p != 0) {
        tmp[0] = lbl_16_rodata_134[0];
        tmp[1] = lbl_16_rodata_134[1];
        tmp[2] = lbl_16_rodata_134[2];
        fn_16_433C(p, tmp);
    }
    return p;
}
