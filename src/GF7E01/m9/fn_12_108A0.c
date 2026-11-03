#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_7B8[];
extern const f32 lbl_12_rodata_7BC[];
extern const f32 lbl_12_rodata_7C0[];
extern const f32 lbl_12_rodata_7C4[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8001F4C0(void *, s32);
extern u32 fn_80123238(void *, u8 *);
extern void fn_8003CFD0(void *, void *);
extern void fn_12_11D4C(void);
extern void fn_12_10AB8(void);
extern void fn_80123034(void);
extern void fn_12_11CC8(void);
extern void fn_80106FBC(f32 *);
extern void *memcpy(void *, const void *, u32);

u32 fn_12_108A0(u32 arg0, u8 *arg1) {
    u32 p = (u32) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x280);
    f32 n;
    u8 b;

    if (p != 0) {
        f32 v[32] __attribute__((aligned(16)));

        fn_8002010C((void *) p, 4, 0x7D);
        *(u16 *) (p + 0xC8) = 0x8100;
        *(u32 *) (p + 0xC4) = (u32) fn_12_11D4C;
        *(u16 *) (p + 6) &= ~2;
        *(u32 *) (p + 0x20) = (u32) fn_12_10AB8;
        *(u32 *) (p + 0x2C) = (u32) fn_80123034;
        if (fn_80123238((void *) p, arg1) != 0) {
            *(u16 *) (p + 0x100) &= ~0x1000;
            *(f32 *) (p + 0x110) = lbl_12_rodata_7B8[0] * *(f32 *) (p + 0x110);
            *(f32 *) (p + 0x114) = lbl_12_rodata_7B8[0] * *(f32 *) (p + 0x114);
            *(f32 *) (p + 0x118) = lbl_12_rodata_7B8[0] * *(f32 *) (p + 0x118);
            *(u32 *) (p + 0xA8) = 0x8B1;
            fn_8001F4C0((void *) p, 0x4B0);
            b = *(u8 *) (arg1 + 0x32);
            *(s16 *) (p + 0xE4) = b ? b : 5;
            if (*(u8 *) (arg1 + 0x33) != 0) {
                n = lbl_12_rodata_7BC[0] * (f32) * (u8 *) (arg1 + 0x33);
            } else {
                n = lbl_12_rodata_7C0[0];
            }
            *(f32 *) (p + 0x20C) = n;
            *(u32 *) (p + 0x1D8) = (u32) fn_12_11CC8;
            *(u16 *) (p + 0x1C4) = 0x30;
            *(f32 *) (p + 0x1CC) = lbl_12_rodata_7C4[0];
            *(f32 *) (p + 0x1D0) = lbl_12_rodata_7BC[0];
            *(u8 *) (p + 0x1C6) = 1;
            *(u8 *) (p + 0x1C7) = 1;
            fn_80106FBC(v);
            *(f32 *) (p + 0x168) = v[0];
            *(f32 *) (p + 0x16C) = v[1];
            *(f32 *) (p + 0x170) = v[2];
            *(u32 *) (p + 0x1F4) = 0x24000;
            *(u8 *) (p + 0x1F1) = 1;
            *(s8 *) (p + 0x23A) = -1;
            memcpy((void *) (p + 0x240), arg1, 0x40);
            *(u32 *) (p + 0x208) = -1;
            *(u8 *) (p + 0x1F0) = 0;
        } else {
            fn_8003CFD0(lbl_802B2900, (void *) p);
        }
    }
    return p;
}
