#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern f32 lbl_15_rodata_1C8;
__declspec(section ".data") extern const f32 lbl_15_rodata_210;
__declspec(section ".data") extern const f32 lbl_15_rodata_C0;
__declspec(section ".data") extern const f32 lbl_15_rodata_F4;

void fn_15_5CCC(u8 * __restrict arg0, u32 arg1, void * __restrict arg2, void * __restrict arg3) {
    u8 *self = arg0;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    M2C_UNK sp10;
    u32 spC;
    u32 *sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    u32 *temp_r3;
    f32 phi_f3;
    u8 phi_r7;

    temp_r3 = M2C_FIELD(self, u32 **, 0xC);
    phi_r7 = 0U;
    if ((temp_r3 != NULL) && ((u32) *temp_r3 == (u32) M2C_FIELD(self, u32 *, 0x10))) {
        phi_r7 = 1U;
    }
    if (phi_r7 == 0) {
        M2C_FIELD(self, f32 *, 0) = (f32) lbl_15_rodata_C0;
        M2C_FIELD(self, f32 *, 0x80) = (f32) M2C_FIELD(arg3, f32 *, 0);
        M2C_FIELD(self, f32 *, 0x84) = (f32) M2C_FIELD(arg3, f32 *, 4);
        M2C_FIELD(self, f32 *, 0x88) = (f32) M2C_FIELD(arg3, f32 *, 8);
        temp_f1 = M2C_FIELD(self, f32 *, 0x80);
        temp_f0 = M2C_FIELD(self, f32 *, 0x84);
        temp_f2 = M2C_FIELD(self, f32 *, 0x88);
        temp_f0_2 = (temp_f2 * temp_f2) + ((temp_f1 * temp_f1) + (temp_f0 * temp_f0));
        phi_f3 = lbl_15_rodata_C0;
        if (temp_f0_2 != lbl_15_rodata_C0) {
            phi_f3 = (f32) __frsqrte(temp_f0_2);
        }
        temp_f9 = M2C_FIELD(self, f32 *, 0x80) * phi_f3;
        temp_f10 = M2C_FIELD(self, f32 *, 0x84) * phi_f3;
        temp_f11 = M2C_FIELD(self, f32 *, 0x88) * phi_f3;
        temp_f7 = (f32) temp_f10 * lbl_15_rodata_210;
        temp_f8 = (f32) temp_f9 * lbl_15_rodata_210;
        temp_f6 = (f32) temp_f11 * lbl_15_rodata_210;
        sp18 = temp_f9;
        sp1C = temp_f10;
        sp20 = temp_f11;
        M2C_FIELD(self, f32 *, 0x80) = (f32) ((f32) temp_f8 + M2C_FIELD(arg2, f32 *, 0));
        M2C_FIELD(self, f32 *, 0x84) = (f32) ((f32) temp_f7 + M2C_FIELD(arg2, f32 *, 4));
        M2C_FIELD(self, f32 *, 0x88) = (f32) ((f32) temp_f6 + M2C_FIELD(arg2, f32 *, 8));
        M2C_FIELD(self, f32 *, 0x98) = (f32) lbl_15_rodata_C0;
        M2C_FIELD(self, f32 *, 0x9C) = (f32) lbl_15_rodata_C0;
        M2C_FIELD(self, f32 *, 0xA0) = (f32) lbl_15_rodata_C0;
        sp24 = temp_f8;
        sp28 = temp_f7;
        M2C_FIELD(self, f32 *, 0xA4) = (f32) (lbl_15_rodata_1C8 * M2C_FIELD(arg3, f32 *, 0));
        M2C_FIELD(self, f32 *, 0xA8) = (f32) (lbl_15_rodata_1C8 * M2C_FIELD(arg3, f32 *, 4));
        sp2C = temp_f6;
        M2C_FIELD(self, f32 *, 0xAC) = (f32) lbl_15_rodata_C0;
        fn_800D335C((u32) &sp10, (u32) (self + 0xC), arg1, 0xC7U, 0U, 0U, 0U, 1U, lbl_15_rodata_F4);
        sp8 = M2C_FIELD(self, u32 **, 0xC);
        spC = M2C_FIELD(self, u32 *, 0x10);
        fn_800D1600(&sp8, 0xB, (s32) (self + 0x14), -1);
    }
}
