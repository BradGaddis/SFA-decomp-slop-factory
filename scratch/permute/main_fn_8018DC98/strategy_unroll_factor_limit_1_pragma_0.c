#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80328460;
extern s32 lbl_80386B30;

u32 fn_8018DC98(u32 arg0, u32 arg1) {
    M2C_UNK *var_r30;
    s32 temp_r29_2;
    s32 temp_r30;
    s32 var_r29;
    u16 temp_r0;
    u16 temp_r0_2;
    void *temp_r29;
    void *temp_r30_2;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_8;
    void *temp_r3_9;

    if ((s32) arg0 != -1) {
        goto block_23;
    }
    var_r29 = 0;
    var_r30 = &lbl_80328460;
    goto loop_21;
block_2:
    if ((s32) arg1 == 0) {
        goto block_11;
    }
    temp_r0 = M2C_FIELD(var_r30, u16 *, 0x10);
    if (temp_r0 == 3) {
        goto block_6;
    }
    if (temp_r0 == 2) {
        goto block_6;
    }
    if (temp_r0 != 1) {
        goto block_11;
    }
block_6:
    temp_r3 = M2C_FIELD(var_r30, void **, 0x4C);
    if (temp_r3 == NULL) {
        goto block_8;
    }
    fn_801488D8(temp_r3, 0);
block_8:
    temp_r3_2 = M2C_FIELD(var_r30, void **, 0x50);
    if (temp_r3_2 == NULL) {
        goto block_10;
    }
    fn_801488D8(temp_r3_2, 0);
block_10:
    M2C_FIELD(var_r30, u16 *, 0x10) = 4U;
    goto block_20;
block_11:
    if ((s32) arg1 != 0) {
        goto block_20;
    }
    if ((u16) M2C_FIELD(var_r30, u16 *, 0x10) != 4) {
        goto block_20;
    }
    if ((s32) M2C_FIELD(var_r30, s32 *, 0xE8) != 1) {
        goto block_19;
    }
    temp_r3_3 = M2C_FIELD(var_r30, void **, 0x4C);
    if (temp_r3_3 == NULL) {
        goto block_16;
    }
    fn_801488D8(temp_r3_3, 1);
block_16:
    temp_r3_4 = M2C_FIELD(var_r30, void **, 0x50);
    if (temp_r3_4 == NULL) {
        goto block_18;
    }
    fn_801488D8(temp_r3_4, 1);
block_18:
    M2C_FIELD(var_r30, u16 *, 0x10) = 3U;
    goto block_20;
block_19:
    M2C_FIELD(var_r30, u16 *, 0x10) = 1U;
block_20:
    var_r30 += 0x114;
    var_r29 += 1;
loop_21:
    if (var_r29 < (s32) lbl_80386B30) {
        goto block_2;
    }
    goto block_41;
block_23:
    if ((s32) arg1 == 0) {
        goto block_32;
    }
    temp_r30 = arg0 * 0x114;
    temp_r29 = (u8 *)&lbl_80328460 + temp_r30;
    temp_r0_2 = M2C_FIELD(temp_r29, u16 *, 0x10);
    if (temp_r0_2 == 3) {
        goto block_27;
    }
    if (temp_r0_2 == 2) {
        goto block_27;
    }
    if (temp_r0_2 != 1) {
        goto block_32;
    }
block_27:
    temp_r3_5 = M2C_FIELD(((u8 *)&lbl_80328460 + temp_r30), void **, 0x4C);
    if (temp_r3_5 == NULL) {
        goto block_29;
    }
    fn_801488D8(temp_r3_5, 0);
block_29:
    temp_r3_6 = M2C_FIELD(((u8 *)&lbl_80328460 + temp_r30), void **, 0x50);
    if (temp_r3_6 == NULL) {
        goto block_31;
    }
    fn_801488D8(temp_r3_6, 0);
block_31:
    M2C_FIELD(temp_r29, u16 *, 0x10) = 4U;
    goto block_41;
block_32:
    if ((s32) arg1 != 0) {
        goto block_41;
    }
    temp_r29_2 = arg0 * 0x114;
    temp_r30_2 = (u8 *)&lbl_80328460 + temp_r29_2;
    if ((u16) M2C_FIELD(temp_r30_2, u16 *, 0x10) != 4) {
        goto block_41;
    }
    temp_r3_7 = (u8 *)&lbl_80328460 + temp_r29_2;
    if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xE8) != 1) {
        goto block_40;
    }
    temp_r3_8 = M2C_FIELD(temp_r3_7, void **, 0x4C);
    if (temp_r3_8 == NULL) {
        goto block_37;
    }
    fn_801488D8(temp_r3_8, 1);
block_37:
    temp_r3_9 = M2C_FIELD(((u8 *)&lbl_80328460 + temp_r29_2), void **, 0x50);
    if (temp_r3_9 == NULL) {
        goto block_39;
    }
    fn_801488D8(temp_r3_9, 1);
block_39:
    M2C_FIELD(temp_r30_2, u16 *, 0x10) = 3U;
    goto block_41;
block_40:
    M2C_FIELD(temp_r30_2, u16 *, 0x10) = 1U;
block_41:
    return 0U;
}