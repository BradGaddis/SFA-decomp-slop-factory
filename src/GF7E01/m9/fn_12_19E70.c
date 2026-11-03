#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_AA0[];
extern const f32 lbl_12_rodata_AA4[];
extern const f32 lbl_12_rodata_AA8[];
extern const f32 lbl_12_rodata_AAC[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_80020288(void *, s32);
extern void fn_801239BC(void);
extern void fn_12_1A288(void);
extern void fn_12_1A1F4(void);
extern void fn_12_1A104(void);
extern void fn_12_1A100(void);
extern void fn_12_1A62C(void);
extern void fn_12_1A628(void);
extern void fn_12_1A554(void);
extern void fn_12_1A550(void);

u32 fn_12_19E70(u32 arg0, u8 *arg1) {
    u32 q;
    u32 p;

    p = (u32) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        *(u32 *) (p + 0x15C) = *(u32 *) arg0;
        fn_8002010C((void *) p, 4, 0x76);
        *(u16 *) (p + 0xC8) = 0x8100;
        *(u32 *) (p + 0xC4) = (u32) fn_801239BC;
        *(u32 *) (p + 0x20) = (u32) fn_12_1A288;
        *(u32 *) (p + 0x24) = (u32) fn_12_1A1F4;
        *(u32 *) (p + 0x2C) = (u32) fn_12_1A104;
        *(u32 *) (p + 0x28) = (u32) fn_12_1A100;
        fn_80020288((void *) p, 4);
        *(u16 *) (p + 0x100) = 0x9000;
        *(u32 *) (p + 0xA8) = 0x668;
        *(f32 *) (p + 0x80) = lbl_12_rodata_AA0[0];
        *(f32 *) (p + 0x84) = lbl_12_rodata_AAC[0];
        *(f32 *) (p + 0x88) = lbl_12_rodata_AA0[0];
        *(u32 *) (p + 0x90) = 0;
        *(u32 *) (p + 0x94) = 0;
        *(u32 *) (p + 0x98) = 0;
        *(f32 *) (p + 0x170) = *(f32 *) (arg1 + 0x10);
        *(f32 *) (p + 0x174) = *(f32 *) (arg1 + 0x14);
        *(f32 *) (p + 0x178) = *(f32 *) (arg1 + 0x18);
        *(f32 *) (p + 0x194) = lbl_12_rodata_AA0[0];
        *(f32 *) (p + 0x190) = lbl_12_rodata_AA0[0];
        *(f32 *) (p + 0x198) = lbl_12_rodata_AA4[0];
        *(u32 *) (p + 0x1A0) = 0;
        *(u32 *) (p + 0x1A4) = 0;
        *(u32 *) (p + 0x1A8) = 0;
        *(u32 *) (p + 0x158) = 0;
        *(f32 *) (p + 0x160) = lbl_12_rodata_AA8[0];
        *(u16 *) (p + 6) |= 1;
        q = (u32) fn_8003D1D4(lbl_802B2900, (s32) p, -1, 0x400);
        if (q != 0) {
            *(u32 *) (q + 0x15C) = *(u32 *) p;
            fn_8002010C((void *) q, 4, 0x76);
            *(u32 *) (q + 0x20) = (u32) fn_12_1A62C;
            *(u32 *) (q + 0x24) = (u32) fn_12_1A628;
            *(u32 *) (q + 0x2C) = (u32) fn_12_1A554;
            *(u32 *) (q + 0x28) = (u32) fn_12_1A550;
            fn_80020288((void *) q, 4);
            *(u16 *) (q + 0x100) = 0x9000;
            *(u32 *) (q + 0xA8) = 0x669;
            *(f32 *) (q + 0x80) = lbl_12_rodata_AA0[0];
            *(f32 *) (q + 0x84) = lbl_12_rodata_AAC[0];
            *(f32 *) (q + 0x88) = lbl_12_rodata_AA0[0];
            *(u32 *) (q + 0x90) = 0;
            *(u32 *) (q + 0x94) = 0;
            *(u32 *) (q + 0x98) = 0;
            *(f32 *) (q + 0x170) = *(f32 *) (arg1 + 0x10);
            *(f32 *) (q + 0x174) = *(f32 *) (arg1 + 0x14);
            *(f32 *) (q + 0x178) = *(f32 *) (arg1 + 0x18);
            *(f32 *) (q + 0x194) = lbl_12_rodata_AA0[0];
            *(f32 *) (q + 0x190) = lbl_12_rodata_AA0[0];
            *(f32 *) (q + 0x198) = lbl_12_rodata_AA4[0];
            *(u32 *) (q + 0x1A0) = 0;
            *(u32 *) (q + 0x1A4) = 0;
            *(u32 *) (q + 0x1A8) = 0;
            *(u32 *) (q + 0x158) = 0;
            *(f32 *) (q + 0x160) = lbl_12_rodata_AA8[0];
            *(u16 *) (q + 6) |= 1;
            *(u16 *) (q + 6) &= ~2;
        }
        if (q != 0) {
            *(u32 *) (q + 0x150) = p + 0x40;
        }
    }
    return p;
}
