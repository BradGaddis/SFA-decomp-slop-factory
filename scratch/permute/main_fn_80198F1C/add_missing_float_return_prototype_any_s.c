#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8034BABC;

    extern M2C_UNK fn_80198A24;
u32 fn_80198F1C(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_ctr;
    s32 temp_ctr_3;
    s32 temp_r26;
    s32 temp_r26_2;
    s32 temp_r3;
    s32 temp_r3_12;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r3_8;
    s32 temp_r4;
    M2C_UNK *phi_r5;
    u32 temp_ctr_2;
    u32 temp_r27;
    u32 temp_r3_10;
    u32 temp_r3_9;
    u8 *temp_r3_11;
    u8 *temp_r31;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    u8 *temp_r5_6;
    s32 temp_r6;
    s32 phi_ctr;
    s32 phi_r3;
    u8 *phi_r4;
    u8 *phi_r5_2;
    u32 phi_ctr_2;
    s32 phi_r6;
    s32 *phi_r3_2;
    u8 *phi_r4_2;
    s32 phi_ctr_3;
    s32 phi_r3_3;
    s32 phi_r6_2;

    temp_r26 = M2C_FIELD(arg2, M2C_UNK *, 0);
    phi_r5 = &lbl_8034BABC;
    phi_ctr = 2;
    phi_r3 = 0;
    phi_r3_3 = 0;
loop_1:
    if ((s8) M2C_FIELD(phi_r5, u8 *, 0) != 0) {
        temp_r3 = phi_r3_3 + 1;
        temp_r5 = (unsigned char *) (phi_r5 + 0xA8);
        phi_r3 = temp_r3;
        if ((s8) M2C_FIELD(phi_r5, u8 *, 0xA8) != 0) {
            temp_r3_2 = temp_r3 + 1;
            temp_r5_2 = temp_r5 + 0xA8;
            phi_r3 = temp_r3_2;
            if ((s8) M2C_FIELD(temp_r5, u8 *, 0xA8) != 0) {
                temp_r3_3 = temp_r3_2 + 1;
                temp_r5_3 = temp_r5_2 + 0xA8;
                phi_r3 = temp_r3_3;
                if ((s8) M2C_FIELD(temp_r5_2, u8 *, 0xA8) != 0) {
                    temp_r3_4 = temp_r3_3 + 1;
                    temp_r5_4 = temp_r5_3 + 0xA8;
                    phi_r3 = temp_r3_4;
                    if ((s8) M2C_FIELD(temp_r5_3, u8 *, 0xA8) != 0) {
                        temp_r3_5 = temp_r3_4 + 1;
                        temp_r5_5 = temp_r5_4 + 0xA8;
                        phi_r3 = temp_r3_5;
                        if ((s8) M2C_FIELD(temp_r5_4, u8 *, 0xA8) != 0) {
                            temp_r3_6 = temp_r3_5 + 1;
                            temp_r5_6 = temp_r5_5 + 0xA8;
                            phi_r3 = temp_r3_6;
                            if ((s8) M2C_FIELD(temp_r5_5, u8 *, 0xA8) != 0) {
                                temp_r3_7 = temp_r3_6 + 1;
                                phi_r3 = temp_r3_7;
                                if ((s8) M2C_FIELD(temp_r5_6, u8 *, 0xA8) != 0) {
                                    temp_r3_8 = temp_r3_7 + 1;
                                    temp_ctr = phi_ctr - 1;
                                    phi_r5 = (int *) (temp_r5_6 + 0xA8 + 0xA8);
                                    phi_ctr = temp_ctr;
                                    phi_r3 = temp_r3_8;
                                    phi_r3 = temp_r3_8;
                                    phi_r3_3 = temp_r3_8;
                                    if (temp_ctr != 0) {
                                        goto loop_1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (phi_r3 == 0x10) {
        return 0U;
    }
    temp_r31 = (u8 *)&lbl_8034BABC + (phi_r3 * 0xA8);
    temp_r27 = fn_801A98C8(temp_r26);
    temp_r3_9 = fn_801A9854(temp_r26);
    temp_r26_2 = (s32) ((temp_r3_9 >> 0x1FU) + temp_r3_9) >> 1;
    /* add `extern f32 fn_801A97E0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_10 = fn_801A97E0(temp_r26);
    M2C_FIELD(temp_r31, u8 **, 4) = (unsigned char *) (fn_8019D228((s32) arg1, (s32) temp_r27, temp_r26_2, temp_r26_2 + ((s32) ((temp_r3_10 >> 0x1FU) + temp_r3_10) >> 1)));
    temp_r3_11 = M2C_FIELD(temp_r31, u8 **, 4);
    if (temp_r3_11 == NULL) {
        return 0U;
    }
    fn_8019C4C0(temp_r3_11, (s32) fn_80198A24, (s32) temp_r31);
    M2C_FIELD(temp_r31, u32 *, 8) = arg0;
    M2C_FIELD(temp_r31, s8 *, 2) = (s8) arg1;
    phi_r6 = 0;
    phi_r6_2 = 0;
    if ((s32) arg1 > 0) {
        temp_r3_12 = arg1 - 8;
        if ((s32) arg1 > 8) {
            phi_r4 = (void *) arg2;
            phi_r5_2 = temp_r31;
            phi_ctr_2 = (u32) (temp_r3_12 + 7) >> 3U;
            if (temp_r3_12 > 0) {
                do {
                    temp_r6 = phi_r6_2 + 8;
                    M2C_FIELD(phi_r5_2, s32 *, 0xC) = (s32) M2C_FIELD(phi_r4, s32 *, 0);
                    M2C_FIELD(phi_r5_2, s32 *, 0x10) = (s32) M2C_FIELD(phi_r4, s32 *, 4);
                    M2C_FIELD(phi_r5_2, s32 *, 0x14) = (s32) M2C_FIELD(phi_r4, s32 *, 8);
                    M2C_FIELD(phi_r5_2, s32 *, 0x18) = (s32) M2C_FIELD(phi_r4, s32 *, 0xC);
                    M2C_FIELD(phi_r5_2, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r4, s32 *, 0x10);
                    M2C_FIELD(phi_r5_2, s32 *, 0x20) = (s32) M2C_FIELD(phi_r4, s32 *, 0x14);
                    M2C_FIELD(phi_r5_2, s32 *, 0x24) = (s32) M2C_FIELD(phi_r4, s32 *, 0x18);
                    M2C_FIELD(phi_r5_2, s32 *, 0x28) = (s32) M2C_FIELD(phi_r4, s32 *, 0x1C);
                    temp_ctr_2 = phi_ctr_2 - 1;
                    phi_r4 += 0x20;
                    phi_r5_2 += 0x20;
                    phi_ctr_2 = temp_ctr_2;
                    phi_r6 = temp_r6;
                    phi_r6_2 = temp_r6;
                } while (temp_ctr_2 != 0);
            }
        }
        temp_r4 = phi_r6 * 4;
        phi_r3_2 = (int *) (arg2 + temp_r4);
        phi_r4_2 = temp_r31 + temp_r4;
        phi_ctr_3 = arg1 - phi_r6;
        if (phi_r6 < (s32) arg1) {
            do {
                M2C_FIELD(phi_r4_2, s32 *, 0xC) = (s32) *phi_r3_2;
                temp_ctr_3 = phi_ctr_3 - 1;
                phi_r3_2 += 4;
                phi_r4_2 += 4;
                phi_ctr_3 = temp_ctr_3;
            } while (temp_ctr_3 != 0);
        }
    }
    M2C_FIELD(temp_r31, s8 *, 1) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x30) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x34) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x38) = 0x7FFFFFFF;
    M2C_FIELD(temp_r31, s32 *, 0x3C) = -1;
    M2C_FIELD(temp_r31, s32 *, 0x40) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x44) = 0;
    M2C_FIELD(temp_r31, s8 *, 3) = 0;
    M2C_FIELD(temp_r31, s32 *, 0xA0) = 0;
    M2C_FIELD(temp_r31, s32 *, 0xA4) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x48) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x4C) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x50) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x54) = 0;
    M2C_FIELD(temp_r31, s8 *, 0) = 1;
    return (u32) temp_r31;
}
