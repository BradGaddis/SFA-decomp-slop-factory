#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900;
__declspec(section ".rodata") extern const f32 lbl_15_rodata_C0;
__declspec(section ".rodata") extern const f32 lbl_15_rodata_C4;
extern void fn_8003CE84(void *, void *);
extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_15_338(void *);

void fn_15_1D8(u8 *arg) {
    u8 *p;
    u8 *g = lbl_802A2B60;

    if ((*(u16 *) (g + 0x14A) & 0x100) != 0) {
        if (*(u16 *) (arg + 8) != 0) {
            fn_8003CE84(&lbl_802B2900, arg);
        }
        return;
    }
    if (((*(u8 *) (g + 0x177) & 2) >> 1) != 0) {
        if (*(u16 *) (arg + 8) != 0) {
            fn_8003CE84(&lbl_802B2900, arg);
        }
        return;
    }
    if (*(u16 *) (arg + 8) == 0) {
        p = fn_8003D1D4(&lbl_802B2900, arg, -1, 0x180);
        if (p != 0) {
            fn_8002010C(p, 1, 0);
            *(u32 *) (p + 0xa8) = 0;
            *(f32 *) (p + 0x88) = lbl_15_rodata_C0;
            *(f32 *) (p + 0x84) = lbl_15_rodata_C0;
            *(f32 *) (p + 0x80) = lbl_15_rodata_C0;
            *(u32 *) (p + 0x90) = 0;
            *(u32 *) (p + 0x94) = 0x8000;
            *(u32 *) (p + 0x98) = 0;
            *(u8 *) (p + 0xac) = 2;
            *(u32 *) (p + 0xc0) = 0;
            *(u8 *) (p + 0xf4) = 0;
            *(f32 *) (p + 0xd8) = lbl_15_rodata_C0;
            *(f32 *) (p + 0xd4) = lbl_15_rodata_C0;
            *(f32 *) (p + 0xd0) = lbl_15_rodata_C0;
            *(f32 *) (p + 0xe4) = lbl_15_rodata_C0;
            *(f32 *) (p + 0xe0) = lbl_15_rodata_C0;
            *(f32 *) (p + 0xdc) = lbl_15_rodata_C0;
            *(f32 *) (p + 0x10c) = lbl_15_rodata_C0;
            *(f32 *) (p + 0x110) = lbl_15_rodata_C0;
            *(f32 *) (p + 0x114) = lbl_15_rodata_C4;
            *(f32 *) (p + 0x120) = lbl_15_rodata_C0;
            *(f32 *) (p + 0x11c) = lbl_15_rodata_C0;
            *(f32 *) (p + 0x118) = lbl_15_rodata_C0;
            *(u32 *) (p + 0x20) = (u32) fn_15_338;
            *(u32 *) (p + 0x24) = 0;
            *(u32 *) (p + 0x2c) = 0;
            *(u32 *) (p + 0x28) = 0;
            *(u16 *) (p + 6) &= 0xFFFE;
        }
    }
}
