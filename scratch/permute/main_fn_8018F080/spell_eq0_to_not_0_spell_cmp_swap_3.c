#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80328460;

    extern M2C_UNK fn_8018E7F0;
u32 fn_8018F080(u32 arg0) {
    s16 spC;
    s16 spA;
    s16 sp8;
    s32 temp_r19;
    s32 temp_r21;
    s32 temp_r21_2;
    s32 temp_r3;
    s32 temp_r5_3;
    s32 temp_r7;
    u32 temp_r18;
    u32 temp_r20;
    u32 temp_r27;
    u32 temp_r27_2;
    u32 temp_r27_3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r5_4;
    u32 temp_r5_5;
    u8 *temp_r23;
    u8 temp_r0;
    u8 *temp_r31;
    u32 phi_r21;
    u32 phi_r18;
    s32 phi_r19;
    u32 phi_r22;
    u32 phi_r27;
    u32 phi_r18_2;
    u32 phi_r26;
    u32 phi_r3;
    u32 phi_r24;
    s32 phi_r22_2;
    u32 phi_r27_2;
    u32 phi_r4;
    s32 phi_r3_2;
    s32 phi_r4_2;
    u32 phi_r27_3;

    u32 saved_reg_r21;
    temp_r20 = M2C_FIELD(arg0, u32 *, 0);
    temp_r7 = M2C_FIELD(arg0, s32 *, 8);
    temp_r31 = (u8 *)&lbl_80328460 + (temp_r20 * 0x114);
    temp_r0 = M2C_FIELD(temp_r31, u8 *, 0x47);
    phi_r21 = saved_reg_r21;
    if ((s32) temp_r0 == 1) {
        if (temp_r7) {
            temp_r27 = M2C_FIELD(temp_r31, u32 *, 0xA8);
            phi_r27 = temp_r27;
            phi_r27_2 = temp_r27;
            phi_r27_3 = temp_r27;
        } else {
            temp_r27_2 = M2C_FIELD(temp_r31, u32 *, 0xA4);
            phi_r27 = temp_r27_2;
            phi_r27_2 = temp_r27_2;
            phi_r27_3 = temp_r27_2;
        }
        temp_r4 = M2C_FIELD(temp_r31, u32 *, 0x98);
        temp_r3 = (s32) ((temp_r4 >> 0x1FU) + temp_r4) >> 1;
        phi_r26 = phi_r27_3 + temp_r3;
        phi_r24 = M2C_FIELD(temp_r31, u32 *, 0xA0) + temp_r3;
    } else {
        temp_r5 = M2C_FIELD(temp_r31, u32 *, 0x98);
        phi_r24 = M2C_FIELD(temp_r31, u32 *, 0xA0) + ((s32) ((temp_r5 >> 0x1FU) + temp_r5) >> 1);
        if (temp_r7 != 0) {
            phi_r3_2 = (s32) M2C_FIELD(temp_r31, s32 *, 0x9C) / 4;
        } else {
            phi_r3_2 = 0;
        }
        temp_r27_3 = M2C_FIELD(temp_r31, u32 *, 0xA4) + phi_r3_2;
        phi_r27 = temp_r27_3;
        phi_r27_2 = temp_r27_3;
        if (temp_r7 != 0) {
            phi_r4_2 = (s32) M2C_FIELD(temp_r31, s32 *, 0x9C) / 4;
        } else {
            phi_r4_2 = 0;
        }
        phi_r21 = (u32) ((s32) M2C_FIELD(temp_r31, s32 *, 0x9C) / 4);
        phi_r26 = M2C_FIELD(temp_r31, u32 *, 0xA8) + phi_r4_2;
    }
    if ((s8) temp_r0 == 2) {
        phi_r19 = 1;
loop_14:
        temp_r3_2 = M2C_FIELD(temp_r31, u32 *, 0xF8);
        temp_r18 = M2C_FIELD(temp_r31, u16 *, 0x32) - temp_r3_2;
        phi_r18 = temp_r18;
        phi_r18_2 = temp_r18;
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r31, u32 *, 0xF8) = 0U;
            phi_r22 = temp_r3_2;
        } else {
            phi_r22 = 0U;
        }
        temp_r3_3 = M2C_FIELD(temp_r31, u32 *, 0xFC);
        if (temp_r3_3 != 0) {
            if ((u32) (temp_r3_3 + 0x10000) == 0xFFFF) {
                M2C_FIELD(temp_r31, u32 *, 0xFC) = 0U;
            } else if ((temp_r3_3 < temp_r18) != 0) {
                if ((phi_r21 < temp_r3_3) != 0) {
                    M2C_FIELD(temp_r31, u32 *, 0xFC) = (u32) (temp_r3_3 - phi_r21);
                } else {
                    M2C_FIELD(temp_r31, u32 *, 0x100) = temp_r3_3;
                    M2C_FIELD(temp_r31, u32 *, 0xFC) = -1U;
                    fn_8018CE8C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    phi_r18 = temp_r3_3;
                    phi_r18_2 = temp_r3_3;
                }
            } else {
                if (temp_r18 > phi_r21) {
                    M2C_FIELD(temp_r31, u32 *, 0xFC) = (u32) (temp_r3_3 - phi_r21);
                } else {
                    M2C_FIELD(temp_r31, u32 *, 0xFC) = (u32) (temp_r3_3 - temp_r18);
                }
                if ((u32) M2C_FIELD(temp_r31, u32 *, 0xFC) == 0) {
                    M2C_FIELD(temp_r31, u32 *, 0x100) = 0U;
                    M2C_FIELD(temp_r31, u32 *, 0xFC) = -1U;
                    fn_8018CE8C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                }
            }
        }
        temp_r23 = (unsigned char *) (M2C_FIELD(temp_r31, u32 *, 0xF0) + phi_r22);
        if (phi_r18 > phi_r21) {
            M2C_FIELD(temp_r31, u32 *, 0xF8) = phi_r21;
            fn_8018CE8C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            phi_r18_2 = phi_r21;
        } else {
            fn_8018CE8C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        if ((phi_r19 == 1) && ((s32) M2C_FIELD(temp_r31, s32 *, 0xB4) == 0)) {
            temp_r5_2 = M2C_FIELD(temp_r31, u32 *, 0x4C);
            temp_r19 = OSDisableInterrupts();
            sp8 = (s16) *temp_r23;
            spA = 0;
            spC = 0;
            if (temp_r5_2 != 0) {
                fn_80148C64(temp_r5_2, (u32) &sp8);
            }
            temp_r3_4 = M2C_FIELD(temp_r31, u32 *, 0x50);
            sp8 = (s16) *(temp_r23 + M2C_FIELD(temp_r31, u16 *, 0x32));
            spA = 0;
            spC = 0;
            if (temp_r3_4 != 0) {
                fn_80148C64(temp_r3_4, (u32) &sp8);
            }
            OSRestoreInterrupts(temp_r19);
            phi_r19 = 0;
        }
        M2C_FIELD(temp_r31, u32 *, 0x110) = 1U;
        fn_80145DD8((u32) (temp_r31 + 0x54), temp_r20, 0U, 1U, (u32) temp_r23, phi_r27, phi_r18_2, 0U);
        phi_r3 = fn_80145DD8((u32) (temp_r31 + 0x74), temp_r20, 0U, 1U, (u32) (temp_r23 + M2C_FIELD(temp_r31, u16 *, 0x32)), phi_r26, phi_r18_2, (u32) fn_8018E7F0);
loop_41:
        if ((u32) M2C_FIELD(temp_r31, u32 *, 0x110) != 0U) {
            phi_r3 = fn_80136388(phi_r3);
            goto loop_41;
        }
        temp_r21 = phi_r21 - phi_r18_2;
        phi_r21 = (u32) temp_r21;
        phi_r27 += phi_r18_2;
        phi_r26 += phi_r18_2;
        if (((u32) (M2C_FIELD(temp_r31, u32 *, 0xFC) + 0x10000) == 0xFFFF) || ((u32) (phi_r18_2 + phi_r22) >= (u16) M2C_FIELD(temp_r31, u16 *, 0x32))) {
            M2C_FIELD(temp_r31, u32 *, 0xF0) = (u32) (M2C_FIELD(temp_r31, u32 *, 0xF0) + (M2C_FIELD(temp_r31, u16 *, 0x32) * 2));
        }
        temp_r5_3 = M2C_FIELD(temp_r31, s32 *, 0xB4);
        if (((!temp_r5_3) && (temp_r3_5 = M2C_FIELD(temp_r31, u32 *, 0x98), (((u32) M2C_FIELD(temp_r31, u32 *, 0xF0) < (u32) (M2C_FIELD(temp_r31, u32 *, 0xA0) + ((s32) ((temp_r3_5 >> 0x1FU) + temp_r3_5) >> 1))) == 0))) || ((temp_r5_3 == 1) && (temp_r3_6 = M2C_FIELD(temp_r31, u32 *, 0x98), (((u32) M2C_FIELD(temp_r31, u32 *, 0xF0) < (u32) (phi_r24 + ((s32) ((temp_r3_6 >> 0x1FU) + temp_r3_6) >> 1))) == 0)))) {
            fn_8018F520(temp_r20, M2C_FIELD(temp_r31, u32 *, 0xF0), (u32) temp_r5_3, ((s32)0), ((s32)0));
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0xB4) == 0) {
                M2C_FIELD(temp_r31, u32 *, 0xF0) = M2C_FIELD(temp_r31, u32 *, 0xA0);
            } else {
                M2C_FIELD(temp_r31, u32 *, 0xF0) = phi_r24;
            }
        }
        if (temp_r21 > 0) {
            goto loop_14;
        }
    } else {
        temp_r21_2 = (s32) M2C_FIELD(temp_r31, s32 *, 0x9C) / (s32) M2C_FIELD(temp_r31, u32 *, 0x98);
        phi_r22_2 = 0;
loop_59:
        if (phi_r22_2 < temp_r21_2) {
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0xB4) == 0) {
                temp_r5_4 = M2C_FIELD(temp_r31, u32 *, 0x98);
                phi_r4 = (u32) (u64) fn_80145DD8((u32) (temp_r31 + 0x54), temp_r20, 0U, 1U, M2C_FIELD(temp_r31, u32 *, 0xA0), phi_r27_2 + (((s32) ((temp_r5_4 >> 0x1FU) + temp_r5_4) >> 1) * phi_r22_2), temp_r5_4 >> 1U, 0U);
            } else {
                temp_r5_5 = M2C_FIELD(temp_r31, u32 *, 0x98);
                phi_r4 = (u32) (u64) fn_80145DD8((u32) (temp_r31 + 0x54), temp_r20, 0U, 1U, phi_r24, phi_r27_2 + (((s32) ((temp_r5_5 >> 0x1FU) + temp_r5_5) >> 1) * phi_r22_2), temp_r5_5 >> 1U, 0U);
            }
            fn_8018F520(temp_r20, phi_r4, ((s32)0), ((s32)0), ((s32)0));
            phi_r22_2 += 1;
            goto loop_59;
        }
    }
    M2C_FIELD(temp_r31, s32 *, 0xB0) = -1;
    return 0U;
}
