#include "types.h"

M2C_UNK fn_800C25B8(M2C_UNK);                       /* extern */
s32 fn_80126758(M2C_UNK);                           /* extern */
s32 fn_80126778(M2C_UNK, s32);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80254D24;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern s32 lbl_803854CC;
extern u8 lbl_80385C90;
extern void *lbl_80386118;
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
    M2C_UNK *var_r31;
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
    s16 temp_r23;
    s32 temp_r0_12;
    s32 temp_r0_19;
    s32 temp_r23_3;
    s32 temp_r3;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r23;
    s32 var_r23_2;
    s32 var_r24;
    s32 var_r27;
    s32 var_r3_15;
    s32 var_r4_6;
    s32 var_r4_9;
    s32 var_r5;
    s32 var_r5_10;
    s32 var_r5_11;
    s32 var_r5_12;
    s32 var_r5_2;
    s32 var_r5_3;
    s32 var_r5_4;
    s32 var_r5_5;
    s32 var_r5_6;
    s32 var_r5_7;
    s32 var_r5_8;
    s32 var_r5_9;
    s8 temp_r23_2;
    u16 temp_r0;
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
    u32 var_ctr;
    u32 var_ctr_10;
    u32 var_ctr_11;
    u32 var_ctr_12;
    u32 var_ctr_13;
    u32 var_ctr_14;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_5;
    u32 var_ctr_6;
    u32 var_ctr_7;
    u32 var_ctr_8;
    u32 var_ctr_9;
    u8 temp_r0_18;
    u8 temp_r0_3;
    u8 temp_r28;
    u8 temp_r6;
    u8 temp_r6_10;
    u8 temp_r6_2;
    u8 temp_r6_3;
    u8 temp_r6_4;
    u8 temp_r6_5;
    u8 temp_r6_6;
    u8 temp_r6_7;
    u8 temp_r6_8;
    u8 temp_r6_9;
    u8 temp_r9;
    u8 temp_r9_2;
    void **var_r4;
    void **var_r4_10;
    void **var_r4_11;
    void **var_r4_12;
    void **var_r4_13;
    void **var_r4_14;
    void **var_r4_2;
    void **var_r4_3;
    void **var_r4_4;
    void **var_r4_5;
    void **var_r4_7;
    void **var_r4_8;
    void **var_r8;
    void **var_r8_2;
    u8 *var_r3;
    u8 *var_r3_10;
    u8 *var_r3_11;
    u8 *var_r3_12;
    u8 *var_r3_13;
    u8 *var_r3_14;
    u8 *var_r3_2;
    u8 *var_r3_3;
    u8 *var_r3_4;
    u8 *var_r3_5;
    u8 *var_r3_6;
    u8 *var_r3_7;
    u8 *var_r3_8;
    u8 *var_r3_9;
    u8 *var_r6;
    u8 *var_r6_2;
    u8 *var_r7;
    u8 *var_r7_10;
    u8 *var_r7_11;
    u8 *var_r7_12;
    u8 *var_r7_2;
    u8 *var_r7_3;
    u8 *var_r7_4;
    u8 *var_r7_5;
    u8 *var_r7_6;
    u8 *var_r7_7;
    u8 *var_r7_8;
    u8 *var_r7_9;

    u32 saved_reg_r27;
    var_r27 = saved_reg_r27;
    temp_r26 = fn_8001DBB8(0U);
    temp_r28 = fn_80126D64();
    if (temp_r26 == 0) {
        return 0;
    }
    if ((s16) M2C_FIELD(temp_r26, s16 *, 0xDE) <= 0) {
        return 0;
    }
    var_r31 = &lbl_80254D24;
    temp_r25 = temp_r28 & 0xF;
    var_r24 = 0;
loop_455:
    if (var_r24 < (s32) lbl_803854CC) {
        if (((u8) M2C_FIELD(var_r31, u8 *, 0xD) != 0) || (M2C_FIELD(var_r31, f32 *, 0x18) > lbl_80388FE8)) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            temp_r0 = M2C_FIELD(var_r31, u16 *, 4);
            switch ((s32) temp_r0) {                /* switch 1; irregular */
            case 0x4A2:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (temp_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1 > lbl_80388FF0) {
                        fn_800C25B8(0x4A2);
                    }
                }
                break;
            case 0x4A3:                             /* switch 1 */
                var_r7 = lbl_80386118;
                var_r5 = 0;
                temp_r6 = M2C_FIELD(var_r7, u8 *, 0x68);
                var_r4 = (void **) (var_r7 + 0x40);
loop_85:
                if (var_r5 >= (s32) temp_r6) {
                    var_r3 = NULL;
                } else {
                    temp_r0_2 = M2C_FIELD(var_r7, u32 *, 0x58);
                    var_r3 = *var_r4;
                    var_ctr = temp_r0_2;
                    if (temp_r0_2 > 0U) {
loop_81:
                        if ((s32) M2C_FIELD(var_r3, u16 *, 4) == 0x4A2) {

                        } else {
                            var_r3 += 0x20;
                            var_ctr -= 1;
                            if (var_ctr == 0U) {
                                goto block_84;
                            }
                            goto loop_81;
                        }
                    } else {
block_84:
                        var_r7 += 4;
                        var_r5 += 1;
                        var_r4 += 4;
                        goto loop_85;
                    }
                }
                if ((u8) M2C_FIELD(var_r3, u8 *, 0xD) == 5) {
                    fn_800C25B8(0x4A3);
                }
                break;
            case 0x4AD:                             /* switch 1 */
                temp_f1_2 = M2C_FIELD(var_r31, f32 *, 0x1C);
                if (temp_f1_2 < lbl_80388FE8) {
                    if (M2C_FIELD(lbl_80386118, f32 *, 0x6C) > lbl_80389014) {
                        var_r23 = fn_80015AB8(0) % 20;
                        if (var_r23 == (s32) M2C_FIELD(var_r31, u8 *, 0xF)) {
                            var_r23 = (var_r23 + 1) % 20;
                        }
                        if ((u32) var_r23 <= 0x13U) {
                            switch (var_r23) {      /* switch 2 */
                            case 1:                 /* switch 2 */
                                fn_800C25B8(0x4AE);
                                break;
                            case 2:                 /* switch 2 */
                                fn_800C25B8(0x4AF);
                                break;
                            case 3:                 /* switch 2 */
                                fn_800C25B8(0x4B0);
                                break;
                            case 4:                 /* switch 2 */
                                fn_800C25B8(0x4B1);
                                break;
                            case 5:                 /* switch 2 */
                                fn_800C25B8(0x4B2);
                                break;
                            case 6:                 /* switch 2 */
                                fn_800C25B8(0x4B3);
                                break;
                            case 7:                 /* switch 2 */
                                fn_800C25B8(0x4B4);
                                break;
                            case 8:                 /* switch 2 */
                                fn_800C25B8(0x49A);
                                break;
                            case 9:                 /* switch 2 */
                                fn_800C25B8(0x49B);
                                break;
                            case 10:                /* switch 2 */
                                fn_800C25B8(0x49C);
                                break;
                            case 11:                /* switch 2 */
                                fn_800C25B8(0x49D);
                                break;
                            case 12:                /* switch 2 */
                                fn_800C25B8(0x49E);
                                break;
                            case 13:                /* switch 2 */
                                fn_800C25B8(0x49F);
                                break;
                            case 14:                /* switch 2 */
                                fn_800C25B8(0x494);
                                break;
                            case 15:                /* switch 2 */
                                fn_800C25B8(0x495);
                                break;
                            case 16:                /* switch 2 */
                                fn_800C25B8(0x496);
                                break;
                            case 17:                /* switch 2 */
                                fn_800C25B8(0x497);
                                break;
                            case 18:                /* switch 2 */
                                fn_800C25B8(0x498);
                                break;
                            case 19:                /* switch 2 */
                                fn_800C25B8(0x499);
                                break;
                            }
                        } else {
                        case 0:                     /* switch 2 */
                            fn_800C25B8(0x4AD);
                        }
                        M2C_FIELD(var_r31, u8 *, 0xF) = (u8) var_r23;
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    }
                } else if (temp_f1_2 > lbl_803890C4) {
                    M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                }
                break;
            case 0x4B5:                             /* switch 1 */
                if ((temp_r28 == 0x21) && ((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0)) {
                    fn_800C25B8(0x4B5);
                    M2C_FIELD(var_r31, u8 *, 0xF) = 1U;
                }
                break;
            case 0x4B8:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_r0_3 = M2C_FIELD(var_r31, u8 *, 0xF);
                    switch ((s32) temp_r0_3) {      /* switch 3; irregular */
                    case 4:                         /* switch 3 */
                        break;
                    case 0:                         /* switch 3 */
                        if (temp_r25 == 1) {
                            temp_f1_3 = M2C_FIELD(var_r31, f32 *, 0x1C);
                            if (temp_f1_3 < lbl_80388FE8) {
                                M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            } else if (temp_f1_3 > lbl_80389068) {
                                fn_800C25B8(0x4B8);
                                M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                                M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                            }
                        }
                        break;
                    case 1:                         /* switch 3 */
                        if (temp_r25 == 2) {
                            fn_800C25B8(0x4B8);
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                        }
                        break;
                    case 2:                         /* switch 3 */
                        if (temp_r25 == 3) {
                            fn_800C25B8(0x4B5);
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                        break;
                    case 3:                         /* switch 3 */
                        temp_f1_4 = M2C_FIELD(var_r31, f32 *, 0x1C);
                        if (temp_f1_4 < lbl_80388FE8) {
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        } else if (temp_f1_4 > lbl_803890CC) {
                            fn_800C25B8(0x4B5);
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                        }
                        break;
                    }
                }
                break;
            case 0x4DA:                             /* switch 1 */
                var_r7_2 = lbl_80386118;
                var_r5_2 = 0;
                temp_r6_2 = M2C_FIELD(var_r7_2, u8 *, 0x68);
                var_r4_2 = (void **) (var_r7_2 + 0x40);
loop_149:
                if (var_r5_2 >= (s32) temp_r6_2) {
                    var_r3_2 = NULL;
                } else {
                    temp_r0_4 = M2C_FIELD(var_r7_2, u32 *, 0x58);
                    var_r3_2 = *var_r4_2;
                    var_ctr_2 = temp_r0_4;
                    if (temp_r0_4 > 0U) {
loop_145:
                        if ((s32) M2C_FIELD(var_r3_2, u16 *, 4) == 0x4B5) {

                        } else {
                            var_r3_2 += 0x20;
                            var_ctr_2 -= 1;
                            if (var_ctr_2 == 0U) {
                                goto block_148;
                            }
                            goto loop_145;
                        }
                    } else {
block_148:
                        var_r7_2 += 4;
                        var_r5_2 += 1;
                        var_r4_2 += 4;
                        goto loop_149;
                    }
                }
                if (((u8) M2C_FIELD(var_r3_2, u8 *, 0xD) == 4) && (temp_r28 == 0x23) && (M2C_FIELD(var_r31, f32 *, 0x1C) < lbl_80388FE8)) {
                    M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                }
                if (M2C_FIELD(var_r31, f32 *, 0x1C) > lbl_80389014) {
                    fn_800C25B8(0x4DA);
                }
                break;
            case 0x116:                             /* switch 1 */
                if ((temp_r28 == 0x23) && ((u8) lbl_80385C90 != 0)) {
                    temp_f1_5 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (temp_f1_5 < lbl_80388FE8) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_5 > lbl_803890D0) {
                        fn_800C25B8(0x116);
                    }
                }
                break;
            case 0x4B6:                             /* switch 1 */
                var_r7_3 = lbl_80386118;
                var_r5_3 = 0;
                temp_r6_3 = M2C_FIELD(var_r7_3, u8 *, 0x68);
                var_r4_3 = (void **) (var_r7_3 + 0x40);
loop_169:
                if (var_r5_3 >= (s32) temp_r6_3) {
                    var_r3_3 = NULL;
                } else {
                    temp_r0_5 = M2C_FIELD(var_r7_3, u32 *, 0x58);
                    var_r3_3 = *var_r4_3;
                    var_ctr_3 = temp_r0_5;
                    if (temp_r0_5 > 0U) {
loop_165:
                        if ((s32) M2C_FIELD(var_r3_3, u16 *, 4) == 0x4B5) {

                        } else {
                            var_r3_3 += 0x20;
                            var_ctr_3 -= 1;
                            if (var_ctr_3 == 0U) {
                                goto block_168;
                            }
                            goto loop_165;
                        }
                    } else {
block_168:
                        var_r7_3 += 4;
                        var_r5_3 += 1;
                        var_r4_3 += 4;
                        goto loop_169;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_3, u8 *, 0xD) == 4) {
                    fn_800C25B8(0x4B6);
                }
                break;
            case 0x4B7:                             /* switch 1 */
                var_r7_4 = lbl_80386118;
                var_r5_4 = 0;
                temp_r6_4 = M2C_FIELD(var_r7_4, u8 *, 0x68);
                var_r4_4 = (void **) (var_r7_4 + 0x40);
loop_179:
                if (var_r5_4 >= (s32) temp_r6_4) {
                    var_r3_4 = NULL;
                } else {
                    temp_r0_6 = M2C_FIELD(var_r7_4, u32 *, 0x58);
                    var_r3_4 = *var_r4_4;
                    var_ctr_4 = temp_r0_6;
                    if (temp_r0_6 > 0U) {
loop_175:
                        if ((s32) M2C_FIELD(var_r3_4, u16 *, 4) == 0x4B6) {

                        } else {
                            var_r3_4 += 0x20;
                            var_ctr_4 -= 1;
                            if (var_ctr_4 == 0U) {
                                goto block_178;
                            }
                            goto loop_175;
                        }
                    } else {
block_178:
                        var_r7_4 += 4;
                        var_r5_4 += 1;
                        var_r4_4 += 4;
                        goto loop_179;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_4, u8 *, 0xD) == 4) {
                    fn_800C25B8(0x4B7);
                }
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) && ((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0)) {
                    temp_f1_6 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (temp_f1_6 < lbl_80388FE8) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_6 > lbl_80389068) {
                        fn_800C25B8(0x4B7);
                        M2C_FIELD(var_r31, u8 *, 0xF) = 1U;
                    }
                }
                break;
            case 0x4D5:                             /* switch 1 */
                var_r7_5 = lbl_80386118;
                var_r5_5 = 0;
                var_r8 = (void **) (var_r7_5 + 0x40);
                temp_r9 = M2C_FIELD(var_r7_5, u8 *, 0x68);
                var_r4_5 = var_r8;
                var_r6 = var_r7_5;
loop_195:
                if (var_r5_5 >= (s32) temp_r9) {
                    var_r3_5 = NULL;
                } else {
                    temp_r0_7 = M2C_FIELD(var_r6, u32 *, 0x58);
                    var_r3_5 = *var_r4_5;
                    var_ctr_5 = temp_r0_7;
                    if (temp_r0_7 > 0U) {
loop_191:
                        if ((s32) M2C_FIELD(var_r3_5, u16 *, 4) == 0x4B8) {

                        } else {
                            var_r3_5 += 0x20;
                            var_ctr_5 -= 1;
                            if (var_ctr_5 == 0U) {
                                goto block_194;
                            }
                            goto loop_191;
                        }
                    } else {
block_194:
                        var_r6 += 4;
                        var_r5_5 += 1;
                        var_r4_5 += 4;
                        goto loop_195;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_5, u8 *, 0xD) == 4) {
                    var_r4_6 = 0;
loop_204:
                    if (var_r4_6 >= (s32) temp_r9) {
                        var_r3_6 = NULL;
                    } else {
                        temp_r0_8 = M2C_FIELD(var_r7_5, u32 *, 0x58);
                        var_r3_6 = *var_r8;
                        var_ctr_6 = temp_r0_8;
                        if (temp_r0_8 > 0U) {
loop_200:
                            if ((s32) M2C_FIELD(var_r3_6, u16 *, 4) == 0x4B6) {

                            } else {
                                var_r3_6 += 0x20;
                                var_ctr_6 -= 1;
                                if (var_ctr_6 == 0U) {
                                    goto block_203;
                                }
                                goto loop_200;
                            }
                        } else {
block_203:
                            var_r7_5 += 4;
                            var_r4_6 += 1;
                            var_r8 += 4;
                            goto loop_204;
                        }
                    }
                    if ((u8) M2C_FIELD(var_r3_6, u8 *, 0xF) == 1) {
                        fn_800C25B8(0x4D5);
                    }
                }
                break;
            case 0x4B9:                             /* switch 1 */
                var_r7_6 = lbl_80386118;
                var_r5_6 = 0;
                temp_r6_5 = M2C_FIELD(var_r7_6, u8 *, 0x68);
                var_r4_7 = (void **) (var_r7_6 + 0x40);
loop_214:
                if (var_r5_6 >= (s32) temp_r6_5) {
                    var_r3_7 = NULL;
                } else {
                    temp_r0_9 = M2C_FIELD(var_r7_6, u32 *, 0x58);
                    var_r3_7 = *var_r4_7;
                    var_ctr_7 = temp_r0_9;
                    if (temp_r0_9 > 0U) {
loop_210:
                        if ((s32) M2C_FIELD(var_r3_7, u16 *, 4) == 0x4D5) {

                        } else {
                            var_r3_7 += 0x20;
                            var_ctr_7 -= 1;
                            if (var_ctr_7 == 0U) {
                                goto block_213;
                            }
                            goto loop_210;
                        }
                    } else {
block_213:
                        var_r7_6 += 4;
                        var_r5_6 += 1;
                        var_r4_7 += 4;
                        goto loop_214;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_7, u8 *, 0xD) == 5) {
                    fn_800C25B8(0x4B9);
                }
                break;
            case 0x47F:                             /* switch 1 */
                var_r7_7 = lbl_80386118;
                var_r5_7 = 0;
                var_r8_2 = (void **) (var_r7_7 + 0x40);
                temp_r9_2 = M2C_FIELD(var_r7_7, u8 *, 0x68);
                var_r4_8 = var_r8_2;
                var_r6_2 = var_r7_7;
loop_224:
                if (var_r5_7 >= (s32) temp_r9_2) {
                    var_r3_8 = NULL;
                } else {
                    temp_r0_10 = M2C_FIELD(var_r6_2, u32 *, 0x58);
                    var_r3_8 = *var_r4_8;
                    var_ctr_8 = temp_r0_10;
                    if (temp_r0_10 > 0U) {
loop_220:
                        if ((s32) M2C_FIELD(var_r3_8, u16 *, 4) == 0x4B8) {

                        } else {
                            var_r3_8 += 0x20;
                            var_ctr_8 -= 1;
                            if (var_ctr_8 == 0U) {
                                goto block_223;
                            }
                            goto loop_220;
                        }
                    } else {
block_223:
                        var_r6_2 += 4;
                        var_r5_7 += 1;
                        var_r4_8 += 4;
                        goto loop_224;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_8, u8 *, 0xD) == 4) {
                    var_r4_9 = 0;
loop_233:
                    if (var_r4_9 >= (s32) temp_r9_2) {
                        var_r3_9 = NULL;
                    } else {
                        temp_r0_11 = M2C_FIELD(var_r7_7, u32 *, 0x58);
                        var_r3_9 = *var_r8_2;
                        var_ctr_9 = temp_r0_11;
                        if (temp_r0_11 > 0U) {
loop_229:
                            if ((s32) M2C_FIELD(var_r3_9, u16 *, 4) == 0x4B6) {

                            } else {
                                var_r3_9 += 0x20;
                                var_ctr_9 -= 1;
                                if (var_ctr_9 == 0U) {
                                    goto block_232;
                                }
                                goto loop_229;
                            }
                        } else {
block_232:
                            var_r7_7 += 4;
                            var_r4_9 += 1;
                            var_r8_2 += 4;
                            goto loop_233;
                        }
                    }
                    if ((u8) M2C_FIELD(var_r3_9, u8 *, 0xF) == 4) {
                        fn_800C25B8(0x47F);
                    }
                }
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    temp_f1_7 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (temp_f1_7 < lbl_80388FE8) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_7 > lbl_80389074) {
                        fn_800C25B8(0x47F);
                    }
                }
                break;
            case 0x4D2:                             /* switch 1 */
                switch ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141)) { /* switch 4; irregular */
                case 2:                             /* switch 4 */
                    var_r27 = fn_80126E1C(0x71);
                default:                            /* switch 4 */
block_247:
                    temp_f1_8 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (temp_f1_8 < lbl_80388FE8) {
                        if (var_r27 >= 0) {
                            var_r27 = (s32) (u8) var_r27;
                            if ((s32) M2C_FIELD(var_r31, u16 *, 0x10) != var_r27) {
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
                                M2C_FIELD(var_r31, u16 *, 0x10) = (u16) var_r27;
                                M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                        }
                    } else if (temp_f1_8 > lbl_80389078) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                    break;
                case 3:                             /* switch 4 */
                    var_r27 = fn_80126E1C(0x72);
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
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) && ((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0) && (M2C_FIELD(&lbl_802A2D20, s16 *, 0xD0) & 2)) {
                    if (fn_80126D80() == 1) {
                        fn_800C25B8(0x4BA);
                    } else {
                        fn_800C25B8(0x21);
                    }
                    M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                }
                break;
            case 0x4D0:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) && ((temp_r3 = fn_80126D80(), ((temp_r3 == 7) != 0)) || (temp_r3 == 6))) {
                    fn_800C25B8(0x4D0);
                }
                break;
            case 0x4C3:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) && ((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0) && (M2C_FIELD(&lbl_802A2D20, s16 *, 0xD0) & 4)) {
                    if (fn_80126D80() == 5) {
                        fn_800C25B8(0x4C3);
                    } else {
                        fn_800C25B8(0x3D0);
                    }
                    M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                }
                break;
            case 0x4D1:                             /* switch 1 */
                var_r7_8 = lbl_80386118;
                var_r5_8 = 0;
                temp_r6_6 = M2C_FIELD(var_r7_8, u8 *, 0x68);
                var_r4_10 = (void **) (var_r7_8 + 0x40);
loop_290:
                if (var_r5_8 >= (s32) temp_r6_6) {
                    var_r3_10 = NULL;
                } else {
                    temp_r0_13 = M2C_FIELD(var_r7_8, u32 *, 0x58);
                    var_r3_10 = *var_r4_10;
                    var_ctr_10 = temp_r0_13;
                    if (temp_r0_13 > 0U) {
loop_286:
                        if ((s32) M2C_FIELD(var_r3_10, u16 *, 4) == 0x4C3) {

                        } else {
                            var_r3_10 += 0x20;
                            var_ctr_10 -= 1;
                            if (var_ctr_10 == 0U) {
                                goto block_289;
                            }
                            goto loop_286;
                        }
                    } else {
block_289:
                        var_r7_8 += 4;
                        var_r5_8 += 1;
                        var_r4_10 += 4;
                        goto loop_290;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_10, u8 *, 0xD) == 4) {
                    fn_800C25B8(0x4D1);
                }
                break;
            case 0x4D6:                             /* switch 1 */
                if (temp_r28 == 0x23) {
                    temp_f1_9 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    temp_r23 = M2C_FIELD(temp_r26, s16 *, 0xDE);
                    if (temp_f1_9 < lbl_80388FE8) {
                        if (((s32) M2C_FIELD(var_r31, u16 *, 0x10) != temp_r23) && ((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0) && ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) == 0x63)) {
                            if (fn_80015AB8(0) & 1) {
                                fn_800C25B8(0x4D6);
                            } else {
                                fn_800C25B8(0x4D7);
                            }
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            M2C_FIELD(var_r31, u8 *, 0xF) = 1U;
                        }
                        if ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) != 0x63) {
                            M2C_FIELD(var_r31, u8 *, 0xF) = 0U;
                        }
                        M2C_FIELD(var_r31, u16 *, 0x10) = (u16) temp_r23;
                    } else if (temp_f1_9 > lbl_803890C4) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x4E4:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) && (fn_80126758(0x72) > 0)) {
                    fn_800C25B8(0x4E4);
                }
                break;
            case 0x4E5:                             /* switch 1 */
                var_r7_9 = lbl_80386118;
                var_r5_9 = 0;
                temp_r6_7 = M2C_FIELD(var_r7_9, u8 *, 0x68);
                var_r4_11 = (void **) (var_r7_9 + 0x40);
loop_317:
                if (var_r5_9 >= (s32) temp_r6_7) {
                    var_r3_11 = NULL;
                } else {
                    temp_r0_14 = M2C_FIELD(var_r7_9, u32 *, 0x58);
                    var_r3_11 = *var_r4_11;
                    var_ctr_11 = temp_r0_14;
                    if (temp_r0_14 > 0U) {
loop_313:
                        if ((s32) M2C_FIELD(var_r3_11, u16 *, 4) == 0x4E4) {

                        } else {
                            var_r3_11 += 0x20;
                            var_ctr_11 -= 1;
                            if (var_ctr_11 == 0U) {
                                goto block_316;
                            }
                            goto loop_313;
                        }
                    } else {
block_316:
                        var_r7_9 += 4;
                        var_r5_9 += 1;
                        var_r4_11 += 4;
                        goto loop_317;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_11, u8 *, 0xD) == 5) {
                    fn_800C25B8(0x4E5);
                }
                break;
            case 0x4E6:                             /* switch 1 */
                var_r7_10 = lbl_80386118;
                var_r5_10 = 0;
                temp_r6_8 = M2C_FIELD(var_r7_10, u8 *, 0x68);
                var_r4_12 = (void **) (var_r7_10 + 0x40);
loop_327:
                if (var_r5_10 >= (s32) temp_r6_8) {
                    var_r3_12 = NULL;
                } else {
                    temp_r0_15 = M2C_FIELD(var_r7_10, u32 *, 0x58);
                    var_r3_12 = *var_r4_12;
                    var_ctr_12 = temp_r0_15;
                    if (temp_r0_15 > 0U) {
loop_323:
                        if ((s32) M2C_FIELD(var_r3_12, u16 *, 4) == 0x4E5) {

                        } else {
                            var_r3_12 += 0x20;
                            var_ctr_12 -= 1;
                            if (var_ctr_12 == 0U) {
                                goto block_326;
                            }
                            goto loop_323;
                        }
                    } else {
block_326:
                        var_r7_10 += 4;
                        var_r5_10 += 1;
                        var_r4_12 += 4;
                        goto loop_327;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_12, u8 *, 0xD) == 5) {
                    fn_800C25B8(0x4E6);
                }
                break;
            case 0x4DD:                             /* switch 1 */
                var_r7_11 = lbl_80386118;
                var_r5_11 = 0;
                temp_r6_9 = M2C_FIELD(var_r7_11, u8 *, 0x68);
                var_r4_13 = (void **) (var_r7_11 + 0x40);
loop_337:
                if (var_r5_11 >= (s32) temp_r6_9) {
                    var_r3_13 = NULL;
                } else {
                    temp_r0_16 = M2C_FIELD(var_r7_11, u32 *, 0x58);
                    var_r3_13 = *var_r4_13;
                    var_ctr_13 = temp_r0_16;
                    if (temp_r0_16 > 0U) {
loop_333:
                        if ((s32) M2C_FIELD(var_r3_13, u16 *, 4) == 0x4E6) {

                        } else {
                            var_r3_13 += 0x20;
                            var_ctr_13 -= 1;
                            if (var_ctr_13 == 0U) {
                                goto block_336;
                            }
                            goto loop_333;
                        }
                    } else {
block_336:
                        var_r7_11 += 4;
                        var_r5_11 += 1;
                        var_r4_13 += 4;
                        goto loop_337;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_13, u8 *, 0xD) == 5) {
                    fn_800C25B8(0x4DD);
                }
                break;
            case 0x49A:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    temp_f1_10 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (temp_f1_10 < lbl_80388FE8) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_10 > lbl_80389078) {
                        fn_800C25B8(0x49A);
                    }
                }
                break;
            case 0x4E2:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    temp_f1_11 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (temp_f1_11 < lbl_80388FE8) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_11 > lbl_803890C0) {
                        fn_800C25B8(0x4E2);
                    }
                }
                break;
            case 0x15:                              /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) && ((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0)) {
                    temp_f1_12 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (temp_f1_12 < lbl_80388FE8) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_12 > lbl_80389044) {
                        fn_800C25B8(0x15);
                        M2C_FIELD(var_r31, u8 *, 0xF) = 0U;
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
                    temp_f1_13 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (temp_f1_13 < lbl_80388FE8) {
                        temp_r23_2 = (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x44);
                        if (temp_r23_2 > (s32) M2C_FIELD(var_r31, u8 *, 0xF)) {
                            if ((s32) (fn_80015AB8(0) % 100) < 0x1E) {
                                fn_800C25B8(0x31);
                            }
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                        M2C_FIELD(var_r31, u8 *, 0xF) = (u8) temp_r23_2;
                    } else if (temp_f1_13 > lbl_803890C4) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x162:                             /* switch 1 */
                var_r7_12 = lbl_80386118;
                var_r5_12 = 0;
                temp_r6_10 = M2C_FIELD(var_r7_12, u8 *, 0x68);
                var_r4_14 = (void **) (var_r7_12 + 0x40);
loop_378:
                if (var_r5_12 >= (s32) temp_r6_10) {
                    var_r3_14 = NULL;
                } else {
                    temp_r0_17 = M2C_FIELD(var_r7_12, u32 *, 0x58);
                    var_r3_14 = *var_r4_14;
                    var_ctr_14 = temp_r0_17;
                    if (temp_r0_17 > 0U) {
loop_374:
                        if ((s32) M2C_FIELD(var_r3_14, u16 *, 4) == 0x31) {

                        } else {
                            var_r3_14 += 0x20;
                            var_ctr_14 -= 1;
                            if (var_ctr_14 == 0U) {
                                goto block_377;
                            }
                            goto loop_374;
                        }
                    } else {
block_377:
                        var_r7_12 += 4;
                        var_r5_12 += 1;
                        var_r4_14 += 4;
                        goto loop_378;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_14, u8 *, 0xD) == 4) {
                    fn_800C25B8(0x162);
                }
                break;
            case 0x3CC:                             /* switch 1 */
                if ((u8) M2C_FIELD(var_r31, u8 *, 0xF) != 0) {
                    M2C_FIELD(var_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                    M2C_FIELD(var_r31, u8 *, 0xF) = 0U;
                }
                if ((s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) == 5) {
                    if ((s32) M2C_FIELD(var_r31, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20)) {
                        fn_800C25B8(0x3CC);
                        M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                    }
                    M2C_FIELD(var_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                } else {
                    M2C_FIELD(var_r31, u16 *, 0x10) = 0U;
                }
                break;
            case 0x3CD:                             /* switch 1 */
                if ((u8) M2C_FIELD(var_r31, u8 *, 0xF) != 0) {
                    M2C_FIELD(var_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                    M2C_FIELD(var_r31, u8 *, 0xF) = 0U;
                }
                if ((s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) == 7) {
                    if ((s32) M2C_FIELD(var_r31, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20)) {
                        fn_800C25B8(0x3CD);
                        M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                    }
                    M2C_FIELD(var_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                } else {
                    M2C_FIELD(var_r31, u16 *, 0x10) = 0U;
                }
                break;
            case 0x3CE:                             /* switch 1 */
                if ((u8) M2C_FIELD(var_r31, u8 *, 0xF) != 0) {
                    M2C_FIELD(var_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                    M2C_FIELD(var_r31, u8 *, 0xF) = 0U;
                }
                if ((s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) == 6) {
                    if ((s32) M2C_FIELD(var_r31, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20)) {
                        fn_800C25B8(0x3CE);
                        M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                    }
                    M2C_FIELD(var_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                } else {
                    M2C_FIELD(var_r31, u16 *, 0x10) = 0U;
                }
                break;
            case 0x3D3:                             /* switch 1 */
                if (temp_r28 >= 0x23U) {
                    temp_r23_3 = (s32) (M2C_FIELD(temp_r26, s16 *, 0xDE) * 0x64) / (s16) M2C_FIELD(temp_r26, s16 *, 0xE0);
                    if ((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0) {
                        M2C_FIELD(var_r31, u8 *, 0xF) = (u8) temp_r23_3;
                    }
                    temp_r0_18 = M2C_FIELD(var_r31, u8 *, 0xF);
                    if ((s32) temp_r0_18 != temp_r23_3) {
                        temp_f1_14 = M2C_FIELD(var_r31, f32 *, 0x1C);
                        if (temp_f1_14 < lbl_80388FE8) {
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        } else if (temp_f1_14 > lbl_80389054) {
                            if ((s32) (temp_r0_18 - temp_r23_3) >= 3) {
                                temp_r0_19 = M2C_FIELD(var_r31, u16 *, 0x10) % 6;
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
                                M2C_FIELD(var_r31, u16 *, 0x10) = (u16) (M2C_FIELD(var_r31, u16 *, 0x10) + 1);
                                M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                            }
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) temp_r23_3;
                        }
                    }
                }
                break;
            case 0x48F:                             /* switch 1 */
                if (temp_r28 <= 0x21U) {
                    temp_f1_15 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (temp_f1_15 < lbl_80388FE8) {
                        var_r23_2 = 0;
                        if ((s32) M2C_FIELD(var_r31, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xC0)) {
                            if ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xC0) == 3) {
                                var_r23_2 = 1;
                            }
                            if (((M2C_FIELD(&lbl_802A2D20, s32 *, 0xC0) % 12) == 0) && ((s32) (fn_80015AB8(0) % 100) < 0x28)) {
                                var_r23_2 = 1;
                                M2C_FIELD(var_r31, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, s32 *, 0xC0);
                            }
                        }
                        if (var_r23_2 != 0) {
                            var_r3_15 = fn_80015AB8(0) % 5;
                            if (var_r3_15 == (s32) M2C_FIELD(var_r31, u8 *, 0xF)) {
                                var_r3_15 = (var_r3_15 + 1) % 5;
                            }
                            switch (var_r3_15) {    /* switch 7; irregular */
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
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                    } else if (temp_f1_15 > lbl_803890C4) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            }
        }
        var_r24 += 1;
        var_r31 += 0x20;
        goto loop_455;
    }
    return 0;
}
