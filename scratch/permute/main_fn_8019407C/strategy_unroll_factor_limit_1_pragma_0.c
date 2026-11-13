#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void *lbl_80386B48;

u32 fn_8019407C(u32 arg0) {
    u16 s0;
    s32 temp_ctr_2;
    s32 temp_r11;
    s32 temp_r3;
    u32 temp_ctr;
    void *temp_r31;
    s32 phi_r12;
    u32 phi_ctr;
    s32 phi_r11;
    s32 phi_r5;
    s32 phi_ctr_2;
    s32 phi_r11_2;
    u32 b0;

    if ((void *) lbl_80386B48 != NULL) {
        return 0x80000000U;
    }
    fn_80177750(8);
    temp_r31 = ((s32)0);
    if (temp_r31 != NULL) {
        M2C_FIELD(temp_r31, u32 *, 0) = 0U;
        M2C_FIELD(temp_r31, u32 *, 4) = -1U;
    }
    lbl_80386B48 = temp_r31;
    fn_801777F8(arg0 * 0x28);
    M2C_FIELD(temp_r31, u32 *, 0) = (u32) ((s32)0);
    if ((u32) M2C_FIELD(temp_r31, u32 *, 0) != 0U) {
        phi_r11 = 0;
        phi_r11_2 = 0;
        if ((s32) arg0 > 0) {
            temp_r3 = arg0 - 8;
            if ((s32) arg0 > 8) {
                phi_r12 = 0;
                phi_ctr = (u32) (temp_r3 + 7) >> 3U;
                if ((temp_r3 > 0) != 0) {
                    do {
                        *(M2C_FIELD(temp_r31, u8 ***, 0) + phi_r12) = (unsigned char *) (-1);
                        *(M2C_FIELD(temp_r31, u8 ***, 0) + (phi_r12 + 0x28)) = (unsigned char *) (-1);
                        temp_r11 = phi_r11_2 + 8;
                        *(M2C_FIELD(temp_r31, u8 ***, 0) + (phi_r12 + 0x50)) = (unsigned char *) (-1);
                        *(M2C_FIELD(temp_r31, u8 ***, 0) + (phi_r12 + 0x78)) = (unsigned char *) (-1);
                        *(M2C_FIELD(temp_r31, u8 ***, 0) + (phi_r12 + 0xA0)) = (unsigned char *) (-1);
                        *(M2C_FIELD(temp_r31, u8 ***, 0) + (phi_r12 + 0xC8)) = (unsigned char *) (-1);
                        *(M2C_FIELD(temp_r31, u8 ***, 0) + (phi_r12 + 0xF0)) = (unsigned char *) (-1);
                        *(M2C_FIELD(temp_r31, u8 ***, 0) + (phi_r12 + 0x118)) = (unsigned char *) (-1);
                        temp_ctr = phi_ctr - 1;
                        phi_r12 += 0x140;
                        phi_ctr = temp_ctr;
                        phi_r11 = temp_r11;
                        phi_r11_2 = temp_r11;
                    } while (temp_ctr);
                }
            }
            phi_r5 = phi_r11 * 0x28;
            phi_ctr_2 = arg0 - phi_r11;
            if (phi_r11 < (s32) arg0) {
                do {
                    *(M2C_FIELD(temp_r31, u8 ***, 0) + phi_r5) = (unsigned char *) (-1);
                    temp_ctr_2 = phi_ctr_2 - 1;
                    phi_r5 += 0x28;
                    phi_ctr_2 = temp_ctr_2;
                } while (temp_ctr_2);
            }
        }
        M2C_FIELD(temp_r31, u32 *, 4) = arg0;
    }
    return 0U;
}
