#include "types.h"
__declspec(section ".rodata") extern const f32 lbl_17_rodata_C0;
extern u8 lbl_802B2900[];
extern u8 lbl_17_data_E8[];
extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8003D75C();
extern void fn_17_B4B4();
extern void fn_17_B500();
extern void fn_17_B548();
extern void fn_17_9B88();
extern s16 fn_80067D2C(s32, void *, s32, void *, s32);
extern void fn_17_9D90(void *, s32);
typedef struct { u8 b7 : 1; u8 rest : 7; } BF_B0;
void fn_17_99F8(void *arg0) {
    u8 *p;
    s32 i;
    u8 *d;
    p = (u8 *) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x120);
    if (p != 0) {
        fn_8002010C(p, 4, 0);
        *(u16 *) (p + 0xe4) = 0;
        *(u32 *) (p + 0xc4) = (u32) fn_17_B500;
        *(u32 *) (p + 0x24) = (u32) fn_8003D75C;
        *(u32 *) (p + 0x2c) = (u32) fn_17_B4B4;
        d = lbl_17_data_E8;
        if (*(s32 *) (d + 0xf0) >= 0) {
            *(s32 *) (p + 0xa8) = *(s32 *) (d + 0xf0);
        } else {
            *(s32 *) (p + 0xa8) = 0;
            *(u32 *) (p + 0x2c) = 0;
            *(u16 *) (p + 6) &= ~1;
        }
        *(f32 *) (p + 0x80) = *(f32 *) (d + 0xf8);
        *(f32 *) (p + 0x84) = *(f32 *) (d + 0xfc);
        *(f32 *) (p + 0x88) = *(f32 *) (d + 0x100);
        *(s32 *) (p + 0x98) = 0;
        *(s32 *) (p + 0x94) = 0;
        *(s32 *) (p + 0x90) = 0;
        ((BF_B0 *) (p + 0xb0))->b7 = 1;
        if (*(s32 *) (d + 0xf4) >= 0) {
            *(s16 *) (p + 0xdc) = fn_80067D2C(*(s32 *) (d + 0xf4), p, 0, p + 0x40, 0x1801);
            *(u16 *) (p + 0xc8) |= 0x2000;
            *(u32 *) (p + 0x28) = (u32) fn_17_B548;
        }
        *(u8 *) (p + 0xcc) = 7;
    }
    if (p != 0) {
        *(u32 *) (p + 0x100) = (u32) arg0;
        *(s32 *) (p + 0x104) = *(s32 *) (*(u8 **) (p + 0x100) + 0xc8);
        *(s32 *) (p + 0x108) = 0;
        *(s32 *) (p + 0x10c) = 0;
        *(f32 *) (p + 0x110) = lbl_17_rodata_C0;
        *(f32 *) (p + 0x118) = lbl_17_rodata_C0;
        for (i = 0; i < 6; i++) { fn_17_9D90(p, i); }
        *(u32 *) (p + 0x20) = (u32) fn_17_9B88;
    }
}