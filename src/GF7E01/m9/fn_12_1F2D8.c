#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_12_rodata_C7C[];
extern const f32 lbl_12_rodata_C18;
extern const f64 lbl_12_rodata_C30;
extern const f32 lbl_12_rodata_C5C;
extern const f32 lbl_12_rodata_C60;

extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_12_1EA50(void);
extern void fn_12_1EA4C(void);
extern void fn_12_1E090(void);
extern void fn_12_1E094(void);
extern void fn_800139B8(void *, void *, u32, void *);
extern void fn_800134B4(void *, void *, void *);
extern void fn_8001475C(void *, void *);
extern s32 fn_80067D2C(s32, void *, void *, s32, s32);

void *fn_12_1F2D8(s32 arg0, s32 arg1, s32 arg2, f32 *arg3, s16 *arg4,
                  f32 arg5) {
    u8 bufB[0x30];
    u8 bufA[0x30];
    u8 *p;
    u8 *q;
    s32 i;

    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        *(u16 *) (p + 0x0E) = 0x3F0;
        *(u32 *) (p + 0x1C) = (u32) lbl_12_rodata_C7C;
        *(u32 *) (p + 0x20) = (u32) fn_12_1EA50;
        *(u32 *) (p + 0x24) = (u32) fn_12_1EA4C;
        *(u32 *) (p + 0x28) = (u32) fn_12_1E090;
        *(u32 *) (p + 0x2C) = (u32) fn_12_1E094;
        *(u16 *) (p + 0x06) |= 1;
        *(f32 *) (p + 0xFC) = arg3[0];
        *(f32 *) (p + 0x100) = arg3[1];
        *(f32 *) (p + 0x104) = arg3[2];
        *(s16 *) (p + 0x10E) = arg4[0];
        *(s16 *) (p + 0x110) = arg4[1];
        *(s16 *) (p + 0x112) = arg4[2];
        *(s16 *) (p + 0x118) = arg1;
        *(s16 *) (p + 0x11A) = arg2;
        *(f32 *) (p + 0xF0) = lbl_12_rodata_C5C * (f32) arg2;
        *(f32 *) (p + 0xF4) = lbl_12_rodata_C60;
        *(f32 *) (p + 0xF8) = lbl_12_rodata_C5C * (f32) arg1;
        *(s16 *) (p + 0x108) = 0;
        *(s16 *) (p + 0x10A) = 0;
        *(s16 *) (p + 0x10C) = 0;
        fn_800139B8(bufB, arg4, 4, arg3);
        fn_800139B8(bufA, p + 0x108, 4, p + 0xF0);
        fn_800134B4(p + 0xC0, bufA, bufB);
        *(f32 *) (p + 0x114) = lbl_12_rodata_C18;
        *(s16 *) (p + 0x11C) = arg1;
        *(s16 *) (p + 0x11E) = arg2;
        i = 0;
        q = p;
        do {
            fn_8001475C(q + 0x130, p + 0xC0);
            *(f32 *) (q + 0x160) = lbl_12_rodata_C18;
            *(f32 *) (q + 0x164) = lbl_12_rodata_C18;
            *(f32 *) (q + 0x168) = lbl_12_rodata_C18;
            *(f32 *) (q + 0x16C) = lbl_12_rodata_C18;
            *(f32 *) (q + 0x170) = lbl_12_rodata_C18;
            *(f32 *) (q + 0x174) = lbl_12_rodata_C18;
            *(u16 *) (q + 0x178) = fn_80067D2C(0x26A, p, q + 0x130, 0, 0x1001);
            i++;
            q += 0x4C;
        } while (i < 9);
        *(u16 *) (p + 0x124) = 0;
        *(f32 *) (p + 0x12C) = arg5;
        *(u16 *) (p + 0x120) = 0;
        *(u16 *) (p + 0x122) = 0;
        *(s16 *) (p + 0x126) = -1;
        *(u32 *) (p + 0x128) = 0;
    }
    return p;
}
