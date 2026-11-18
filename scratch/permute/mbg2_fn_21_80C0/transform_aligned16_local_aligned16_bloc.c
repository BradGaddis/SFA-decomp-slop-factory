#include "types.h"

extern s32 fn_21_8040();          /* extern */
__declspec(section ".data") extern M2C_UNK lbl_21_bss_18;
__declspec(section ".data") extern M2C_UNK lbl_21_data_73F0;
__declspec(section ".data") extern M2C_UNK lbl_21_data_74F0;

void fn_21_80C0(u16 arg0) {
    s32 temp_r4_4;
    u16 __attribute__((aligned(16))) temp_r0;
    u16 __attribute__((aligned(16))) temp_r5_4;
    u32 __attribute__((aligned(16))) temp_r4;
    u32 __attribute__((aligned(16))) temp_r8;
    u32 __attribute__((aligned(16))) temp_r6;
    void *temp_r4_2;
    void *temp_r3;
    u8 temp_r4_3;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r5_5;
    void *temp_r6_2;
    void *temp_r7;
    void *temp_r8_2;

    if ((s32) arg0 == 0xA) {
        goto block_34;
    }
    if ((s32) arg0 >= 0xA) {
        goto __attribute__((aligned(16))) block_4;
    }
    if ((s32) arg0 == 8) {
        goto block_6;
    }
    return;
block_4:
    if ((s32) arg0 >= 0xC) {
        goto block_34;
    }
    goto block_25;
block_6:
  temp_r4 = M2C_FIELD(temp_r3, u32 *, 0x14);
     temp_r3 = (u8 *)&lbl_21_bss_18 + 0xBC;
    temp_r8 = M2C_FIELD(&lbl_21_data_73F0, u8 *, 8) & 0x7F;
    if (temp_r8 == 0) {
        goto block_8;
    }
    M2C_FIELD(temp_r3, s32 *, 0x24) = (s32) (temp_r8 + 1);
    goto block_9;
block_8:
    M2C_FIELD(temp_r3, s32 *, 0x24) = 0;
block_9:
    if ((u8) M2C_FIELD(&lbl_21_bss_18, u8 *, 0xBC) == 0) {
        goto block_12;
    }
    temp_r5 = (u8 *)&lbl_21_bss_18 + 0xBC;
    if ((u8) M2C_FIELD(temp_r5, u8 *, 0x4A) == 0) {
        goto block_12;
    }
    M2C_FIELD(temp_r3, u32 *, 0x14) = (u32) (((u8) M2C_FIELD(&lbl_21_data_73F0, u8 *, 8) >> 7U) & 1);
    M2C_FIELD(temp_r5, s32 *, 0x20) = (s32) M2C_FIELD(temp_r5, s32 *, 0x24);
    goto block_21;
block_12:
    if ((u8) M2C_FIELD(&lbl_21_bss_18, u8 *, 0xBC) == 0) {
        goto block_18;
    }
    if ((u8) !temp_r4) {
        goto block_16;
    }
    temp_r6 = ((u8) M2C_FIELD(&lbl_21_data_73F0, u8 *, 8) >> 7U) & 1;
    if (temp_r6 != 0) {
        goto block_16;
    }
    temp_r5_2 = (u8 *)&lbl_21_bss_18 + 0xBC;
    M2C_FIELD(temp_r3, u32 *, 0x14) = temp_r6;
    M2C_FIELD(temp_r5_2, s32 *, 0x20) = (s32) M2C_FIELD(temp_r5_2, s32 *, 0x24);
    M2C_FIELD(temp_r5_2, s8 *, 0x4A) = 0x80;
    goto block_21;
block_16:
    if ((u8) !temp_r4) {
        goto block_21;
    }
    temp_r4_2 = (u8 *)&lbl_21_bss_18 + 0xBC;
    M2C_FIELD(temp_r4_2, s32 *, 0x20) = (s32) M2C_FIELD(temp_r4_2, s32 *, 0x24);
    goto block_21;
block_18:
    temp_r7 = (u8 *)&lbl_21_bss_18 + 0xBC;
    if ((u8) M2C_FIELD(temp_r7, u8 *, 0x4A) == 0) {
        goto block_21;
    }
    M2C_FIELD(temp_r7, s32 *, 0x20) = (s32) M2C_FIELD(temp_r7, s32 *, 0x24);
    M2C_FIELD(temp_r3, u32 *, 0x14) = (u32) (((u8) M2C_FIELD(&lbl_21_data_73F0, u8 *, 8) >> 7U) & 1);
    if (!(((u8) M2C_FIELD(&lbl_21_data_73F0, u8 *, 0x15) >> 2U) & 1)) {
        goto block_21;
    }
    M2C_FIELD(&lbl_21_bss_18, u8 *, 0xBC) = 1U;
block_21:
    if (temp_r8 != 0) {
        goto block_24;
    }
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x14) != 0) {
        goto block_34;
    }
    M2C_FIELD(&lbl_21_bss_18, u8 *, 0xBC) = 0U;
    return;
block_24:
  temp_r0 = ((M2C_FIELD(&lbl_21_data_73F0, u8 *, 0xB) << 8) & 0x700) | (M2C_FIELD(&lbl_21_data_73F0, u8 *, 0xA) & ~0x700);
     temp_r5_3 = (u8 *)&lbl_21_bss_18 + 0xBC;
    M2C_FIELD(temp_r5_3, u16 *, 0xC) = temp_r0;
    M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0xBC), s32 *, 8) = fn_21_8040(temp_r0, (s32) &lbl_21_data_73F0, temp_r5_3);
    return;
block_25:
    temp_r4_3 = *((u8 *)&lbl_21_data_74F0 + (((u8) M2C_FIELD(&lbl_21_data_73F0, u8 *, 0xB) >> 3U) & 0x1F));
    temp_r5_4 = (M2C_FIELD(&lbl_21_data_73F0, u8 *, 0xA) & ~0x700) | ((M2C_FIELD(&lbl_21_data_73F0, u8 *, 0xB) << 8) & 0x700);
    temp_r8_2 = (u8 *)&lbl_21_bss_18 + 0xBC;
    M2C_FIELD(&lbl_21_bss_18, s32 *, 0x390) = 0;
    M2C_FIELD(temp_r8_2, u16 *, 0xC) = temp_r5_4;
    M2C_FIELD(temp_r8_2, s32 *, 0x18) = (s32) temp_r4_3;
    M2C_FIELD(temp_r8_2, s32 *, 0x10) = (s32) (temp_r4_3 * 4);
    if ((u8) M2C_FIELD(&lbl_21_bss_18, u8 *, 0xBC) == 0) {
        goto block_27;
    }
    if ((u32) M2C_FIELD(temp_r8_2, u32 *, 0x20) != 0U) {
        goto block_28;
    }
block_27:
    temp_r5_5 = (u8 *)&lbl_21_bss_18 + 0xBC;
    M2C_FIELD(temp_r5_5, s32 *, 4) = 0;
    temp_r4_4 = (s32) (0x7F - M2C_FIELD(&lbl_21_bss_18, s32 *, 0x384)) >> 3;
    M2C_FIELD(temp_r5_5, s16 *, 0x48) = 0;
    M2C_FIELD(temp_r5_5, s8 *, 0x1C) = (s8) (temp_r4_4 + 0x10);
    M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0xBC), s32 *, 8) = fn_21_8040(M2C_FIELD(temp_r8_2, u16 *, 0xC), temp_r4_4, temp_r5_5, 0);
    goto block_29;
block_28:
    M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0xBC), s32 *, 8) = fn_21_8040(temp_r5_4);
block_29:
    temp_r6_2 = (u8 *)&lbl_21_bss_18 + 0xBC;
    M2C_FIELD(temp_r6_2, s8 *, 0x4A) = 0x3C;
    M2C_FIELD(temp_r6_2, s32 *, 0x14) = (s32) (((u8) M2C_FIELD(&lbl_21_data_73F0, u8 *, 8) >> 7U) & 1);
    M2C_FIELD(temp_r6_2, s32 *, 0x20) = (s32) M2C_FIELD(temp_r6_2, s32 *, 0x24);
    if (!(((u8) M2C_FIELD(&lbl_21_data_73F0, u8 *, 0x15) >> 2U) & 1)) {
        goto block_33;
    }
    if (!(M2C_FIELD(&lbl_21_data_73F0, u8 *, 8) & 0x7F)) {
        goto block_33;
    }
    if ((u8) M2C_FIELD(&lbl_21_bss_18, u8 *, 0xBC) != 0) {
        goto block_34;
    }
    M2C_FIELD(&lbl_21_bss_18, u8 *, 0xBC) = 1U;
    return;
block_33:
    M2C_FIELD(&lbl_21_bss_18, u8 *, 0xBC) = 0U;
block_34:
    return;
}
