#include "types.h"

extern M2C_UNK memset();       /* extern */
__declspec(section ".data") extern s32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern s32 lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_20;
__declspec(section ".data") extern s32 lbl_8_bss_24;
__declspec(section ".data") extern s32 lbl_8_bss_28;
__declspec(section ".data") extern s32 lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern s32 lbl_8_bss_34;

void fn_8_7CDC(s32 arg0, s32 arg1) {
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r8;
    s32 var_r8;
    u32 b0;

    var_r8 = 0x1F - CLZ(0x10);
    lbl_8_bss_10 = arg0;
    lbl_8_bss_14 = arg1;
    lbl_8_bss_34 = 0xA;
    if (var_r8 < 0xA) {
        goto block_2;
    }
    var_r8 = -1;
block_2:
    lbl_8_bss_30 = var_r8 - 1;
    lbl_8_bss_24 = lbl_8_bss_10;
    memset(lbl_8_bss_10, 0, 0x28, &lbl_8_bss_24);
    temp_r7 = lbl_8_bss_10 + 0x28;
    lbl_8_bss_18 = temp_r7;
    temp_r8 = (temp_r7 + 0xF) & 0xFFFFFFF0;
    temp_r7_2 = lbl_8_bss_14 - (temp_r8 - lbl_8_bss_10);
    lbl_8_bss_18 = temp_r8;
    lbl_8_bss_1C = temp_r7_2;
    lbl_8_bss_20 = temp_r7_2;
    lbl_8_bss_28 = 0;
    lbl_8_bss_2C = 0;
    return;
}
