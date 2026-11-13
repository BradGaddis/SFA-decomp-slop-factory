#include "types.h"


u32 fn_801CFBEC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    M2C_UNK sp8;
    s32 temp_r21;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r22;
    s32 var_r23;
    s32 var_r31;
    s32 var_r3;
    u32 var_r0;
    u8 temp_r0;
    void *temp_r20;
    void *temp_r30;
    u32 b0;

    u8 *sp14;
    u8 *sp10;
    if (fn_801D946C((void *) arg0, 5) != 0) {
        goto block_2;
    }
    return 1U;
block_2:
    temp_r30 = M2C_FIELD(arg0, void **, 0x1F74);
    if ((s32) M2C_FIELD(temp_r30, s32 *, 0x34) != -1) {
        goto block_20;
    }
    temp_r3 = fn_801D946C((void *) arg0, 0x3B);
    if (!(temp_r3 == 1)) {
        return 1U;
    }
        goto block_8;
        }
        if (temp_r3 >= 1) {
        goto block_6;
        }
        goto block_18;
        block_6:
        if (temp_r3 >= 3) {
        goto block_18;
        }
        goto block_9;
        block_8:
        var_r0 = arg1;
        goto block_19;
        block_9:
        temp_r20 = M2C_FIELD(arg0, void **, 0x1F74);
        var_r22 = 0;
        var_r23 = 0;
        temp_r21 = M2C_FIELD(temp_r20, s32 *, 0);
        var_r31 = 0;
        loop_10:
        fn_801B209C(temp_r21, &sp8, var_r31);
        var_r0_2 = (int) (sp10);
        if (var_r22 <= var_r0_2) {
        goto block_12;
        }
        var_r0_2 = var_r22;
        block_12:
        var_r3 = (int) (sp14);
        var_r22 = var_r0_2;
        if (var_r23 <= var_r3) {
        goto block_14;
        }
        var_r3 = var_r23;
        block_14:
        var_r31 += 1;
        var_r23 = var_r3;
        if (var_r31 < 3) {
        goto loop_10;
        }
        M2C_FIELD(temp_r20, s32 *, 8) = var_r22;
        M2C_FIELD(temp_r20, s32 *, 4) = var_r3;
        if ((s32) M2C_FIELD(temp_r20, s32 *, 4) < 2) {
        goto block_17;
        }
        var_r0 = 2;
        goto block_19;
        block_17:
        var_r0 = arg1;
        goto block_19;
        block_18:
        var_r0 = arg1;
        block_19:
        M2C_FIELD(temp_r30, s32 *, 0x34) = (s32) var_r0;
        block_20:
        if ((s32) M2C_FIELD(temp_r30, s32 *, 0x2C) != -1) {
        goto block_22;
        }
        M2C_FIELD(temp_r30, s32 *, 0x2C) = (s32) arg1;
        block_22:
        temp_r3_2 = fn_801D946C((void *) arg0, 0x1D);
        if (temp_r3_2 == -1) {
        goto block_41;
        }
        if (fn_801D946C((void *) arg0, 0x37) == 0) {
        goto block_25;
        }
        var_r0_3 = (s32) arg1 < M2C_FIELD(temp_r30, s32 *, 0x24);
        goto block_26;
        block_25:
        var_r0_3 = arg1 == M2C_FIELD(temp_r30, s32 *, 0x2C);
        block_26:
        if (var_r0_3 == 0) {
        goto block_41;
        }
        if ((s32) M2C_FIELD(temp_r30, s32 *, 0x34) == temp_r3_2) {
        goto block_41;
        }
        if ((s32) arg3 >= 4) {
        goto block_30;
        }
        var_r0_4 = 0;
        goto block_39;
        block_30:
        if ((u8) M2C_FIELD(arg2, u8 *, 0) == 0) {
        goto block_32;
        }
        var_r0_4 = 0;
        goto block_39;
        block_32:
        if ((u8) M2C_FIELD(arg2, u8 *, 1) == 0) {
        goto block_34;
        }
        var_r0_4 = 0;
        goto block_39;
        block_34:
        if ((u8) M2C_FIELD(arg2, u8 *, 2) == 1) {
        goto block_36;
        }
        var_r0_4 = 0;
        goto block_39;
        block_36:
        temp_r0 = M2C_FIELD(arg2, u8 *, 3);
        if (temp_r0 != 0xB3) {
        goto block_38;
        }
        var_r0_4 = 1;
        goto block_39;
        block_38:
        var_r0_4 = temp_r0 == 0xB8;
        block_39:
        if (var_r0_4 == 0) {
        goto block_41;
        }
        M2C_FIELD(temp_r30, s32 *, 0x34) = temp_r3_2;
        block_41:
        M2C_FIELD(temp_r30, s32 *, 0x24) = (s32) arg1;
        if ((s32) M2C_FIELD(temp_r30, s32 *, 0x34) == (s32) arg1) {
        goto block_43;
block_43:
    return fn_801CF6F0(arg0, M2C_FIELD(arg0, u32 *, 0x1F80), arg2, arg3, arg4, arg5);
}
