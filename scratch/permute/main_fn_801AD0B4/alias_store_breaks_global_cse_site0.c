#include "types.h"

extern M2C_UNK memset();           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80219C0C;
__declspec(section ".data") extern M2C_UNK lbl_803655F8;

void fn_801AD0B4(void) {
    u32 sp8;
    s32 temp_ctr;
    s32 temp_r0;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r4_7;
    s32 phi_ctr;
    u8 *phi_r4;

    temp_r0 = M2C_FIELD(&lbl_803655F8, s32 *, 0) - 1;
    M2C_FIELD(&lbl_803655F8, s32 *, 0) = temp_r0;
    if (!temp_r0) {
        phi_r4 = (u8 *)&lbl_803655F8 + 0x14;
        phi_ctr = 4;
        do {
            if (((s32) M2C_FIELD(phi_r4, s32 *, 0) == 1) && (phi_r4 != NULL)) {
                M2C_FIELD(phi_r4, s32 *, 0) = 0;
            }
            temp_r4 = phi_r4 + 0xC;
            if (((s32) M2C_FIELD(phi_r4, s32 *, 0xC) == 1) && (temp_r4 != NULL)) {
                M2C_FIELD(phi_r4, s32 *, 0xC) = 0;
            }
            temp_r4_2 = temp_r4 + 0xC;
            if (((s32) M2C_FIELD(temp_r4, s32 *, 0xC) == 1) && (temp_r4_2 != NULL)) {
                M2C_FIELD(temp_r4, s32 *, 0xC) = 0;
            }
            temp_r4_3 = temp_r4_2 + 0xC;
            if (((s32) M2C_FIELD(temp_r4_2, s32 *, 0xC) == 1) && (temp_r4_3 != NULL)) {
                M2C_FIELD(temp_r4_2, s32 *, 0xC) = 0;
            }
            temp_r4_4 = temp_r4_3 + 0xC;
            if (((s32) M2C_FIELD(temp_r4_3, s32 *, 0xC) == 1) && (temp_r4_4 != NULL)) {
                M2C_FIELD(temp_r4_3, s32 *, 0xC) = 0;
            }
            temp_r4_5 = temp_r4_4 + 0xC;
            if (((s32) M2C_FIELD(temp_r4_4, s32 *, 0xC) == 1) && (temp_r4_5 != NULL)) {
                M2C_FIELD(temp_r4_4, s32 *, 0xC) = 0;
            }
            temp_r4_6 = temp_r4_5 + 0xC;
            if (((s32) M2C_FIELD(temp_r4_5, s32 *, 0xC) == 1) && (temp_r4_6 != NULL)) {
                M2C_FIELD(temp_r4_5, s32 *, 0xC) = 0;
            }
            temp_r4_7 = temp_r4_6 + 0xC;
            if (((s32) M2C_FIELD(temp_r4_6, s32 *, 0xC) == 1) && (temp_r4_7 != NULL)) {
                M2C_FIELD(temp_r4_6, s32 *, 0xC) = 0;
            }
            temp_ctr = phi_ctr - 1;
            phi_r4 = temp_r4_7 + 0xC;
            *((s32 *) &phi_ctr) = temp_ctr;
        } while (temp_ctr != 0);
        memset((u8 *)&lbl_803655F8 + 0x14, 0, 0x180);
        if ((u32) M2C_FIELD(&lbl_803655F8, u32 *, 4) == 0U) {
            ARFree(&sp8);
            if (sp8 != (u32) M2C_FIELD(&lbl_803655F8, u32 *, 0xC)) {
                fn_801AB68C((s32) &lbl_80219C0C);
            }
            M2C_FIELD(&lbl_803655F8, s32 *, 8) = 0;
            M2C_FIELD(&lbl_803655F8, u32 *, 0xC) = 0U;
            M2C_FIELD(&lbl_803655F8, s32 *, 0x10) = 0;
        }
    }
}
