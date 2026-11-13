#include "types.h"

extern M2C_UNK fn_800C25B8();                       /* extern */
extern s32 fn_80126758();                           /* extern */
extern s32 fn_80126778();                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80254D24;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern s32 lbl_803854CC;
extern u8 lbl_80385C90;
extern u8 *lbl_80386118;
extern void *lbl_80386450;
extern const f32 lbl_80388FE8;
extern const f32 lbl_80388FF0;
extern const f32 lbl_80389014;
extern const f32 lbl_80389038;
extern f32 lbl_80389044;
extern const f32 lbl_80389054;
extern const f32 lbl_80389068;
extern f32 lbl_80389074;
extern f32 lbl_80389078;
extern const f32 lbl_803890C0;
extern f32 lbl_803890C4;
extern const f32 lbl_803890CC;
extern const f32 lbl_803890D0;

s32 fn_800B624C(void) {
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f1_15;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    s16 temp_r23_2;
    s32 temp_r0_12;
    s32 temp_r0_19;
    s32 temp_r23;
    s32 temp_r23_4;
    s32 temp_r3_19;
    s32 temp_r3_20;
    s32 temp_r3_21;
    s32 temp_r3_32;
    s32 temp_r4;
    s8 temp_r23_3;
    u16 temp_r0;
    u32 temp_ctr;
    u32 temp_ctr_10;
    u32 temp_ctr_11;
    u32 temp_ctr_12;
    u32 temp_ctr_13;
    u32 temp_ctr_14;
    u32 temp_ctr_2;
    u32 temp_ctr_3;
    u32 temp_ctr_4;
    u32 temp_ctr_5;
    u32 temp_ctr_6;
    u32 temp_ctr_7;
    u32 temp_ctr_8;
    u32 temp_ctr_9;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_13;
    u32 temp_r0_14;
    u32 temp_r0_15;
    u32 temp_r0_16;
    u32 temp_r0_17;
    u32 temp_r0_2;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r0_9;
    u32 temp_r25;
    u32 temp_r26;
    u8 temp_r0_18;
    u8 temp_r0_3;
    u8 temp_r28;
    u8 temp_r9;
    u8 temp_r9_2;
    void **temp_r8;
    void **temp_r8_2;
    void *temp_r3;
    void *temp_r3_10;
    void *temp_r3_11;
    void *temp_r3_12;
    void *temp_r3_13;
    void *temp_r3_14;
    void *temp_r3_15;
    void *temp_r3_16;
    void *temp_r3_17;
    void *temp_r3_18;
    void *temp_r3_22;
    void *temp_r3_23;
    void *temp_r3_24;
    void *temp_r3_25;
    void *temp_r3_26;
    void *temp_r3_27;
    void *temp_r3_28;
    void *temp_r3_29;
    void *temp_r3_2;
    void *temp_r3_30;
    void *temp_r3_31;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_8;
    void *temp_r3_9;
    s32 phi_r24;
    M2C_UNK *phi_r31;
    s32 phi_r0;
    s32 phi_r5;
    u8 *phi_r7;
    u8 *phi_r3;
    u32 phi_ctr;
    void *phi_r3_2;
    s32 phi_r5_2;
    u8 *phi_r6;
    u8 *phi_r3_3;
    u32 phi_ctr_2;
    void *phi_r3_4;
    s32 phi_r4;
    u8 *phi_r7_2;
    u8 *phi_r3_5;
    u32 phi_ctr_3;
    void *phi_r3_6;
    s32 phi_r5_3;
    u8 *phi_r7_3;
    u8 *phi_r3_7;
    u32 phi_ctr_4;
    void *phi_r3_8;
    s32 phi_r23;
    s32 phi_r3_9;
    s32 phi_r5_4;
    u8 *phi_r7_4;
    u8 *phi_r3_10;
    u32 phi_ctr_5;
    void *phi_r3_11;
    s32 phi_r5_5;
    u8 *phi_r7_5;
    u8 *phi_r3_12;
    u32 phi_ctr_6;
    void *phi_r3_13;
    s32 phi_r5_6;
    u8 *phi_r7_6;
    u8 *phi_r3_14;
    u32 phi_ctr_7;
    void *phi_r3_15;
    s32 phi_r5_7;
    u8 *phi_r7_7;
    u8 *phi_r3_16;
    u32 phi_ctr_8;
    void *phi_r3_17;
    s32 phi_r27;
    s32 phi_r5_8;
    u8 *phi_r7_8;
    u8 *phi_r3_18;
    u32 phi_ctr_9;
    void *phi_r3_19;
    s32 phi_r5_9;
    u8 *phi_r7_9;
    u8 *phi_r3_20;
    u32 phi_ctr_10;
    void *phi_r3_21;
    s32 phi_r5_10;
    u8 *phi_r7_10;
    u8 *phi_r3_22;
    u32 phi_ctr_11;
    void *phi_r3_23;
    s32 phi_r5_11;
    u8 *phi_r7_11;
    u8 *phi_r3_24;
    u32 phi_ctr_12;
    void *phi_r3_25;
    s32 phi_r5_12;
    u8 *phi_r6_2;
    u8 *phi_r3_26;
    u32 phi_ctr_13;
    void *phi_r3_27;
    s32 phi_r4_2;
    u8 *phi_r7_12;
    u8 *phi_r3_28;
    u32 phi_ctr_14;
    void *phi_r3_29;
    u8 phi_r23_2;
    void **phi_r4_3;
    void **phi_r4_4;
    void **phi_r8;
    void **phi_r4_5;
    void **phi_r4_6;
    void **phi_r4_7;
    void **phi_r4_8;
    void **phi_r4_9;
    void **phi_r4_10;
    void **phi_r4_11;
    void **phi_r4_12;
    void **phi_r4_13;
    void **phi_r4_14;
    void **phi_r8_2;

    u32 saved_reg_r27;
    temp_r26 = fn_8001DBB8(0U);
    temp_r28 = fn_80126D64();
    phi_r27 = saved_reg_r27;
    if (temp_r26 == 0) {
        return 0;
    }
    if ((s16) M2C_FIELD(temp_r26, s16 *, 0xDE) <= 0) {
        return 0;
    }
    temp_r25 = temp_r28 & 0xF;
    phi_r24 = 0;
    phi_r31 = &lbl_80254D24;
loop_455:
    if (phi_r24 < (s32) lbl_803854CC) {
        if (((u8) M2C_FIELD(phi_r31, u8 *, 0xD) != 0) || (M2C_FIELD(phi_r31, f32 *, 0x18) > lbl_80388FE8)) {
            phi_r0 = 1;
        } else {
            phi_r0 = 0;
        }
        if (phi_r0 == 0) {
            temp_r0 = M2C_FIELD(phi_r31, u16 *, 4);
            switch ((s32) temp_r0) {                /* switch 1; irregular */
            case 0x4A2:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                    if (temp_f1 < lbl_80388FE8) {
                        M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1 > lbl_80388FF0) {
                        fn_800C25B8(0x4A2);
                    }
                }
                break;
            case 0x4A3:                             /* switch 1 */
                phi_r5_3 = 0;
                phi_r7_3 = lbl_80386118;
                phi_r4_5 = (void **) (lbl_80386118 + 0x40);
loop_85:
                if (phi_r5_3 >= (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                    phi_r3_8 = NULL;
                } else {
                    temp_r0_2 = M2C_FIELD(phi_r7_3, u32 *, 0x58);
                    temp_r3 = *phi_r4_5;
                    phi_r3_7 = temp_r3;
                    phi_ctr_4 = temp_r0_2;
                    phi_r3_8 = temp_r3;
                    if (temp_r0_2 > 0U) {
loop_81:
                        if ((s32) M2C_FIELD(phi_r3_7, u16 *, 4) == 0x4A2) {

                        } else {
                            temp_r3_2 = phi_r3_7 + 0x20;
                            temp_ctr = phi_ctr_4 - 1;
                            phi_r3_7 = temp_r3_2;
                            phi_ctr_4 = temp_ctr;
                            phi_r3_8 = temp_r3_2;
                            if (temp_ctr == 0U) {
                                goto block_84;
                            }
                            goto loop_81;
                        }
                    } else {
block_84:
                        phi_r5_3 += 1;
                        phi_r7_3 += 4;
                        phi_r4_5 += 4;
                        goto loop_85;
                    }
                }
                if ((u8) M2C_FIELD(phi_r3_8, u8 *, 0xD) == 5) {
                    fn_800C25B8(0x4A3);
                }
                break;
            case 0x4AD:                             /* switch 1 */
                temp_f1_2 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                if (temp_f1_2 < lbl_80388FE8) {
                    if (M2C_FIELD(lbl_80386118, f32 *, 0x6C) > lbl_80389014) {
                        temp_r23 = fn_80015AB8(0) % 20;
                        phi_r23_2 = (u8) temp_r23;
                        if (temp_r23 == (s32) M2C_FIELD(phi_r31, u8 *, 0xF)) {
                            phi_r23_2 = (temp_r23 + 1) % 20;
                        }
                        switch (phi_r23_2) {        /* switch 2 */
                        default:                    /* switch 2 */
                            fn_800C25B8(0x4AD);
                            break;
                        case 1:                     /* switch 2 */
                            fn_800C25B8(0x4AE);
                            break;
                        case 2:                     /* switch 2 */
                            fn_800C25B8(0x4AF);
                            break;
                        case 3:                     /* switch 2 */
                            fn_800C25B8(0x4B0);
                            break;
                        case 4:                     /* switch 2 */
                            fn_800C25B8(0x4B1);
                            break;
                        case 5:                     /* switch 2 */
                            fn_800C25B8(0x4B2);
                            break;
                        case 6:                     /* switch 2 */
                            fn_800C25B8(0x4B3);
                            break;
                        case 7:                     /* switch 2 */
                            fn_800C25B8(0x4B4);
                            break;
                        case 8:                     /* switch 2 */
                            fn_800C25B8(0x49A);
                            break;
                        case 9:                     /* switch 2 */
                            fn_800C25B8(0x49B);
                            break;
                        case 10:                    /* switch 2 */
                            fn_800C25B8(0x49C);
                            break;
                        case 11:                    /* switch 2 */
                            fn_800C25B8(0x49D);
                            break;
                        case 12:                    /* switch 2 */
                            fn_800C25B8(0x49E);
                            break;
                        case 13:                    /* switch 2 */
                            fn_800C25B8(0x49F);
                            break;
                        case 14:                    /* switch 2 */
                            fn_800C25B8(0x494);
                            break;
                        case 15:                    /* switch 2 */
                            fn_800C25B8(0x495);
                            break;
                        case 16:                    /* switch 2 */
                            fn_800C25B8(0x496);
                            break;
                        case 17:                    /* switch 2 */
                            fn_800C25B8(0x497);
                            break;
                        case 18:                    /* switch 2 */
                            fn_800C25B8(0x498);
                            break;
                        case 19:                    /* switch 2 */
                            fn_800C25B8(0x499);
                            break;
                        }
                        M2C_FIELD(phi_r31, u8 *, 0xF) = phi_r23_2;
                        M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    }
                } else if (temp_f1_2 > lbl_803890C4) {
                    M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                }
                break;
            case 0x4B5:                             /* switch 1 */
                if ((temp_r28 == 0x21) && ((u8) M2C_FIELD(phi_r31, u8 *, 0xF) == 0)) {
                    fn_800C25B8(0x4B5);
                    M2C_FIELD(phi_r31, u8 *, 0xF) = 1U;
                }
                break;
            case 0x4B8:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_r0_3 = M2C_FIELD(phi_r31, u8 *, 0xF);
                    switch ((s32) temp_r0_3) {      /* switch 3; irregular */
                    case 4:                         /* switch 3 */
                        break;
                    case 0:                         /* switch 3 */
                        if (temp_r25 == 1) {
                            temp_f1_3 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                            if (temp_f1_3 < lbl_80388FE8) {
                                M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            } else if (temp_f1_3 > lbl_80389068) {
                                fn_800C25B8(0x4B8);
                                M2C_FIELD(phi_r31, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r31, u8 *, 0xF) + 1);
                                M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                            }
                        }
                        break;
                    case 1:                         /* switch 3 */
                        if (temp_r25 == 2) {
                            fn_800C25B8(0x4B8);
                            M2C_FIELD(phi_r31, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r31, u8 *, 0xF) + 1);
                        }
                        break;
                    case 2:                         /* switch 3 */
                        if (temp_r25 == 3) {
                            fn_800C25B8(0x4B5);
                            M2C_FIELD(phi_r31, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r31, u8 *, 0xF) + 1);
                            M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                        break;
                    case 3:                         /* switch 3 */
                        temp_f1_4 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                        if (temp_f1_4 < lbl_80388FE8) {
                            M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        } else if (temp_f1_4 > lbl_803890CC) {
                            fn_800C25B8(0x4B5);
                            M2C_FIELD(phi_r31, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r31, u8 *, 0xF) + 1);
                            M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                        }
                        break;
                    }
                }
                break;
            case 0x4DA:                             /* switch 1 */
                phi_r5_8 = 0;
                phi_r7_8 = lbl_80386118;
                phi_r4_10 = (void **) (lbl_80386118 + 0x40);
loop_149:
                if (phi_r5_8 >= (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                    phi_r3_19 = NULL;
                } else {
                    temp_r0_4 = M2C_FIELD(phi_r7_8, u32 *, 0x58);
                    temp_r3_3 = *phi_r4_10;
                    phi_r3_18 = temp_r3_3;
                    phi_ctr_9 = temp_r0_4;
                    phi_r3_19 = temp_r3_3;
                    if (temp_r0_4 > 0U) {
loop_145:
                        if ((s32) M2C_FIELD(phi_r3_18, u16 *, 4) == 0x4B5) {

                        } else {
                            temp_r3_4 = phi_r3_18 + 0x20;
                            temp_ctr_2 = phi_ctr_9 - 1;
                            phi_r3_18 = temp_r3_4;
                            phi_ctr_9 = temp_ctr_2;
                            phi_r3_19 = temp_r3_4;
                            if (temp_ctr_2 == 0U) {
                                goto block_148;
                            }
                            goto loop_145;
                        }
                    } else {
block_148:
                        phi_r5_8 += 1;
                        phi_r7_8 += 4;
                        phi_r4_10 += 4;
                        goto loop_149;
                    }
                }
                if (((u8) M2C_FIELD(phi_r3_19, u8 *, 0xD) == 4) && (temp_r28 == 0x23) && (M2C_FIELD(phi_r31, f32 *, 0x1C) < lbl_80388FE8)) {
                    M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                }
                if (M2C_FIELD(phi_r31, f32 *, 0x1C) > lbl_80389014) {
                    fn_800C25B8(0x4DA);
                }
                break;
            case 0x116:                             /* switch 1 */
                if ((temp_r28 == 0x23) && ((u8) lbl_80385C90 != 0)) {
                    temp_f1_5 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                    if (temp_f1_5 < lbl_80388FE8) {
                        M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_5 > lbl_803890D0) {
                        fn_800C25B8(0x116);
                    }
                }
                break;
            case 0x4B6:                             /* switch 1 */
                phi_r5_4 = 0;
                phi_r7_4 = lbl_80386118;
                phi_r4_6 = (void **) (lbl_80386118 + 0x40);
loop_169:
                if (phi_r5_4 >= (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                    phi_r3_11 = NULL;
                } else {
                    temp_r0_5 = M2C_FIELD(phi_r7_4, u32 *, 0x58);
                    temp_r3_5 = *phi_r4_6;
                    phi_r3_10 = temp_r3_5;
                    phi_ctr_5 = temp_r0_5;
                    phi_r3_11 = temp_r3_5;
                    if (temp_r0_5 > 0U) {
loop_165:
                        if ((s32) M2C_FIELD(phi_r3_10, u16 *, 4) == 0x4B5) {

                        } else {
                            temp_r3_6 = phi_r3_10 + 0x20;
                            temp_ctr_3 = phi_ctr_5 - 1;
                            phi_r3_10 = temp_r3_6;
                            phi_ctr_5 = temp_ctr_3;
                            phi_r3_11 = temp_r3_6;
                            if (temp_ctr_3 == 0U) {
                                goto block_168;
                            }
                            goto loop_165;
                        }
                    } else {
block_168:
                        phi_r5_4 += 1;
                        phi_r7_4 += 4;
                        phi_r4_6 += 4;
                        goto loop_169;
                    }
                }
                if ((u8) M2C_FIELD(phi_r3_11, u8 *, 0xD) == 4) {
                    fn_800C25B8(0x4B6);
                }
                break;
            case 0x4B7:                             /* switch 1 */
                phi_r5_6 = 0;
                phi_r7_6 = lbl_80386118;
                phi_r4_8 = (void **) (lbl_80386118 + 0x40);
loop_179:
                if (phi_r5_6 >= (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                    phi_r3_15 = NULL;
                } else {
                    temp_r0_6 = M2C_FIELD(phi_r7_6, u32 *, 0x58);
                    temp_r3_7 = *phi_r4_8;
                    phi_r3_14 = temp_r3_7;
                    phi_ctr_7 = temp_r0_6;
                    phi_r3_15 = temp_r3_7;
                    if (temp_r0_6 > 0U) {
loop_175:
                        if ((s32) M2C_FIELD(phi_r3_14, u16 *, 4) == 0x4B6) {

                        } else {
                            temp_r3_8 = phi_r3_14 + 0x20;
                            temp_ctr_4 = phi_ctr_7 - 1;
                            phi_r3_14 = temp_r3_8;
                            phi_ctr_7 = temp_ctr_4;
                            phi_r3_15 = temp_r3_8;
                            if (temp_ctr_4 == 0U) {
                                goto block_178;
                            }
                            goto loop_175;
                        }
                    } else {
block_178:
                        phi_r5_6 += 1;
                        phi_r7_6 += 4;
                        phi_r4_8 += 4;
                        goto loop_179;
                    }
                }
                if ((u8) M2C_FIELD(phi_r3_15, u8 *, 0xD) == 4) {
                    fn_800C25B8(0x4B7);
                }
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) && ((u8) M2C_FIELD(phi_r31, u8 *, 0xF) == 0)) {
                    temp_f1_6 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                    if (temp_f1_6 < lbl_80388FE8) {
                        M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_6 > lbl_80389068) {
                        fn_800C25B8(0x4B7);
                        M2C_FIELD(phi_r31, u8 *, 0xF) = 1U;
                    }
                }
                break;
            case 0x4D5:                             /* switch 1 */
                temp_r8 = (void **) (lbl_80386118 + 0x40);
                temp_r9 = M2C_FIELD(lbl_80386118, u8 *, 0x68);
                phi_r5_12 = 0;
                phi_r6_2 = lbl_80386118;
                phi_r7_12 = lbl_80386118;
                phi_r4_14 = temp_r8;
                phi_r8_2 = temp_r8;
loop_195:
                if (phi_r5_12 >= (s32) temp_r9) {
                    phi_r3_27 = NULL;
                } else {
                    temp_r0_7 = M2C_FIELD(phi_r6_2, u32 *, 0x58);
                    temp_r3_9 = *phi_r4_14;
                    phi_r3_26 = temp_r3_9;
                    phi_ctr_13 = temp_r0_7;
                    phi_r3_27 = temp_r3_9;
                    if (temp_r0_7 > 0U) {
loop_191:
                        if ((s32) M2C_FIELD(phi_r3_26, u16 *, 4) == 0x4B8) {

                        } else {
                            temp_r3_10 = phi_r3_26 + 0x20;
                            temp_ctr_5 = phi_ctr_13 - 1;
                            phi_r3_26 = temp_r3_10;
                            phi_ctr_13 = temp_ctr_5;
                            phi_r3_27 = temp_r3_10;
                            if (temp_ctr_5 == 0U) {
                                goto block_194;
                            }
                            goto loop_191;
                        }
                    } else {
block_194:
                        phi_r5_12 += 1;
                        phi_r6_2 += 4;
                        phi_r4_14 += 4;
                        goto loop_195;
                    }
                }
                if ((u8) M2C_FIELD(phi_r3_27, u8 *, 0xD) == 4) {
                    phi_r4_2 = 0;
loop_204:
                    if (phi_r4_2 >= (s32) temp_r9) {
                        phi_r3_29 = NULL;
                    } else {
                        temp_r0_8 = M2C_FIELD(phi_r7_12, u32 *, 0x58);
                        temp_r3_11 = *phi_r8_2;
                        phi_r3_28 = temp_r3_11;
                        phi_ctr_14 = temp_r0_8;
                        phi_r3_29 = temp_r3_11;
                        if (temp_r0_8 > 0U) {
loop_200:
                            if ((s32) M2C_FIELD(phi_r3_28, u16 *, 4) == 0x4B6) {

                            } else {
                                temp_r3_12 = phi_r3_28 + 0x20;
                                temp_ctr_6 = phi_ctr_14 - 1;
                                phi_r3_28 = temp_r3_12;
                                phi_ctr_14 = temp_ctr_6;
                                phi_r3_29 = temp_r3_12;
                                if (temp_ctr_6 == 0U) {
                                    goto block_203;
                                }
                                goto loop_200;
                            }
                        } else {
block_203:
                            phi_r4_2 += 1;
                            phi_r7_12 += 4;
                            phi_r8_2 += 4;
                            goto loop_204;
                        }
                    }
                    if ((u8) M2C_FIELD(phi_r3_29, u8 *, 0xF) == 1) {
                        fn_800C25B8(0x4D5);
                    }
                }
                break;
            case 0x4B9:                             /* switch 1 */
                phi_r5_5 = 0;
                phi_r7_5 = lbl_80386118;
                phi_r4_7 = (void **) (lbl_80386118 + 0x40);
loop_214:
                if (phi_r5_5 >= (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                    phi_r3_13 = NULL;
                } else {
                    temp_r0_9 = M2C_FIELD(phi_r7_5, u32 *, 0x58);
                    temp_r3_13 = *phi_r4_7;
                    phi_r3_12 = temp_r3_13;
                    phi_ctr_6 = temp_r0_9;
                    phi_r3_13 = temp_r3_13;
                    if (temp_r0_9 > 0U) {
loop_210:
                        if ((s32) M2C_FIELD(phi_r3_12, u16 *, 4) == 0x4D5) {

                        } else {
                            temp_r3_14 = phi_r3_12 + 0x20;
                            temp_ctr_7 = phi_ctr_6 - 1;
                            phi_r3_12 = temp_r3_14;
                            phi_ctr_6 = temp_ctr_7;
                            phi_r3_13 = temp_r3_14;
                            if (temp_ctr_7 == 0U) {
                                goto block_213;
                            }
                            goto loop_210;
                        }
                    } else {
block_213:
                        phi_r5_5 += 1;
                        phi_r7_5 += 4;
                        phi_r4_7 += 4;
                        goto loop_214;
                    }
                }
                if ((u8) M2C_FIELD(phi_r3_13, u8 *, 0xD) == 5) {
                    fn_800C25B8(0x4B9);
                }
                break;
            case 0x47F:                             /* switch 1 */
                temp_r8_2 = (void **) (lbl_80386118 + 0x40);
                temp_r9_2 = M2C_FIELD(lbl_80386118, u8 *, 0x68);
                phi_r5_2 = 0;
                phi_r6 = lbl_80386118;
                phi_r7_2 = lbl_80386118;
                phi_r4_4 = temp_r8_2;
                phi_r8 = temp_r8_2;
loop_224:
                if (phi_r5_2 >= (s32) temp_r9_2) {
                    phi_r3_4 = NULL;
                } else {
                    temp_r0_10 = M2C_FIELD(phi_r6, u32 *, 0x58);
                    temp_r3_15 = *phi_r4_4;
                    phi_r3_3 = temp_r3_15;
                    phi_ctr_2 = temp_r0_10;
                    phi_r3_4 = temp_r3_15;
                    if (temp_r0_10 > 0U) {
loop_220:
                        if ((s32) M2C_FIELD(phi_r3_3, u16 *, 4) == 0x4B8) {

                        } else {
                            temp_r3_16 = phi_r3_3 + 0x20;
                            temp_ctr_8 = phi_ctr_2 - 1;
                            phi_r3_3 = temp_r3_16;
                            phi_ctr_2 = temp_ctr_8;
                            phi_r3_4 = temp_r3_16;
                            if (temp_ctr_8 == 0U) {
                                goto block_223;
                            }
                            goto loop_220;
                        }
                    } else {
block_223:
                        phi_r5_2 += 1;
                        phi_r6 += 4;
                        phi_r4_4 += 4;
                        goto loop_224;
                    }
                }
                if ((u8) M2C_FIELD(phi_r3_4, u8 *, 0xD) == 4) {
                    phi_r4 = 0;
loop_233:
                    if (phi_r4 >= (s32) temp_r9_2) {
                        phi_r3_6 = NULL;
                    } else {
                        temp_r0_11 = M2C_FIELD(phi_r7_2, u32 *, 0x58);
                        temp_r3_17 = *phi_r8;
                        phi_r3_5 = temp_r3_17;
                        phi_ctr_3 = temp_r0_11;
                        phi_r3_6 = temp_r3_17;
                        if (temp_r0_11 > 0U) {
loop_229:
                            if ((s32) M2C_FIELD(phi_r3_5, u16 *, 4) == 0x4B6) {

                            } else {
                                temp_r3_18 = phi_r3_5 + 0x20;
                                temp_ctr_9 = phi_ctr_3 - 1;
                                phi_r3_5 = temp_r3_18;
                                phi_ctr_3 = temp_ctr_9;
                                phi_r3_6 = temp_r3_18;
                                if (temp_ctr_9 == 0U) {
                                    goto block_232;
                                }
                                goto loop_229;
                            }
                        } else {
block_232:
                            phi_r4 += 1;
                            phi_r7_2 += 4;
                            phi_r8 += 4;
                            goto loop_233;
                        }
                    }
                    if ((u8) M2C_FIELD(phi_r3_6, u8 *, 0xF) == 4) {
                        fn_800C25B8(0x47F);
                    }
                }
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    temp_f1_7 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                    if (temp_f1_7 < lbl_80388FE8) {
                        M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_7 > lbl_80389074) {
                        fn_800C25B8(0x47F);
                    }
                }
                break;
            case 0x4D2:                             /* switch 1 */
                switch ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141)) { /* switch 4; irregular */
                case 2:                             /* switch 4 */
                    temp_r3_19 = fn_80126E1C(0x71);
                    phi_r27 = temp_r3_19;
                    phi_r27 = temp_r3_19;
                default:                            /* switch 4 */
block_247:
                    temp_f1_8 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                    if (temp_f1_8 < lbl_80388FE8) {
                        if (phi_r27 >= 0) {
                            phi_r27 = (s32) (phi_r27 & 0xFF);
                            if ((s32) M2C_FIELD(phi_r31, u16 *, 0x10) != (s32) (u8) phi_r27) {
                                if (fn_80126DB0() != 0) {
                                    temp_r0_12 = fn_80015AB8(0) % 3;
                                    switch (temp_r0_12) { /* switch 5; irregular */
                                    default:        /* switch 5 */
                                        fn_800C25B8(0x4D2);
                                        break;
                                    case 1:         /* switch 5 */
                                        fn_800C25B8(0x4D3);
                                        break;
                                    case 2:         /* switch 5 */
                                        fn_800C25B8(0x4D4);
                                        break;
                                    }
                                }
                                M2C_FIELD(phi_r31, u16 *, 0x10) = (u16) (u8) phi_r27;
                                M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                        }
                    } else if (temp_f1_8 > lbl_80389078) {
                        M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                    break;
                case 3:                             /* switch 4 */
                    temp_r3_20 = fn_80126E1C(0x72);
                    phi_r27 = temp_r3_20;
                    phi_r27 = temp_r3_20;
                    goto block_247;
                }
                break;
            case 0x48C:                             /* switch 1 */
                if (temp_r28 == 0x23) {
                    temp_r4 = -((lbl_80385C90 == 0) & 1);
                    if (((s32) (temp_r4 + 3) == fn_80126778(0x71, temp_r4)) && (fn_8001CFEC() == 0)) {
                        fn_800C25B8(0x48C);
                    }
                }
                break;
            case 0x4BA:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) && ((u8) M2C_FIELD(phi_r31, u8 *, 0xF) == 0) && (M2C_FIELD(&lbl_802A2D20, s16 *, 0xD0) & 2)) {
                    if (fn_80126D80() == 1) {
                        fn_800C25B8(0x4BA);
                    } else {
                        fn_800C25B8(0x21);
                    }
                    M2C_FIELD(phi_r31, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r31, u8 *, 0xF) + 1);
                }
                break;
            case 0x4D0:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) && ((temp_r3_21 = fn_80126D80(), ((temp_r3_21 == 7) != 0)) || (temp_r3_21 == 6))) {
                    fn_800C25B8(0x4D0);
                }
                break;
            case 0x4C3:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) && ((u8) M2C_FIELD(phi_r31, u8 *, 0xF) == 0) && (M2C_FIELD(&lbl_802A2D20, s16 *, 0xD0) & 4)) {
                    if (fn_80126D80() == 5) {
                        fn_800C25B8(0x4C3);
                    } else {
                        fn_800C25B8(0x3D0);
                    }
                    M2C_FIELD(phi_r31, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r31, u8 *, 0xF) + 1);
                }
                break;
            case 0x4D1:                             /* switch 1 */
                phi_r5_7 = 0;
                phi_r7_7 = lbl_80386118;
                phi_r4_9 = (void **) (lbl_80386118 + 0x40);
loop_290:
                if (phi_r5_7 >= (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                    phi_r3_17 = NULL;
                } else {
                    temp_r0_13 = M2C_FIELD(phi_r7_7, u32 *, 0x58);
                    temp_r3_22 = *phi_r4_9;
                    phi_r3_16 = temp_r3_22;
                    phi_ctr_8 = temp_r0_13;
                    phi_r3_17 = temp_r3_22;
                    if (temp_r0_13 > 0U) {
loop_286:
                        if ((s32) M2C_FIELD(phi_r3_16, u16 *, 4) == 0x4C3) {

                        } else {
                            temp_r3_23 = phi_r3_16 + 0x20;
                            temp_ctr_10 = phi_ctr_8 - 1;
                            phi_r3_16 = temp_r3_23;
                            phi_ctr_8 = temp_ctr_10;
                            phi_r3_17 = temp_r3_23;
                            if (temp_ctr_10 == 0U) {
                                goto block_289;
                            }
                            goto loop_286;
                        }
                    } else {
block_289:
                        phi_r5_7 += 1;
                        phi_r7_7 += 4;
                        phi_r4_9 += 4;
                        goto loop_290;
                    }
                }
                if ((u8) M2C_FIELD(phi_r3_17, u8 *, 0xD) == 4) {
                    fn_800C25B8(0x4D1);
                }
                break;
            case 0x4D6:                             /* switch 1 */
                if (temp_r28 == 0x23) {
                    temp_f1_9 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                    temp_r23_2 = M2C_FIELD(temp_r26, s16 *, 0xDE);
                    if (temp_f1_9 < lbl_80388FE8) {
                        if (((s32) M2C_FIELD(phi_r31, u16 *, 0x10) != temp_r23_2) && ((u8) M2C_FIELD(phi_r31, u8 *, 0xF) == 0) && ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) == 0x63)) {
                            if (fn_80015AB8(0) & 1) {
                                fn_800C25B8(0x4D6);
                            } else {
                                fn_800C25B8(0x4D7);
                            }
                            M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            M2C_FIELD(phi_r31, u8 *, 0xF) = 1U;
                        }
                        if ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) != 0x63) {
                            M2C_FIELD(phi_r31, u8 *, 0xF) = 0U;
                        }
                        M2C_FIELD(phi_r31, u16 *, 0x10) = (u16) temp_r23_2;
                    } else if (temp_f1_9 > lbl_803890C4) {
                        M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x4E4:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) && (fn_80126758(0x72) > 0)) {
                    fn_800C25B8(0x4E4);
                }
                break;
            case 0x4E5:                             /* switch 1 */
                phi_r5_11 = 0;
                phi_r7_11 = lbl_80386118;
                phi_r4_13 = (void **) (lbl_80386118 + 0x40);
loop_317:
                if (phi_r5_11 >= (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                    phi_r3_25 = NULL;
                } else {
                    temp_r0_14 = M2C_FIELD(phi_r7_11, u32 *, 0x58);
                    temp_r3_24 = *phi_r4_13;
                    phi_r3_24 = temp_r3_24;
                    phi_ctr_12 = temp_r0_14;
                    phi_r3_25 = temp_r3_24;
                    if (temp_r0_14 > 0U) {
loop_313:
                        if ((s32) M2C_FIELD(phi_r3_24, u16 *, 4) == 0x4E4) {

                        } else {
                            temp_r3_25 = phi_r3_24 + 0x20;
                            temp_ctr_11 = phi_ctr_12 - 1;
                            phi_r3_24 = temp_r3_25;
                            phi_ctr_12 = temp_ctr_11;
                            phi_r3_25 = temp_r3_25;
                            if (temp_ctr_11 == 0U) {
                                goto block_316;
                            }
                            goto loop_313;
                        }
                    } else {
block_316:
                        phi_r5_11 += 1;
                        phi_r7_11 += 4;
                        phi_r4_13 += 4;
                        goto loop_317;
                    }
                }
                if ((u8) M2C_FIELD(phi_r3_25, u8 *, 0xD) == 5) {
                    fn_800C25B8(0x4E5);
                }
                break;
            case 0x4E6:                             /* switch 1 */
                phi_r5_10 = 0;
                phi_r7_10 = lbl_80386118;
                phi_r4_12 = (void **) (lbl_80386118 + 0x40);
loop_327:
                if (phi_r5_10 >= (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                    phi_r3_23 = NULL;
                } else {
                    temp_r0_15 = M2C_FIELD(phi_r7_10, u32 *, 0x58);
                    temp_r3_26 = *phi_r4_12;
                    phi_r3_22 = temp_r3_26;
                    phi_ctr_11 = temp_r0_15;
                    phi_r3_23 = temp_r3_26;
                    if (temp_r0_15 > 0U) {
loop_323:
                        if ((s32) M2C_FIELD(phi_r3_22, u16 *, 4) == 0x4E5) {

                        } else {
                            temp_r3_27 = phi_r3_22 + 0x20;
                            temp_ctr_12 = phi_ctr_11 - 1;
                            phi_r3_22 = temp_r3_27;
                            phi_ctr_11 = temp_ctr_12;
                            phi_r3_23 = temp_r3_27;
                            if (temp_ctr_12 == 0U) {
                                goto block_326;
                            }
                            goto loop_323;
                        }
                    } else {
block_326:
                        phi_r5_10 += 1;
                        phi_r7_10 += 4;
                        phi_r4_12 += 4;
                        goto loop_327;
                    }
                }
                if ((u8) M2C_FIELD(phi_r3_23, u8 *, 0xD) == 5) {
                    fn_800C25B8(0x4E6);
                }
                break;
            case 0x4DD:                             /* switch 1 */
                phi_r5_9 = 0;
                phi_r7_9 = lbl_80386118;
                phi_r4_11 = (void **) (lbl_80386118 + 0x40);
loop_337:
                if (phi_r5_9 >= (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                    phi_r3_21 = NULL;
                } else {
                    temp_r0_16 = M2C_FIELD(phi_r7_9, u32 *, 0x58);
                    temp_r3_28 = *phi_r4_11;
                    phi_r3_20 = temp_r3_28;
                    phi_ctr_10 = temp_r0_16;
                    phi_r3_21 = temp_r3_28;
                    if (temp_r0_16 > 0U) {
loop_333:
                        if ((s32) M2C_FIELD(phi_r3_20, u16 *, 4) == 0x4E6) {

                        } else {
                            temp_r3_29 = phi_r3_20 + 0x20;
                            temp_ctr_13 = phi_ctr_10 - 1;
                            phi_r3_20 = temp_r3_29;
                            phi_ctr_10 = temp_ctr_13;
                            phi_r3_21 = temp_r3_29;
                            if (temp_ctr_13 == 0U) {
                                goto block_336;
                            }
                            goto loop_333;
                        }
                    } else {
block_336:
                        phi_r5_9 += 1;
                        phi_r7_9 += 4;
                        phi_r4_11 += 4;
                        goto loop_337;
                    }
                }
                if ((u8) M2C_FIELD(phi_r3_21, u8 *, 0xD) == 5) {
                    fn_800C25B8(0x4DD);
                }
                break;
            case 0x49A:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    temp_f1_10 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                    if (temp_f1_10 < lbl_80388FE8) {
                        M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_10 > lbl_80389078) {
                        fn_800C25B8(0x49A);
                    }
                }
                break;
            case 0x4E2:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    temp_f1_11 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                    if (temp_f1_11 < lbl_80388FE8) {
                        M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_11 > lbl_803890C0) {
                        fn_800C25B8(0x4E2);
                    }
                }
                break;
            case 0x15:                              /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) && ((u8) M2C_FIELD(phi_r31, u8 *, 0xF) == 0)) {
                    temp_f1_12 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                    if (temp_f1_12 < lbl_80388FE8) {
                        M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_12 > lbl_80389044) {
                        fn_800C25B8(0x15);
                        M2C_FIELD(phi_r31, u8 *, 0xF) = 0U;
                    }
                }
                break;
            case 0x4DC:                             /* switch 1 */
                if (((void *) lbl_80386450 != NULL) && ((s8) M2C_FIELD(lbl_80386450, u8 *, 0x711) != 0)) {
                    fn_800C25B8(0x4DC);
                }
                break;
            case 0x54:                              /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) && ((s32) ((s32) (M2C_FIELD(&lbl_802A2D20, s16 *, 0xCC) * 0x64) / (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0xCE)) <= 0x19)) {
                    fn_800C25B8(0x54);
                }
                break;
            case 0x31:                              /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) <= 2U) {
                    temp_f1_13 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                    if (temp_f1_13 < lbl_80388FE8) {
                        temp_r23_3 = (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x44);
                        if (temp_r23_3 > (s32) M2C_FIELD(phi_r31, u8 *, 0xF)) {
                            if ((s32) (fn_80015AB8(0) % 100) < 0x1E) {
                                fn_800C25B8(0x31);
                            }
                            M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                        M2C_FIELD(phi_r31, u8 *, 0xF) = (u8) temp_r23_3;
                    } else if (temp_f1_13 > lbl_803890C4) {
                        M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x162:                             /* switch 1 */
                phi_r5 = 0;
                phi_r7 = lbl_80386118;
                phi_r4_3 = (void **) (lbl_80386118 + 0x40);
loop_378:
                if (phi_r5 >= (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                    phi_r3_2 = NULL;
                } else {
                    temp_r0_17 = M2C_FIELD(phi_r7, u32 *, 0x58);
                    temp_r3_30 = *phi_r4_3;
                    phi_r3 = temp_r3_30;
                    phi_ctr = temp_r0_17;
                    phi_r3_2 = temp_r3_30;
                    if (temp_r0_17 > 0U) {
loop_374:
                        if ((s32) M2C_FIELD(phi_r3, u16 *, 4) == 0x31) {

                        } else {
                            temp_r3_31 = phi_r3 + 0x20;
                            temp_ctr_14 = phi_ctr - 1;
                            phi_r3 = temp_r3_31;
                            phi_ctr = temp_ctr_14;
                            phi_r3_2 = temp_r3_31;
                            if (temp_ctr_14 == 0U) {
                                goto block_377;
                            }
                            goto loop_374;
                        }
                    } else {
block_377:
                        phi_r5 += 1;
                        phi_r7 += 4;
                        phi_r4_3 += 4;
                        goto loop_378;
                    }
                }
                if ((u8) M2C_FIELD(phi_r3_2, u8 *, 0xD) == 4) {
                    fn_800C25B8(0x162);
                }
                break;
            case 0x3CC:                             /* switch 1 */
                if ((u8) M2C_FIELD(phi_r31, u8 *, 0xF) != 0) {
                    M2C_FIELD(phi_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                    M2C_FIELD(phi_r31, u8 *, 0xF) = 0U;
                }
                if ((s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) == 5) {
                    if ((s32) M2C_FIELD(phi_r31, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20)) {
                        fn_800C25B8(0x3CC);
                        M2C_FIELD(phi_r31, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r31, u8 *, 0xF) + 1);
                    }
                    M2C_FIELD(phi_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                } else {
                    M2C_FIELD(phi_r31, u16 *, 0x10) = 0U;
                }
                break;
            case 0x3CD:                             /* switch 1 */
                if ((u8) M2C_FIELD(phi_r31, u8 *, 0xF) != 0) {
                    M2C_FIELD(phi_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                    M2C_FIELD(phi_r31, u8 *, 0xF) = 0U;
                }
                if ((s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) == 7) {
                    if ((s32) M2C_FIELD(phi_r31, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20)) {
                        fn_800C25B8(0x3CD);
                        M2C_FIELD(phi_r31, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r31, u8 *, 0xF) + 1);
                    }
                    M2C_FIELD(phi_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                } else {
                    M2C_FIELD(phi_r31, u16 *, 0x10) = 0U;
                }
                break;
            case 0x3CE:                             /* switch 1 */
                if ((u8) M2C_FIELD(phi_r31, u8 *, 0xF) != 0) {
                    M2C_FIELD(phi_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                    M2C_FIELD(phi_r31, u8 *, 0xF) = 0U;
                }
                if ((s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) == 6) {
                    if ((s32) M2C_FIELD(phi_r31, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20)) {
                        fn_800C25B8(0x3CE);
                        M2C_FIELD(phi_r31, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r31, u8 *, 0xF) + 1);
                    }
                    M2C_FIELD(phi_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                } else {
                    M2C_FIELD(phi_r31, u16 *, 0x10) = 0U;
                }
                break;
            case 0x3D3:                             /* switch 1 */
                if (temp_r28 >= 0x23U) {
                    temp_r23_4 = (s32) (M2C_FIELD(temp_r26, s16 *, 0xDE) * 0x64) / (s16) M2C_FIELD(temp_r26, s16 *, 0xE0);
                    if ((u8) M2C_FIELD(phi_r31, u8 *, 0xF) == 0) {
                        M2C_FIELD(phi_r31, u8 *, 0xF) = (u8) temp_r23_4;
                    }
                    temp_r0_18 = M2C_FIELD(phi_r31, u8 *, 0xF);
                    if ((s32) temp_r0_18 != temp_r23_4) {
                        temp_f1_14 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                        if (temp_f1_14 < lbl_80388FE8) {
                            M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        } else if (temp_f1_14 > lbl_80389054) {
                            if ((s32) (temp_r0_18 - temp_r23_4) >= 3) {
                                temp_r0_19 = M2C_FIELD(phi_r31, u16 *, 0x10) % 6;
                                switch (temp_r0_19) { /* switch 6; irregular */
                                default:            /* switch 6 */
                                    fn_800C25B8(0x3D3);
                                    break;
                                case 1:             /* switch 6 */
                                    fn_800C25B8(0x3D6);
                                    break;
                                case 2:             /* switch 6 */
                                    fn_800C25B8(0x3D4);
                                    break;
                                case 3:             /* switch 6 */
                                    fn_800C25B8(0x3D7);
                                    break;
                                case 4:             /* switch 6 */
                                    fn_800C25B8(0x3D5);
                                    break;
                                case 5:             /* switch 6 */
                                    fn_800C25B8(0x3D8);
                                    break;
                                }
                                M2C_FIELD(phi_r31, u16 *, 0x10) = (u16) (M2C_FIELD(phi_r31, u16 *, 0x10) + 1);
                                M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                            }
                            M2C_FIELD(phi_r31, u8 *, 0xF) = (u8) temp_r23_4;
                        }
                    }
                }
                break;
            case 0x48F:                             /* switch 1 */
                if (temp_r28 <= 0x21U) {
                    temp_f1_15 = M2C_FIELD(phi_r31, f32 *, 0x1C);
                    if (temp_f1_15 < lbl_80388FE8) {
                        phi_r23 = 0;
                        if ((s32) M2C_FIELD(phi_r31, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xC0)) {
                            if ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xC0) == 3) {
                                phi_r23 = 1;
                            }
                            if (((M2C_FIELD(&lbl_802A2D20, s32 *, 0xC0) % 12) == 0) && ((s32) (fn_80015AB8(0) % 100) < 0x28)) {
                                M2C_FIELD(phi_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, s32 *, 0xC0);
                                phi_r23 = 1;
                            }
                        }
                        if (phi_r23 != 0) {
                            /* add `extern f32 fn_80015AB8(s32);` at file scope if retail shows a bare `bl` with no conversion */
                            temp_r3_32 = fn_80015AB8(0) % 5;
                            phi_r3_9 = temp_r3_32;
                            if (temp_r3_32 == (s32) M2C_FIELD(phi_r31, u8 *, 0xF)) {
                                phi_r3_9 = (temp_r3_32 + 1) % 5;
                            }
                            switch (phi_r3_9) {     /* switch 7; irregular */
                            default:                /* switch 7 */
                                fn_800C25B8(0x48F);
                                break;
                            case 1:                 /* switch 7 */
                                fn_800C25B8(0x490);
                                break;
                            case 2:                 /* switch 7 */
                                fn_800C25B8(0x491);
                                break;
                            case 3:                 /* switch 7 */
                                fn_800C25B8(0x492);
                                break;
                            case 4:                 /* switch 7 */
                                fn_800C25B8(0x493);
                                break;
                            }
                            M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                    } else if (temp_f1_15 > lbl_803890C4) {
                        M2C_FIELD(phi_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            }
        }
        phi_r24 += 1;
        phi_r31 += 0x20;
        goto loop_455;
    }
    return 0;
}
