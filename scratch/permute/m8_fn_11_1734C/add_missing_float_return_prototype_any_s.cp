#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern f32 lbl_11_rodata_CB8;
extern f32 lbl_11_rodata_CBC;
extern f32 lbl_11_rodata_CC0;
extern f32 lbl_11_rodata_CC8;
extern f32 lbl_11_rodata_D04;

extern void fn_11_3C2E4(s16);
extern void fn_11_3C504(void *, Vec *, s32, f32, f32);
extern void fn_11_41ADC(void *, void *, void *, void *);
extern s32 fn_8001EEC0(void *);
extern "C" u8 * fn_8001F194(u16);
extern "C" void fn_800EB088(f32 *, u8, s32, s32);
extern void fn_80020FD4(void *, s32, void *, void *);
extern void fn_8009145C(s32, f32 *, f32, s32, s32, f32);

s32 fn_11_1734C(u8 *self, u8 *arg1, u8 *arg2) {
    Vec sp __attribute__((aligned(16)));
    s16 t;
    s32 n;
    u8 *r;

    *(u16 *) (self + 0x12E) |= 0x200;
    switch (*(s16 *) (self + 0xF4)) {
    case 0x21:
    case 0x22:
    case 0x2A:
    case 0x2B:
        break;
    case 0x2C:
    case 0x2D:
    case 0x42: {
        u16 m = *(u16 *) (arg1 + 0x28);
        if (m == 0 || m == 8) {
            if (*(s16 *) (self + 0xF4) == 0x42) {
                *(u8 *) (arg2 + 0x20) = 0x1D;
            } else {
                *(u8 *) (arg2 + 0x20) = 0x1C;
            }
            fn_11_3C2E4(*(s16 *) (self + 0xF4));
            return 0;
        }
        break;
    } }
    n = fn_8001EEC0(arg1);
    if (*(u16 *) (arg1 + 0x28) == 0x45) {
        n = 0;
    }
    /* add `extern f32 fn_8001F194(s32);` at file scope if retail shows a bare `bl` with no conversion */
    r = fn_8001F194(*(u16 *) (arg1 + 0x28));
    *(f32 *) (self + 0x1CC) = *(f32 *) (arg2 + 8);
    *(f32 *) (self + 0x1D0) = *(f32 *) (arg2 + 0xC);
    *(f32 *) (self + 0x1D4) = *(f32 *) (arg2 + 0x10);
    if (*(s16 *) (r + 6) > 0) {
        t = *(s16 *) (self + 0xF4);
        if (t != 0x21 && t != 0x22 && (u16) (t - 0x2A) > 1U) {
            if ((u16) (t - 0x2C) > 1U && t != 0x42) {
                goto block_30;
            }
            if (*(u16 *) (arg1 + 0x28) == 0x26) {
                goto block_30;
            }
            if (*(s16 *) (self + 0xDE) - n > 0) {
                goto block_30;
            }
        }
        fn_11_41ADC(self + 0x40, self + 0x1A0, self + 0x1B0, arg1);
        t = *(s16 *) (self + 0xF4);
        if (t == 0x2C || t == 0x2D || t == 0x42) {
            *(f32 *) (self + 0x1A4) *= lbl_11_rodata_D04;
        }
        if (*(u16 *) (arg1 + 0x28) == 0x26) {
            *(u16 *) (self + 0x12E) |= 0x1000;
        }
        *(u16 *) (self + 0x12E) |= 0x40;
    }
block_30:
    if (*(s16 *) (self + 0xDE) > 0 && n > 0) {
        *(s16 *) (self + 0xDE) -= n;
        fn_800EB088((f32 *) (arg2 + 8), *(u8 *) (arg1 + 0x2A), 5, 0);
        *(f32 *) (self + 0xE8) = lbl_11_rodata_CC0;
        if (*(s16 *) (self + 0xDE) <= 0) {
            *(s16 *) (self + 0xDE) = 0;
            *(u16 *) (self + 6) &= 0xFFFFFFFD;
            fn_80020FD4(self, 6, arg1, arg2);
            return 1;
        }
        fn_8009145C(0x36, (f32 *) (self + 0x80), lbl_11_rodata_CC0, 0, 0,
                    lbl_11_rodata_CBC);
    }
    sp.x = *(f32 *) (self + 0x80) - *(f32 *) (arg2 + 8);
    sp.y = *(f32 *) (self + 0x84) - *(f32 *) (arg2 + 0xC);
    sp.z = *(f32 *) (self + 0x88) - *(f32 *) (arg2 + 0x10);
    fn_11_3C504(self + 0x160, &sp, 0, lbl_11_rodata_CC8, lbl_11_rodata_CB8);
    return 0;
}
