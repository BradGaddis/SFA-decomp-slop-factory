#include "types.h"

__declspec(section ".data") extern s32 lbl_11_rodata_A70;
__declspec(section ".data") extern f32 lbl_11_rodata_A88;
__declspec(section ".data") extern f32 lbl_11_rodata_AC4;
__declspec(section ".data") extern f32 lbl_11_rodata_AC8;
__declspec(section ".data") extern f32 lbl_11_rodata_ACC;
__declspec(section ".data") extern f32 lbl_11_rodata_AD0;
__declspec(section ".data") extern f32 lbl_11_rodata_AD4;

void fn_11_F6D4(u32 arg0, s32 arg1, void * __restrict arg2) {
    void *self = arg2;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    s16 sp10;
    s16 spE;
    s16 spC;
    s32 sp8;
    f32 phi_f3;
    f32 phi_f2;
    f32 phi_f4;

    if (self != NULL) {
        phi_f3 = M2C_FIELD(self, f32 *, 0);
        phi_f2 = M2C_FIELD(self, f32 *, 4);
        phi_f4 = M2C_FIELD(self, f32 *, 8);
    } else {
        phi_f3 = lbl_11_rodata_A88;
        *((s32 *) &phi_f2) = lbl_11_rodata_A88;
        phi_f4 = lbl_11_rodata_A88;
    }
    if (arg1 != 1) {
        if (arg1 < 1) {
            goto block_8;
        }
        if (arg1 < 3) {
            spC = 0;
            spE = -0x8000;
            sp10 = 0;
            sp14 = lbl_11_rodata_AD4 - phi_f3;
            sp18 = -phi_f2;
            sp1C = lbl_11_rodata_AD0 - phi_f4;
        } else {
block_8:
            spC = 0;
            spE = -0x8000;
            sp10 = 0;
            sp14 = -phi_f3;
            sp18 = -phi_f2;
            sp1C = lbl_11_rodata_AC4 - phi_f4;
        }
    } else {
        spC = 0;
        spE = -0x8000;
        sp10 = 0;
        sp14 = lbl_11_rodata_ACC - phi_f3;
        sp18 = -phi_f2;
        sp1C = lbl_11_rodata_AD0 - phi_f4;
    }
    sp8 = lbl_11_rodata_A70;
    fn_800C9BF0(arg0, 0x10CU, (u32) &sp14, (u32) &spC, arg0 + 0x40, (u32) &sp8, lbl_11_rodata_AC8);
}
