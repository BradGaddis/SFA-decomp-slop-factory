#include "types.h"


void fn_21_820(void *arg0, s32 arg1, u32 arg2, M2C_UNK arg_sp0) {
    s32 temp_ctr;
    s32 temp_r11;
    u8 temp_r12_2;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r3_3;
    s32 temp_r9;
    s32 temp_r9_2;
    u32 temp_r0;
    u32 temp_r23;
    u32 temp_r3;
    u32 temp_r4;
    u32 temp_r5;
    u8 temp_r12;
    s32 temp_r25;
    temp_r3_2 * void;
    u32 phi_r23;
    s32 phi_r0;
    u32 phi_r4;
    s32 phi_r30;
    s32 phi_r3;
    s32 phi_ctr;
    u32 phi_r4_2;

    temp_r3 = M2C_FIELD(arg0, u32 *, 8);
    phi_r4_2 = 0x100U;
    if (temp_r3 <= 0x100000U) {
        phi_r4_2 = temp_r3 >> 0xCU;
    }
    temp_r26 = (arg2 << 5) & 0x800;
    temp_r27 = (arg2 >> 4U) & 0x18;
    temp_r25 = (arg2 << 5) & 0x7E0;
    phi_r23 = 0U;
    phi_r30 = 0;
    do {
        if (phi_r23 & 1) {
            temp_r0 = phi_r23 >> 1U;
            phi_r0 = (*(arg1 + (7 - temp_r0)) & ~0xFF00) | ((*(arg1 + (0xF - temp_r0)) << 8) & 0xFF00);
        } else {
            temp_r3_2 = arg1 + (phi_r23 >> 1U);
            phi_r0 = (M2C_FIELD(temp_r3_2, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(temp_r3_2, u8 *, 8) << 8) & 0xFF00);
        }
        temp_r11 = temp_r25 + (temp_r26 + temp_r27 + ((8 * arg2) & 0x1F000)) + (phi_r30 << 0xC);
        phi_r4 = 0x8080U;
        phi_r3 = 0;
        phi_ctr = 4;
loop_7:
        temp_r12 = phi_r4 & phi_r0;
        temp_r9 = temp_r12 & 0xFF00;
        temp_r4 = phi_r4 >> 1U;
        temp_r12_2 = phi_r0 & temp_r4;
        temp_r9_2 = temp_r12_2 & 0xFF00;
        *(temp_r11 + (M2C_FIELD(arg0, s32 *, 0xC) + phi_r3)) = (2 & ((s32) (-temp_r9 | temp_r9) >> 0x1F) & ~1) | ((u32) (-(s32) temp_r12 | temp_r12) >> 0x1FU);
        temp_r3_3 = phi_r3 + 1;
        temp_r5 = M2C_FIELD(arg0, s32 *, 0xC) + temp_r3_3;
        *(temp_r11 + temp_r5) = (2 & ((s32) (-temp_r9_2 | temp_r9_2) >> 0x1F) & ~1) | ((u32) (-(s32) temp_r12_2 | temp_r12_2) >> 0x1FU);
        temp_ctr = phi_ctr - 1;
        phi_r4 = temp_r4 >> 1U;
        phi_r3 = temp_r3_3 + 1;
        phi_ctr = temp_ctr;
        if (temp_ctr != 0) {
            goto loop_7;
        }
        fn_8012F190(temp_r27 + (((((arg2 >> 9U) & 0x1F) + phi_r30) << 0xC) + temp_r25 + temp_r26 + M2C_FIELD(arg0, s32 *, 0xC)), 0x20U, temp_r5);
        temp_r23 = phi_r23 + 1;
        phi_r23 = temp_r23;
        phi_r30 += phi_r4_2 >> 3U;
    } while (temp_r23 < 8U);
}
