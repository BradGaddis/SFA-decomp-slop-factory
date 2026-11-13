#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_21_bss_18;
__declspec(section ".data") extern u32 lbl_21_data_7804;
__declspec(section ".data") extern s32 lbl_21_data_7808;

s8 fn_21_7920(u32 arg0) {
    u16 s0;
    u32 temp_r0;
    u32 var_ctr;
    u32 var_r7;
    u8 var_r8;

    if ((s8) M2C_FIELD(&lbl_21_bss_18, u8 *, 0x376) != 0) {
        goto block_2;
    }
    M2C_FIELD(&lbl_21_bss_18, u8 *, 0x375) = 0U;
    M2C_FIELD(&lbl_21_bss_18, u8 *, 0x376) = 1U;
block_2:
    temp_r0 = arg0 >> 0x10U;
    var_r7 = lbl_21_data_7804;
    var_r8 = M2C_FIELD(&lbl_21_bss_18, u8 *, 0x375);
    var_ctr = temp_r0;
    if (temp_r0 <= 0U) {
        goto block_12;
    }
loop_4:
    var_r8 = var_r7 & 3;
    if ((s32) var_r8 == 3) {
        goto block_9;
    }
    if ((s32) var_r8 >= 3) {
        goto block_11;
    }
    if ((s32) var_r8 == 0) {
        goto block_9;
    }
    if ((s32) var_r8 >= 0) {
        goto block_10;
    }
    goto block_11;
block_9:
    var_r7 = (var_r7 >> 1U) | lbl_21_data_7808;
    goto block_11;
block_10:
    var_r7 = var_r7 >> 1U;
block_11:
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_4;
    }
block_12:
    M2C_FIELD(&lbl_21_bss_18, u8 *, 0x375) = var_r8;
    lbl_21_data_7804 = var_r7;
    if (!(var_r7 & 1)) {
        goto block_15;
    }
    return (s8) M2C_FIELD(&lbl_21_bss_18, u8 *, 0x374);
block_15:
    return (s8) -(s8) M2C_FIELD(&lbl_21_bss_18, u8 *, 0x374);
}