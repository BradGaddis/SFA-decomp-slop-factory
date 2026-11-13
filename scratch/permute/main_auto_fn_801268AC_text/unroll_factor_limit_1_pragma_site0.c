#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void *lbl_80386450;
extern const f32 lbl_8038A8F8;
extern f32 lbl_8038A908;

u32 fn_801268AC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r0;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 var_ctr;
    s32 var_r4;
    u32 temp_r29;
    u32 var_r3;
    u8 *var_r5;

    var_r3 = arg0;
    temp_r7 = (s32) arg3 >> 0x1F;
    temp_r6 = (temp_r7 ^ arg3) - temp_r7;
    temp_r29 = var_r3;
    if (temp_r6 < 0x2710) {
        var_r3 = fn_801273B4(var_r3, arg1, arg2, (u32) temp_r6);
        if (var_r3 == 0) {
            M2C_FIELD(temp_r29, f32 *, 0) = (f32) lbl_8038A8F8;
            M2C_FIELD(temp_r29, f32 *, 4) = (f32) lbl_8038A8F8;
            M2C_FIELD(temp_r29, f32 *, 8) = (f32) lbl_8038A8F8;
            M2C_FIELD(arg1, M2C_UNK *, 0) = (f32) lbl_8038A908;
            M2C_FIELD(arg2, M2C_UNK *, 0) = (f32) lbl_8038A908;
            return var_r3;
        }
        /* Duplicate return node #22. Try simplifying control flow for better match */
        return var_r3;
    }
    var_r4 = 0;
    var_r5 = lbl_80386450;
loop_4:
    if (var_r5 != NULL) {
        if (var_r4 >= 8) {
            var_r3 = 0;
        } else if (((u32) (M2C_FIELD(var_r5, s32 *, 0) + 0x10000) != -1U) && (var_r3 = M2C_FIELD(var_r5, u32 *, 4), ((var_r3 == 0) == 0))) {

        } else {
            var_r3 = 0;
        }
        if (var_r3 != 0) {
            temp_r0 = M2C_FIELD(var_r3, s32 *, 0x14);
            if (temp_r0 != 0) {
                temp_r7_2 = M2C_FIELD(var_r3, s32 *, 0x18);
                if (temp_r7_2 != 0) {
                    var_r3 += temp_r0;
                    var_ctr = temp_r7_2;
                    if (temp_r7_2 > 0) {
loop_15:
                        if ((u32) M2C_FIELD(var_r3, u32 *, 0) == (u32) temp_r6) {
                            M2C_FIELD(temp_r29, f32 *, 0) = (f32) M2C_FIELD(var_r3, f32 *, 0xC);
                            M2C_FIELD(temp_r29, f32 *, 4) = (f32) M2C_FIELD(var_r3, f32 *, 0x10);
                            M2C_FIELD(temp_r29, f32 *, 8) = (f32) M2C_FIELD(var_r3, f32 *, 0x14);
                            if (arg1 != 0) {
                                M2C_FIELD(arg1, M2C_UNK *, 0) = (f32) M2C_FIELD(var_r3, f32 *, 0x18);
                            }
                            if (arg2 != 0) {
                                M2C_FIELD(arg2, M2C_UNK *, 0) = (f32) M2C_FIELD(var_r3, f32 *, 0x1C);
                                return var_r3;
                            }
                            /* Duplicate return node #22. Try simplifying control flow for better match */
                            return var_r3;
                        }
                        var_r3 += 0x20;
                        var_ctr -= 1;
                        if (var_ctr == 0) {
                            goto block_21;
                        }
                        goto loop_15;
                    }
                }
            }
        }
block_21:
        var_r4 += 1;
        var_r5 += 0x18;
        if (var_r4 >= 8) {
            /* Duplicate return node #22. Try simplifying control flow for better match */
            return var_r3;
        }
        goto loop_4;
    }
    return var_r3;
}
