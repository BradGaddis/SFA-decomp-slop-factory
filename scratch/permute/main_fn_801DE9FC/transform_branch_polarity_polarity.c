#include "types.h"

extern M2C_UNK memcpy();                 /* extern */
extern M2C_UNK memset();             /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021A994;

u32 fn_801DE9FC(u32 arg0, u32 arg1, u32 arg2) {
    s8 sp8;
    s32 temp_r0;
    s32 temp_r29;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r30;
    s32 var_r31;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r4;
    u32 temp_r3;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 temp_r28_2;
    u8 temp_r29_2;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 *temp_r28;

    u32 saved_reg_r31;
    u32 saved_reg_r30;
    var_r30 = saved_reg_r30;
    var_r31 = saved_reg_r31;
    var_r4 = 0;
    M2C_FIELD(arg1, M2C_UNK *, 0) = 0;
    M2C_FIELD(arg2, M2C_UNK *, 0) = 0;
    temp_r28 = M2C_FIELD(arg0, void **, 4);
    sp8 = 0;
    temp_r29 = (int) (temp_r28 + 0x60);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_r0 >= 2) {
        goto block_4;
    }
    if (temp_r0 >= -1) {
        goto block_5;
    }
block_4:
    var_r4 = 1;
block_5:
    if (var_r4 != 0) {
        goto block_7;
    }
    var_r0 = 0;
    goto block_8;
block_7:
    memset(&sp8, 0, 0x21);
    memcpy(&sp8, temp_r29, 0x20);
    var_r0 = 1;
block_8:
    if (var_r0 != 0) {
        goto block_10;
    }
    return 0U;
block_10:
    temp_r29_2 = M2C_FIELD(temp_r28, u8 *, 0x38);
    temp_r28_2 = M2C_FIELD(temp_r28, u8 *, 0x39);
    temp_r3 = fn_801FA628((u32) &sp8, (u32) &lbl_8021A994, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if (!(temp_r3 != 0)) {
        return 0U;
    }
        goto block_12;
        }
        var_r0_2 = 0;
        goto block_31;
        block_12:
        var_r5 = (unsigned char *) (temp_r3 + 4);
        var_r3 = 0;
        loop_13:
        temp_r4 = *var_r5;
        if ((s8) temp_r4 == 0x2E) {
        goto block_21;
        }
        if ((s8) temp_r4 == 0x20) {
        goto block_21;
        }
        if ((s8) temp_r4 == 0) {
        goto block_21;
        }
        var_r0_3 = 0;
        if ((s8) temp_r4 < 0x30) {
        goto block_19;
        }
        if ((s8) temp_r4 > 0x39) {
        goto block_19;
        }
        var_r0_3 = 1;
        block_19:
        if (var_r0_3 == 0) {
        goto block_21;
        }
        var_r5 += 1;
        var_r3 = ((s8) temp_r4 + (var_r3 * 0xA)) - 0x30;
        goto loop_13;
        block_21:
        var_r31 = var_r3;
        var_r5_2 = var_r5 + 1;
        var_r3_2 = 0;
        loop_22:
        temp_r4_2 = *var_r5_2;
        if ((s8) temp_r4_2 == 0x2E) {
        goto block_30;
        }
        if ((s8) temp_r4_2 == 0x20) {
        goto block_30;
        }
        if ((s8) temp_r4_2 == 0) {
        goto block_30;
        }
        var_r0_4 = 0;
        if ((s8) temp_r4_2 < 0x30) {
        goto block_28;
        }
        if ((s8) temp_r4_2 > 0x39) {
        goto block_28;
        }
        var_r0_4 = 1;
        block_28:
        if (var_r0_4 == 0) {
        goto block_30;
        }
        var_r5_2 += 1;
        var_r3_2 = ((s8) temp_r4_2 + (var_r3_2 * 0xA)) - 0x30;
        goto loop_22;
        block_30:
        var_r30 = var_r3_2;
        var_r0_2 = 1;
        block_31:
        if (var_r0_2 != 0) {
        goto block_33;
block_33:
    if ((s32) (temp_r28_2 + (temp_r29_2 * 0x64)) < (s32) (var_r30 + (var_r31 * 0x64))) {
        goto block_35;
    }
    M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) temp_r29_2;
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) temp_r28_2;
    goto block_36;
block_35:
    M2C_FIELD(arg1, M2C_UNK *, 0) = var_r31;
    M2C_FIELD(arg2, M2C_UNK *, 0) = var_r30;
block_36:
    return 1U;
}
