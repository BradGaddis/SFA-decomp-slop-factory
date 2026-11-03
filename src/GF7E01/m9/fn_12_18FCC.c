#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_A78[];
extern const f32 lbl_12_rodata_A7C[];
extern const f32 lbl_12_rodata_A80[];
extern const f32 lbl_12_rodata_A8C[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_80020288(void *, s32);
extern void fn_801239BC(void);
extern void fn_12_193FC(void);
extern void fn_12_19368(void);
extern void fn_12_19278(void);
extern void fn_12_19274(void);
extern void fn_12_197A0(void);
extern void fn_12_1979C(void);
extern void fn_12_196C8(void);
extern void fn_12_196C4(void);

u32 fn_12_18FCC(u32 arg0, u8 *arg1) {
    u32 q;
    u32 p;

    p = (u32) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        *(u32 *) (p + 0x15C) = *(u32 *) arg0;
        fn_8002010C((void *) p, 4, 0x76);
        *(u16 *) (p + 0xC8) = 0x8100;
        *(u32 *) (p + 0xC4) = (u32) fn_801239BC;
        *(u32 *) (p + 0x20) = (u32) fn_12_193FC;
        *(u32 *) (p + 0x24) = (u32) fn_12_19368;
        *(u32 *) (p + 0x2C) = (u32) fn_12_19278;
        *(u32 *) (p + 0x28) = (u32) fn_12_19274;
        fn_80020288((void *) p, 4);
        *(u16 *) (p + 0x100) = 0x9000;
        *(u32 *) (p + 0xA8) = 0x664;
        *(f32 *) (p + 0x80) = lbl_12_rodata_A78[0];
        *(f32 *) (p + 0x84) = lbl_12_rodata_A8C[0];
        *(f32 *) (p + 0x88) = lbl_12_rodata_A78[0];
        *(u32 *) (p + 0x90) = 0;
        *(u32 *) (p + 0x94) = 0;
        *(u32 *) (p + 0x98) = 0;
        *(f32 *) (p + 0x170) = *(f32 *) (arg1 + 0x10);
        *(f32 *) (p + 0x174) = *(f32 *) (arg1 + 0x14);
        *(f32 *) (p + 0x178) = *(f32 *) (arg1 + 0x18);
        *(f32 *) (p + 0x194) = lbl_12_rodata_A78[0];
        *(f32 *) (p + 0x190) = lbl_12_rodata_A78[0];
        *(f32 *) (p + 0x198) = lbl_12_rodata_A7C[0];
        *(u32 *) (p + 0x1A0) = 0;
        *(u32 *) (p + 0x1A4) = 0;
        *(u32 *) (p + 0x1A8) = 0;
        *(u32 *) (p + 0x158) = 0;
        *(f32 *) (p + 0x164) = lbl_12_rodata_A80[0];
        *(u16 *) (p + 6) |= 1;
        q = (u32) fn_8003D1D4(lbl_802B2900, (s32) p, -1, 0x400);
        if (q != 0) {
            fn_8002010C((void *) q, 4, 0x76);
            *(u32 *) (q + 0x15C) = *(u32 *) p;
            *(u32 *) (q + 0x20) = (u32) fn_12_197A0;
            *(u32 *) (q + 0x24) = (u32) fn_12_1979C;
            *(u32 *) (q + 0x2C) = (u32) fn_12_196C8;
            *(u32 *) (q + 0x28) = (u32) fn_12_196C4;
            fn_80020288((void *) q, 4);
            *(u16 *) (q + 0x100) = 0x9000;
            *(u32 *) (q + 0xA8) = 0x665;
            *(f32 *) (q + 0x80) = lbl_12_rodata_A78[0];
            *(f32 *) (q + 0x84) = lbl_12_rodata_A8C[0];
            *(f32 *) (q + 0x88) = lbl_12_rodata_A78[0];
            *(u32 *) (q + 0x90) = 0;
            *(u32 *) (q + 0x94) = 0;
            *(u32 *) (q + 0x98) = 0;
            *(f32 *) (q + 0x170) = *(f32 *) (arg1 + 0x10);
            *(f32 *) (q + 0x174) = *(f32 *) (arg1 + 0x14);
            *(f32 *) (q + 0x178) = *(f32 *) (arg1 + 0x18);
            *(u32 *) (q + 0x180) = *(u32 *) (arg1 + 0x20);
            *(u32 *) (q + 0x184) = *(u32 *) (arg1 + 0x24);
            *(u32 *) (q + 0x188) = *(u32 *) (arg1 + 0x28);
            *(f32 *) (q + 0x194) = lbl_12_rodata_A78[0];
            *(f32 *) (q + 0x190) = lbl_12_rodata_A78[0];
            *(f32 *) (q + 0x198) = lbl_12_rodata_A7C[0];
            *(u32 *) (q + 0x1A0) = 0;
            *(u32 *) (q + 0x1A4) = 0;
            *(u32 *) (q + 0x1A8) = 0;
            *(u32 *) (q + 0x158) = 0;
            *(f32 *) (q + 0x164) = lbl_12_rodata_A80[0];
            *(u16 *) (q + 6) |= 1;
            *(u16 *) (q + 6) &= ~2;
        }
        if (q != 0) {
            *(u32 *) (q + 0x150) = p + 0x40;
        }
    }
    return p;
}
