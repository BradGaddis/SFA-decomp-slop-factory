#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021BF78;

void fn_801E62E4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    s32 temp_r6;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_r12;
    s32 var_r6;
    s32 var_r8_2;
    u32 var_r8;
    u8 *var_r10;
    u8 *var_r11;
    u8 *var_r5;
    u8 *var_r7;

    var_r10 = (unsigned char *) (arg0 + 0x1000);
    var_r11 = (unsigned char *) (arg0 + 0x2000);
    var_r12 = 0;
    var_ctr = 0x80;
    do {
        temp_r8 = var_r12 - 0x80;
        temp_r8_2 = var_r12 - 0x7F;
        var_r12 += 2;
        M2C_FIELD(var_r10, f32 *, 0xC) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x38) * (f32) temp_r8) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(var_r10, f32 *, 8) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x3C) * (f32) temp_r8) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(var_r10, f32 *, 4) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(var_r10, f32 *, 0) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(var_r11, f32 *, 0xC) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(var_r11, f32 *, 8) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x44) * (f32) temp_r8) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(var_r11, f32 *, 4) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x48) * (f32) temp_r8) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(var_r11, f32 *, 0) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(var_r10, f32 *, 0x1C) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x38) * (f32) temp_r8_2) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(var_r10, f32 *, 0x18) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x3C) * (f32) temp_r8_2) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(var_r10, f32 *, 0x14) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(var_r10, f32 *, 0x10) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        var_r10 += 0x20;
        M2C_FIELD(var_r11, f32 *, 0x1C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(var_r11, f32 *, 0x18) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x44) * (f32) temp_r8_2) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(var_r11, f32 *, 0x14) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x48) * (f32) temp_r8_2) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(var_r11, f32 *, 0x10) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        var_r11 += 0x20;
        var_ctr -= 1;
    } while (var_ctr != 0);
    if (0 < 0x30) {
        var_r8 = arg0;
        var_ctr_2 = 6;
        do {
            M2C_FIELD(var_r8, f32 *, 0xC) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 8) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 4) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0) = (f32) (u8) arg1;
            M2C_FIELD(var_r8, f32 *, 0x1C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x18) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x14) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x10) = (f32) (u8) arg1;
            M2C_FIELD(var_r8, f32 *, 0x2C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x28) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x20) = (f32) (u8) arg1;
            M2C_FIELD(var_r8, f32 *, 0x3C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x38) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x34) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x30) = (f32) (u8) arg1;
            M2C_FIELD(var_r8, f32 *, 0x4C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x48) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x44) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x40) = (f32) (u8) arg1;
            M2C_FIELD(var_r8, f32 *, 0x5C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x58) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x54) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x50) = (f32) (u8) arg1;
            M2C_FIELD(var_r8, f32 *, 0x6C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x68) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x64) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x60) = (f32) (u8) arg1;
            M2C_FIELD(var_r8, f32 *, 0x7C) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x78) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x74) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x4C);
            M2C_FIELD(var_r8, f32 *, 0x70) = (f32) (u8) arg1;
            var_r8 += 0x80;
            var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
    }
    var_r7 = (unsigned char *) (arg0 + 0x300);
    var_r8_2 = 0x30;
    var_ctr_3 = 0x29;
    do {
        temp_f7 = (f32) var_r8_2 - M2C_FIELD(&lbl_8021BF78, f32 *, 0x54);
        if (temp_f7 < M2C_FIELD(&lbl_8021BF78, f32 *, 0x40)) {
            var_f0 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        } else {
            var_f0 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x50);
            if (var_f0 < temp_f7) {

            } else {
                var_f0 = temp_f7;
            }
        }
        temp_r8_3 = var_r8_2 + 1;
        temp_f8 = (M2C_FIELD(&lbl_8021BF78, f32 *, 0x58) * var_f0) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34);
        M2C_FIELD(var_r7, f32 *, 0xC) = temp_f8;
        temp_f7_2 = (f32) temp_r8_3 - M2C_FIELD(&lbl_8021BF78, f32 *, 0x54);
        M2C_FIELD(var_r7, f32 *, 8) = temp_f8;
        M2C_FIELD(var_r7, f32 *, 4) = temp_f8;
        M2C_FIELD(var_r7, f32 *, 0) = (f32) (u8) arg2;
        if (temp_f7_2 < M2C_FIELD(&lbl_8021BF78, f32 *, 0x40)) {
            var_f0_2 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        } else {
            var_f0_2 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x50);
            if (temp_f7_2 > var_f0_2) {

            } else {
                var_f0_2 = temp_f7_2;
            }
        }
        temp_f8_2 = (M2C_FIELD(&lbl_8021BF78, f32 *, 0x58) * var_f0_2) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34);
        var_r8_2 = temp_r8_3 + 1;
        M2C_FIELD(var_r7, f32 *, 0x1C) = temp_f8_2;
        M2C_FIELD(var_r7, f32 *, 0x18) = temp_f8_2;
        M2C_FIELD(var_r7, f32 *, 0x14) = temp_f8_2;
        M2C_FIELD(var_r7, f32 *, 0x10) = (f32) (u8) arg2;
        var_r7 += 0x20;
        var_ctr_3 -= 1;
    } while (var_ctr_3 != 0);
    var_r5 = (unsigned char *) (arg0 + 0x820);
    var_r6 = 0x82;
    var_ctr_4 = 0x3F;
    do {
        temp_f7_3 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x5C) - (f32) var_r6;
        if (temp_f7_3 < M2C_FIELD(&lbl_8021BF78, f32 *, 0x40)) {
            var_f0_3 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        } else {
            var_f0_3 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x50);
            if (temp_f7_3 > var_f0_3) {

            } else {
                var_f0_3 = temp_f7_3;
            }
        }
        temp_r6 = var_r6 + 1;
        temp_f8_3 = (M2C_FIELD(&lbl_8021BF78, f32 *, 0x60) * var_f0_3) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34);
        M2C_FIELD(var_r5, f32 *, 0xC) = temp_f8_3;
        temp_f7_4 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x5C) - (f32) temp_r6;
        M2C_FIELD(var_r5, f32 *, 8) = temp_f8_3;
        M2C_FIELD(var_r5, f32 *, 4) = temp_f8_3;
        M2C_FIELD(var_r5, f32 *, 0) = (f32) (u8) arg3;
        if (temp_f7_4 < M2C_FIELD(&lbl_8021BF78, f32 *, 0x40)) {
            var_f0_4 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        } else {
            var_f0_4 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x50);
            if (temp_f7_4 > var_f0_4) {

            } else {
                var_f0_4 = temp_f7_4;
            }
        }
        temp_f8_4 = (M2C_FIELD(&lbl_8021BF78, f32 *, 0x60) * var_f0_4) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34);
        var_r6 = temp_r6 + 1;
        M2C_FIELD(var_r5, f32 *, 0x1C) = temp_f8_4;
        M2C_FIELD(var_r5, f32 *, 0x18) = temp_f8_4;
        M2C_FIELD(var_r5, f32 *, 0x14) = temp_f8_4;
        M2C_FIELD(var_r5, f32 *, 0x10) = (f32) (u8) arg3;
        var_r5 += 0x20;
        var_ctr_4 -= 1;
    } while (var_ctr_4 != 0);
}
