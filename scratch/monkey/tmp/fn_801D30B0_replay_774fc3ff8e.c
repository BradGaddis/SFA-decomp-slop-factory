#include "types.h"


u32 fn_801D30B0(u32 arg0, u32 arg1, u32 arg2) {
    s32 spC;
    s32 sp8;
    s16 temp_r7_11;
    s16 temp_r7_12;
    s32 temp_ctr;
    s32 temp_ctr_4;
    s32 temp_r0;
    s32 temp_r0_4;
    s32 temp_r10;
    s32 temp_r12;
    s32 temp_r3_3;
    s32 temp_r6;
    s32 temp_r6_4;
    s32 temp_r6_6;
    s32 temp_r7;
    s32 temp_r8_10;
    u32 temp_ctr_2;
    u32 temp_ctr_3;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_5;
    u32 temp_r12_2;
    u32 temp_r12_3;
    u32 temp_r12_4;
    u32 temp_r12_5;
    u32 temp_r12_6;
    u32 temp_r12_7;
    u32 temp_r12_8;
    u32 temp_r12_9;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 temp_r6_2;
    u32 temp_r6_3;
    u32 temp_r6_5;
    u32 temp_r6_7;
    u32 temp_r7_10;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_r7_5;
    u32 temp_r7_6;
    u32 temp_r7_7;
    u32 temp_r7_8;
    u32 temp_r7_9;
    u32 temp_r8;
    u32 temp_r8_2;
    u32 temp_r8_3;
    u32 temp_r8_4;
    u32 temp_r8_5;
    u32 temp_r8_6;
    u32 temp_r8_7;
    u32 temp_r8_8;
    u32 temp_r8_9;
    void *temp_r30;
    u8 *temp_r31;
    u8 *temp_r3;
    void *temp_r3_2;
    void *temp_r5_4;
    void *temp_r5_5;
    void *temp_r9;
    u8 *phi_r7;
    s32 phi_ctr;
    s32 phi_r7_2;
    u32 phi_r12;
    u32 phi_ctr_2;
    u32 phi_r12_2;
    u32 phi_ctr_3;
    s32 phi_r6;
    s32 phi_ctr_4;
    u32 phi_r3;
    u32 phi_r6_2;

    temp_r30 = M2C_FIELD(arg0, void **, 0x1FB8);
    temp_r3 = (unsigned char *) (arg0 + 0x11D8);
    M2C_FIELD(arg0, s32 *, 0xD44) = (s32) M2C_FIELD(arg1, s32 *, 0x10);
    M2C_FIELD(arg0, s32 *, 0xD48) = (s32) M2C_FIELD(arg1, s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0xD4C) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
    M2C_FIELD(arg0, s32 *, 0xD50) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
    M2C_FIELD(arg0, s32 *, 0xD54) = (s32) M2C_FIELD(arg1, s32 *, 0x28);
    M2C_FIELD(arg0, s32 *, 0xD58) = (s32) M2C_FIELD(arg1, s32 *, 0x2C);
    M2C_FIELD(arg0, s32 *, 0xD5C) = (s32) M2C_FIELD(arg1, s32 *, 0x14);
    M2C_FIELD(arg0, s16 *, 0xD60) = (s16) (s8) M2C_FIELD(arg1, u8 *, 0x54);
    M2C_FIELD(arg0, s16 *, 0xD62) = 0;
    phi_r3 = (u32) temp_r3;
    if ((s32) arg2 != 0) {
        if (0 < 0x40) {
            phi_r7 = temp_r3;
            phi_ctr = 2;
            do {
                M2C_FIELD(phi_r7, s16 *, 0) = -1;
                M2C_FIELD(phi_r7, s16 *, 4) = -1;
                M2C_FIELD(phi_r7, s16 *, 8) = -1;
                M2C_FIELD(phi_r7, s16 *, 0xC) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x10) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x14) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x18) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x1C) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x20) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x24) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x28) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x2C) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x30) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x34) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x38) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x3C) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x40) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x44) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x48) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x4C) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x50) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x54) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x58) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x5C) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x60) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x64) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x68) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x6C) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x70) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x74) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x78) = -1;
                M2C_FIELD(phi_r7, s16 *, 0x7C) = -1;
                temp_ctr = phi_ctr - 1;
                phi_r7 += 0x80;
                phi_ctr = temp_ctr;
            } while (temp_ctr != 0);
        }
        M2C_FIELD(temp_r3, s16 *, 2) = -1;
    } else {
        temp_r0 = M2C_FIELD(arg1, s32 *, 0x18);
        if ((temp_r0 == 1) || (temp_r0 == 2)) {
            temp_r7 = M2C_FIELD(arg1, s32 *, 0x14);
            temp_r6 = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x164), s32 *, 0x6C);
            phi_r7_2 = temp_r7;
            if (temp_r7 < temp_r6) {
                phi_r7_2 = temp_r7 + 0x400;
            }
            temp_r12 = temp_r6 + 1;
            temp_r6_2 = phi_r7_2 - temp_r12;
            phi_r12 = (u32) temp_r12;
            phi_r12_2 = (u32) temp_r12;
            phi_r6_2 = temp_r6_2;
            if (temp_r12 < phi_r7_2) {
                temp_r0_2 = temp_r6_2 >> 3U;
                phi_ctr_2 = temp_r0_2;
                if (temp_r0_2 != 0) {
                    do {
                        temp_r8 = phi_r12 >> 0x1FU;
                        temp_r7_2 = (phi_r12 << 0x1A) - temp_r8;
                        temp_r12_2 = phi_r12 + 1;
                        temp_r8_2 = temp_r12_2 >> 0x1FU;
                        temp_r12_3 = temp_r12_2 + 1;
                        temp_r7_3 = (temp_r12_2 << 0x1A) - temp_r8_2;
                        temp_r8_3 = temp_r12_3 >> 0x1FU;
                        temp_r7_4 = (temp_r12_3 << 0x1A) - temp_r8_3;
                        temp_r12_4 = temp_r12_3 + 1;
                        *(temp_r3 + ((((temp_r7_2 << 6) | (temp_r7_2 >> 0x1AU)) + temp_r8) * 4)) = -1;
                        temp_r8_4 = temp_r12_4 >> 0x1FU;
                        temp_r7_5 = (temp_r12_4 << 0x1A) - temp_r8_4;
                        temp_r12_5 = temp_r12_4 + 1;
                        *(temp_r3 + ((((temp_r7_3 << 6) | (temp_r7_3 >> 0x1AU)) + temp_r8_2) * 4)) = -1;
                        temp_r8_5 = temp_r12_5 >> 0x1FU;
                        temp_r7_6 = (temp_r12_5 << 0x1A) - temp_r8_5;
                        temp_r12_6 = temp_r12_5 + 1;
                        *(temp_r3 + ((((temp_r7_4 << 6) | (temp_r7_4 >> 0x1AU)) + temp_r8_3) * 4)) = -1;
                        temp_r8_6 = temp_r12_6 >> 0x1FU;
                        temp_r7_7 = (temp_r12_6 << 0x1A) - temp_r8_6;
                        temp_r12_7 = temp_r12_6 + 1;
                        *(temp_r3 + ((((temp_r7_5 << 6) | (temp_r7_5 >> 0x1AU)) + temp_r8_4) * 4)) = -1;
                        temp_r8_7 = temp_r12_7 >> 0x1FU;
                        temp_r7_8 = (temp_r12_7 << 0x1A) - temp_r8_7;
                        *(temp_r3 + ((((temp_r7_6 << 6) | (temp_r7_6 >> 0x1AU)) + temp_r8_5) * 4)) = -1;
                        temp_r12_8 = temp_r12_7 + 1;
                        *(temp_r3 + ((((temp_r7_7 << 6) | (temp_r7_7 >> 0x1AU)) + temp_r8_6) * 4)) = -1;
                        temp_r8_8 = temp_r12_8 >> 0x1FU;
                        temp_r12_9 = temp_r12_8 + 1;
                        temp_r7_9 = (temp_r12_8 << 0x1A) - temp_r8_8;
                        *(temp_r3 + ((((temp_r7_8 << 6) | (temp_r7_8 >> 0x1AU)) + temp_r8_7) * 4)) = -1;
                        *(temp_r3 + ((((temp_r7_9 << 6) | (temp_r7_9 >> 0x1AU)) + temp_r8_8) * 4)) = -1;
                        temp_ctr_2 = phi_ctr_2 - 1;
                        phi_r12 = temp_r12_9;
                        phi_ctr_2 = temp_ctr_2;
                        phi_r12_2 = temp_r12_9;
                    } while (temp_ctr_2 != 0);
                    temp_r6_3 = temp_r6_2 & 7;
                    phi_r6_2 = temp_r6_3;
                    if (temp_r6_3 != 0) {
                        goto block_13;
                    }
                } else {
block_13:
                    phi_ctr_3 = phi_r6_2;
                    do {
                        temp_r8_9 = phi_r12_2 >> 0x1FU;
                        temp_r7_10 = (phi_r12_2 << 0x1A) - temp_r8_9;
                        *(temp_r3 + ((((temp_r7_10 << 6) | (temp_r7_10 >> 0x1AU)) + temp_r8_9) * 4)) = -1;
                        temp_ctr_3 = phi_ctr_3 - 1;
                        phi_r12_2 += 1;
                        phi_ctr_3 = temp_ctr_3;
                    } while (temp_ctr_3 != 0);
                }
            }
        }
    }
    temp_r6_4 = M2C_FIELD(arg1, s32 *, 0x14);
    temp_r6_5 = (u32) temp_r6_4 >> 0x1FU;
    temp_r5 = (temp_r6_4 << 0x1A) - temp_r6_5;
    temp_r10 = ((temp_r5 << 6) | (temp_r5 >> 0x1AU)) + temp_r6_5;
    temp_r8_10 = temp_r10 * 4;
    temp_r9 = temp_r3 + temp_r8_10;
    M2C_FIELD(temp_r9, s16 *, 0) = (s16) M2C_FIELD(arg0, s16 *, 0xD60);
    if ((s32) arg2 != 0) {
        M2C_FIELD(temp_r9, s16 *, 2) = 0;
    } else if (((s32) M2C_FIELD(arg1, s32 *, 0x14) == 0) && ((s16) M2C_FIELD(temp_r3, s16 *, 2) == -1)) {
        M2C_FIELD(temp_r3, s16 *, 2) = 0;
    } else {
        phi_r6 = 0;
        phi_ctr_4 = 0x40;
loop_21:
        temp_r5_2 = (temp_r10 - phi_r6) + 0x3F;
        temp_r5_3 = temp_r5_2 >> 0x1FU;
        temp_r0_3 = (temp_r5_2 << 0x1A) - temp_r5_3;
        temp_r0_4 = (((temp_r0_3 << 6) | (temp_r0_3 >> 0x1AU)) + temp_r5_3) * 4;
        temp_r7_11 = *(temp_r3 + temp_r0_4);
        if (temp_r7_11 != -1) {
            M2C_FIELD((temp_r3 + temp_r8_10), s16 *, 2) = (s16) (temp_r7_11 + M2C_FIELD((temp_r3 + temp_r0_4), s16 *, 2));
        } else {
            temp_ctr_4 = phi_ctr_4 - 1;
            phi_r6 += 1;
            phi_ctr_4 = temp_ctr_4;
            if (temp_ctr_4 != 0) {
                goto loop_21;
            }
        }
    }
    temp_r5_4 = temp_r3 + temp_r8_10;
    M2C_FIELD(arg0, s16 *, 0xD62) = (s16) M2C_FIELD(temp_r5_4, s16 *, 2);
    if ((s32) M2C_FIELD(arg1, s32 *, 0x18) == 3) {
        temp_r7_12 = M2C_FIELD(temp_r9, s16 *, 0);
        if (temp_r7_12 != 0) {
            temp_r6_6 = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x164), s32 *, 0x6C);
            temp_r6_7 = (u32) temp_r6_6 >> 0x1FU;
            temp_r0_5 = (temp_r6_6 << 0x1A) - temp_r6_7;
            temp_r3_2 = temp_r3 + ((((temp_r0_5 << 6) | (temp_r0_5 >> 0x1AU)) + temp_r6_7) * 4);
            M2C_FIELD(temp_r3_2, s16 *, 2) = (s16) (temp_r7_12 + M2C_FIELD(temp_r5_4, s16 *, 2));
            M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x164), s16 *, 0x2E) = (s16) M2C_FIELD(temp_r3_2, s16 *, 2);
            temp_r31 = M2C_FIELD(temp_r30, void **, 0x164);
            fn_801DA1CC((s32) (temp_r31 + 0x10), (s32) &sp8, (s32) &spC);
            M2C_FIELD(temp_r31, s32 *, 0x30) = (s32) (sp8 - M2C_FIELD(arg0, s32 *, 0xD88));
            M2C_FIELD(temp_r31, s32 *, 0x34) = spC;
            M2C_FIELD(temp_r31, s32 *, 0xC) = 1;
            if ((s32) M2C_FIELD(arg0, s32 *, 0xDB4) <= (s32) M2C_FIELD(temp_r31, s32 *, 0x30)) {
                M2C_FIELD(arg0, s32 *, 0xD90) = (s32) M2C_FIELD(temp_r31, s32 *, 0xC);
                M2C_FIELD(arg0, s32 *, 0xD94) = (s32) M2C_FIELD(temp_r31, s32 *, 0x10);
                M2C_FIELD(arg0, s32 *, 0xD98) = (s32) M2C_FIELD(temp_r31, s32 *, 0x14);
                M2C_FIELD(arg0, s32 *, 0xD9C) = (s32) M2C_FIELD(temp_r31, s32 *, 0x18);
                M2C_FIELD(arg0, s32 *, 0xDA0) = (s32) M2C_FIELD(temp_r31, s32 *, 0x1C);
                M2C_FIELD(arg0, s32 *, 0xDA4) = (s32) M2C_FIELD(temp_r31, s32 *, 0x20);
                M2C_FIELD(arg0, s32 *, 0xDA8) = (s32) M2C_FIELD(temp_r31, s32 *, 0x24);
                M2C_FIELD(arg0, s32 *, 0xDAC) = (s32) M2C_FIELD(temp_r31, s32 *, 0x28);
                M2C_FIELD(arg0, s32 *, 0xDB0) = (s32) M2C_FIELD(temp_r31, s32 *, 0x2C);
                M2C_FIELD(arg0, s32 *, 0xDB4) = (s32) M2C_FIELD(temp_r31, s32 *, 0x30);
                M2C_FIELD(arg0, s32 *, 0xDB8) = (s32) M2C_FIELD(temp_r31, s32 *, 0x34);
            }
            temp_r5_5 = M2C_FIELD(temp_r30, void **, 0x164);
            M2C_FIELD(temp_r5_5, s32 *, 0x3C) = (s32) M2C_FIELD(temp_r5_5, s32 *, 0x34);
            M2C_FIELD(temp_r5_5, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0xE8C) + (M2C_FIELD(temp_r5_5, s32 *, 0x30) - M2C_FIELD(arg0, s32 *, 0xE64)));
            M2C_FIELD(temp_r5_5, s32 *, 0x4C) = (s32) M2C_FIELD(temp_r5_5, s32 *, 0x30);
            M2C_FIELD(temp_r5_5, s32 *, 0x50) = (s32) (M2C_FIELD(temp_r5_5, s32 *, 0x30) + M2C_FIELD(arg0, s32 *, 0xE8C));
            temp_r3_3 = M2C_FIELD(temp_r5_5, s32 *, 0x38);
            phi_r3 = (u32) temp_r3_3;
            if ((s32) M2C_FIELD(arg0, s32 *, 0xFAC) < temp_r3_3) {
                M2C_FIELD(arg0, s32 *, 0xFAC) = temp_r3_3;
                M2C_FIELD(arg0, s32 *, 0xFB0) = (s32) M2C_FIELD(temp_r5_5, s32 *, 0x3C);
            }
        }
    }
    return phi_r3;
}
