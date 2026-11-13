#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const s32 lbl_8038B100;

u32 wcstombs(u32 arg0, u32 arg1, u32 arg2) {
    s32 var_r27;
    s32 sp8;
    s32 temp_r0;
    s32 temp_r0_2;
    M2C_UNK spC;
    u16 var_r6;
    u32 var_r30;
    u8 *var_r5;
    u32 var_r31;

    var_r31 = 0;
    if ((arg0 == 0) || (arg1 == 0)) {
        return 0U;
    }
    *((s32 *) &var_r30) = arg1;
loop_21:
    if (var_r31 > arg2) {
        /* Duplicate return node #22. Try simplifying control flow for better match */
        return var_r31;
    }
    var_r6 = M2C_FIELD(var_r30, M2C_UNK *, 0);
    if (var_r6 == 0) {
        M2C_FIELD(var_r31 + arg0, M2C_UNK *, 0) = 0;
        return var_r31;
    }
    var_r30 += 2;
    sp8 = lbl_8038B100;
    if (var_r6 < 0x80U) {
        var_r27 = 1;
    } else if (var_r6 < 0x800U) {
        var_r27 = 2;
    } else {
        var_r27 = 3;
    }
    var_r5 = (unsigned char *) (&spC + var_r27);
    if (var_r27 != 2) {
        if (var_r27 < 2) {
            if (var_r27 < 1) {

            } else {
                goto block_18;
            }
        } else if (var_r27 < 4) {
            temp_r0 = var_r6 & 0x3F;
            var_r6 = (var_r6 >> 6U) & 0x3FF;
            var_r5 -= 1;
            M2C_FIELD(var_r5, s8 *, -1) = (s8) (temp_r0 | 0x80);
            goto block_17;
        }
    } else {
block_17:
        temp_r0_2 = var_r6 & 0x3F;
        var_r6 = (var_r6 >> 6U) & 0x3FF;
        var_r5 -= 1;
        M2C_FIELD(var_r5, s8 *, -1) = (s8) (temp_r0_2 | 0x80);
block_18:
        M2C_FIELD(var_r5, s8 *, -1) = (s8) (var_r6 | *(&sp8 + var_r27));
    }
    if ((u32) (var_r31 + var_r27) <= arg2) {
        fn_801FA8A0(arg0 + var_r31, &spC, var_r27);
        var_r31 += var_r27;
        goto loop_21;
    }
    return var_r31;
}
