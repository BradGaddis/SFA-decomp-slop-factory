#include "types.h"

extern s32 fn_20_62E0();                                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_20_bss_18;
__declspec(section ".data") extern M2C_UNK lbl_20_data_B388;

void fn_20_6600(s32 arg0, u8 arg1, M2C_UNK arg_sp0) {
    s32 temp_r0_2;
    s32 var_r27;
    u16 temp_r0;
    u8 temp_r28;
    u8 var_r28;
    u8 *temp_r3;
    void *var_r29;
    void *var_r30;

    u32 saved_reg_r30;
    u32 saved_reg_r28;
    u32 saved_reg_r27;
    var_r27 = saved_reg_r27;
    var_r28 = saved_reg_r28;
    var_r30 = (void *) (saved_reg_r30);
    temp_r0 = arg0 - 0xC0;
    var_r29 = NULL;
    if (temp_r0 > 3U) {
        goto block_2;
    }
    var_r30 = (u8 *)&lbl_20_bss_18 + 0x178;
    var_r27 = 0;
    var_r29 = (u8 *)&lbl_20_data_B388 + 0x60 + 0xC0;
    goto block_4;
block_2:
    if (temp_r0 > 7U) {
        goto block_4;
    }
    var_r30 = (u8 *)&lbl_20_bss_18 + 0x1C4;
    var_r27 = 1;
    var_r29 = (u8 *)&lbl_20_data_B388 + 0x60 + 0xC4;
block_4:
    if (temp_r0 != 0x11) {
        goto block_6;
    }
    M2C_FIELD(((u8 *)&lbl_20_bss_18 + 0x210), s16 *, 0x3E) = (s16) ((arg1 << 6) & 0x3FC0);
    return;
block_6:
    if (temp_r0 != 0x15) {
        goto block_11;
    }
    if (arg1 & 1) {
        goto block_9;
    }
    M2C_FIELD(&lbl_20_bss_18, s8 *, 0x178) = 0;
block_9:
    if (arg1 & 2) {
        goto block_37;
    }
    M2C_FIELD(&lbl_20_bss_18, s8 *, 0x1C4) = 0;
    return;
block_11:
    if (var_r29 == NULL) {
        goto block_37;
    }
    temp_r0_2 = temp_r0 & 3;
    if (temp_r0_2 == 2) {
        goto block_23;
    }
    if (temp_r0_2 >= 2) {
        goto block_16;
    }
    if (temp_r0_2 == 0) {
        goto block_18;
    }
    return;
block_16:
    if (temp_r0_2 >= 4) {
        goto block_37;
    }
    goto block_24;
block_18:
    temp_r3 = (u8 *)&lbl_20_data_B388 + 0x3C0;
    M2C_FIELD(var_r30, s8 *, 0x3C) = (s8) (((u8) M2C_FIELD(var_r29, u8 *, 0) >> 6U) & 3);
    temp_r28 = M2C_FIELD(var_r30, u8 *, 0x28);
    M2C_FIELD(var_r30, u8 *, 0x28) = (u8) ((((u8) M2C_FIELD(var_r29, u8 *, 0) >> 4U) & 1) ^ 1);
    M2C_FIELD(var_r30, s32 *, 0x14) = (s32) (((u8) M2C_FIELD(var_r29, u8 *, 0) >> 5U) & 1);
    M2C_FIELD(var_r30, s8 *, 0x1D) = (s8) *(temp_r3 + ((M2C_FIELD(var_r29, u8 *, 0) * 4) & 0x3C));
    if ((u8) M2C_FIELD(var_r30, u8 *, 0x28) != 0) {
        goto block_21;
    }
    if ((u8) M2C_FIELD(var_r30, u8 *, 0) != 1) {
        goto block_21;
    }
    M2C_FIELD(var_r30, s8 *, 0x1C) = (s8) *(temp_r3 + ((M2C_FIELD(var_r29, u8 *, 0) * 4) & 0x3C));
    return;
block_21:
    M2C_FIELD(var_r30, s32 *, 0x24) = (s32) (M2C_FIELD(&lbl_20_data_B388, s32 *, 0x3B0) * ((M2C_FIELD(var_r29, u8 *, 0) & 0xF) + 1));
    if (temp_r28 != 0) {
        goto block_37;
    }
    M2C_FIELD(var_r30, s16 *, 0x2A) = 0xF;
    M2C_FIELD(var_r30, s32 *, 0x20) = 0;
    return;
block_23:
    M2C_FIELD(var_r30, u16 *, 0xC) = (u16) ((M2C_FIELD(var_r29, u8 *, 2) & ~0x700) | ((M2C_FIELD(var_r29, u8 *, 3) << 8) & 0x700));
    M2C_FIELD(var_r30, s32 *, 8) = fn_20_62E0(M2C_FIELD(var_r30, u16 *, 0xC));
    return;
block_24:
    M2C_FIELD(var_r30, u16 *, 0xC) = (u16) ((M2C_FIELD(var_r29, u8 *, 2) & ~0x700) | ((M2C_FIELD(var_r29, u8 *, 3) << 8) & 0x700));
    M2C_FIELD(var_r30, s32 *, 8) = fn_20_62E0(M2C_FIELD(var_r30, u16 *, 0xC));
    M2C_FIELD(var_r30, s32 *, 0x18) = (s32) *((u8 *)&lbl_20_data_B388 + 0x160 + (((u8) M2C_FIELD(var_r29, u8 *, 3) >> 3U) & 0x1F));
    M2C_FIELD(var_r30, s32 *, 0x10) = (s32) (M2C_FIELD(&lbl_20_data_B388, s32 *, 0x3AC) * M2C_FIELD(var_r30, s32 *, 0x18));
    if ((u8) M2C_FIELD(var_r30, u8 *, 0) != 0) {
        goto block_27;
    }
    if ((u16) M2C_FIELD(var_r30, u16 *, 0x3E) != 0) {
        goto block_27;
    }
    M2C_FIELD(var_r30, s32 *, 4) = 0;
block_27:
    if (var_r27 != 0) {
        goto block_29;
    }
    var_r28 = M2C_FIELD(((u8 *)&lbl_20_data_B388 + 0x60), u8 *, 0xD5) & 1;
block_29:
    if (var_r27 != 1) {
        goto block_31;
    }
    var_r28 = ((u8) M2C_FIELD(((u8 *)&lbl_20_data_B388 + 0x60), u8 *, 0xD5) >> 1U) & 1;
block_31:
    if (var_r28 == 0) {
        goto block_33;
    }
    M2C_FIELD(var_r30, u8 *, 0) = 1U;
block_33:
    if (((u8) M2C_FIELD(var_r29, u8 *, 0) >> 4U) & 1) {
        goto block_35;
    }
    M2C_FIELD(var_r30, s8 *, 0x1C) = (s8) M2C_FIELD(((u8 *)&lbl_20_data_B388 + 0x3C0), f32 *, 0x3C);
    goto block_36;
block_35:
    M2C_FIELD(var_r30, s8 *, 0x1C) = (s8) (u8) M2C_FIELD(var_r30, s8 *, 0x1D);
block_36:
    M2C_FIELD(var_r30, s16 *, 0x2A) = 0xF;
    M2C_FIELD(var_r30, s32 *, 0x20) = 0;
    M2C_FIELD(var_r30, s32 *, 0x30) = 0;
    M2C_FIELD(var_r30, s8 *, 0x3A) = 0;
block_37:
    return;
}
