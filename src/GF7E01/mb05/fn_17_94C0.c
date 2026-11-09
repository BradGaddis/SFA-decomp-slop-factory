#include "types.h"

typedef struct S_fn_17_94C0_bit {
    u8 top:1;
    u8 low:7;
} S_fn_17_94C0_bit;

extern void *fn_8003D1D4(void *, void *, s32, u32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8001F4C0(void *, u16);
extern s16 fn_80067D2C(s32, void *, s32, void *, s32);
extern void fn_17_96E0(s32, s32, s32, f32, f32);
extern void fn_17_98D0(void);
extern void fn_17_9940(void);
extern void fn_17_99BC(void);
extern void fn_17_B548(void);
extern u8 lbl_17_data_E8[];
extern u8 *lbl_17_bss_268;
extern f32 lbl_17_rodata_C0[];
extern u8 lbl_802B2900[];

void fn_17_94C0(u8 *a, u8 *b) {
    u8 *q;
    u8 *d;
    s16 n;
    s32 v;
    f32 z;

    a = fn_8003D1D4(lbl_802B2900, a, -1, 0x190);
    if (a != 0) {
        fn_8002010C(a, 4, 0x95);
        fn_8001F4C0(a, (u16)*(s16 *)lbl_17_bss_268);
        *(s16 *)(a + 0xE4) = *(s16 *)(lbl_17_bss_268 + 2);
        n = *(s16 *)(a + 0xDE);
        *(void **)(a + 0xC4) = (void *)fn_17_96E0;
        *(void **)(a + 0x20) = (void *)&fn_17_99BC;
        *(void **)(a + 0x24) = (void *)&fn_17_9940;
        *(void **)(a + 0x2C) = (void *)&fn_17_98D0;
        d = lbl_17_data_E8;
        v = *(s32 *)(d + 0x14);
        if (v >= 0) {
            *(s32 *)(a + 0xA8) = v;
        } else {
            *(s32 *)(a + 0xA8) = 0;
            *(void **)(a + 0x2C) = 0;
            *(u16 *)(a + 6) &= 0xFFFE;
        }
        *(f32 *)(a + 0x80) = *(f32 *)(d + 0x1C);
        *(f32 *)(a + 0x84) = *(f32 *)(d + 0x20);
        *(f32 *)(a + 0x88) = *(f32 *)(d + 0x24);
        *(s32 *)(a + 0x98) = 0;
        *(s32 *)(a + 0x94) = 0;
        *(s32 *)(a + 0x90) = 0;
        ((S_fn_17_94C0_bit *)(a + 0xB0))->top = 1;
        if (*(s32 *)(d + 0x18) >= 0) {
            *(s16 *)(a + 0xDC) = fn_80067D2C(*(s32 *)(d + 0x18), a, 0, a + 0x40, 0x1801);
            *(u16 *)(a + 0xC8) |= 0x2000;
            *(void **)(a + 0x28) = (void *)&fn_17_B548;
        }
        *(s8 *)(a + 0xCC) = 7;
        q = *(u8 **)(a + 0x10);
        q = *(u8 **)(q + 0x10);
        q = *(u8 **)(q + 0x10);
        q = *(u8 **)(q + 0x10);
        q = *(u8 **)(q + 0x10);
        *(u8 **)(a + 0x100) = q;
        *(s32 *)(a + 0x104) = *(s32 *)(*(u8 **)(a + 0x100) + 0xC8);
        *(s32 *)(a + 0x108) = 0;
        *(u8 **)(a + 0x10C) = b;
        *(s32 *)(a + 0x90) = 0x4000;
        *(s32 *)(a + 0x94) = 0x4000;
        *(s32 *)(a + 0x98) = 0;
        *(s32 *)(a + 0x178) = 0x161F;
        z = lbl_17_rodata_C0[0];
        *(f32 *)(a + 0x158) = z;
        *(f32 *)(a + 0x154) = z;
        *(f32 *)(a + 0x150) = z;
        *(s32 *)(a + 0x160) = 0x4000;
        *(s32 *)(a + 0x164) = 0x4000;
        *(s32 *)(a + 0x168) = 0;
        *(f32 *)(a + 0x174) = z;
        *(f32 *)(a + 0x170) = z;
        *(f32 *)(a + 0x16C) = z;
        *(u8 *)(a + 0x17C) = 0;
        *(u16 *)(a + 0x180) = 0;
        q = *(u8 **)(a + 0x100);
        *(s32 *)(q + 0x204) = *(s32 *)(q + 0x204) + n;
        *(s16 *)(*(u8 **)(a + 0x10) + 0xDE) = n;
        *(s32 *)(*(u8 **)(a + 0x100) + *(s32 *)(a + 0x10C) * 4 + 0x1D4) = n;
    }
}
