#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 sp58;

extern void *lbl_80386450;
extern f32 lbl_8038A8F8;
extern f32 lbl_8038A908;

u32 fn_80126B18(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2) {
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f4;
    s32 temp_r0;
    s32 temp_r7;
    s32 var_ctr;
    s32 var_r5;
    u32 var_r0;
    u32 var_r4;
    u8 *var_r3;
    u8 *var_r6;
    u8 *var_r3_2;

    u32 saved_reg_lr;
    u32 saved_reg_f31;
    u32 saved_reg_r31;
    var_r4 = arg1;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x14) = (s32) saved_reg_r31;
    var_r6 = lbl_80386450;
    if (var_r6 == NULL) {
        return 0U;
    }
    if ((s32) var_r4 < 0) {
        var_r4 = (u32) -(s32) var_r4;
    }
    if ((s32) var_r4 < 0x2710) {
        if (fn_801273B4((u32) &sp40, (u32) &sp14, (u32) &sp10, var_r4) == 0) {
            sp40 = lbl_8038A8F8;
            sp44 = lbl_8038A8F8;
            sp48 = lbl_8038A8F8;
            sp14 = lbl_8038A908;
            sp10 = lbl_8038A908;
        }
    } else {
        var_r5 = 0;
loop_8:
        if (var_r6 != NULL) {
            if (8 <= var_r5) {
                var_r3 = NULL;
            } else if (((u32) (M2C_FIELD(var_r6, s32 *, 0) + 0x10000) != -1U) && (var_r3 = M2C_FIELD(var_r6, void **, 4), ((var_r3 == NULL) == 0))) {

            } else {
                var_r3 = NULL;
            }
            if ((var_r3 != NULL) && (temp_r0 = M2C_FIELD(var_r3, s32 *, 0x14), ((temp_r0 == 0) == 0)) && (temp_r7 = M2C_FIELD(var_r3, s32 *, 0x18), ((temp_r7 == 0) == 0)) && (var_r3_2 = var_r3 + temp_r0, var_ctr = temp_r7, ((temp_r7 > 0) != 0))) {
loop_19:
                if ((u32) M2C_FIELD(var_r3_2, u32 *, 0) == var_r4) {
                    sp40 = M2C_FIELD(var_r3_2, f32 *, 0xC);
                    sp44 = M2C_FIELD(var_r3_2, f32 *, 0x10);
                    sp48 = M2C_FIELD(var_r3_2, f32 *, 0x14);
                    if (&sp14 != NULL) {
                        sp14 = M2C_FIELD(var_r3_2, f32 *, 0x18);
                    }
                    if (&sp10 != NULL) {
                        sp10 = M2C_FIELD(var_r3_2, f32 *, 0x1C);
                    }
                } else {
                    var_r3_2 += 0x20;
                    var_ctr -= 1;
                    if (var_ctr == 0) {
                        goto block_25;
                    }
                    goto loop_19;
                }
            } else {
block_25:
                var_r5 += 1;
                var_r6 += 0x18;
                if (8 > var_r5) {
                    goto loop_8;
                }
            }
        }
    }
    if ((s32) arg0 < 0) {
        return 0U;
    }
    if (fn_8001DA20(arg0, (u32) &sp30) == 0) {
        sp30 = lbl_8038A8F8;
        sp34 = lbl_8038A8F8;
        sp38 = lbl_8038A8F8;
    }
    var_f4 = sp10;
    temp_f3 = sp30 - sp40;
    temp_f2 = sp34 - sp44;
    sp18 = temp_f3;
    sp1C = temp_f2;
    sp20 = sp38 - sp48;
    if (var_f4 < lbl_8038A8F8) {
        var_f4 = -var_f4;
    }
    temp_f1 = sp1C;
    if (temp_f1 < -var_f4) {
        var_r0 = 0xA;
    } else if (temp_f1 > var_f4) {
        var_r0 = 0xB;
    } else {
        sp1C = lbl_8038A8F8;
        if (M2C_BITWISE(f32, fn_8015ECE4(temp_f1, temp_f2, temp_f3, var_f4)) > sp14) {
            var_r0 = 1;
        } else {
            var_r0 = -1U;
        }
    }
    return var_r0 >> 0x1FU;
}
