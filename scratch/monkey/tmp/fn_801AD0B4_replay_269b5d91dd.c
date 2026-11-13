#include "types.h"

extern M2C_UNK memset();           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80219C0C;
__declspec(section ".data") extern M2C_UNK lbl_803655F8;

void fn_801AD0B4(void) {
    u32 sp8;
    s32 temp_r0;
    s32 var_ctr;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r4_7;
    u8 *var_r4;

    temp_r0 = M2C_FIELD(&lbl_803655F8, s32 *, 0) - 1;
    M2C_FIELD(&lbl_803655F8, s32 *, 0) = temp_r0;
    if (temp_r0 != 0) {
        goto block_31;
    }
    var_r4 = (u8 *)&lbl_803655F8 + 0x14;
    var_ctr = 4;
loop_2:
    if ((s32) M2C_FIELD(var_r4, s32 *, 0) != 1) {
        goto block_5;
    }
    if (var_r4 == NULL) {
        goto block_5;
    }
    M2C_FIELD(var_r4, s32 *, 0) = 0;
block_5:
    temp_r4 = var_r4 + 0xC;
    if ((s32) M2C_FIELD(var_r4, s32 *, 0xC) != 1) {
        goto block_8;
    }
    if (temp_r4 == NULL) {
        goto block_8;
    }
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
block_8:
    temp_r4_2 = temp_r4 + 0xC;
    if ((s32) M2C_FIELD(temp_r4, s32 *, 0xC) != 1) {
        goto block_11;
    }
    if (temp_r4_2 == NULL) {
        goto block_11;
    }
    M2C_FIELD(temp_r4, s32 *, 0xC) = 0;
block_11:
    temp_r4_3 = temp_r4_2 + 0xC;
    if ((s32) M2C_FIELD(temp_r4_2, s32 *, 0xC) != 1) {
        goto block_14;
    }
    if (temp_r4_3 == NULL) {
        goto block_14;
    }
    M2C_FIELD(temp_r4_2, s32 *, 0xC) = 0;
block_14:
    temp_r4_4 = temp_r4_3 + 0xC;
    if ((s32) M2C_FIELD(temp_r4_3, s32 *, 0xC) != 1) {
        goto block_17;
    }
    if (temp_r4_4 == NULL) {
        goto block_17;
    }
    M2C_FIELD(temp_r4_3, s32 *, 0xC) = 0;
block_17:
    temp_r4_5 = temp_r4_4 + 0xC;
    if ((s32) M2C_FIELD(temp_r4_4, s32 *, 0xC) != 1) {
        goto block_20;
    }
    if (temp_r4_5 == NULL) {
        goto block_20;
    }
    M2C_FIELD(temp_r4_4, s32 *, 0xC) = 0;
block_20:
    temp_r4_6 = temp_r4_5 + 0xC;
    if ((s32) M2C_FIELD(temp_r4_5, s32 *, 0xC) != 1) {
        goto block_23;
    }
    if (temp_r4_6 == NULL) {
        goto block_23;
    }
    M2C_FIELD(temp_r4_5, s32 *, 0xC) = 0;
block_23:
    temp_r4_7 = temp_r4_6 + 0xC;
    if ((s32) M2C_FIELD(temp_r4_6, s32 *, 0xC) != 1) {
        goto block_26;
    }
    if (temp_r4_7 == NULL) {
        goto block_26;
    }
    M2C_FIELD(temp_r4_6, s32 *, 0xC) = 0;
block_26:
    var_r4 = temp_r4_7 + 0xC;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_2;
    }
    memset((u8 *)&lbl_803655F8 + 0x14, 0, 0x180);
    if ((u32) M2C_FIELD(&lbl_803655F8, u32 *, 4) != 0U) {
        goto block_31;
    }
    ARFree(&sp8);
    if (sp8 == (u32) M2C_FIELD(&lbl_803655F8, u32 *, 0xC)) {
        goto block_30;
    }
    fn_801AB68C((s32) &lbl_80219C0C);
block_30:
    M2C_FIELD(&lbl_803655F8, s32 *, 8) = 0;
    M2C_FIELD(&lbl_803655F8, u32 *, 0xC) = 0U;
    M2C_FIELD(&lbl_803655F8, s32 *, 0x10) = 0;
block_31:
    return;
}