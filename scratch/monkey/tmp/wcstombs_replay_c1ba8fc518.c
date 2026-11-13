#include "types.h"

extern const s32 lbl_8038B100;

u32 wcstombs(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK spC;
    s32 sp8;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r27;
    u16 var_r6;
    u32 var_r30;
    u32 var_r31;
    u8 *var_r5;

    var_r31 = 0;
    if (arg0 == 0) {
        goto block_2;
    }
    if (arg1 != 0) {
        goto block_3;
    }
block_2:
    return 0U;
block_3:
    var_r30 = arg1;
    goto loop_21;
block_4:
    var_r6 = M2C_FIELD(var_r30, M2C_UNK *, 0);
    if (var_r6 != 0) {
        goto block_6;
    }
    M2C_FIELD(arg0 + var_r31, M2C_UNK *, 0) = 0;
    return var_r31;
block_6:
    var_r30 += 2;
    sp8 = lbl_8038B100;
    if (var_r6 >= 0x80U) {
        goto block_8;
    }
    var_r27 = 1;
    goto block_11;
block_8:
    if (var_r6 >= 0x800U) {
        goto block_10;
    }
    var_r27 = 2;
    goto block_11;
block_10:
    var_r27 = 3;
block_11:
    var_r5 = (unsigned char *) (&spC + var_r27);
    if (var_r27 == 2) {
        goto block_17;
    }
    if (var_r27 >= 2) {
        goto block_15;
    }
    if (var_r27 >= 1) {
        goto block_18;
    }
    goto block_19;
block_15:
    if (var_r27 >= 4) {
        goto block_19;
    }
    temp_r0 = var_r6 & 0x3F;
    var_r6 = (var_r6 >> 6U) & 0x3FF;
    var_r5 -= 1;
    M2C_FIELD(var_r5, s8 *, -1) = (s8) (temp_r0 | 0x80);
block_17:
    temp_r0_2 = var_r6 & 0x3F;
    var_r6 = (var_r6 >> 6U) & 0x3FF;
    var_r5 -= 1;
    M2C_FIELD(var_r5, s8 *, -1) = (s8) (temp_r0_2 | 0x80);
block_18:
    M2C_FIELD(var_r5, s8 *, -1) = (s8) (var_r6 | *(&sp8 + var_r27));
block_19:
    if ((u32) (var_r31 + var_r27) > arg2) {
        goto block_22;
    }
    fn_801FA8A0(arg0 + var_r31, &spC, var_r27);
    var_r31 += var_r27;
loop_21:
    if (var_r31 <= arg2) {
        goto block_4;
    }
block_22:
    return var_r31;
}
