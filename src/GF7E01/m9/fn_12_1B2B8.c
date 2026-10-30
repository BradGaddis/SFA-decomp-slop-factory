#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_AEC[];
extern const f32 lbl_12_rodata_AF0[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_12_1B3AC(void *, void *);
extern void fn_12_1B5D0(void);
extern void fn_12_1B5D4(void);
extern void fn_12_1B6A4(void);
extern void fn_12_1B714(void);
extern void fn_80020288(void *, s32);

u8 *fn_12_1B2B8(s32 arg0, u8 *arg1) {
    u8 *p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    f32 f;

    if (p != 0) {
        *(void **) (p + 0x20) = (void *) fn_12_1B714;
        *(void **) (p + 0x24) = (void *) fn_12_1B6A4;
        *(void **) (p + 0x2C) = (void *) fn_12_1B5D4;
        *(void **) (p + 0x28) = (void *) fn_12_1B5D0;
        fn_80020288(p, 4);
        *(u16 *) (p + 0x06) |= 1;
        fn_12_1B3AC(p, arg1);
        *(u32 *) (p + 0xA8) = 0x12E2;
        if (*(u8 *) (arg1 + 0x33) != 0) {
            f = lbl_12_rodata_AEC[0] * (f32) * (u8 *) (arg1 + 0x33);
        } else {
            f = lbl_12_rodata_AF0[0];
        }
        *(f32 *) (p + 0x254) = f;
    }
    return p;
}
