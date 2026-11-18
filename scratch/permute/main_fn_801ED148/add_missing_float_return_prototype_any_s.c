#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021C500;

u32 fn_801ED148(u32 arg0, u32 arg1, u32 arg2) {
    u32 *temp_r28;
    u32 temp_r27;
    u32 __attribute__((aligned(16))) temp_r30;
    u32 temp_r30_2;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 var_r5;
    u32 var_r6;
    u32 var_r6_2;

    temp_r27 = arg1 + (arg0 - 1);
    var_r5 = 0x700;
    if (temp_r27 < arg0) {
        return 0x700U;
    }
    if ((arg0 <= (u32) M2C_FIELD(&lbl_8021C500, u32 *, 4)) && (temp_r27 >= (u32) M2C_FIELD(&lbl_8021C500, u32 *, 0))) {
        if ((((s32) arg2 == 0) && ((s32) M2C_FIELD(&lbl_8021C500, s32 *, 8) == 0)) || (((s32) arg2 == 1) && ((s32) M2C_FIELD(&lbl_8021C500, s32 *, 0xC) == 0))) {
            var_r5 = 0x700;
        } else {
            var_r5 = 0;
            if (arg0 < (u32) M2C_FIELD(&lbl_8021C500, u32 *, 0)) {
                var_r6 = 0x700;
                temp_r30 = ((M2C_FIELD(&lbl_8021C500, u32 *, 0) - arg0) + arg0) - 1;
                if (!(temp_r30 >= arg0)) {

                } else if ((arg0 <= (u32) M2C_FIELD(&lbl_8021C500, u32 *, 4)) && (temp_r30 >= (u32) M2C_FIELD(&lbl_8021C500, u32 *, 0))) {
                    if ((((s32) arg2 == 0) && ((s32) M2C_FIELD(&lbl_8021C500, s32 *, 8) == 0)) || (((s32) arg2 == 1) && ((s32) M2C_FIELD(&lbl_8021C500, s32 *, 0xC) == 0))) {
                        var_r6 = 0x700;
                    } else {
                        var_r6 = 0;
                        if (arg0 < (u32) M2C_FIELD(&lbl_8021C500, u32 *, 0)) {
                            var_r6 = fn_801ED148(arg0, M2C_FIELD(&lbl_8021C500, u32 *, 0) - arg0, arg2);
                        }
                        if (((s32) var_r6 == 0) && (temp_r30 > (u32) M2C_FIELD(&lbl_8021C500, u32 *, 4))) {
                            /* add `extern f32 fn_801ED148(s32);` at file scope if retail shows a bare `bl` with no conversion */
                            var_r6 = fn_801ED148(M2C_FIELD(&lbl_8021C500, u32 *, 4), temp_r30 - M2C_FIELD(&lbl_8021C500, u32 *, 4), arg2);
                        }
                    }
                }
                var_r5 = var_r6;
            }
            if ((s32) var_r5 == 0) {
                temp_r28 = (unsigned int *)((u8 *)&lbl_8021C500 + 4);
                temp_r3 = *temp_r28;
                if (temp_r27 > temp_r3) {
                    var_r6_2 = 0x700;
                    temp_r30_2 = ((temp_r27 - temp_r3) + temp_r3) - 1;
                    if (temp_r30_2 < temp_r3) {

                    } else if ((temp_r3 <= (u32) M2C_FIELD(&lbl_8021C500, u32 *, 4)) && (temp_r30_2 >= (u32) M2C_FIELD(&lbl_8021C500, u32 *, 0))) {
                        if ((((s32) arg2 == 0) && ((s32) M2C_FIELD(&lbl_8021C500, s32 *, 8) == 0)) || (((s32) arg2 == 1) && ((s32) M2C_FIELD(&lbl_8021C500, s32 *, 0xC) == 0))) {
                            var_r6_2 = 0x700;
                        } else {
                            var_r6_2 = 0;
                            if (temp_r3 < (u32) M2C_FIELD(&lbl_8021C500, u32 *, 0)) {
                                var_r6_2 = fn_801ED148(temp_r3, M2C_FIELD(&lbl_8021C500, u32 *, 0) - temp_r3, arg2);
                            }
                            if ((s32) var_r6_2 == 0) {
                                temp_r3_2 = *temp_r28;
                                if (temp_r30_2 > temp_r3_2) {
                                    var_r6_2 = fn_801ED148(temp_r3_2, temp_r30_2 - temp_r3_2, arg2);
                                }
                            }
                        }
                    }
                    var_r5 = var_r6_2;
                }
            }
        }
    }
    return var_r5;
}
