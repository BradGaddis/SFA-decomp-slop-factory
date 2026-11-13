#include "types.h"


u32 fn_801DD468(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    s32 temp_r0;
    s32 temp_r3;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_5;
    u32 var_r0_4;
    u8 temp_r0_2;
    void *var_r3;
    u8 *var_r8;

    M2C_FIELD(arg2, M2C_UNK *, 0) = -1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0);
    var_r8 = M2C_FIELD(arg0, void **, 4);
    if (temp_r0 >= 2) {
        goto block_4;
    }
    if (temp_r0 >= -1) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r0 = 0;
    goto block_5;
block_4:
    var_r0 = 1;
block_5:
    if (var_r0 != 0) {
        goto block_7;
    }
    var_r0_2 = 0;
    goto block_13;
block_7:
    temp_r3 = M2C_FIELD(arg0, s32 *, 0xC);
    var_r0_3 = 0;
    if (temp_r3 == 0x6B) {
        goto block_9;
    }
    if (temp_r3 < 0x6E) {
        goto block_10;
    }
block_9:
    var_r0_3 = 1;
block_10:
    if (var_r0_3 != 0) {
        goto block_12;
    }
    var_r0_2 = 0;
    goto block_13;
block_12:
    var_r0_2 = 1;
block_13:
    if (var_r0_2 != 0) {
        goto block_15;
    }
    var_r3 = NULL;
    goto block_21;
block_15:
    var_r3 = NULL;
    var_ctr = 0xD;
loop_16:
    if ((u8) M2C_FIELD(var_r8, u8 *, 0x198) != (u8) arg1) {
        goto block_18;
    }
    var_r3 = var_r8 + 0x180;
    goto block_21;
block_18:
    if ((u8) M2C_FIELD(var_r8, u8 *, 0x1D8) != (u8) arg1) {
        goto block_20;
    }
    var_r3 = var_r8 + 0x1C0;
    goto block_21;
block_20:
    var_r8 += 0x80;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_16;
    }
block_21:
    if (var_r3 != NULL) {
        goto block_23;
    }
    return 0U;
block_23:
    if ((u8) arg1 < 0xC0U) {
        goto block_26;
    }
    if ((u8) arg1 > 0xDFU) {
        goto block_26;
    }
    var_r0_4 = 0xC0U;
    goto block_33;
block_26:
    if ((u8) arg1 < 0xE0U) {
        goto block_29;
    }
    if ((u8) arg1 > 0xEFU) {
        goto block_29;
    }
    var_r0_4 = 0xE0U;
    goto block_33;
block_29:
    if ((u8) arg1 == 0xBD) {
        goto block_31;
    }
    if ((u8) arg1 != 0xBF) {
        goto block_32;
    }
block_31:
    var_r0_4 = 0xBDU;
    goto block_33;
block_32:
    var_r0_4 = 0U;
block_33:
    if (var_r0_4 == 0xE0U) {
        goto block_35;
    }
    var_r0_5 = 0;
    goto block_40;
block_35:
    temp_r0_2 = M2C_FIELD(var_r3, u8 *, 0x20);
    if ((temp_r0_2 <= 1U) != 0) {
        goto block_37;
    }
    var_r0_5 = 0;
    goto block_40;
block_37:
    if (temp_r0_2 != 0) {
        goto block_39;
    }
    var_r0_5 = 0;
    goto block_40;
block_39:
    var_r0_5 = 1;
block_40:
    if (var_r0_5 != 0) {
        goto block_42;
    }
    return 0U;
block_42:
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) M2C_FIELD(var_r3, u8 ***, 0x22);
    return 1U;
}
