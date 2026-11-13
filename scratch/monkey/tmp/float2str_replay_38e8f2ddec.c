#include "types.h"

extern M2C_UNK @stringBase0_8021CB18;
__declspec(section ".data") extern M2C_UNK lbl_80298858;
extern const f64 lbl_8038B108;

u32 float2str_801F7F10(u8 *arg0, void *arg1, u32 arg2, u32 arg3, f32 farg0) {
    u8 sp11;
    u8 sp10;
    s16 spE;
    u8 spC;
    s16 spA;
    s8 sp8;
    s32 temp_ctr_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r7_2;
    u32 temp_ctr;
    u32 temp_ctr_3;
    u32 temp_ctr_4;
    u32 temp_ctr_5;
    u32 temp_ctr_6;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r28_3;
    u32 temp_r28_4;
    u32 temp_r3_10;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u8 *temp_r5_3;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_8;
    u8 temp_r3_4;
    void *temp_r28;
    void *temp_r28_2;
    void *temp_r30;
    void *temp_r30_10;
    void *temp_r30_11;
    void *temp_r30_12;
    void *temp_r30_13;
    void *temp_r30_14;
    void *temp_r30_15;
    void *temp_r30_2;
    void *temp_r30_3;
    void *temp_r30_4;
    u8 *temp_r30_5;
    void *temp_r30_6;
    void *temp_r30_7;
    void *temp_r30_8;
    void *temp_r30_9;
    void *temp_r5;
    void *temp_r5_2;
    u8 *phi_r5;
    u32 phi_r5_2;
    s32 phi_r7;
    s32 phi_r6;
    s32 phi_r7_2;
    u8 *phi_r30;
    u32 phi_ctr;
    u8 *phi_r30_2;
    s32 phi_ctr_2;
    s32 phi_r3;
    u8 *phi_r5_3;
    u8 *phi_r30_3;
    u8 *phi_r30_4;
    u32 phi_ctr_3;
    u8 *phi_r30_5;
    u32 phi_ctr_4;
    u8 *phi_r30_6;
    s32 phi_r4;
    u8 *phi_r30_7;
    u8 *phi_r5_4;
    u8 *phi_r30_8;
    u32 phi_ctr_5;
    u8 *phi_r5_5;
    u8 *phi_r30_9;
    u32 phi_ctr_6;
    u8 *phi_r30_10;
    u8 *phi_r30_11;
    s16 phi_r6_2;
    u8 *phi_r30_12;
    s32 phi_r7_3;
    s8 phi_r8;
    s32 phi_r3_2;
    u8 *phi_r30_13;
    u8 phi_r3_3;
    u8 *phi_r4_2;
    u8 *phi_r30_14;
    u8 *phi_r30_15;
    u32 phi_r28;
    u32 phi_r30_16;
    u32 phi_r28_2;
    s32 phi_r3_4;
    u32 phi_r3_5;
    u32 phi_r3_6;

    if ((s32) M2C_FIELD(arg1, s32 *, 0xC) > 0x1FD) {
        return 0U;
    }
    sp8 = 0;
    spA = 0x20;
    fn_801F3ACC((u32) &sp8, (u32) &spC, arg2, arg3);
    temp_r5 = &sp11 + sp10;
    phi_r5 = temp_r5;
    phi_r5_2 = (u32) temp_r5;
loop_4:
    if (sp10 > 1U) {
        temp_r5_2 = phi_r5 - 1;
        phi_r5 = temp_r5_2;
        phi_r5_2 = (u32) temp_r5_2;
        phi_r5_2 = (u32) temp_r5_2;
        if ((s32) M2C_FIELD(phi_r5, u8 *, -1) == 0x30) {
            sp10 -= 1;
            spE += 1;
            goto loop_4;
        }
    }
    switch ((s32) sp11) {                           /* switch 1; irregular */
    case 0x30:                                      /* switch 1 */
        spE = 0;
    default:                                        /* switch 1 */
        temp_r30 = arg0 - 1;
        temp_r0 = M2C_FIELD(arg1, u8 *, 5);
        spE = (sp10 + spE) - 1;
        M2C_FIELD(arg0, s8 *, -1) = 0;
        phi_r30 = temp_r30;
        phi_r30_2 = temp_r30;
        phi_r30_3 = temp_r30;
        phi_r30_4 = temp_r30;
        phi_r30_5 = temp_r30;
        phi_r30_6 = temp_r30;
        phi_r30_7 = temp_r30;
        phi_r30_8 = temp_r30;
        phi_r30_9 = temp_r30;
        phi_r30_10 = temp_r30;
        phi_r30_11 = temp_r30;
        phi_r30_12 = temp_r30;
        phi_r30_16 = (u32) temp_r30;
        switch ((s32) temp_r0) {                    /* switch 2; irregular */
        case 0x67:                                  /* switch 2 */
        case 0x47:                                  /* switch 2 */
            temp_r4 = M2C_FIELD(arg1, s32 *, 0xC);
            if ((s32) sp10 > temp_r4) {
                fn_801F862C((u32) &spC, (u32) temp_r4);
            }
            if ((spE < -4) || (temp_r3 = M2C_FIELD(arg1, s32 *, 0xC), ((spE < temp_r3) == 0))) {
                if ((u8) M2C_FIELD(arg1, u8 *, 3) != 0) {
                    M2C_FIELD(arg1, s32 *, 0xC) = (s32) (M2C_FIELD(arg1, s32 *, 0xC) - 1);
                } else {
                    M2C_FIELD(arg1, s32 *, 0xC) = (s32) (sp10 - 1);
                }
                if ((u8) M2C_FIELD(arg1, u8 *, 5) == 0x67) {
                    M2C_FIELD(arg1, u8 *, 5) = 0x65U;
                } else {
                    M2C_FIELD(arg1, u8 *, 5) = 0x45U;
                }
            case 0x65:                              /* switch 2 */
            case 0x45:                              /* switch 2 */
                temp_r4_2 = M2C_FIELD(arg1, s32 *, 0xC) + 1;
                if ((s32) sp10 > temp_r4_2) {
                    fn_801F862C((u32) &spC, (u32) temp_r4_2);
                }
                phi_r6_2 = spE;
                phi_r8 = 0x2B;
                if (spE < 0) {
                    phi_r6_2 = -spE;
                    phi_r8 = 0x2D;
                }
                phi_r7_3 = 0;
loop_60:
                if (phi_r6_2 != 0) {
block_59:
                    M2C_FIELD(phi_r30_12, s8 *, -1) = (s8) ((phi_r6_2 % 10) + 0x30);
                    phi_r6_2 = (s16) (phi_r6_2 / 10);
                    phi_r30_12 -= 1;
                    phi_r7_3 += 1;
                    goto loop_60;
                }
                if (phi_r7_3 < 2) {
                    goto block_59;
                }
                M2C_FIELD(phi_r30_12, s8 *, -1) = phi_r8;
                temp_r3_2 = M2C_FIELD(arg1, s32 *, 0xC);
                temp_r30_2 = phi_r30_12 - 2;
                M2C_FIELD(phi_r30_12, u8 *, -2) = (u8) M2C_FIELD(arg1, u8 *, 5);
                phi_r30_13 = temp_r30_2;
                phi_r30_14 = temp_r30_2;
                phi_r30_15 = temp_r30_2;
                if ((s32) (temp_r3_2 + (arg0 - temp_r30_2)) > 0x1FD) {
                    return 0U;
                }
                if ((s32) sp10 < (s32) (temp_r3_2 + 1)) {
                    phi_r3_2 = (temp_r3_2 + 2) - sp10;
loop_67:
                    temp_r3_3 = phi_r3_2 - 1;
                    phi_r3_2 = temp_r3_3;
                    if (temp_r3_3 != 0) {
                        temp_r30_3 = phi_r30_13 - 1;
                        M2C_FIELD(phi_r30_13, s8 *, -1) = 0x30;
                        phi_r30_13 = temp_r30_3;
                        phi_r30_14 = temp_r30_3;
                        phi_r30_15 = temp_r30_3;
                        goto loop_67;
                    }
                }
                phi_r3_3 = sp10;
                phi_r4_2 = &(&sp11)[sp10];
loop_70:
                temp_r3_4 = phi_r3_3 - 1;
                phi_r3_3 = temp_r3_4;
                if (temp_r3_4 != 0) {
                    temp_r30_4 = phi_r30_14 - 1;
                    M2C_FIELD(phi_r30_14, u8 *, -1) = (u8) M2C_FIELD(phi_r4_2, u8 *, -1);
                    phi_r4_2 -= 1;
                    phi_r30_14 = temp_r30_4;
                    phi_r30_15 = temp_r30_4;
                    goto loop_70;
                }
                if (((s32) M2C_FIELD(arg1, s32 *, 0xC) != 0) || ((u8) M2C_FIELD(arg1, u8 *, 3) != 0)) {
                    M2C_FIELD(phi_r30_14, u8 *, -1) = 0x2EU;
                    phi_r30_15 = phi_r30_14 - 1;
                }
                temp_r30_5 = phi_r30_15 - 1;
                M2C_FIELD(phi_r30_15, u8 *, -1) = sp11;
                phi_r30_16 = (u32) temp_r30_5;
                if ((s8) spC != 0) {
                    M2C_FIELD(temp_r30_5, s8 *, -1) = 0x2D;
                    phi_r30_16 = (u32) (temp_r30_5 - 1);
                } else {
                    temp_r0_2 = M2C_FIELD(arg1, u8 *, 1);
                    if (temp_r0_2 == 1) {
                        M2C_FIELD(temp_r30_5, s8 *, -1) = 0x2B;
                        phi_r30_16 = (u32) (temp_r30_5 - 1);
                    } else if (temp_r0_2 == 2) {
                        M2C_FIELD(temp_r30_5, s8 *, -1) = 0x20;
                        phi_r30_16 = (u32) (temp_r30_5 - 1);
                    }
                }
                goto block_126;
            }
            if ((u8) M2C_FIELD(arg1, u8 *, 3) != 0) {
                M2C_FIELD(arg1, s32 *, 0xC) = (s32) (temp_r3 - (spE + 1));
            } else {
                temp_r0_3 = sp10 - (spE + 1);
                M2C_FIELD(arg1, s32 *, 0xC) = temp_r0_3;
                if (temp_r0_3 < 0) {
                    M2C_FIELD(arg1, s32 *, 0xC) = 0;
                }
            }
        case 0x66:                                  /* switch 2 */
        case 0x46:                                  /* switch 2 */
            temp_r7 = (sp10 - spE) - 1;
            phi_r7 = temp_r7;
            phi_r7_2 = temp_r7;
            if (temp_r7 < 0) {
                phi_r7 = 0;
                phi_r7_2 = 0;
            }
            temp_r0_4 = M2C_FIELD(arg1, s32 *, 0xC);
            if (phi_r7 > temp_r0_4) {
                fn_801F862C((u32) &spC, sp10 - (phi_r7 - temp_r0_4));
                temp_r7_2 = (sp10 - spE) - 1;
                phi_r7_2 = temp_r7_2;
                if (temp_r7_2 < 0) {
                    phi_r7_2 = 0;
                }
            }
            temp_r6 = spE + 1;
            phi_r6 = temp_r6;
            if (temp_r6 < 0) {
                phi_r6 = 0;
            }
            if ((s32) (phi_r6 + phi_r7_2) > 0x1FD) {
                return 0U;
            }
            temp_r3_5 = M2C_FIELD(arg1, s32 *, 0xC) - phi_r7_2;
            temp_r5_3 = &(&sp11)[sp10];
            phi_r5_3 = temp_r5_3;
            phi_r5_4 = temp_r5_3;
            phi_r5_5 = temp_r5_3;
            phi_r3_4 = temp_r3_5;
            if (temp_r3_5 > 0) {
                temp_r0_5 = (u32) temp_r3_5 >> 3U;
                phi_ctr = temp_r0_5;
                if (temp_r0_5 != 0) {
                    do {
                        M2C_FIELD(phi_r30, s8 *, -1) = 0x30;
                        M2C_FIELD(phi_r30, s8 *, -2) = 0x30;
                        M2C_FIELD(phi_r30, s8 *, -3) = 0x30;
                        M2C_FIELD(phi_r30, s8 *, -4) = 0x30;
                        M2C_FIELD(phi_r30, s8 *, -5) = 0x30;
                        M2C_FIELD(phi_r30, s8 *, -6) = 0x30;
                        M2C_FIELD(phi_r30, s8 *, -7) = 0x30;
                        temp_r30_6 = phi_r30 - 8;
                        M2C_FIELD(phi_r30, s8 *, -8) = 0x30;
                        temp_ctr = phi_ctr - 1;
                        phi_r30 = temp_r30_6;
                        phi_ctr = temp_ctr;
                        phi_r30_2 = temp_r30_6;
                        phi_r30_3 = temp_r30_6;
                        phi_r30_4 = temp_r30_6;
                        phi_r30_5 = temp_r30_6;
                        phi_r30_6 = temp_r30_6;
                        phi_r30_7 = temp_r30_6;
                        phi_r30_8 = temp_r30_6;
                        phi_r30_9 = temp_r30_6;
                        phi_r30_10 = temp_r30_6;
                        phi_r30_11 = temp_r30_6;
                        phi_r30_16 = (u32) temp_r30_6;
                    } while (temp_ctr != 0);
                    temp_r3_6 = temp_r3_5 & 7;
                    phi_r3_4 = temp_r3_6;
                    if (temp_r3_6 != 0) {
                        goto block_93;
                    }
                } else {
block_93:
                    phi_ctr_2 = phi_r3_4;
                    do {
                        temp_r30_7 = phi_r30_2 - 1;
                        M2C_FIELD(phi_r30_2, s8 *, -1) = 0x30;
                        temp_ctr_2 = phi_ctr_2 - 1;
                        phi_r30_2 = temp_r30_7;
                        phi_ctr_2 = temp_ctr_2;
                        phi_r30_3 = temp_r30_7;
                        phi_r30_4 = temp_r30_7;
                        phi_r30_5 = temp_r30_7;
                        phi_r30_6 = temp_r30_7;
                        phi_r30_7 = temp_r30_7;
                        phi_r30_8 = temp_r30_7;
                        phi_r30_9 = temp_r30_7;
                        phi_r30_10 = temp_r30_7;
                        phi_r30_11 = temp_r30_7;
                        phi_r30_16 = (u32) temp_r30_7;
                    } while (temp_ctr_2 != 0);
                }
            }
            phi_r3 = 0;
loop_97:
            if ((phi_r3 < phi_r7_2) && (phi_r3 < (s32) sp10)) {
                temp_r5_4 = phi_r5_3 - 1;
                temp_r30_8 = phi_r30_3 - 1;
                M2C_FIELD(phi_r30_3, u8 *, -1) = (u8) M2C_FIELD(phi_r5_3, u8 *, -1);
                phi_r3 += 1;
                phi_r5_3 = temp_r5_4;
                phi_r30_3 = temp_r30_8;
                phi_r30_4 = temp_r30_8;
                phi_r30_5 = temp_r30_8;
                phi_r30_6 = temp_r30_8;
                phi_r30_7 = temp_r30_8;
                phi_r5_4 = temp_r5_4;
                phi_r30_8 = temp_r30_8;
                phi_r5_5 = temp_r5_4;
                phi_r30_9 = temp_r30_8;
                phi_r30_10 = temp_r30_8;
                phi_r30_11 = temp_r30_8;
                phi_r30_16 = (u32) temp_r30_8;
                goto loop_97;
            }
            temp_r3_7 = phi_r7_2 - phi_r3;
            phi_r3_5 = temp_r3_7;
            if (phi_r3 < phi_r7_2) {
                temp_r0_6 = temp_r3_7 >> 3U;
                phi_ctr_3 = temp_r0_6;
                if (temp_r0_6 != 0) {
                    do {
                        M2C_FIELD(phi_r30_4, s8 *, -1) = 0x30;
                        M2C_FIELD(phi_r30_4, s8 *, -2) = 0x30;
                        M2C_FIELD(phi_r30_4, s8 *, -3) = 0x30;
                        M2C_FIELD(phi_r30_4, s8 *, -4) = 0x30;
                        M2C_FIELD(phi_r30_4, s8 *, -5) = 0x30;
                        M2C_FIELD(phi_r30_4, s8 *, -6) = 0x30;
                        M2C_FIELD(phi_r30_4, s8 *, -7) = 0x30;
                        temp_r30_9 = phi_r30_4 - 8;
                        M2C_FIELD(phi_r30_4, s8 *, -8) = 0x30;
                        temp_ctr_3 = phi_ctr_3 - 1;
                        phi_r30_4 = temp_r30_9;
                        phi_ctr_3 = temp_ctr_3;
                        phi_r30_5 = temp_r30_9;
                        phi_r30_6 = temp_r30_9;
                        phi_r30_7 = temp_r30_9;
                        phi_r30_8 = temp_r30_9;
                        phi_r30_9 = temp_r30_9;
                        phi_r30_10 = temp_r30_9;
                        phi_r30_11 = temp_r30_9;
                        phi_r30_16 = (u32) temp_r30_9;
                    } while (temp_ctr_3 != 0);
                    temp_r3_8 = temp_r3_7 & 7;
                    phi_r3_5 = temp_r3_8;
                    if (temp_r3_8 != 0) {
                        goto block_103;
                    }
                } else {
block_103:
                    phi_ctr_4 = phi_r3_5;
                    do {
                        temp_r30_10 = phi_r30_5 - 1;
                        M2C_FIELD(phi_r30_5, s8 *, -1) = 0x30;
                        temp_ctr_4 = phi_ctr_4 - 1;
                        phi_r30_5 = temp_r30_10;
                        phi_ctr_4 = temp_ctr_4;
                        phi_r30_6 = temp_r30_10;
                        phi_r30_7 = temp_r30_10;
                        phi_r30_8 = temp_r30_10;
                        phi_r30_9 = temp_r30_10;
                        phi_r30_10 = temp_r30_10;
                        phi_r30_11 = temp_r30_10;
                        phi_r30_16 = (u32) temp_r30_10;
                    } while (temp_ctr_4 != 0);
                }
            }
            if (((s32) M2C_FIELD(arg1, s32 *, 0xC) != 0) || ((u8) M2C_FIELD(arg1, u8 *, 3) != 0)) {
                temp_r30_11 = phi_r30_6 - 1;
                M2C_FIELD(phi_r30_6, s8 *, -1) = 0x2E;
                phi_r30_7 = temp_r30_11;
                phi_r30_8 = temp_r30_11;
                phi_r30_9 = temp_r30_11;
                phi_r30_10 = temp_r30_11;
                phi_r30_11 = temp_r30_11;
                phi_r30_16 = (u32) temp_r30_11;
            }
            if (phi_r6 != 0) {
                phi_r4 = 0;
loop_111:
                if (phi_r4 < (s32) (phi_r6 - sp10)) {
                    temp_r30_12 = phi_r30_7 - 1;
                    M2C_FIELD(phi_r30_7, s8 *, -1) = 0x30;
                    phi_r4 += 1;
                    phi_r30_7 = temp_r30_12;
                    phi_r30_8 = temp_r30_12;
                    phi_r30_9 = temp_r30_12;
                    phi_r30_11 = temp_r30_12;
                    phi_r30_16 = (u32) temp_r30_12;
                    goto loop_111;
                }
                temp_r3_9 = phi_r6 - phi_r4;
                phi_r3_6 = temp_r3_9;
                if (phi_r4 < phi_r6) {
                    temp_r0_7 = temp_r3_9 >> 3U;
                    phi_ctr_5 = temp_r0_7;
                    if (temp_r0_7 != 0) {
                        do {
                            M2C_FIELD(phi_r30_8, u8 *, -1) = (u8) M2C_FIELD(phi_r5_4, u8 *, -1);
                            M2C_FIELD(phi_r30_8, u8 *, -2) = (u8) M2C_FIELD(phi_r5_4, u8 *, -2);
                            M2C_FIELD(phi_r30_8, u8 *, -3) = (u8) M2C_FIELD(phi_r5_4, u8 *, -3);
                            M2C_FIELD(phi_r30_8, u8 *, -4) = (u8) M2C_FIELD(phi_r5_4, u8 *, -4);
                            M2C_FIELD(phi_r30_8, u8 *, -5) = (u8) M2C_FIELD(phi_r5_4, u8 *, -5);
                            M2C_FIELD(phi_r30_8, u8 *, -6) = (u8) M2C_FIELD(phi_r5_4, u8 *, -6);
                            M2C_FIELD(phi_r30_8, u8 *, -7) = (u8) M2C_FIELD(phi_r5_4, u8 *, -7);
                            temp_r5_5 = phi_r5_4 - 8;
                            temp_r30_13 = phi_r30_8 - 8;
                            M2C_FIELD(phi_r30_8, u8 *, -8) = (u8) M2C_FIELD(phi_r5_4, u8 *, -8);
                            temp_ctr_5 = phi_ctr_5 - 1;
                            phi_r5_4 = temp_r5_5;
                            phi_r30_8 = temp_r30_13;
                            phi_ctr_5 = temp_ctr_5;
                            phi_r5_5 = temp_r5_5;
                            phi_r30_9 = temp_r30_13;
                            phi_r30_11 = temp_r30_13;
                            phi_r30_16 = (u32) temp_r30_13;
                        } while (temp_ctr_5 != 0);
                        temp_r3_10 = temp_r3_9 & 7;
                        phi_r3_6 = temp_r3_10;
                        if (temp_r3_10 != 0) {
                            goto block_116;
                        }
                    } else {
block_116:
                        phi_ctr_6 = phi_r3_6;
                        do {
                            temp_r30_14 = phi_r30_9 - 1;
                            M2C_FIELD(phi_r30_9, u8 *, -1) = (u8) M2C_FIELD(phi_r5_5, u8 *, -1);
                            temp_ctr_6 = phi_ctr_6 - 1;
                            phi_r5_5 -= 1;
                            phi_r30_9 = temp_r30_14;
                            phi_ctr_6 = temp_ctr_6;
                            phi_r30_11 = temp_r30_14;
                            phi_r30_16 = (u32) temp_r30_14;
                        } while (temp_ctr_6 != 0);
                    }
                }
            } else {
                temp_r30_15 = phi_r30_10 - 1;
                M2C_FIELD(phi_r30_10, s8 *, -1) = 0x30;
                phi_r30_11 = temp_r30_15;
                phi_r30_16 = (u32) temp_r30_15;
            }
            if ((s8) spC != 0) {
                M2C_FIELD(phi_r30_11, s8 *, -1) = 0x2D;
                phi_r30_16 = (u32) (phi_r30_11 - 1);
            } else {
                temp_r0_8 = M2C_FIELD(arg1, u8 *, 1);
                if (temp_r0_8 == 1) {
                    M2C_FIELD(phi_r30_11, s8 *, -1) = 0x2B;
                    phi_r30_16 = (u32) (phi_r30_11 - 1);
                } else if (temp_r0_8 == 2) {
                    M2C_FIELD(phi_r30_11, s8 *, -1) = 0x20;
                    phi_r30_16 = (u32) (phi_r30_11 - 1);
                }
            }
block_126:
        default:                                    /* switch 2 */
            return phi_r30_16;
        }
        break;
    case 0x49:                                      /* switch 1 */
        if (farg0 < (f32) lbl_8038B108) {
            temp_r28 = arg0 - 5;
            phi_r28_2 = (u32) temp_r28;
            if (*((u8 *)&lbl_80298858 + M2C_FIELD(arg1, u8 *, 5)) & 0x80) {
                fn_801FA8E4((u32) temp_r28, (u32) (&@stringBase0_8021CB18 + 1), phi_r5_2, M2C_ERROR(/* Read from unset register $r6 */));
            } else {
                fn_801FA8E4((u32) temp_r28, (u32) (&@stringBase0_8021CB18 + 6), phi_r5_2, M2C_ERROR(/* Read from unset register $r6 */));
            }
        } else {
            temp_r28_2 = arg0 - 4;
            phi_r28_2 = (u32) temp_r28_2;
            if (*((u8 *)&lbl_80298858 + M2C_FIELD(arg1, u8 *, 5)) & 0x80) {
                fn_801FA8E4((u32) temp_r28_2, (u32) (&@stringBase0_8021CB18 + 0xB), phi_r5_2, M2C_ERROR(/* Read from unset register $r6 */));
            } else {
                fn_801FA8E4((u32) temp_r28_2, (u32) (&@stringBase0_8021CB18 + 0xF), phi_r5_2, M2C_ERROR(/* Read from unset register $r6 */));
            }
        }
        return phi_r28_2;
    case 0x4E:                                      /* switch 1 */
        if ((s8) spC != 0) {
            temp_r28_3 = arg0 - 5;
            phi_r28 = temp_r28_3;
            if (*((u8 *)&lbl_80298858 + M2C_FIELD(arg1, u8 *, 5)) & 0x80) {
                fn_801FA8E4(temp_r28_3, (u32) (&@stringBase0_8021CB18 + 0x13), phi_r5_2, M2C_ERROR(/* Read from unset register $r6 */));
            } else {
                fn_801FA8E4(temp_r28_3, (u32) (&@stringBase0_8021CB18 + 0x18), phi_r5_2, M2C_ERROR(/* Read from unset register $r6 */));
            }
        } else {
            temp_r28_4 = arg0 - 4;
            phi_r28 = temp_r28_4;
            if (*((u8 *)&lbl_80298858 + M2C_FIELD(arg1, u8 *, 5)) & 0x80) {
                fn_801FA8E4(temp_r28_4, (u32) (&@stringBase0_8021CB18 + 0x1D), phi_r5_2, M2C_ERROR(/* Read from unset register $r6 */));
            } else {
                fn_801FA8E4(temp_r28_4, (u32) (&@stringBase0_8021CB18 + 0x21), phi_r5_2, M2C_ERROR(/* Read from unset register $r6 */));
            }
        }
        return phi_r28;
    }
}