#include "types.h"

extern M2C_UNK memcpy();            /* extern */

s32 fn_21_D3C(u8 *arg1, M2C_UNK arg_sp0) {
    s32 temp_ctr_2;
    s32 temp_r28;
    u32 temp_ctr;
    u32 temp_r11;
    u32 temp_r29;
    u32 temp_r3;
    u32 temp_r4;
    u32 temp_r5;
    u8 *temp_r30;
    u8 *temp_r30_2;
    u8 *temp_r31;
    u32 phi_r29;
    s32 phi_r28;
    u8 phi_r4;
    u8 *phi_r30;
    u32 phi_r3;
    u8 *phi_r30_2;
    u32 phi_ctr;
    u32 phi_r3_2;
    u32 phi_r3_3;
    u8 *phi_r30_3;
    s32 phi_ctr_2;

    if (M2C_FIELD(arg1, s32 *, 0x13F8) & 0x400) {
        return -1;
    }
    if ((u8) M2C_FIELD(arg1, u8 *, 0x1388) != 0) {
        return -1;
    }
    phi_r29 = 0U;
    phi_r28 = 0;
loop_7:
    if (phi_r29 >= (u8) M2C_FIELD(arg1, u8 *, 0x136A)) {
        return -1;
    }
    temp_r31 = M2C_FIELD(arg1, s32 *, 0x1404) + phi_r28;
    if (memcmp(temp_r31 + 0xF, arg1 + 0x136E, 0xA) != 0) {
        phi_r29 += 1;
        phi_r28 += 0x10000;
        goto loop_7;
    }
    temp_r5 = temp_r31 + 0x10000;
    phi_r4 = M2C_FIELD(arg1, u8 *, 0xE);
    phi_r30 = temp_r31 + 0x3E;
loop_14:
    if ((phi_r4 == 0) || (phi_r30 >= temp_r5)) {
        temp_r29 = (M2C_FIELD(arg1, u8 *, 0x1383) & ~0xFF00) | ((M2C_FIELD(arg1, u8 *, 0x1384) << 8) & 0xFF00);
        temp_r28 = (M2C_FIELD(arg1, u8 *, 0x1386) & ~0xFF00) | ((M2C_FIELD(arg1, u8 *, 0x1387) << 8) & 0xFF00);
        if ((void *) (temp_r29 + phi_r30 + 0x15) >= temp_r5) {
            return -1;
        }
        M2C_FIELD(phi_r30, u8 *, 0) = 3U;
        M2C_FIELD(phi_r30, u8 *, 1) = (u8) M2C_FIELD(arg1, u8 *, 0xE);
        memcpy(phi_r30 + 2, arg1 + 0x1378, 0xE);
        M2C_FIELD(phi_r30, u8 *, 0x12) = 4U;
        temp_r30 = phi_r30 + 0x13;
        phi_r3 = 0U;
        phi_r30_2 = temp_r30;
        phi_r3_2 = 0U;
        phi_r3_3 = 0U;
        phi_r30_3 = temp_r30;
        if (temp_r29 > 0U) {
            temp_r4 = temp_r29 - 8;
            if (temp_r29 > 8U) {
                phi_ctr = (u32) (temp_r4 + 7) >> 3U;
                if (temp_r4 > 0U) {
                    do {
                        temp_r11 = temp_r28 + phi_r3;
                        M2C_FIELD(phi_r30_2, u8 *, 0) = *(temp_r28 + (*(arg1 + (((temp_r11 >> 0xBU) & 0x1FFFFC) + 0x1280)) + phi_r3));
                        M2C_FIELD(phi_r30_2, u8 *, 1) = (u8) *(temp_r28 + (*(arg1 + ((((u32) (temp_r11 + 1) >> 0xBU) & 0x1FFFFC) + 0x1280)) + phi_r3 + 1));
                        M2C_FIELD(phi_r30_2, u8 *, 2) = (u8) *(temp_r28 + (*(arg1 + ((((u32) (temp_r11 + 2) >> 0xBU) & 0x1FFFFC) + 0x1280)) + phi_r3 + 2));
                        M2C_FIELD(phi_r30_2, u8 *, 3) = (u8) *(temp_r28 + (*(arg1 + ((((u32) (temp_r11 + 3) >> 0xBU) & 0x1FFFFC) + 0x1280)) + phi_r3 + 3));
                        M2C_FIELD(phi_r30_2, u8 *, 4) = (u8) *(temp_r28 + (*(arg1 + ((((u32) (temp_r11 + 4) >> 0xBU) & 0x1FFFFC) + 0x1280)) + phi_r3 + 4));
                        M2C_FIELD(phi_r30_2, u8 *, 5) = (u8) *(temp_r28 + (*(arg1 + ((((u32) (temp_r11 + 5) >> 0xBU) & 0x1FFFFC) + 0x1280)) + phi_r3 + 5));
                        M2C_FIELD(phi_r30_2, u8 *, 6) = (u8) *(temp_r28 + (*(arg1 + ((((u32) (temp_r11 + 6) >> 0xBU) & 0x1FFFFC) + 0x1280)) + phi_r3 + 6));
                        temp_r3 = phi_r3 + 8;
                        M2C_FIELD(phi_r30_2, u8 *, 7) = (u8) *(temp_r28 + (*(arg1 + ((((u32) (temp_r11 + 7) >> 0xBU) & 0x1FFFFC) + 0x1280)) + phi_r3 + 7));
                        temp_r30_2 = phi_r30_2 + 8;
                        temp_ctr = phi_ctr - 1;
                        phi_r3 = temp_r3;
                        phi_r30_2 = temp_r30_2;
                        phi_ctr = temp_ctr;
                        phi_r3_2 = temp_r3;
                        phi_r3_3 = temp_r3;
                        phi_r30_3 = temp_r30_2;
                    } while (temp_ctr != 0);
                }
            }
            phi_ctr_2 = temp_r29 - phi_r3_2;
            if (phi_r3_2 < temp_r29) {
                do {
                    *phi_r30_3 = *(temp_r28 + (*(arg1 + ((((u32) (temp_r28 + phi_r3_3) >> 0xBU) & 0x1FFFFC) + 0x1280)) + phi_r3_3));
                    temp_ctr_2 = phi_ctr_2 - 1;
                    phi_r3_3 += 1;
                    phi_r30_3 += 1;
                    phi_ctr_2 = temp_ctr_2;
                } while (temp_ctr_2 != 0);
            }
        }
        M2C_FIELD(temp_r31, s8 *, 0x3B) = (s8) (M2C_FIELD(arg1, u8 *, 0xE) + 1);
        M2C_FIELD(arg1, s8 *, 0x12BD) = 1;
        return 0;
    }
    if (((u8) M2C_FIELD(phi_r30, u8 *, 0) != 3) || ((u8) M2C_FIELD(phi_r30, u8 *, 0x12) != 4)) {
        return -1;
    }
    phi_r4 -= 1;
    phi_r30 = ((M2C_FIELD(phi_r30, u8 *, 0xD) & ~0xFF00) | ((M2C_FIELD(phi_r30, u8 *, 0xE) << 8) & 0xFF00)) + phi_r30 + 0x15;
    goto loop_14;
}