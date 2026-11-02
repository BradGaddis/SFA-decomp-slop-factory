#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_A58[];
extern const f32 lbl_12_rodata_A5C[];
extern const f32 lbl_12_rodata_A60[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_80020288(void *, s32);
extern u32 fn_12_18168(void *, u8 *);
extern void fn_12_17F2C(void);
extern void fn_12_17F30(void);
extern void fn_12_17FE0(void);
extern void fn_12_18044(void);

u32 fn_12_17DBC(u32 arg0, u8 *arg1) {
    u32 p = (u32) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);

    if (p != 0) {
        u32 q;

        *(u32 *) (p + 0x20) = (u32) fn_12_18044;
        *(u32 *) (p + 0x24) = (u32) fn_12_17FE0;
        *(u32 *) (p + 0x2C) = (u32) fn_12_17F30;
        *(u32 *) (p + 0x28) = (u32) fn_12_17F2C;
        fn_80020288((void *) p, 4);
        *(u16 *) (p + 0x100) = 0x9000;
        *(u32 *) (p + 0xA8) = 0x58E;
        *(u16 *) (p + 0xE0) = 0xC8;
        *(u16 *) (p + 0xDE) = 0xC8;
        *(f32 *) (p + 0x80) = *(f32 *) (arg1 + 0x10);
        *(f32 *) (p + 0x84) = *(f32 *) (arg1 + 0x14);
        *(f32 *) (p + 0x88) = *(f32 *) (arg1 + 0x18);
        *(u32 *) (p + 0x90) = *(u32 *) (arg1 + 0x20);
        *(u32 *) (p + 0x94) = *(u32 *) (arg1 + 0x24);
        *(u32 *) (p + 0x98) = *(u32 *) (arg1 + 0x28);
        *(f32 *) (p + 0x170) = *(f32 *) (arg1 + 0x10);
        *(f32 *) (p + 0x174) = *(f32 *) (arg1 + 0x14);
        *(f32 *) (p + 0x178) = *(f32 *) (arg1 + 0x18);
        *(f32 *) (p + 0x194) = lbl_12_rodata_A58[0];
        *(f32 *) (p + 0x190) = lbl_12_rodata_A58[0];
        *(f32 *) (p + 0x198) = lbl_12_rodata_A5C[0];
        *(f32 *) (p + 0x168) = lbl_12_rodata_A60[0];
        if (*(u8 *) (arg1 + 0x32) != 0) {
            *(u16 *) (p + 0xE4) = *(u8 *) (arg1 + 0x32) * 0x64;
        } else {
            *(u16 *) (p + 0xE4) = 1;
        }
        *(u16 *) (p + 0x6) |= 1;
        q = fn_12_18168((void *) p, arg1);
        if (q != 0) {
            *(u32 *) (q + 0x150) = p + 0x40;
        }
    }
    return p;
}
