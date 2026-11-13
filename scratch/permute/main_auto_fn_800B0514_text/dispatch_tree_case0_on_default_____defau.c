#include "types.h"

extern u8 *lbl_80386070;
extern const f32 lbl_80388F78;

u32 fn_800B0514(u32 arg0, u32 arg1, u32 arg2) {
    f32 sp24;
    void *sp8;
    u32 phi_r30_2;
    s32 temp_r0_12;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_8;
    s32 temp_r28;
    s32 temp_r28_2;
    s32 temp_r28_3;
    s32 temp_r28_4;
    s32 temp_r28_5;
    s32 temp_r3_15;
    s32 temp_r3_3;
    s32 temp_r3_5;
    s32 temp_r3_6;
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_13;
    u32 temp_r0_15;
    u32 temp_r0_17;
    u32 temp_r0_18;
    u32 temp_r0_20;
    u32 temp_r0_22;
    u32 temp_r0_23;
    u32 temp_r0_4;
    u32 temp_r0_7;
    u32 temp_r0_9;
    u32 temp_r3;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_12;
    u32 temp_r3_13;
    u32 temp_r3_14;
    u32 temp_r3_16;
    u32 temp_r3_17;
    u32 temp_r3_18;
    u32 temp_r3_19;
    u32 temp_r3_20;
    u8 *phi_r25;
    u32 temp_r3_22;
    u32 temp_r3_23;
    u32 temp_r3_2;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u8 temp_r0_14;
    u8 temp_r0_16;
    u8 temp_r0_19;
    u8 temp_r0_21;
    u8 temp_r0_2;
    u8 temp_r0_3;
    void *temp_r22;
    void *temp_r24;
    void *temp_r24_2;
    void *temp_r24_3;
    void *temp_r24_4;
    void *temp_r26;
    void *temp_r26_2;
    void *temp_r26_3;
    void *temp_r3_24;
    void *temp_r3_25;
    void *temp_r3_4;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r5;
    u32 phi_r30;
    u8 *phi_r22;
    s32 phi_r27;
    u8 *phi_r4;
    u8 *phi_r3;
    s32 phi_ctr;
    s32 temp_ctr;
    u8 *phi_r27_2;
    s32 phi_r28;
    u32 phi_r29;
    u32 phi_r22_2;
    u8 *phi_r23;
    s32 phi_r28_2;
    u32 phi_r26;
    u32 temp_r3_21;
    u32 phi_r27_3;
    u8 *phi_r23_2;
    u32 phi_r26_2;
    u8 *phi_r25_2;
    u32 phi_r27_4;
    u8 *phi_r23_3;
    u32 phi_r26_3;
    u8 *phi_r25_3;
    u32 phi_r27_5;
    u8 *phi_r23_4;
    u32 phi_r26_4;
    u8 *phi_r25_4;
    u32 phi_r27_6;
    u8 *phi_r23_5;

    u32 saved_reg_r27;
    phi_r27 = saved_reg_r27;
    if ((void *) lbl_80386070 == NULL) {
        return 0U;
    }
    M2C_FIELD(arg0, u8 **, 0x20) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x20) + arg0);
    phi_r28 = (s32) arg1;
    phi_r29 = 0U;
    phi_r28_2 = (s32) arg1;
    if ((u32) M2C_FIELD(arg0, u32 *, 0x18) != 0U) {
        M2C_FIELD(arg0, u8 **, 0x1C) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x1C) + arg0);
        temp_r26 = M2C_FIELD(lbl_80386070, void **, 0x1CC);
        if (temp_r26 != NULL) {
            phi_r27 = (s32) M2C_FIELD(lbl_80386070, u32 *, 0x1C8);
        }
        M2C_FIELD(lbl_80386070, u32 *, 0x1C8) = (u32) M2C_FIELD(arg0, u32 *, 0x18);
        M2C_FIELD(lbl_80386070, void **, 0x1CC) = (void *) M2C_FIELD(arg0, void **, 0x1C);
        phi_r30 = 0U;
        phi_r22 = M2C_FIELD(lbl_80386070, void **, 0x1CC);
loop_12:
        if (phi_r30 < (u32) M2C_FIELD(arg0, u32 *, 0x18)) {
            temp_r0 = M2C_FIELD(phi_r22, u32 *, 4);
            if (temp_r0 != 0U) {
                M2C_FIELD(phi_r22, u32 *, 4) = (u32) (temp_r0 + arg0);
                temp_r0_2 = M2C_FIELD(phi_r22, u8 *, 0);
                if ((s32) temp_r0_2 != 0) {
                    if ((s32) temp_r0_2 >= 0) {

                    }
                } else {
                    fn_801776B8();
                    fn_80160A74((s32) M2C_FIELD(phi_r22, u32 *, 4), arg1 + (phi_r30 + 1));
                }
            }
            phi_r30 += 1;
            phi_r22 += 8;
            goto loop_12;
        }
        if (temp_r26 != NULL) {
            phi_r4 = temp_r26;
            phi_r3 = M2C_FIELD(lbl_80386070, void **, 0x1CC);
            phi_ctr = phi_r27;
            if (phi_r27 > 0) {
loop_15:
                if ((u32) M2C_FIELD(phi_r4, u32 *, 4) != 0U) {
                    M2C_FIELD(phi_r3, u8 *, 0) = (u8) M2C_FIELD(phi_r4, u8 *, 0);
                    M2C_FIELD(phi_r3, u8 *, 1) = (u8) M2C_FIELD(phi_r4, u8 *, 1);
                    M2C_FIELD(phi_r3, u8 *, 2) = (u8) M2C_FIELD(phi_r4, u8 *, 2);
                    M2C_FIELD(phi_r3, u8 *, 3) = (u8) M2C_FIELD(phi_r4, u8 *, 3);
                    M2C_FIELD(phi_r3, u32 *, 4) = (u32) M2C_FIELD(phi_r4, u32 *, 4);
                }
                if ((u32) M2C_FIELD(phi_r3, u32 *, 4) == 0U) {
loop_18:
                    goto loop_18;
                }
                temp_ctr = phi_ctr - 1;
                phi_r4 += 8;
                phi_r3 += 8;
                phi_ctr = temp_ctr;
                if (temp_ctr == 0) {
                    goto block_20;
                }
                goto loop_15;
            }
        }
        goto block_20;
    }
block_20:
    phi_r30_2 = 0U;
    phi_r27_2 = M2C_FIELD(arg0, void **, 0x20);
loop_164:
    if (phi_r30_2 >= (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
        if (arg2 != 0) {
            M2C_FIELD(arg2, M2C_UNK *, 0) = phi_r29;
            goto block_173;
        }
        if (phi_r29 != 0) {
            temp_r3 = fn_8015FFD4(phi_r29 << 7);
            M2C_FIELD(arg0, u32 *, 8) = temp_r3;
            if (temp_r3 == 0) {
                return 1U;
            }
            temp_r3_2 = fn_8015FFD4((phi_r29 * 2) << 5);
            M2C_FIELD(arg0, u32 *, 0xC) = temp_r3_2;
            if (temp_r3_2 == 0) {
                fn_80160030(M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), s32 *, 8));
                return 2U;
            }
            fn_800B0074(arg0);
            goto block_173;
        }
block_173:
        return 0U;
    }
    M2C_FIELD(phi_r27_2, u8 **, 4) = (u8 *) (M2C_FIELD(phi_r27_2, u8 **, 4) + arg0);
    temp_r0_3 = M2C_FIELD(phi_r27_2, u8 *, 0);
    switch (temp_r0_3) {                            /* switch 1 */
    case 8:                                         /* switch 1 */
        temp_r26_2 = M2C_FIELD(phi_r27_2, void **, 4);
        temp_r0_4 = M2C_FIELD(temp_r26_2, u32 *, 0xC);
        if (temp_r0_4 != 0U) {
            M2C_FIELD(temp_r26_2, u32 *, 0xC) = (u32) (temp_r0_4 + arg0);
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x18) != 0U) {
            M2C_FIELD(temp_r26_2, s32 *, 0) = (s32) (M2C_FIELD(temp_r26_2, s32 *, 0) + arg1);
            fn_80177F4C(&sp8, *(M2C_FIELD(lbl_80386070, u8 **, 0x1CC) + ((M2C_FIELD(temp_r26_2, u32 *, 4) * 8) - 4)));
        } else {
            M2C_FIELD(temp_r26_2, u32 *, 4) = (u32) (M2C_FIELD(temp_r26_2, u32 *, 4) + arg0);
            M2C_FIELD(temp_r26_2, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r26_2, s32 *, 0x10) + arg0);
            M2C_FIELD(temp_r26_2, u32 *, 8) = (u32) (M2C_FIELD(temp_r26_2, u32 *, 8) + arg0);
            temp_r0_5 = M2C_FIELD(temp_r26_2, s32 *, 0);
            M2C_FIELD(temp_r26_2, s32 *, 0) = phi_r28;
            temp_r28 = phi_r28 + 1;
            fn_80160A74(temp_r0_5 + arg0, M2C_FIELD(temp_r26_2, s32 *, 0));
            fn_80177F4C(&sp8, (void *) M2C_FIELD(temp_r26_2, u32 *, 4));
            phi_r28 = temp_r28;
            phi_r28_2 = temp_r28;
        }
        sp24 = lbl_80388F78;
        temp_r0_6 = (s32) M2C_FIELD(sp8, u16 *, 2) >> 1;
        if ((u32) temp_r0_6 > phi_r29) {
            phi_r29 = (u32) temp_r0_6;
        }
    case 0:
    case 0:
    default:                                        /* switch 1 */
block_163:
        phi_r30_2 += 1;
        phi_r27_2 += 0x30;
        goto loop_164;
    case 15:                                        /* switch 1 */
    case 16:                                        /* switch 1 */
        temp_r5 = M2C_FIELD(phi_r27_2, void **, 4);
        if ((u32) M2C_FIELD(arg0, u32 *, 0x18) == 0U) {
            M2C_FIELD(temp_r5, u32 *, 8) = (u32) (M2C_FIELD(temp_r5, u32 *, 8) + arg0);
        }
        temp_r0_7 = M2C_FIELD(temp_r5, u32 *, 0xC);
        if (temp_r0_7 != 0U) {
            M2C_FIELD(temp_r5, u32 *, 0xC) = (u32) (temp_r0_7 + arg0);
        }
        if ((u8) M2C_FIELD(phi_r27_2, u8 *, 0) == 0xF) {
            if ((u32) M2C_FIELD(arg0, u32 *, 0x18) != 0U) {
                fn_80177F4C(&sp8, *(M2C_FIELD(lbl_80386070, u8 **, 0x1CC) + ((M2C_FIELD(temp_r5, u32 *, 4) * 8) - 4)));
            } else {
                M2C_FIELD(temp_r5, u32 *, 4) = (u32) (M2C_FIELD(temp_r5, u32 *, 4) + arg0);
                M2C_FIELD(temp_r5, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r5, s32 *, 0x10) + arg0);
                fn_80177F4C(&sp8, (void *) M2C_FIELD(temp_r5, u32 *, 4));
            }
            sp24 = lbl_80388F78;
            temp_r0_8 = (s32) M2C_FIELD(sp8, u16 *, 2) >> 1;
            if ((u32) temp_r0_8 > phi_r29) {
                phi_r29 = (u32) temp_r0_8;
            }
        }
        goto block_163;
    case 9:                                         /* switch 1 */
    case 18:                                        /* switch 1 */
        temp_r4 = M2C_FIELD(phi_r27_2, void **, 4);
        temp_r0_9 = M2C_FIELD(temp_r4, u32 *, 4);
        if (temp_r0_9 != 0) {
            M2C_FIELD(temp_r4, u32 *, 4) = (u32) (temp_r0_9 + arg0);
        }
        temp_r3_3 = M2C_FIELD(temp_r4, s32 *, 0);
        if ((u32) temp_r3_3 != 0U) {
            if ((u32) M2C_FIELD(arg0, u32 *, 0x18) != 0U) {
                M2C_FIELD(temp_r4, s32 *, 0) = (s32) (temp_r3_3 + arg1);
            } else {
                M2C_FIELD(temp_r4, s32 *, 0) = phi_r28;
                temp_r28_2 = phi_r28 + 1;
                fn_80160A74(temp_r3_3 + arg0, M2C_FIELD(temp_r4, s32 *, 0));
                phi_r28 = temp_r28_2;
                phi_r28_2 = temp_r28_2;
            }
        }
        goto block_163;
    case 14:                                        /* switch 1 */
        temp_r3_4 = M2C_FIELD(phi_r27_2, void **, 4);
        temp_r0_10 = M2C_FIELD(temp_r3_4, u32 *, 4);
        if (temp_r0_10 != 0) {
            M2C_FIELD(temp_r3_4, u32 *, 4) = (u32) (temp_r0_10 + arg0);
        }
        goto block_163;
    case 10:                                        /* switch 1 */
        temp_r4_2 = M2C_FIELD(phi_r27_2, void **, 4);
        temp_r3_5 = M2C_FIELD(temp_r4_2, s32 *, 0);
        if ((u32) temp_r3_5 != 0U) {
            if ((u32) M2C_FIELD(arg0, u32 *, 0x18) != 0U) {
                M2C_FIELD(temp_r4_2, s32 *, 0) = (s32) (temp_r3_5 + arg1);
            } else {
                M2C_FIELD(temp_r4_2, s32 *, 0) = phi_r28;
                temp_r28_3 = phi_r28 + 1;
                fn_80160A74(temp_r3_5 + arg0, M2C_FIELD(temp_r4_2, s32 *, 0));
                phi_r28 = temp_r28_3;
                phi_r28_2 = temp_r28_3;
            }
        }
        goto block_163;
    case 11:                                        /* switch 1 */
        temp_r26_3 = M2C_FIELD(phi_r27_2, void **, 4);
        temp_r0_11 = M2C_FIELD(temp_r26_3, u32 *, 4);
        if (temp_r0_11 != 0) {
            M2C_FIELD(temp_r26_3, u32 *, 4) = (u32) (temp_r0_11 + arg0);
        }
        temp_r3_6 = M2C_FIELD(temp_r26_3, s32 *, 0);
        if ((u32) temp_r3_6 != 0U) {
            if ((u32) M2C_FIELD(arg0, u32 *, 0x18) != 0U) {
                M2C_FIELD(temp_r26_3, s32 *, 0) = (s32) (temp_r3_6 + arg1);
            } else {
                M2C_FIELD(temp_r26_3, s32 *, 0) = phi_r28;
                temp_r28_4 = phi_r28 + 1;
                fn_80160A74(temp_r3_6 + arg0, M2C_FIELD(temp_r26_3, s32 *, 0));
                phi_r28 = temp_r28_4;
                phi_r28_2 = temp_r28_4;
                phi_r28_2 = temp_r28_4;
            }
            phi_r22_2 = 0U;
            phi_r23 = temp_r26_3;
loop_63:
            if (phi_r22_2 < (u32) M2C_FIELD(temp_r26_3, u32 *, 0xC)) {
                if ((u32) M2C_FIELD(arg0, u32 *, 0x18) != 0U) {
                    M2C_FIELD(phi_r23, s32 *, 0x10) = (s32) (M2C_FIELD(phi_r23, s32 *, 0x10) + arg1);
                } else {
                    temp_r0_12 = M2C_FIELD(phi_r23, s32 *, 0x10);
                    M2C_FIELD(phi_r23, s32 *, 0x10) = phi_r28_2;
                    temp_r28_5 = phi_r28_2 + 1;
                    fn_80160A74(temp_r0_12 + arg0, M2C_FIELD(phi_r23, s32 *, 0x10));
                    phi_r28 = temp_r28_5;
                    phi_r28_2 = temp_r28_5;
                    phi_r28_2 = temp_r28_5;
                }
                phi_r22_2 += 1;
                phi_r23 += 4;
                goto loop_63;
            }
            fn_80160F48(M2C_FIELD(temp_r26_3, s32 *, 0), -1, lbl_80386070 + 0x40, lbl_80386070 + 0x44);
            temp_r0_13 = M2C_FIELD(lbl_80386070, u32 *, 0x40);
            if (temp_r0_13 != 0) {
                temp_r3_7 = fn_8015FFD4(temp_r0_13 * 0xC);
                M2C_FIELD(temp_r26_3, u32 *, 0x54) = temp_r3_7;
                if (temp_r3_7 == 0) {
                    if ((void *) lbl_80386070 != NULL) {
                        phi_r26 = 0U;
                        phi_r25 = M2C_FIELD(arg0, void **, 0x20);
loop_85:
                        if (phi_r26 < (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
                            temp_r0_14 = M2C_FIELD(phi_r25, u8 *, 0);
                            temp_r24 = M2C_FIELD(phi_r25, void **, 4);
                            switch ((s32) temp_r0_14) { /* switch 2; irregular */
                            case 11:                /* switch 2 */
                                temp_r3_8 = M2C_FIELD(temp_r24, u32 *, 0x54);
                                if (temp_r3_8 != 0U) {
                                    fn_80160030((s32) temp_r3_8);
                                }
                                temp_r3_9 = M2C_FIELD(temp_r24, u32 *, 0x58);
                                if (temp_r3_9 != 0U) {
                                    fn_80160030((s32) temp_r3_9);
                                }
                                phi_r27_3 = 0U;
                                phi_r23_2 = temp_r24;
loop_82:
                                if (phi_r27_3 < (u32) M2C_FIELD(temp_r24, u32 *, 0xC)) {
                                    temp_r3_10 = M2C_FIELD(phi_r23_2, u32 *, 0x10);
                                    if (temp_r3_10 != 0) {
                                        fn_80160B24(temp_r3_10);
                                    }
                                    phi_r27_3 += 1;
                                    phi_r23_2 += 4;
                                    goto loop_82;
                                }
                                /* fallthrough */
                            case 0:
    case 0:
    default:                /* switch 2 */
                            case 18:                /* switch 2 */
                                fn_80160B24(M2C_FIELD(temp_r24, u32 *, 0));
                                break;
                            }
                            phi_r26 += 1;
                            phi_r25 += 0x30;
                            goto loop_85;
                        }
                    }
                    return 3U;
                }
            }
            temp_r0_15 = M2C_FIELD(lbl_80386070, u32 *, 0x44);
            if (temp_r0_15 != 0) {
                temp_r3_11 = fn_8015FFD4(temp_r0_15 * 0xC);
                M2C_FIELD(temp_r26_3, u32 *, 0x58) = temp_r3_11;
                if (temp_r3_11 == 0) {
                    if ((void *) lbl_80386070 != NULL) {
                        phi_r26_2 = 0U;
                        phi_r25_2 = M2C_FIELD(arg0, void **, 0x20);
loop_108:
                        if (phi_r26_2 < (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
                            temp_r0_16 = M2C_FIELD(phi_r25_2, u8 *, 0);
                            temp_r24_2 = M2C_FIELD(phi_r25_2, void **, 4);
                            switch ((s32) temp_r0_16) { /* switch 3; irregular */
                            case 11:                /* switch 3 */
                                temp_r3_12 = M2C_FIELD(temp_r24_2, u32 *, 0x54);
                                if (temp_r3_12 != 0U) {
                                    fn_80160030((s32) temp_r3_12);
                                }
                                temp_r3_13 = M2C_FIELD(temp_r24_2, u32 *, 0x58);
                                if (temp_r3_13 != 0U) {
                                    fn_80160030((s32) temp_r3_13);
                                }
                                phi_r27_4 = 0U;
                                phi_r23_3 = temp_r24_2;
loop_105:
                                if (phi_r27_4 < (u32) M2C_FIELD(temp_r24_2, u32 *, 0xC)) {
                                    temp_r3_14 = M2C_FIELD(phi_r23_3, u32 *, 0x10);
                                    if (temp_r3_14 != 0) {
                                        fn_80160B24(temp_r3_14);
                                    }
                                    phi_r27_4 += 1;
                                    phi_r23_3 += 4;
                                    goto loop_105;
                                }
                                /* fallthrough */
                            case 0:
    case 0:
    default:                /* switch 3 */
                            case 18:                /* switch 3 */
                                fn_80160B24(M2C_FIELD(temp_r24_2, u32 *, 0));
                                break;
                            }
                            phi_r26_2 += 1;
                            phi_r25_2 += 0x30;
                            goto loop_108;
                        }
                    }
                    return 4U;
                }
            }
            goto block_163;
        }
        goto block_163;
    case 20:                                        /* switch 1 */
        temp_r22 = M2C_FIELD(phi_r27_2, void **, 4);
        temp_r0_17 = M2C_FIELD(temp_r22, u32 *, 4);
        if (temp_r0_17 != 0) {
            M2C_FIELD(temp_r22, u32 *, 4) = (u32) (temp_r0_17 + arg0);
        }
        temp_r3_15 = M2C_FIELD(temp_r22, s32 *, 0);
        if ((u32) temp_r3_15 != 0U) {
            fn_80160F48(temp_r3_15, -1, lbl_80386070 + 0x40, lbl_80386070 + 0x44);
            temp_r0_18 = M2C_FIELD(lbl_80386070, u32 *, 0x40);
            if (temp_r0_18 != 0) {
                temp_r3_16 = fn_8015FFD4(temp_r0_18 * 0xC);
                M2C_FIELD(temp_r22, u32 *, 0x54) = temp_r3_16;
                if (temp_r3_16 == 0) {
                    if ((void *) lbl_80386070 != NULL) {
                        phi_r26_3 = 0U;
                        phi_r25_3 = M2C_FIELD(arg0, void **, 0x20);
loop_134:
                        if (phi_r26_3 < (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
                            temp_r0_19 = M2C_FIELD(phi_r25_3, u8 *, 0);
                            temp_r24_3 = M2C_FIELD(phi_r25_3, void **, 4);
                            switch ((s32) temp_r0_19) { /* switch 4; irregular */
                            case 11:                /* switch 4 */
                                temp_r3_17 = M2C_FIELD(temp_r24_3, u32 *, 0x54);
                                if (temp_r3_17 != 0U) {
                                    fn_80160030((s32) temp_r3_17);
                                }
                                temp_r3_18 = M2C_FIELD(temp_r24_3, u32 *, 0x58);
                                if (temp_r3_18 != 0U) {
                                    fn_80160030((s32) temp_r3_18);
                                }
                                phi_r27_5 = 0U;
                                phi_r23_4 = temp_r24_3;
loop_131:
                                if (phi_r27_5 < (u32) M2C_FIELD(temp_r24_3, u32 *, 0xC)) {
                                    temp_r3_19 = M2C_FIELD(phi_r23_4, u32 *, 0x10);
                                    if (temp_r3_19 != 0) {
                                        fn_80160B24(temp_r3_19);
                                    }
                                    phi_r27_5 += 1;
                                    phi_r23_4 += 4;
                                    goto loop_131;
                                }
                                /* fallthrough */
                            case 0:
    case 0:
    default:                /* switch 4 */
                            case 18:                /* switch 4 */
                                fn_80160B24(M2C_FIELD(temp_r24_3, u32 *, 0));
                                break;
                            }
                            phi_r26_3 += 1;
                            phi_r25_3 += 0x30;
                            goto loop_134;
                        }
                    }
                    return 3U;
                }
            }
            temp_r0_20 = M2C_FIELD(lbl_80386070, u32 *, 0x44);
            if (temp_r0_20 != 0) {
                temp_r3_20 = fn_8015FFD4(temp_r0_20 * 0xC);
                M2C_FIELD(temp_r22, u32 *, 0x58) = temp_r3_20;
                if (temp_r3_20 == 0) {
                    if ((void *) lbl_80386070 != NULL) {
                        phi_r26_4 = 0U;
                        phi_r25_4 = M2C_FIELD(arg0, void **, 0x20);
loop_157:
                        if (phi_r26_4 < (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
                            temp_r0_21 = M2C_FIELD(phi_r25_4, u8 *, 0);
                            temp_r24_4 = M2C_FIELD(phi_r25_4, void **, 4);
                            switch ((s32) temp_r0_21) { /* switch 5; irregular */
                            case 11:                /* switch 5 */
                                temp_r3_21 = M2C_FIELD(temp_r24_4, u32 *, 0x54);
                                if (temp_r3_21 != 0U) {
                                    fn_80160030((s32) temp_r3_21);
                                }
                                temp_r3_22 = M2C_FIELD(temp_r24_4, u32 *, 0x58);
                                if (temp_r3_22 != 0U) {
                                    fn_80160030((s32) temp_r3_22);
                                }
                                phi_r27_6 = 0U;
                                phi_r23_5 = temp_r24_4;
loop_154:
                                if (phi_r27_6 < (u32) M2C_FIELD(temp_r24_4, u32 *, 0xC)) {
                                    temp_r3_23 = M2C_FIELD(phi_r23_5, u32 *, 0x10);
                                    if (temp_r3_23 != 0) {
                                        fn_80160B24(temp_r3_23);
                                    }
                                    phi_r27_6 += 1;
                                    phi_r23_5 += 4;
                                    goto loop_154;
                                }
                                /* fallthrough */
                            case 0:
    case 0:
    default:                /* switch 5 */
                            case 18:                /* switch 5 */
                                fn_80160B24(M2C_FIELD(temp_r24_4, u32 *, 0));
                                break;
                            }
                            phi_r26_4 += 1;
                            phi_r25_4 += 0x30;
                            goto loop_157;
                        }
                    }
                    return 4U;
                }
            }
            goto block_163;
        }
        goto block_163;
    case 17:                                        /* switch 1 */
        temp_r3_24 = M2C_FIELD(phi_r27_2, void **, 4);
        temp_r0_22 = M2C_FIELD(temp_r3_24, u32 *, 0x14);
        if (temp_r0_22 != 0U) {
            M2C_FIELD(temp_r3_24, u32 *, 0x14) = (u32) (temp_r0_22 + arg0);
        }
        goto block_163;
    case 2:                                         /* switch 1 */
        temp_r3_25 = M2C_FIELD(phi_r27_2, void **, 4);
        temp_r0_23 = M2C_FIELD(temp_r3_25, u32 *, 8);
        if (temp_r0_23 != 0U) {
            M2C_FIELD(temp_r3_25, u32 *, 8) = (u32) (temp_r0_23 + arg0);
        }
        goto block_163;
    }
}
