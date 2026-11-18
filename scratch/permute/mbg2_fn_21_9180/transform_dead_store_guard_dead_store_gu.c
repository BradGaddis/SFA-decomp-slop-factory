#include "types.h"

M2C_UNK fn_21_6060(void *, M2C_UNK);                /* extern */
M2C_UNK fn_21_7C80(M2C_UNK, void *, void *, void *, void *, void *, void *, void *); /* extern */
M2C_UNK fn_21_8980(M2C_UNK *, M2C_UNK *);           /* extern */
M2C_UNK fn_21_8E40();                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_21_bss_18;
__declspec(section ".data") extern M2C_UNK lbl_21_data_7390;
__declspec(section ".data") extern f32 lbl_21_rodata_174;
__declspec(section ".data") extern f32 lbl_21_rodata_178;

void fn_21_9180(M2C_UNK arg_sp0) {
    s32 temp_r3;
    void *temp_r10;
    void *temp_r11;
    void *temp_r12;
    void *temp_r30;
    void *temp_r4;
    void *temp_r5;
    void *temp_r6;
    void *temp_r7;
    void *temp_r8;
    void *temp_r9;

    fn_21_8980(&lbl_21_bss_18, &lbl_21_data_7390);
    fn_21_6060((u8 *)&lbl_21_bss_18 + 0x24, 0x4C);
    fn_21_6060((u8 *)&lbl_21_bss_18 + 0x70, 0x4C);
    fn_21_6060((u8 *)&lbl_21_bss_18 + 0xBC, 0x4C);
    fn_21_6060((u8 *)&lbl_21_bss_18 + 0x108, 0x4C);
    fn_21_6060((u8 *)&lbl_21_bss_18 + 0x178, 0x4C);
    fn_21_6060((u8 *)&lbl_21_bss_18 + 0x1C4, 0x4C);
    fn_21_6060((u8 *)&lbl_21_bss_18 + 0x210, 0x4C);
    fn_21_6060((u8 *)&lbl_21_bss_18 + 0x25C, 0x4C);
    fn_21_6060((u8 *)&lbl_21_bss_18 + 0x2A8, 0x4C);
    fn_21_6060((u8 *)&lbl_21_bss_18 + 0x154, 0x24);
    fn_21_6060((u8 *)&lbl_21_bss_18 + 0x2F4, 0x4C);
    fn_21_6060((u8 *)&lbl_21_bss_18 + 0x340, 0x18);
    temp_r30 = (u8 *)&lbl_21_bss_18 + 0x24;
    temp_r12 = (u8 *)&lbl_21_bss_18 + 0x70;
    temp_r11 = (u8 *)&lbl_21_bss_18 + 0xBC;
    temp_r8 = (u8 *)&lbl_21_bss_18 + 0x340;
    temp_r10 = (u8 *)&lbl_21_bss_18 + 0x108;
    temp_r9 = (u8 *)&lbl_21_bss_18 + 0x2F4;
    temp_r7 = (u8 *)&lbl_21_bss_18 + 0x178;
    temp_r6 = (u8 *)&lbl_21_bss_18 + 0x1C4;
    temp_r5 = (u8 *)&lbl_21_bss_18 + 0x210;
    temp_r4 = (u8 *)&lbl_21_bss_18 + 0x154;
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
    fn_21_7C80(0, temp_r4, temp_r5, temp_r6, temp_r7, temp_r8, temp_r9, temp_r10);
    fn_21_8E40();
    temp_r3 = VIGetTvFormat();
    if (temp_r3 != 2) {
        if (temp_r3 < 2) {
            if (temp_r3 != 0) {
                goto block_7;
            }
            goto block_6;
        }
        if (temp_r3 != 5) {
block_7:
            M2C_FIELD(&lbl_21_data_7390, s32 *, 0x3B4) = 2;
            M2C_FIELD(&lbl_21_data_7390, f32 *, 0x3B8) = (f32) lbl_21_rodata_178;
            if (M2C_FIELD(&lbl_21_data_7390, f32 *, 0x3B8)) M2C_FIELD(&lbl_21_data_7390, s32 *, 0x3A8) = 0x280;
            M2C_FIELD(&lbl_21_data_7390, s32 *, 0x3AC) = 0x280;
            M2C_FIELD(&lbl_21_data_7390, s32 *, 0x3B0) = 0xA0;
            M2C_FIELD(&lbl_21_data_7390, s32 *, 0x3BC) = 0x32;
            return;
        }
        goto block_6;
    }
block_6:
    M2C_FIELD(&lbl_21_data_7390, s32 *, 0x3B4) = 2;
    M2C_FIELD(&lbl_21_data_7390, f32 *, 0x3B8) = (f32) lbl_21_rodata_174;
    M2C_FIELD(&lbl_21_data_7390, s32 *, 0x3BC) = 0x3C;
}
