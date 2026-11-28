#pragma opt_loop_invariants off
#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_13_bss_8[];
extern u8 lbl_80230734[];
extern u8 lbl_80232E38[];
extern const f32 lbl_13_rodata_17C[];
extern const f32 lbl_13_rodata_178[];
extern s32 fn_800203E4(s32);
extern f32 fn_8015F068(s32);
extern f32 fn_8015EFD0(s32);
extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_13_16C8(void);
extern void fn_13_168C(void);
extern void fn_8001F4C0(void *, s32);
extern void fn_800950A4(void *, void *, void *, void *);
extern void fn_80094D18(void *, s32);

s32 fn_13_1810(u8 *arg0, u8 *arg1) {
    s32 n = *(s16 *)(arg1 + 0x1A);
    u8 *arena = lbl_802B2900;

    while (n-- > 0) {
        s32 k = fn_800203E4(0xFFF) * 16;
        f32 a = (f32)fn_800203E4(0x3E8) / lbl_13_rodata_17C[0];
        f32 t = (f32) * (s16 *)(arg1 + 0x16) * a;
        f32 y = t * fn_8015F068(k) + *(f32 *)(arg1 + 8);
        f32 z = t * fn_8015EFD0(k) + *(f32 *)(arg1 + 0x10);
        f32 x = *(f32 *)(arg1 + 0xC);
        s16 p = *(s16 *)(arg1 + 2);
        u8 *o = fn_8003D1D4(arena, arg0, -1, 0x400);

        if (o != NULL) {
            fn_8002010C(o, 4, 0x1B);
            *(void **)(o + 0x20) = fn_13_16C8;
            *(void **)(o + 0x2C) = fn_13_168C;
            fn_8001F4C0(o, 0xA);
            *(u16 *)(o + 0xE4) = 1;
            *(u32 *)(o + 0xA8) = 0x64A;
            *(u16 *)(o + 0xC8) |= 0x8000;
            *(u16 *)(o + 0xC8) |= 0x4000;
            *(f32 *)(o + 0x80) = y;
            *(f32 *)(o + 0x84) = x;
            *(f32 *)(o + 0x88) = z;
            *(u32 *)(o + 0x94) = fn_800203E4(0x7FFF) * 2;
            *(f32 *)(o + 0xA4) = lbl_13_rodata_178[0];
            *(f32 *)(o + 0xA0) = lbl_13_rodata_178[0];
            *(f32 *)(o + 0x9C) = lbl_13_rodata_178[0];
            *(s16 *)(o + 0x100) = p;
            fn_800950A4(o + 0x104, lbl_13_bss_8, lbl_80230734 + 0x34,
                        lbl_80232E38 + 0x7A4);
            fn_80094D18(o + 0x104, 6);
        }
    }
    return 0;
}