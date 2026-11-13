#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_80176E98(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    u16 s0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    u32 temp_r3;
    u32 var_ctr;
    u32 var_r30;
    u32 var_r3;
    u32 var_r5_2;
    u8 *var_r5;
    u8 *var_r4;
    u32 b0;

    var_r3 = arg0;
    if ((var_r3 < arg1) != 0) {
        temp_r4 = arg1 - var_r3;
        if ((s32) (temp_r4 / 8) <= 0x14) {
            var_r5 = (unsigned char *)(arg1 - 8);
            var_ctr = (u32) ((var_r5 + 8) - var_r3) >> 3U;
            if ((unsigned int) var_r5 >= var_r3) {
                do {
                    temp_f0 = M2C_FIELD(var_r5, f32 *, 0);
                    var_r4 = var_r5 + 8;
                    temp_r3 = M2C_FIELD(var_r5, u32 *, 4);
loop_5:
                    temp_f1 = M2C_FIELD(var_r4, f32 *, 0);
                    if ((temp_f1 > (unsigned int) temp_f0) && ((unsigned int) var_r4 <= arg1)) {
                        M2C_FIELD(var_r4, f32 *, -8) = temp_f1;
                        M2C_FIELD(var_r4, u32 *, -4) = (u32) M2C_FIELD(var_r4, u32 *, 4);
                        var_r4 += 8;
                        goto loop_5;
                    }
                    M2C_FIELD(var_r4, f32 *, -8) = temp_f0;
                    var_r5 -= 8;
                    M2C_FIELD(var_r4, u32 *, -4) = temp_r3;
                    var_ctr -= 1;
                } while (var_ctr != 0);
                return temp_r3;
            }
            /* Duplicate return node #18. Try simplifying control flow for better match */
            return var_r3;
        }
        var_r30 = var_r3;
        temp_r4_2 = temp_r4 / 8;
        var_r5_2 = arg1;
        temp_f2 = M2C_FIELD((var_r3 + (((s32) (((u32) temp_r4_2 >> 0x1FU) + temp_r4_2) >> 1) * 8)), f32 *, 8);
loop_11:
        temp_f0_2 = M2C_FIELD(var_r30, f32 *, 0);
        if (temp_f0_2 > temp_f2) {
            var_r30 += 8;
            goto loop_11;
        }
loop_14:
        temp_f1_2 = M2C_FIELD(var_r5_2, f32 *, 0);
        if (temp_f1_2 < temp_f2) {
            var_r5_2 -= 8;
            goto loop_14;
        }
        if (var_r30 < var_r5_2) {
            temp_r4_3 = M2C_FIELD(var_r30, s32 *, 4);
            M2C_FIELD(var_r30, f32 *, 0) = temp_f1_2;
            M2C_FIELD(var_r30, s32 *, 4) = (s32) M2C_FIELD(var_r5_2, s32 *, 4);
            var_r30 += 8;
            M2C_FIELD(var_r5_2, f32 *, 0) = temp_f0_2;
            M2C_FIELD(var_r5_2, s32 *, 4) = temp_r4_3;
            var_r5_2 -= 8;
            goto loop_11;
        }
        var_r3 = fn_80176E98(var_r30, arg1, M2C_ERROR(/* Read from unset register _r5 */), M2C_BITWISE(f32, fn_80176E98(var_r3, var_r30 - 8, var_r5_2, temp_f1_2)));
        /* Duplicate return node #18. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
