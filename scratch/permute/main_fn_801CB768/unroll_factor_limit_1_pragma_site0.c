#pragma ppc_unroll_factor_limit 1
#include "types.h"


    extern M2C_UNK fn_801CB9E8;
u32 fn_801CB768(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK sp10;
    s32 spC;
    M2C_UNK sp8;
    s32 temp_r0;
    s32 temp_r21_2;
    s32 temp_r3_2;
    s32 var_r0;
    s32 var_r21;
    s32 var_r22;
    s32 var_r27;
    s32 var_r28_2;
    s32 var_r29_2;
    s32 var_r30;
    u32 temp_r21;
    u32 temp_r27;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 var_r28;
    u32 var_r29;
    u32 var_r30_2;
    u32 var_r3;
    void *temp_r31;
    void *var_r6;

    u32 saved_reg_r29;
    u32 saved_reg_r28;
    var_r28 = saved_reg_r28;
    var_r29 = saved_reg_r29;
    var_r6 = NULL;
    temp_r21 = arg0 + 0xD28;
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x34C8);
    temp_r31 = M2C_FIELD(arg0, void **, 0x1FFC);
    if (temp_r3 != 0U) {
        goto block_2;
    }
    goto block_5;
block_2:
    if ((s32) M2C_FIELD(temp_r31, s32 *, 0x40) <= 0) {
        goto block_4;
    }
    goto block_5;
block_4:
    var_r6 = (void *) (temp_r3 + 0xD0C);
block_5:
    if (var_r6 != NULL) {
        goto block_7;
    }
    var_r0 = -1;
    goto block_8;
block_7:
    var_r28 = M2C_FIELD(var_r6, u32 *, 0xC);
    var_r0 = 0;
    var_r29 = M2C_FIELD(var_r6, u32 *, 0x10);
block_8:
    if (var_r0 == 0) {
        goto block_10;
    }
    M2C_FIELD(temp_r31, void (**)(void *, void *, s32, void *), 0x3C) = (void (*)(void *, void *, int, void *)) (fn_801CB9E8);
    return (u32) fn_801CB9E8;
block_10:
    var_r3 = fn_801DA92C(temp_r21, var_r29, arg2, (u32) var_r6, ((s32)0));
    temp_r27 = var_r3;
    if (temp_r27 < 0) {
        goto block_35;
    }
    if (fn_801D946C((void *) arg0, 5) != 0) {
        goto block_13;
    }
    fn_801DA8A4((void *) temp_r21, (s32) temp_r27, (s32) var_r29);
    M2C_FIELD(temp_r31, void (**)(void *, void *, s32, void *), 0x3C) = (void (*)(void *, void *, int, void *)) (fn_801CB9E8);
    return (u32) fn_801CB9E8;
block_13:
    var_r3 = fn_801DA8B0((void *) temp_r21, (s32) var_r29, &spC);
    if (var_r3 < 0) {
        goto block_35;
    }
    fn_801DA8A4((void *) temp_r21, (s32) var_r3, (s32) var_r29);
    var_r30 = 0;
    temp_r3_2 = (var_r3 - temp_r27) - M2C_FIELD(temp_r31, s32 *, 0x38);
    if (temp_r3_2 < 0) {
        goto block_29;
    }
    var_r27 = 0;
    var_r29_2 = (temp_r3_2 / 32) * var_r28 * 0x12;
    if (var_r29_2 <= 0) {
        goto block_24;
    }
    temp_r21_2 = var_r28 * 0x12;
    var_r22 = var_r29_2;
    temp_r0 = var_r28 * ((s32) arg2 / temp_r21_2) * 0x12;
    if (temp_r0 >= var_r29_2) {
        goto block_18;
    }
    var_r22 = temp_r0;
block_18:
    var_r30_2 = arg1;
    var_r27 = 0;
    var_r28_2 = 0;
    goto loop_22;
block_19:
    if (fn_801A2184((void *) var_r30_2, 0x12, &sp8) == 0) {
        goto block_21;
    }
    var_r27 = 1;
    goto block_23;
block_21:
    var_r30_2 += 0x12;
    var_r28_2 += 0x12;
loop_22:
    if (var_r28_2 < var_r22) {
        goto block_19;
    }
block_23:
    var_r30 = var_r28_2;
    var_r29_2 -= var_r22;
    M2C_FIELD(temp_r31, s32 *, 0x38) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x38) + ((var_r28_2 / temp_r21_2) << 5));
block_24:
    if (var_r29_2 > 0) {
        goto block_27;
    }
    if (spC == 0) {
        goto block_27;
    }
    M2C_FIELD(temp_r31, void (**)(void *, void *, s32, void *), 0x3C) = (void (*)(void *, void *, int, void *)) (fn_801CB9E8);
    var_r27 = fn_801A2184((void *) arg1, (s32) arg2, &sp10);
block_27:
    if (var_r27 == 0) {
        goto block_34;
    }
    fn_801D950C((s32) arg0, 6, 0);
    goto block_34;
block_29:
    if (spC == 0) {
        goto block_34;
    }
    var_r21 = ((s32) -temp_r3_2 / 32) << 5;
    if (var_r21 <= 0) {
        goto block_32;
    }
    temp_r3_3 = fn_801A2004(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1FFC), u32 *, 0), var_r28, (u32) var_r21);
    var_r21 -= temp_r3_3;
    M2C_FIELD(temp_r31, s32 *, 0x38) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x38) - temp_r3_3);
block_32:
    if (var_r21 > 0) {
        goto block_34;
    }
    M2C_FIELD(temp_r31, void (**)(void *, void *, s32, void *), 0x3C) = (void (*)(void *, void *, int, void *)) (fn_801CB9E8);
block_34:
    M2C_FIELD(arg3, M2C_UNK *, 0) = var_r30;
    var_r3 = M2C_FIELD(arg0, u32 *, 0x9C4) + var_r30;
    M2C_FIELD(arg0, u32 *, 0x9C4) = var_r3;
    M2C_FIELD(arg0, s32 *, 0x9C0) = (s32) (M2C_FIELD(arg0, s32 *, 0x9C0) + (var_r30 >> 0x1F) + M2C_CARRY);
block_35:
    return var_r3;
}
