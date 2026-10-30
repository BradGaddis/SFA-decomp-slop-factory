#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_AB8[];
extern const f32 lbl_12_rodata_ABC[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_80020288(void *, s32);
extern void fn_8001F4C0(void *, s32);
extern void fn_801239BC(void);
extern void fn_12_1AACC(void *, void *);
extern void fn_12_1ACD4(void);
extern void fn_12_1AD34(void);
extern void fn_12_1AE30(void);
extern void fn_12_1AE9C(void);

u8 *fn_12_1A9A4(s32 arg0, u8 *arg1) {
    u8 *p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);

    if (p != 0) {
        f32 n;

        fn_8002010C(p, 4, 0x23);
        *(u16 *) (p + 0xC8) = 0xC100;
        *(void **) (p + 0xC4) = (void *) fn_801239BC;
        *(void **) (p + 0x20) = (void *) fn_12_1AE9C;
        *(void **) (p + 0x24) = (void *) fn_12_1AE30;
        *(void **) (p + 0x2C) = (void *) fn_12_1AD34;
        *(void **) (p + 0x28) = (void *) fn_12_1ACD4;
        fn_80020288(p, 4);
        *(u16 *) (p + 0x06) |= 1;
        fn_12_1AACC(p, arg1);
        *(u32 *) (p + 0xA8) = 0x5B4;
        fn_8001F4C0(p, 0x3C);
        if (*(u8 *) (arg1 + 0x33) != 0) {
            n = lbl_12_rodata_AB8[0] * (f32) * (u8 *) (arg1 + 0x33);
        } else {
            n = lbl_12_rodata_ABC[0];
        }
        *(f32 *) (p + 0x254) = n;
    }
    return p;
}
