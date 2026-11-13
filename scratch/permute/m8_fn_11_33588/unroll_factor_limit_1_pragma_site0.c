#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_11_35DFC(f32 *, s16);                    /* extern */

s16 fn_11_33588(void * __restrict arg1, void * __restrict arg2, u32 arg4, void * __restrict arg_sp0, f32 arg_sp10, f32 arg_sp14, M2C_UNK arg_sp20, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48) {
    void *self = arg1;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 var_r3;
    void *temp_r31;
    void *var_r4;

    u8 *sp;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    var_r4 = self;
    *(sp + (-0x60 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    var_r3 = M2C_FIELD(var_r4, s16 *, 2);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    temp_r31 = var_r4;
    arg_sp40 = M2C_FIELD(arg2, f32 *, 0);
    arg_sp44 = M2C_FIELD(arg2, f32 *, 4);
    arg_sp48 = M2C_FIELD(arg2, f32 *, 8);
    if (var_r3 != 3) {
        if (var_r3 < 3) {
            if (var_r3 != 1) {
                goto block_14;
            }
            temp_r0 = M2C_FIELD(temp_r31, s16 *, 0);
            if (temp_r0 == 1) {
                arg_sp30 = M2C_FIELD(temp_r31, f32 *, 8);
                arg_sp34 = M2C_FIELD(temp_r31, f32 *, 0xC);
                arg_sp38 = M2C_FIELD(temp_r31, f32 *, 0x10);
                arg_sp14 = M2C_FIELD(temp_r31, f32 *, 0x14);
            } else if ((temp_r0 == 2) || (temp_r0 == 5)) {
                fn_801268AC((u32) &arg_sp30, (u32) &arg_sp14, (u32) &arg_sp10, M2C_BITWISE(u32, M2C_FIELD(temp_r31, f32 *, 8)), arg4);
            }
            temp_f3 = arg_sp44;
            temp_f4 = arg_sp40 - arg_sp30;
            temp_f1 = arg_sp48;
            temp_f2 = temp_f3 - arg_sp34;
            arg_sp40 = temp_f4;
            arg_sp44 = temp_f2;
            arg_sp48 = temp_f1 - arg_sp38;
            if (M2C_BITWISE(f32, fn_8015ECE4(temp_f1, temp_f2, temp_f3, temp_f4)) < arg_sp14) {
                return M2C_FIELD(temp_r31, s16 *, 2);
            }
            goto block_35;
        }
        if (var_r3 != 5) {
            if (var_r3 < 5) {
                fn_801268AC((u32) &arg_sp30, (u32) &arg_sp14, (u32) &arg_sp10, (u32) M2C_FIELD(temp_r31, s16 *, 0x1A), arg4);
                fn_801268AC((u32) &arg_sp20, (u32) &arg_sp14, (u32) &arg_sp10, M2C_BITWISE(u32, M2C_FIELD(temp_r31, f32 *, 8)), ((s32)0));
                if ((s32) M2C_BITWISE(u8, M2C_FIELD(temp_r31, f32 *, 0xC)) == 2) {
                    if (fn_80126A4C(arg_sp14, arg_sp10, ((s32)0), ((s32)0), ((s32)0)) > 0) {
                        return M2C_FIELD(temp_r31, s16 *, 2);
                    }
                    goto block_35;
                }
                if (fn_80126A4C(arg_sp14, arg_sp10, ((s32)0), ((s32)0), ((s32)0)) < 0) {
                    return M2C_FIELD(temp_r31, s16 *, 2);
                }
                goto block_35;
            }
block_14:
            temp_r0_2 = M2C_FIELD(temp_r31, s16 *, 0);
            if (temp_r0_2 == 1) {
                temp_f4_2 = M2C_FIELD(temp_r31, f32 *, 8);
                var_r4 = (void *)1;
                arg_sp30 = temp_f4_2;
                arg_sp34 = M2C_FIELD(temp_r31, f32 *, 0xC);
                arg_sp38 = M2C_FIELD(temp_r31, f32 *, 0x10);
                arg_sp14 = M2C_FIELD(temp_r31, f32 *, 0x14);
                arg_sp10 = M2C_FIELD(temp_r31, f32 *, 0x18);
            } else if ((temp_r0_2 == 2) || (temp_r0_2 == 5)) {
                fn_801268AC((u32) &arg_sp30, (u32) &arg_sp14, (u32) &arg_sp10, M2C_FIELD(temp_r31, u32 *, 8), arg4);
                var_r4 = (void *) (s8) M2C_BITWISE(u8, M2C_FIELD(temp_r31, f32 *, 0xC));
            }
            if (var_r4 == (void *)2) {
                if (fn_80126A4C(arg_sp14, arg_sp10, ((s32)0), ((s32)0), ((s32)0)) > 0) {
                    return M2C_FIELD(temp_r31, s16 *, 2);
                }
                goto block_35;
            }
            if (fn_80126A4C(arg_sp14, arg_sp10, ((s32)0), ((s32)0), ((s32)0)) < 0) {
                return M2C_FIELD(temp_r31, s16 *, 2);
            }
            goto block_35;
        }
        fn_11_35DFC(&arg_sp30, M2C_FIELD(temp_r31, s16 *, 0x1A));
        fn_801268AC((u32) &arg_sp20, (u32) &arg_sp14, (u32) &arg_sp10, M2C_BITWISE(u32, M2C_FIELD(temp_r31, f32 *, 8)), ((s32)0));
        if ((s32) M2C_BITWISE(u8, M2C_FIELD(temp_r31, f32 *, 0xC)) == 2) {
            if (fn_80126A4C(arg_sp14, arg_sp10, ((s32)0), ((s32)0), ((s32)0)) > 0) {
                return M2C_FIELD(temp_r31, s16 *, 2);
            }
            goto block_35;
        }
        if (fn_80126A4C(arg_sp14, arg_sp10, ((s32)0), ((s32)0), ((s32)0)) < 0) {
            return M2C_FIELD(temp_r31, s16 *, 2);
        }
block_35:
        var_r3 = -1;
        /* Duplicate return node #36. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
