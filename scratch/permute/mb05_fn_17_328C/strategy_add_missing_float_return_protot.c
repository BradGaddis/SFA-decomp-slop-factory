#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern f32 lbl_17_rodata_140;
__declspec(section ".data") extern const f32 lbl_17_rodata_C0;

s32 fn_17_328C(u8 *arg0) {
    s32 sp20;
    s32 sp8;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    s32 var_r3_2;
    s32 *var_r5_2;
    s32 temp_r3_2;
    s32 var_r31;
    s32 var_r3;
    s32 *var_r5;
    void *temp_r3;

    temp_f4 = M2C_FIELD(arg0, f32 *, 0x134);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x138);
    temp_f3 = temp_f4 * temp_f4;
    if ((temp_f3 + (temp_f2 * temp_f2)) < lbl_17_rodata_140) {
        var_r5 = &sp20;
        var_r3 = 0;
        if ((u8) M2C_FIELD(arg0, u8 *, 0x168) == 0) {
            sp20 = 0;
            var_r3 = 1;
            var_r5 += 4;
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0x169) == 0) {
            *var_r5 = 1;
            var_r5 += 4;
            var_r3 += 1;
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0x16A) == 0) {
            *var_r5 = 2;
            var_r5 += 4;
            var_r3 += 1;
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0x16B) == 0) {
            *var_r5 = 3;
            var_r5 += 4;
            var_r3 += 1;
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0x16C) == 0) {
            *var_r5 = 4;
            var_r5 += 4;
            var_r3 += 1;
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0x16D) == 0) {
            *var_r5 = 5;
            var_r3 += 1;
        }
        if (var_r3 <= 0) {
            var_r31 = -1;
        } else {
            var_r31 = (&sp20)[fn_8003C9A4(0, var_r3 - 1)];
        }
    } else {
        var_r31 = (((fn_8015F1BC(-temp_f4, temp_f2, temp_f3) + 0x1555) / 10922) + 6) % 6;
        temp_r3 = arg0 + var_r31;
        if ((u8) M2C_FIELD(temp_r3, u8 *, 0x168) != 0) {
            /* add `extern f32 fn_8003C8FC(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r3_2 = fn_8003C8FC((s32) temp_r3);
            var_r31 = (var_r31 + (temp_r3_2 + 6)) % 6;
            if ((u8) M2C_FIELD((u8 *) arg0, u8 *, var_r31 + 0x168) != 0) {
                var_r31 = ((var_r31 - (temp_r3_2 * 2)) + 6) % 6;
                if ((u8) M2C_FIELD((u8 *) arg0, u8 *, var_r31 + 0x168) != 0) {
                    var_r5_2 = &sp8;
                    var_r3_2 = 0;
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x168) == 0) {
                        sp8 = 0;
                        var_r3_2 = 1;
                        var_r5_2 += 4;
                    }
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x169) == 0) {
                        *var_r5_2 = 1;
                        var_r5_2 += 4;
                        var_r3_2 += 1;
                    }
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x16A) == 0) {
                        *var_r5_2 = 2;
                        var_r5_2 += 4;
                        var_r3_2 += 1;
                    }
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x16B) == 0) {
                        *var_r5_2 = 3;
                        var_r5_2 += 4;
                        var_r3_2 += 1;
                    }
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x16C) == 0) {
                        *var_r5_2 = 4;
                        var_r5_2 += 4;
                        var_r3_2 += 1;
                    }
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x16D) == 0) {
                        *var_r5_2 = 5;
                        var_r3_2 += 1;
                    }
                    if (!(var_r3_2 > 0)) {
                        var_r31 = -1;
                    } else {
                        var_r31 = (&sp8)[fn_8003C9A4(0, var_r3_2 - 1)];
                    }
                }
            }
        }
    }
    if (var_r31 >= 0) {
        M2C_FIELD((arg0 + var_r31), s8 *, 0x168) = 3;
        M2C_FIELD(arg0, u8 *, 0x170) = (u8) (M2C_FIELD(arg0, u8 *, 0x170) + 1);
        M2C_FIELD(arg0, u8 *, 0x174) = (u8) (M2C_FIELD(arg0, u8 *, 0x174) + 1);
        M2C_FIELD(arg0, s8 *, 0x176) = (s8) var_r31;
        M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) lbl_17_rodata_C0;
        return 1;
    }
    return 0;
}
