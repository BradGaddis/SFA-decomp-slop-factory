#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK memcpy();                      /* extern */

u32 fn_801D1E14(u32 arg0, u32 arg1) {
    M2C_UNK sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    void *sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r22;
    s32 temp_r30_2;
    s32 temp_r4_2;
    s32 temp_ret;
    s32 temp_ret_2;
    u32 temp_r21_2;
    u32 temp_r27;
    u32 temp_r28;
    u32 temp_r30;
    u32 temp_r31_2;
    void *temp_r21;
    u8 *temp_r29;
    void *temp_r31;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r4;
    void *temp_r6;
    s32 phi_r5;
    s32 phi_r21;
    s32 phi_r26;
    s32 phi_r25;

    u8 *sp60;
    u8 *sp5C;
    temp_r29 = M2C_FIELD(arg0, void **, 0x1FB8);
    temp_r27 = (unsigned int) (temp_r29 + 0x8C);
    temp_r28 = M2C_FIELD(temp_r29, u32 *, 0);
    if (fn_801D1BA4(arg0, temp_r27, (u32) &sp34, (u32) &sp10) != 0) {
        return 0U;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x38) == 3) {
        temp_r0 = M2C_FIELD(temp_r29, s32 *, 0xA4);
        if (temp_r0 != 2) {
            if (temp_r0 < 2) {
                goto block_8;
            }
            if (temp_r0 < 4) {
                temp_r3 = M2C_FIELD(temp_r29, void **, 0x160);
                temp_r6 = M2C_FIELD(temp_r29, void **, 0x164);
                phi_r26 = M2C_FIELD(temp_r3, s32 *, 0x40) + M2C_FIELD(temp_r6, s32 *, 0x40);
                phi_r25 = M2C_FIELD(temp_r3, s32 *, 0x44) + M2C_FIELD(temp_r6, s32 *, 0x44);
            } else {
block_8:
                phi_r26 = 0;
                phi_r25 = 0;
            }
        } else {
            temp_r3_2 = M2C_FIELD(temp_r29, void **, 0x160);
            phi_r26 = M2C_FIELD(temp_r3_2, s32 *, 0x40);
            phi_r25 = M2C_FIELD(temp_r3_2, s32 *, 0x44);
        }
    } else {
        phi_r26 = 0;
        phi_r25 = 0;
    }
    temp_r21 = M2C_FIELD(sp10, void **, 0x54);
    memcpy(M2C_FIELD(temp_r21, s32 *, 0), M2C_FIELD(temp_r29, s32 *, 0xF8C), M2C_FIELD(temp_r29, s32 *, 0xF90));
    temp_r31 = (void *) (arg0 + 0xE40);
    temp_r4 = (void *) (arg0 + 0xDE8);
    M2C_FIELD(temp_r21, s32 *, 4) = (s32) M2C_FIELD(temp_r29, s32 *, 0xF90);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xE40) == 0) {
        sp14 = M2C_FIELD(temp_r4, s32 *, 4);
        sp18 = M2C_FIELD(temp_r4, s32 *, 8);
        sp1C = M2C_FIELD(temp_r4, s32 *, 0xC);
        sp20 = M2C_FIELD(temp_r4, s32 *, 0x10);
        sp24 = M2C_FIELD(temp_r4, s32 *, 0x14);
        sp28 = M2C_FIELD(temp_r4, s32 *, 0x18);
        sp2C = M2C_FIELD(temp_r4, s32 *, 0x1C);
        sp30 = M2C_FIELD(temp_r4, s32 *, 0x20);
        temp_r0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1FB8), s32 *, 0x74);
        phi_r5 = 0;
        if ((temp_r0_2 != 4) && (temp_r0_2 < 4)) {
            if (temp_r0_2 != 2) {
                if (temp_r0_2 < 2) {

                } else {
                    phi_r5 = 1;
                }
            } else {
                phi_r5 = 1;
            }
        }
        if ((phi_r5 == 0) && ((s32) M2C_FIELD(arg0, s32 *, 0xA14) != 0)) {
            sp2C = 0;
        }
        fn_801DA1CC((s32) &sp14, (s32) &sp8, (s32) &spC);
        M2C_FIELD(temp_r31, s32 *, 4) = sp14;
        M2C_FIELD(temp_r31, s32 *, 8) = sp18;
        M2C_FIELD(temp_r31, s32 *, 0xC) = sp1C;
        M2C_FIELD(temp_r31, s32 *, 0x10) = sp20;
        M2C_FIELD(temp_r31, s32 *, 0x14) = sp24;
        M2C_FIELD(temp_r31, s32 *, 0x18) = sp28;
        M2C_FIELD(temp_r31, s32 *, 0x1C) = sp2C;
        M2C_FIELD(temp_r31, s32 *, 0x20) = sp30;
        M2C_FIELD(temp_r31, s32 *, 0x24) = (s32) (sp8 - M2C_FIELD((arg0 + 0xD64), s32 *, 0x24));
        M2C_FIELD(temp_r31, s32 *, 0x28) = spC;
        M2C_FIELD(arg0, s32 *, 0xE40) = 1;
    }
    temp_ret = fn_801DF824();
    temp_r21_2 = (u32) (u64) temp_ret;
    temp_r22 = temp_ret;
    temp_r30 = fn_801A9744((s32) arg1, 0, 1);
    temp_r31_2 = fn_801B51BC(temp_r28, arg1, (u32) &sp34);
    temp_r30_2 = fn_801A9744((s32) arg1, 0, 1) - temp_r30;
    temp_ret_2 = fn_801DF824();
    fn_801DBD24(arg0 + ((M2C_FIELD(temp_r27, s32 *, 0x18) << 5) + 0x34D8), (s32) (u32) (u64) temp_ret_2, (temp_ret_2 - temp_r22) - !M2C_CARRY);
    M2C_FIELD(arg0, s32 *, 0x9FC) = (s32) (M2C_FIELD(arg0, s32 *, 0x9FC) + sp5C);
    M2C_FIELD(arg0, s32 *, 0xA00) = (s32) (M2C_FIELD(arg0, s32 *, 0xA00) + sp60);
    if ((s32) temp_r31_2 != -1) {
        if ((s32) temp_r31_2 < -1) {
            if ((s32) temp_r31_2 != -3) {
                if ((s32) temp_r31_2 < -3) {
                    goto block_38;
                }
                if (temp_r30_2 > 0) {
                    phi_r21 = 0;
                } else {
                    phi_r21 = fn_801CEB3C((s32) arg0, -2);
                }
            } else if (temp_r30_2 > 0) {
                phi_r21 = 0;
            } else {
                phi_r21 = fn_801CEB3C((s32) arg0, -3);
            }
        } else if ((s32) temp_r31_2 < 1) {
            phi_r21 = 0;
        } else {
            goto block_38;
        }
    } else {
block_38:
        phi_r21 = fn_801CEB3C((s32) arg0, -0xFFF0FA);
    }
    fn_801CCAD8((s32) arg0, M2C_FIELD(arg0, s32 *, 0x1FC0), temp_r30_2);
    M2C_FIELD(arg0, s32 *, 0x9A4) = (s32) (M2C_FIELD(arg0, s32 *, 0x9A4) + temp_r30_2);
    M2C_FIELD(arg0, s32 *, 0x9A0) = (s32) (M2C_FIELD(arg0, s32 *, 0x9A0) + (temp_r30_2 >> 0x1F) + M2C_CARRY);
    if (phi_r21 != 0) {
        fn_801D6414(sp10);
        return (u32) phi_r21;
    }
    if (temp_r30_2 > 0) {
        fn_801D654C((void *) arg0, 0);
        M2C_FIELD(sp10, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 0xDE8);
        M2C_FIELD(sp10, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 0xDEC);
        M2C_FIELD(sp10, s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 0xDF0);
        M2C_FIELD(sp10, s32 *, 0x18) = (s32) M2C_FIELD(arg0, s32 *, 0xDF4);
        M2C_FIELD(sp10, s32 *, 0x1C) = (s32) M2C_FIELD(arg0, s32 *, 0xDF8);
        M2C_FIELD(sp10, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 0xDFC);
        M2C_FIELD(sp10, s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0xE00);
        M2C_FIELD(sp10, s32 *, 0x28) = (s32) M2C_FIELD(arg0, s32 *, 0xE04);
        M2C_FIELD(sp10, s32 *, 0x2C) = (s32) M2C_FIELD(arg0, s32 *, 0xE08);
        M2C_FIELD(sp10, s32 *, 0x30) = (s32) M2C_FIELD(arg0, s32 *, 0xE0C);
        M2C_FIELD(sp10, s32 *, 0x34) = (s32) M2C_FIELD(arg0, s32 *, 0xE10);
        M2C_FIELD(sp10, s32 *, 0x3C) = (s32) M2C_FIELD(sp10, s32 *, 0x34);
        M2C_FIELD(sp10, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0xE8C) + (M2C_FIELD(sp10, s32 *, 0x30) - M2C_FIELD(arg0, s32 *, 0xE64)));
        M2C_FIELD(sp10, s32 *, 0x4C) = (s32) M2C_FIELD(sp10, s32 *, 0x30);
        M2C_FIELD(sp10, s32 *, 0x50) = (s32) (M2C_FIELD(sp10, s32 *, 0x30) + M2C_FIELD(arg0, s32 *, 0xE8C));
        temp_r4_2 = M2C_FIELD(sp10, s32 *, 0x38);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xFAC) < temp_r4_2) {
            M2C_FIELD(arg0, s32 *, 0xFAC) = temp_r4_2;
            M2C_FIELD(arg0, s32 *, 0xFB0) = (s32) M2C_FIELD(sp10, s32 *, 0x3C);
        }
        M2C_FIELD(sp10, s32 *, 0x48) = (s32) M2C_FIELD(temp_r29, s32 *, 0x88);
        M2C_FIELD(sp10, s32 *, 0x40) = (s32) (sp5C + (phi_r26 + M2C_FIELD(temp_r29, s32 *, 0x174)));
        M2C_FIELD(sp10, s32 *, 0x44) = (s32) (sp60 + phi_r25);
        if (((s32) M2C_FIELD(temp_r27, s32 *, 0x38) != 3) && ((void *) M2C_FIELD(temp_r29, void **, 0x168) == NULL)) {
            M2C_FIELD(temp_r29, void **, 0x168) = sp10;
        } else {
            M2C_FIELD(temp_r29, void **, 0x168) = NULL;
        }
        M2C_FIELD(temp_r29, s32 *, 0x16C) = 0;
        M2C_FIELD(temp_r29, s32 *, 0x170) = 0;
        if ((void *) M2C_FIELD(temp_r29, void **, 0x168) == NULL) {
            if (((s32) M2C_FIELD(arg0, s32 *, 0x38) == 3) && ((temp_r0_3 = M2C_FIELD(temp_r27, s32 *, 0x18), ((temp_r0_3 == 1) != 0)) || (temp_r0_3 == 2))) {
                fn_801D63EC(sp10);
            } else {
                fn_801D6400(sp10);
            }
            fn_801B765C((void *) temp_r28, arg0 + 0x958, arg0 + 0x95C);
            M2C_FIELD(temp_r29, s32 *, 0x84) = 0;
        }
        fn_801D7394((void *) arg0, 1, (void *) M2C_FIELD(temp_r27, s32 *, 0x18));
    } else if ((void *) M2C_FIELD(temp_r29, void **, 0x168) == NULL) {
        fn_801D6414(sp10);
    }
    return 0U;
}
