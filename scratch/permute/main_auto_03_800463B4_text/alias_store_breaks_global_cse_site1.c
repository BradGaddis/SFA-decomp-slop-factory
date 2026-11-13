#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;

void fn_800463B4(void const *arg0) {
    M2C_FIELD(arg0, s8 *, 0x260) = 1;
    return;
}

void fn_800463C0(void *arg0) {
    s16 temp_r4;
    s16 temp_r4_2;
    s16 var_r0;
    s16 var_r4;
    s16 var_r5;
    s16 var_r5_2;
    s16 var_r5_3;
    s16 var_r6;

    var_r6 = 0;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x261) == 0) {
        goto block_2;
    }
    var_r6 = 1;
    goto block_7;
block_2:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 6U) {
        goto block_7;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        goto block_5;
    }
    var_r6 = 1;
    goto block_7;
block_5:
    if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) != 0) {
        goto block_7;
    }
    var_r6 = 1;
block_7:
    temp_r4 = M2C_FIELD(arg0, s16 *, 0x264);
    var_r5 = M2C_FIELD(arg0, s16 *, 0x26A);
    if ((s32) (temp_r4 & ~(temp_r4 >> 0x1F)) <= var_r5) {
        goto block_9;
    }
    goto block_10;
block_9:
    var_r5 = temp_r4 & ~(temp_r4 >> 0x1F);
block_10:
    M2C_FIELD(arg0, s16 *, 0x264) = var_r5;
    temp_r4_2 = M2C_FIELD(arg0, s16 *, 0x266);
    var_r5_2 = M2C_FIELD(arg0, s16 *, 0x26C);
    if ((s32) (temp_r4_2 & ~(temp_r4_2 >> 0x1F)) <= var_r5_2) {
        goto block_12;
    }
    goto block_13;
block_12:
    var_r5_2 = temp_r4_2 & ~(temp_r4_2 >> 0x1F);
block_13:
    M2C_FIELD(arg0, s16 *, 0x266) = var_r5_2;
    var_r4 = M2C_FIELD(arg0, s16 *, 0x268);
    var_r0 = var_r4;
    if (var_r6 <= var_r4) {
        goto block_15;
    }
    *((s32 *) &var_r0) = var_r6;
block_15:
    var_r5_3 = M2C_FIELD(arg0, s16 *, 0x26E);
    if (var_r0 <= var_r5_3) {
        goto block_17;
    }
    goto block_20;
block_17:
    if (var_r6 <= var_r4) {
        goto block_19;
    }
    var_r4 = var_r6;
block_19:
    var_r5_3 = var_r4;
block_20:
    M2C_FIELD(arg0, s16 *, 0x268) = var_r5_3;
    M2C_FIELD(arg0, s16 *, 0xEA) = (s16) M2C_FIELD(arg0, s16 *, 0x268);
    M2C_FIELD(arg0, s16 *, 0xEC) = (s16) M2C_FIELD(arg0, s16 *, 0x26E);
    M2C_FIELD(arg0, s8 *, 0x159) = (s8) (M2C_FIELD(arg0, s16 *, 0x264) <= 0);
    M2C_FIELD(arg0, s8 *, 0x15A) = (s8) (M2C_FIELD(arg0, s16 *, 0x266) <= 0);
    return;
}
