#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021BF78;

u32 fn_801E6AD0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1) {
    f32 temp_f10;
    s32 temp_r3_2;
    s32 temp_r0;
    s32 __attribute__((aligned(16))) temp_r3;
    f32 temp_f4;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_r31;
    s32 var_r3;
    s32 var_r3_2;
    u32 var_r6;
    u8 *var_r11;
    u8 *var_r12;
    u32 var_r10;

    var_r6 = arg3;
    var_r10 = var_r6;
    var_r11 = (unsigned char *) (var_r6 + 0x1000);
    var_r12 = (unsigned char *) (var_r6 + 0x2000);
    var_r31 = 0;
    for (var_ctr = 0; var_ctr < 0x100; var_ctr++) {
        temp_r8 = var_r31 - 0x10;
        temp_r0 = var_r31 - 0x80;
        var_r31 += 1;
        temp_f10 = (M2C_FIELD(&lbl_8021BF78, f32 *, 0x84) * (f32) temp_r8) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34);
        M2C_FIELD(var_r10, f32 *, 0xC) = temp_f10;
        M2C_FIELD(var_r10, f32 *, 8) = temp_f10;
        M2C_FIELD(var_r10, f32 *, 4) = temp_f10;
        var_r10 += 0x10;
        M2C_FIELD(var_r11, f32 *, 0xC) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x38) * (f32) temp_r0) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(var_r11, f32 *, 8) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x3C) * (f32) temp_r0) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(var_r11, f32 *, 4) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(var_r11, f32 *, 0) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        var_r11 += 0x10;
        M2C_FIELD(var_r12, f32 *, 0xC) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        M2C_FIELD(var_r12, f32 *, 8) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x44) * (f32) temp_r0) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(var_r12, f32 *, 4) = (f32) ((M2C_FIELD(&lbl_8021BF78, f32 *, 0x48) * (f32) temp_r0) + M2C_FIELD(&lbl_8021BF78, f32 *, 0x34));
        M2C_FIELD(var_r12, f32 *, 0) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        var_r12 += 0x10;
    }
    temp_r8_2 = arg2 - arg1;
    temp_f4 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x50) / (f32) temp_r8_2;
    if ((s32) arg0 == 1) {
        var_r3_2 = 0;
        for (var_ctr_2 = 0; var_ctr_2 < 0x80; var_ctr_2++) {
            if (var_r3_2 < (s32) arg1) {
                M2C_FIELD(var_r6, f32 *, 0) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x50);
            } else if (var_r3_2 > (s32) arg2) {
                M2C_FIELD(var_r6, f32 *, 0) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
            } else {
                M2C_FIELD(var_r6, f32 *, 0) = (f32) (temp_f4 * (f32) (temp_r8_2 - (var_r3_2 - arg1)));
            }
            temp_r3 = var_r3_2 + 1;
            if (temp_r3 < (s32) arg1) {
                M2C_FIELD(var_r6, f32 *, 0x10) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x50);
            } else if (temp_r3 > (s32) arg2) {
                M2C_FIELD(var_r6, f32 *, 0x10) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
            } else {
                M2C_FIELD(var_r6, f32 *, 0x10) = (f32) (temp_f4 * (f32) (temp_r8_2 - (temp_r3 - arg1)));
            }
            var_r6 += 0x20;
            var_r3_2 = temp_r3 + 1;
        }
        return (u32) var_r3_2;
    }
  var_ctr_3 = 0x80;
     var_r3 = 0;
    do {
        if (var_r3 < (s32) arg1) {
            M2C_FIELD(var_r6, f32 *, 0) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        } else if (var_r3 > (s32) arg2) {
            M2C_FIELD(var_r6, f32 *, 0) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x50);
        } else {
            M2C_FIELD(var_r6, f32 *, 0) = (f32) (temp_f4 * (f32) (var_r3 - arg1));
        }
        temp_r3_2 = var_r3 + 1;
        if (temp_r3_2 < (s32) arg1) {
            M2C_FIELD(var_r6, f32 *, 0x10) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x40);
        } else if (temp_r3_2 > (s32) arg2) {
            M2C_FIELD(var_r6, f32 *, 0x10) = (f32) M2C_FIELD(&lbl_8021BF78, f32 *, 0x50);
        } else {
            M2C_FIELD(var_r6, f32 *, 0x10) = (f32) (temp_f4 * (f32) (temp_r3_2 - arg1));
        }
        var_r6 += 0x20;
        var_r3 = temp_r3_2 + 1;
        var_ctr_3 -= 1;
    } while (var_ctr_3);
    return (u32) var_r3;
}
