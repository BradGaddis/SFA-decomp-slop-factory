#include "types.h"

extern M2C_UNK fn_20_6040();                /* extern */
extern M2C_UNK fn_20_7C60(); /* extern */
extern M2C_UNK fn_20_8960();           /* extern */
extern M2C_UNK fn_20_8E20();                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_20_bss_18;
__declspec(section ".data") extern M2C_UNK lbl_20_data_B388;
__declspec(section ".data") extern f32 lbl_20_rodata_174;
__declspec(section ".data") extern f32 lbl_20_rodata_178;

void fn_20_9160(M2C_UNK arg_sp0) {
    s32 temp_r3;
    void *temp_r10;
    void *temp_r11;
    void *temp_r12;
    void *temp_r30;
    void *temp_r4;
    void *temp_r5;
    void *temp_r6;
    void *temp_r7;
    void *temp_r9;
    void *temp_r8;

    fn_20_8960(&lbl_20_bss_18, &lbl_20_data_B388);
    fn_20_6040((u8 *)&lbl_20_bss_18 + 0x24, 0x4C);
    fn_20_6040((u8 *)&lbl_20_bss_18 + 0x70, 0x4C);
    fn_20_6040((u8 *)&lbl_20_bss_18 + 0xBC, 0x4C);
    fn_20_6040((u8 *)&lbl_20_bss_18 + 0x108, 0x4C);
    fn_20_6040((u8 *)&lbl_20_bss_18 + 0x178, 0x4C);
    fn_20_6040((u8 *)&lbl_20_bss_18 + 0x1C4, 0x4C);
    fn_20_6040((u8 *)&lbl_20_bss_18 + 0x210, 0x4C);
    fn_20_6040((u8 *)&lbl_20_bss_18 + 0x25C, 0x4C);
    fn_20_6040((u8 *)&lbl_20_bss_18 + 0x2A8, 0x4C);
    fn_20_6040((u8 *)&lbl_20_bss_18 + 0x154, 0x24);
    fn_20_6040((u8 *)&lbl_20_bss_18 + 0x2F4, 0x4C);
    fn_20_6040((u8 *)&lbl_20_bss_18 + 0x340, 0x18);
    temp_r30 = (u8 *)&lbl_20_bss_18 + 0x24;
    temp_r12 = (u8 *)&lbl_20_bss_18 + 0x70;
    temp_r11 = (u8 *)&lbl_20_bss_18 + 0xBC;
    temp_r8 = (u8 *)&lbl_20_bss_18 + 0x340;
    temp_r10 = (u8 *)&lbl_20_bss_18 + 0x108;
    temp_r9 = (u8 *)&lbl_20_bss_18 + 0x2F4;
    temp_r7 = (u8 *)&lbl_20_bss_18 + 0x178;
    temp_r6 = (u8 *)&lbl_20_bss_18 + 0x1C4;
    temp_r5 = (u8 *)&lbl_20_bss_18 + 0x210;
    temp_r4 = (u8 *)&lbl_20_bss_18 + 0x154;
    M2C_FIELD(temp_r30, s16 *, 0x3E) = 0;
    M2C_FIELD(temp_r12, s16 *, 0x3E) = 0;
    M2C_FIELD(temp_r11, s16 *, 0x3E) = 0;
    M2C_FIELD(temp_r10, s16 *, 0x3E) = 0;
    M2C_FIELD(temp_r9, s16 *, 0x3C) = 0;
    M2C_FIELD(temp_r8, s16 *, 0xE) = 0;
    M2C_FIELD(temp_r7, s16 *, 0x3E) = 0;
    M2C_FIELD(temp_r6, s16 *, 0x3E) = 0;
    M2C_FIELD(temp_r5, s16 *, 0x3E) = 0;
    M2C_FIELD(temp_r30, s32 *, 4) = 0;
    M2C_FIELD(temp_r12, s32 *, 4) = 0;
    M2C_FIELD(temp_r11, s32 *, 4) = 0;
    M2C_FIELD(temp_r10, s32 *, 4) = 0;
    M2C_FIELD(temp_r4, s32 *, 4) = 0;
    M2C_FIELD(temp_r9, s32 *, 4) = 0;
    M2C_FIELD(temp_r8, s32 *, 4) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x48) = 0;
    M2C_FIELD(temp_r12, s16 *, 0x48) = 0;
    M2C_FIELD(temp_r11, s16 *, 0x48) = 0;
    M2C_FIELD(temp_r7, s32 *, 4) = 0;
    M2C_FIELD(temp_r6, s32 *, 4) = 0;
    M2C_FIELD(temp_r5, s32 *, 4) = 0;
    M2C_FIELD(temp_r8, s8 *, 0xD) = 0;
    fn_20_7C60(0, temp_r4, temp_r5, temp_r6, temp_r7, temp_r8, temp_r9, temp_r10);
    fn_20_8E20();
    temp_r3 = VIGetTvFormat();
    if (temp_r3 != 2) {
        if (temp_r3 < 2) {
            if (temp_r3 != 0) {
        goto block_6;
            }
            goto block_6;
        }
        if (temp_r3 != 5) {
block_7:
            M2C_FIELD(&lbl_20_data_B388, s32 *, 0x3B4) = 2;
            M2C_FIELD(&lbl_20_data_B388, f32 *, 0x3B8) = (f32) lbl_20_rodata_178;
            if (M2C_FIELD(&lbl_20_data_B388, f32 *, 0x3B8)) M2C_FIELD(&lbl_20_data_B388, s32 *, 0x3A8) = 0x280;
            M2C_FIELD(&lbl_20_data_B388, s32 *, 0x3AC) = 0x280;
            M2C_FIELD(&lbl_20_data_B388, s32 *, 0x3B0) = 0xA0;
            M2C_FIELD(&lbl_20_data_B388, s32 *, 0x3BC) = 0x32;
            return;
        }
                goto block_7;
    }
block_6:
    M2C_FIELD(&lbl_20_data_B388, s32 *, 0x3B4) = 2;
    M2C_FIELD(&lbl_20_data_B388, f32 *, 0x3B8) = (f32) lbl_20_rodata_174;
    M2C_FIELD(&lbl_20_data_B388, s32 *, 0x3BC) = 0x3C;
}
