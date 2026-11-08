#include "types.h"

extern const f32 lbl_17_rodata_C0;
extern u8 lbl_17_rodata_C8[];
extern u8 lbl_80385C90[];
extern u8 lbl_17_data_8[];
extern s32 fn_8001EEC0(u8 *);
extern void fn_800EB088(s32, u8, s32, s32);
extern void fn_80091E9C(s32, s32, s32, s32, f32, f32);
extern void fn_80020FD4(u8 *, s32, u8 *, u8 *);
extern void fn_8005E564(void *, void *, s32);

s32 fn_17_96E0(u8 *self, u8 *arg1, u8 *arg2) {
    u8 *base;
    u8 *p;
    s32 n;

    base = *(u8 **)(self + 0x100);
    base += *(u32 *)(self + 0x10C);

    if (base[0x196] != 0) {
        n = fn_8001EEC0(arg1);
        fn_800EB088((s32)(arg2 + 8), *(u8 *)(arg1 + 0x2A), 5, 0);
        fn_80091E9C(0x36, 0, 0, 0, *(f32 *)lbl_17_rodata_C8,
                    lbl_17_rodata_C0);
        *(u16 *)(self + 0xE2) += n;
        *(s16 *)(self + 0xDE) -= n;
        *(u32 *)(*(u8 **)(self + 0x100) + 0x214) += n;
        n = *(s16 *)(self + 0xDE);
        if (n <= 0) {
            u8 *st = *(u8 **)(self + 0x100);
            s32 k = *(u8 *)lbl_80385C90 * 0x18;
            s32 idx = *(u8 *)(st + 0x177) * 4;
            s32 v = *(s32 *)(lbl_17_data_8 + k + idx);
            u8 *p2;

            if (v >= 0)
                fn_8005E564(st, self + 0x70, v);
            *(u32 *)(*(u8 **)(self + 0x100) + 0x214) += *(s16 *)(self + 0xDE);
            p2 = *(u8 **)(self + 0x100);
            p2 += *(u32 *)(self + 0x10C);
            p2[0x168] = 4;
            p2 = *(u8 **)(self + 0x100);
            p2 += *(u32 *)(self + 0x10C) * 4;
            *(u32 *)(p2 + 0x1A4) = 0;
            *(u8 *)(*(u8 **)(self + 0x10) + 0x383) = 1;
        }
        if (n > 0) {
            *(u8 *)(*(u8 **)(self + 0x10) + 0x382) = 1;
        } else {
            fn_80020FD4(self, 6, arg1, arg2);
            if (n < 0)
                n = 0;
        }
        *(s16 *)(self + 0xDE) = n;
        *(s16 *)(*(u8 **)(self + 0x10) + 0xDE) = n;
        p = *(u8 **)(self + 0x100);
        p += *(u32 *)(self + 0x10C) * 4;
        *(u32 *)(p + 0x1D4) = (s16) n;
    } else {
        fn_80091E9C(0x80, 0, 0, 0, *(f32 *)lbl_17_rodata_C8,
                    lbl_17_rodata_C0);
    }
    return 0;
}
