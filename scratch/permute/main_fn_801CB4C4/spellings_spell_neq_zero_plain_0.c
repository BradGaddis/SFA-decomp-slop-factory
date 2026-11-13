#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021A360;

    extern M2C_UNK fn_801CB5F4;
u32 fn_801CB4C4(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 var_r0;
    s32 var_r29;
    s32 var_r30;
    u32 temp_r4;
    u32 var_r25;
    void *temp_r31;
    u8 *var_r3;

    u32 saved_reg_r29;
    var_r29 = saved_reg_r29;
    var_r25 = arg1;
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
    temp_r31 = M2C_FIELD(arg0, void **, 0x1FFC);
    if (fn_801CDFF0((void *) arg0) < 0x6C) {
        goto block_2;
    }
    M2C_FIELD(temp_r31, u32 (**)(u32, u32, u32, u32), 0x3C) = (unsigned int (*)(unsigned int, unsigned int, unsigned int, unsigned int)) (fn_801CB5F4);
    return (u32) fn_801CB5F4;
block_2:
    var_r30 = 0;
    goto loop_6;
block_3:
    if (memcmp((void *) var_r25, &lbl_8021A360, 0x12) == 0) {
        goto block_5;
    }
    M2C_FIELD(temp_r31, u32 (**)(u32, u32, u32, u32), 0x3C) = (unsigned int (*)(unsigned int, unsigned int, unsigned int, unsigned int)) (fn_801CB5F4);
    goto block_7;
block_5:
    var_r25 += 0x12;
    var_r30 += 0x12;
loop_6:
    if (var_r30 < (s32) (arg2 - 0x12)) {
        goto block_3;
    }
block_7:
    M2C_FIELD(arg3, M2C_UNK *, 0) = var_r30;
    M2C_FIELD(arg0, s32 *, 0x9C4) = (s32) (M2C_FIELD(arg0, s32 *, 0x9C4) + var_r30);
    M2C_FIELD(arg0, s32 *, 0x9C0) = (s32) (M2C_FIELD(arg0, s32 *, 0x9C0) + (var_r30 >> 0x1F) + M2C_CARRY);
    temp_r4 = M2C_FIELD(arg0, u32 *, 0x34C8);
    if (temp_r4 != 0U) {
        goto block_9;
    }
    var_r3 = NULL;
    goto block_12;
block_9:
    if ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x1FFC), s32 *, 0x40) <= 0) {
        goto block_11;
    }
    var_r3 = NULL;
    goto block_12;
block_11:
    var_r3 = (unsigned char *) (temp_r4 + 0xD0C);
block_12:
    if (var_r3 != NULL) {
        goto block_14;
    }
    var_r0 = -1;
    goto block_15;
block_14:
    var_r29 = M2C_FIELD(var_r3, s32 *, 0xC);
    var_r0 = 0;
block_15:
    if (var_r0) {
        goto block_17;
    }
    var_r3 = M2C_FIELD(temp_r31, void **, 0x38);
    M2C_FIELD(temp_r31, void **, 0x38) = (void *) (var_r3 + ((var_r30 / (s32) (var_r29 * 0x12)) << 5));
block_17:
    return (u32) var_r3;
}
