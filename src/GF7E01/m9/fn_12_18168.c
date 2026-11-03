#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_A58[];
extern const f32 lbl_12_rodata_A5C[];
extern const f32 lbl_12_rodata_A60[];
extern const f32 lbl_12_rodata_A64[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_80020288(void *, s32);
extern void fn_801239BC(void);
extern void fn_12_18564(void);
extern void fn_12_184D0(void);
extern void fn_12_183E0(void);
extern void fn_12_183DC(void);
extern void fn_12_188C4(void);
extern void fn_12_187F0(void);
extern void fn_12_187EC(void);

u32 fn_12_18168(u32 arg0, u8 *arg1) {
    u32 p;
    u32 q;

    p = (u32) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        *(u32 *) (p + 0x160) = *(u32 *) arg0;
        fn_8002010C((void *) p, 4, 0x76);
        *(u16 *) (p + 0xC8) = 0x8100;
        *(u32 *) (p + 0xC4) = (u32) fn_801239BC;
        *(u32 *) (p + 0x20) = (u32) fn_12_18564;
        *(u32 *) (p + 0x24) = (u32) fn_12_184D0;
        *(u32 *) (p + 0x2C) = (u32) fn_12_183E0;
        *(u32 *) (p + 0x28) = (u32) fn_12_183DC;
        fn_80020288((void *) p, 4);
        *(u16 *) (p + 0x100) = 0x9000;
        *(u32 *) (p + 0xA8) = 0x590;
        *(f32 *) (p + 0x80) = lbl_12_rodata_A58[0];
        *(f32 *) (p + 0x84) = lbl_12_rodata_A64[0];
        *(f32 *) (p + 0x88) = lbl_12_rodata_A58[0];
        *(u32 *) (p + 0x90) = 0;
        *(u32 *) (p + 0x94) = 0;
        *(u32 *) (p + 0x98) = 0;
        *(f32 *) (p + 0x170) = *(f32 *) (arg1 + 0x10);
        *(f32 *) (p + 0x174) = *(f32 *) (arg1 + 0x14);
        *(f32 *) (p + 0x178) = *(f32 *) (arg1 + 0x18);
        *(f32 *) (p + 0x194) = lbl_12_rodata_A58[0];
        *(f32 *) (p + 0x190) = lbl_12_rodata_A58[0];
        *(f32 *) (p + 0x198) = lbl_12_rodata_A5C[0];
        *(u32 *) (p + 0x1A0) = 0;
        *(u32 *) (p + 0x1A4) = 0;
        *(u32 *) (p + 0x1A8) = 0;
        *(u32 *) (p + 0x15C) = 0;
        *(f32 *) (p + 0x168) = lbl_12_rodata_A60[0];
        *(u16 *) (p + 6) |= 1;
        q = (u32) fn_8003D1D4(lbl_802B2900, (s32) p, -1, 0x400);
    if (q != 0) {
        *(u32 *) (q + 0x160) = *(u32 *) p;
        *(u32 *) (q + 0x20) = (u32) fn_12_188C4;
        *(u32 *) (q + 0x2C) = (u32) fn_12_187F0;
        *(u32 *) (q + 0x28) = (u32) fn_12_187EC;
        fn_80020288((void *) q, 4);
        *(u16 *) (q + 0x100) = 0x9000;
        *(u32 *) (q + 0xA8) = 0x58F;
        *(f32 *) (q + 0x80) = lbl_12_rodata_A58[0];
        *(f32 *) (q + 0x84) = lbl_12_rodata_A64[0];
        *(f32 *) (q + 0x88) = lbl_12_rodata_A58[0];
        *(u32 *) (q + 0x90) = 0;
        *(u32 *) (q + 0x94) = 0;
        *(u32 *) (q + 0x98) = 0;
        *(f32 *) (q + 0x170) = *(f32 *) (arg1 + 0x10);
        *(f32 *) (q + 0x174) = *(f32 *) (arg1 + 0x14);
        *(f32 *) (q + 0x178) = *(f32 *) (arg1 + 0x18);
        *(f32 *) (q + 0x194) = lbl_12_rodata_A58[0];
        *(f32 *) (q + 0x190) = lbl_12_rodata_A58[0];
        *(f32 *) (q + 0x198) = lbl_12_rodata_A5C[0];
        *(u32 *) (q + 0x1A0) = 0;
        *(u32 *) (q + 0x1A4) = 0;
        *(u32 *) (q + 0x1A8) = 0;
        *(u32 *) (q + 0x15C) = 0;
        *(f32 *) (q + 0x168) = lbl_12_rodata_A60[0];
        *(u16 *) (q + 6) |= 1;
        *(u16 *) (q + 6) &= ~2;
    }
        if (q != 0) {
            *(u32 *) (q + 0x150) = p + 0x40;
        }
    }
    return p;
}
