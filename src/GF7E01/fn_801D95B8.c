#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036C3E8;

s32 fn_801D95B8(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r28;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r30;
    u8 *var_r29;
    u32 temp_r31;
    u32 *var_p;

    if (arg0 != 0) {
        goto block_16;
    }
    temp_r28 = arg1 * 4;
    var_r30 = 0;
    var_r29 = (u8 *)&lbl_8036C3E8 + 0x204;
loop_2:
    temp_r31 = *(u32 *)var_r29;
    if (temp_r31 == 0U) {
        goto block_14;
    }
    if ((s32) arg1 != 6) {
        goto block_7;
    }
    if ((s32) arg2 != 1) {
        goto block_7;
    }
    if (fn_801DB13C((s32) temp_r31, 3) != 0) {
        goto block_7;
    }
    var_r0 = 0;
    goto block_12;
block_7:
    if ((s32) arg1 != 5) {
        goto block_11;
    }
    if ((s32) arg2 != 1) {
        goto block_11;
    }
    if (fn_801DB13C((s32) temp_r31, 2) != 0) {
        goto block_11;
    }
    var_r0 = 0;
    goto block_12;
block_11:
    var_r0 = 1;
block_12:
    if (var_r0 == 0) {
        goto block_14;
    }
    M2C_FIELD(temp_r31 + temp_r28, u32 *, 0xA04) = arg2;
block_14:
    var_r30 += 1;
    var_r29 += 4;
    if ((var_r30 < 8) != 0) {
        goto loop_2;
    }
    M2C_FIELD((u8 *) &lbl_8036C3E8, u32 *, temp_r28) = arg2;
    goto block_40;
block_16:
    if (fn_801CEA44((s32) arg0) == 0) {
        goto block_18;
    }
    fn_801CEB3C(0, -0xFFFEEE);
    return;
block_18:
    if ((s32) arg1 != 6) {
        goto block_22;
    }
    if ((s32) arg2 != 1) {
        goto block_22;
    }
    if (fn_801DB13C((s32) arg0, 3) != 0) {
        goto block_22;
    }
    var_r0_2 = 0;
    goto block_27;
block_22:
    if ((s32) arg1 != 5) {
        goto block_26;
    }
    if ((s32) arg2 != 1) {
        goto block_26;
    }
    if (fn_801DB13C((s32) arg0, 2) != 0) {
        goto block_26;
    }
    var_r0_2 = 0;
    goto block_27;
block_26:
    var_r0_2 = 1;
block_27:
    if (var_r0_2 == 0) {
        goto block_29;
    }
    var_p = (u32 *) ((u8 *) arg0 + arg1 * 4);
    var_p[0x281] = arg2;
block_29:
    if ((s32) arg1 != 6) {
        goto block_33;
    }
    if ((s32) arg2 != 1) {
        goto block_33;
    }
    if (fn_801DB13C((s32) arg0, 3) != 0) {
        goto block_33;
    }
    var_r0_3 = 0;
    goto block_38;
block_33:
    if ((s32) arg1 != 5) {
        goto block_37;
    }
    if ((s32) arg2 != 1) {
        goto block_37;
    }
    if (fn_801DB13C((s32) arg0, 2) != 0) {
        goto block_37;
    }
    var_r0_3 = 0;
    goto block_38;
block_37:
    var_r0_3 = 1;
block_38:
    if (var_r0_3 == 0) {
        goto block_40;
    }
    var_p = (u32 *) ((u8 *) arg0 + arg1 * 4);
    var_p[0x2E5] = arg2;
block_40:
    return 0;
}
