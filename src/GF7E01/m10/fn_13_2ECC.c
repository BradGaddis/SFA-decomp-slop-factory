#include "types.h"

extern void fn_13_2B50();
extern s8 lbl_13_data_80[];
extern s16 lbl_13_rodata_1B8;
extern const f32 lbl_13_rodata_1C0;
extern const f32 lbl_13_rodata_1C4;
extern const f32 lbl_13_rodata_1E8[1];
extern const f32 lbl_13_rodata_1EC;
extern const f32 lbl_13_rodata_1F0;
extern u8 lbl_802B2900[];

extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(u8 *, s32, s32);
extern void *fn_800554C8(u8 *, s32, s32, s32);
extern void fn_80020BC4(void *);

u32 fn_13_2ECC(s32 arg0, u8 *arg1, s16 arg2) {
    u8 *self = arg1;
    u8 *p;
    void *q;
    s16 t;

    if (!self) {
        return 0U;
    }
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        fn_8002010C(p, 4, 0);
        *(s16 *)(p + 0x178) = arg2;
        if (*(s16 *)(p + 0x178) != 0) {
            *(s32 *)(p + 0xA8) = lbl_13_rodata_1B8;
        } else {
            t = *(s16 *)(self + 0x14);
            q = fn_800554C8(p, 0, t >= 5, t);
            *(void **)(p + 0x17C) = q;
            if (q != 0) {
                *(u32 *)(p + 0x180) = *(u32 *)q;
            }
            *(u16 *)(p + 6) &= 0xFFFE;
        }
        *(s8 *)(p + 0xAC) = 2;
        *(void **)(p + 0x20) = (void *)&fn_13_2B50;
        *(f32 *)(p + 0xEC) = lbl_13_rodata_1E8[0];
        *(f32 *)(p + 0xF0) = lbl_13_rodata_1C4;
        *(f32 *)(p + 0x80) = *(f32 *)(self + 8);
        *(f32 *)(p + 0x84) = *(f32 *)(self + 0xC);
        *(f32 *)(p + 0x88) = *(f32 *)(self + 0x10);
        *(s16 *)(p + 0x176) = lbl_13_data_80[*(s16 *)(self + 0x14)];
        *(f32 *)(p + 0x168) = *(s16 *)(self + 2);
        *(f32 *)(p + 0x150) = *(f32 *)(p + 0x80);
        *(f32 *)(p + 0x154) = *(f32 *)(p + 0x84);
        *(f32 *)(p + 0x158) = *(f32 *)(p + 0x88);
        *(f32 *)(p + 0x15C) = *(s16 *)(self + 0x16);
        *(f32 *)(p + 0x160) = *(s16 *)(self + 0x18);
        fn_80020BC4(p + 0x100);
        if (*(s16 *)(p + 0x178) != 0) {
            *(f32 *)(p + 0x114) = lbl_13_rodata_1EC;
            *(f32 *)(p + 0x118) = lbl_13_rodata_1C0;
        } else {
            *(f32 *)(p + 0x114) = lbl_13_rodata_1F0;
            *(f32 *)(p + 0x118) = lbl_13_rodata_1EC;
        }
    }
    return (u32)p;
}
