#include "types.h"

extern s32 fn_21_6300();                                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_21_bss_18;
__declspec(section ".data") extern M2C_UNK lbl_21_data_7390;

void fn_21_6620(s32 arg0, u8 arg1, M2C_UNK arg_sp0) {
    s32 temp_r0_2;
    u16 temp_r0;
    u8 temp_r28;
    u8 *temp_r3;
    s32 __attribute__((aligned(16))) phi_r27;
    void *phi_r30;
    void *phi_r29;
    u8 phi_r28;

    u32 saved_reg_r28;
    u32 saved_reg_r27;
    u32 saved_reg_r30;
    temp_r0 = arg0 - 0xC0;
    phi_r29 = NULL;
    phi_r30 = (void *) (saved_reg_r30);
    phi_r27 = saved_reg_r27;
    *((s32 *) &phi_r28) = saved_reg_r28;
    if (temp_r0 <= 3U) {
        phi_r29 = (u8 *)&lbl_21_data_7390 + 0x60 + 0xC0;
        phi_r30 = (u8 *)&lbl_21_bss_18 + 0x178;
        phi_r27 = 0;
    } else if ((temp_r0 <= 7U) != 0) {
        phi_r29 = (u8 *)&lbl_21_data_7390 + 0x60 + 0xC4;
        phi_r30 = (u8 *)&lbl_21_bss_18 + 0x1C4;
        phi_r27 = 1;
    }
    if (temp_r0 == 0x11) {
        M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0x210), s16 *, 0x3E) = (s16) ((arg1 << 6) & 0x3FC0);
        return;
    }
    if (temp_r0 == 0x15) {
        if (!(arg1 & 1)) {
            M2C_FIELD(&lbl_21_bss_18, s8 *, 0x178) = 0;
        }
        if (!(arg1 & 2)) {
            M2C_FIELD(&lbl_21_bss_18, s8 *, 0x1C4) = 0;
        }
    } else if (phi_r29 != NULL) {
        temp_r0_2 = temp_r0 & 3;
        if (temp_r0_2 != 2) {
            if (temp_r0_2 < 2) {
                if (temp_r0_2 != 0) {
                    return;
                }
                temp_r3 = (u8 *)&lbl_21_data_7390 + 0x3C0;
                M2C_FIELD(phi_r30, s8 *, 0x3C) = (s8) (((u8) M2C_FIELD(phi_r29, u8 *, 0) >> 6U) & 3);
                temp_r28 = M2C_FIELD(phi_r30, u8 *, 0x28);
                M2C_FIELD(phi_r30, u8 *, 0x28) = (u8) ((((u8) M2C_FIELD(phi_r29, u8 *, 0) >> 4U) & 1) ^ 1);
                M2C_FIELD(phi_r30, s32 *, 0x14) = (s32) (((u8) M2C_FIELD(phi_r29, u8 *, 0) >> 5U) & 1);
                M2C_FIELD(phi_r30, s8 *, 0x1D) = (s8) *(temp_r3 + ((M2C_FIELD(phi_r29, u8 *, 0) * 4) & 0x3C));
                if (((u8) M2C_FIELD(phi_r30, u8 *, 0x28) == 0) && ((u8) M2C_FIELD(phi_r30, u8 *, 0) == 1)) {
                    M2C_FIELD(phi_r30, s8 *, 0x1C) = (s8) *(temp_r3 + ((M2C_FIELD(phi_r29, u8 *, 0) * 4) & 0x3C));
                    return;
                }
                M2C_FIELD(phi_r30, s32 *, 0x24) = (s32) (M2C_FIELD(&lbl_21_data_7390, s32 *, 0x3B0) * ((M2C_FIELD(phi_r29, u8 *, 0) & 0xF) + 1));
                if (!temp_r28) {
                    M2C_FIELD(phi_r30, s16 *, 0x2A) = 0xF;
                    M2C_FIELD(phi_r30, s32 *, 0x20) = 0;
                }
            } else if (temp_r0_2 < 4) {
                M2C_FIELD(phi_r30, u16 *, 0xC) = (u16) (((M2C_FIELD(phi_r29, u8 *, 3) << 8) & 0x700) | (M2C_FIELD(phi_r29, u8 *, 2) & ~0x700));
                M2C_FIELD(phi_r30, s32 *, 8) = fn_21_6300(M2C_FIELD(phi_r30, u16 *, 0xC));
                M2C_FIELD(phi_r30, s32 *, 0x18) = (s32) *((u8 *)&lbl_21_data_7390 + 0x160 + (((u8) M2C_FIELD(phi_r29, u8 *, 3) >> 3U) & 0x1F));
                M2C_FIELD(phi_r30, s32 *, 0x10) = (s32) (M2C_FIELD(&lbl_21_data_7390, s32 *, 0x3AC) * M2C_FIELD(phi_r30, s32 *, 0x18));
                if (((u8) M2C_FIELD(phi_r30, u8 *, 0) == 0) && ((u16) M2C_FIELD(phi_r30, u16 *, 0x3E) == 0)) {
                    M2C_FIELD(phi_r30, s32 *, 4) = 0;
                }
                if (phi_r27 == 0) {
                    phi_r28 = M2C_FIELD(((u8 *)&lbl_21_data_7390 + 0x60), u8 *, 0xD5) & 1;
                }
                if (phi_r27 == 1) {
                    phi_r28 = ((u8) M2C_FIELD(((u8 *)&lbl_21_data_7390 + 0x60), u8 *, 0xD5) >> 1U) & 1;
                }
                if (phi_r28 != 0) {
                    M2C_FIELD(phi_r30, u8 *, 0) = 1U;
                }
                if (!(((u8) M2C_FIELD(phi_r29, u8 *, 0) >> 4U) & 1)) {
                    M2C_FIELD(phi_r30, s8 *, 0x1C) = (s8) M2C_FIELD(((u8 *)&lbl_21_data_7390 + 0x3C0), f32 *, 0x3C);
                } else {
                    M2C_FIELD(phi_r30, s8 *, 0x1C) = (s8) (u8) M2C_FIELD(phi_r30, s8 *, 0x1D);
                }
                M2C_FIELD(phi_r30, s16 *, 0x2A) = 0xF;
                M2C_FIELD(phi_r30, s32 *, 0x20) = 0;
                M2C_FIELD(phi_r30, s32 *, 0x30) = 0;
                M2C_FIELD(phi_r30, s8 *, 0x3A) = 0;
            }
        } else {
            M2C_FIELD(phi_r30, u16 *, 0xC) = (u16) (((M2C_FIELD(phi_r29, u8 *, 3) << 8) & 0x700) | (M2C_FIELD(phi_r29, u8 *, 2) & ~0x700));
            M2C_FIELD(phi_r30, s32 *, 8) = fn_21_6300(M2C_FIELD(phi_r30, u16 *, 0xC));
        }
    }
}
