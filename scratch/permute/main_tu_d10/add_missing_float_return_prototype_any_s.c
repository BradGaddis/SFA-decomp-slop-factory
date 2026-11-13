#include "types.h"

extern f32 fn_800C25B8();                           /* extern */
extern s32 fn_80126758();                           /* extern */
extern s32 fn_80126778();                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802562A4;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_803854D0;
extern M2C_UNK lbl_80385CC0;
extern void *lbl_80386118;
extern const f32 lbl_80388FE4;
extern const f32 lbl_80388FE8;
extern const f32 lbl_80388FEC;
extern f32 lbl_80388FF0;
extern f32 lbl_80389014;
extern const f32 lbl_80389038;
extern const f32 lbl_80389054;
extern const f32 lbl_80389068;
extern const f32 lbl_80389074;
extern f32 lbl_80389078;
extern f32 lbl_803890B8;
extern f32 lbl_803890BC;
extern const f32 lbl_803890C0;
extern const f32 lbl_803890C4;
extern const f32 lbl_803890C8;

s32 fn_800B4BE8(void) {
    M2C_UNK *var_r23;
    f32 temp_f2;
    f32 var_f1;
    s32 temp_r0_5;
    s32 temp_r20;
    s32 temp_r27;
    s32 temp_r28;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_ret;
    s32 temp_ret_24;
    s32 temp_ret_44;
    s32 temp_ret_62;
    s32 var_r0;
    s32 var_r21;
    s32 var_r24;
    s8 temp_r31;
    u8 temp_r31_2;
    u16 temp_r0;
    u16 temp_r0_4;
    u16 temp_r3_8;
    u32 temp_r3;
    u32 temp_ret_11;
    u32 temp_ret_12;
    u32 temp_ret_14;
    u32 temp_ret_16;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r22;
    u8 temp_r3_6;
    u8 temp_r3_7;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_9;
    void *temp_ret_10;
    void *temp_ret_13;
    void *temp_ret_15;
    void *temp_ret_17;
    void *temp_ret_18;
    void *temp_ret_19;
    void *temp_ret_20;
    void *temp_ret_21;
    void *temp_ret_22;
    void *temp_ret_23;
    void *temp_ret_25;
    void *temp_ret_5;
    void *temp_ret_27;
    void *temp_ret_28;
    void *temp_ret_29;
    void *temp_ret_2;
    void *temp_ret_30;
    void *temp_ret_31;
    void *temp_ret_32;
    void *temp_ret_33;
    void *temp_ret_34;
    void *temp_ret_35;
    void *temp_ret_36;
    void *temp_ret_37;
    void *temp_ret_38;
    void *temp_ret_39;
    void *temp_ret_3;
    void *temp_ret_40;
    void *temp_ret_41;
    void *temp_ret_42;
    void *temp_ret_43;
    void *temp_ret_45;
    void *temp_ret_46;
    void *temp_ret_47;
    void *temp_ret_48;
    void *temp_ret_49;
    void *temp_ret_4;
    void *temp_ret_50;
    void *temp_ret_51;
    void *temp_ret_52;
    void *temp_ret_53;
    void *temp_ret_54;
    void *temp_ret_55;
    void *temp_ret_56;
    void *temp_ret_57;
    void *temp_ret_58;
    void *temp_ret_59;
    void *temp_ret_26;
    void *temp_ret_60;
    void *temp_ret_61;
    void *temp_ret_63;
    void *temp_ret_6;
    void *temp_ret_7;
    void *temp_ret_8;
    void *temp_ret_9;

    temp_r3 = fn_8001DBB8(0U);
    if (temp_r3 == 0) {
        return 0;
    }
    if ((s16) M2C_FIELD(temp_r3, s16 *, 0xDE) <= 0) {
        return 0;
    }
    temp_r20 = fn_80126758(0x32);
    temp_r27 = fn_80126778(0x32);
    temp_r22 = temp_r20 - temp_r27;
    if (temp_r20 != 0) {
        var_r21 = (s32) (temp_r27 * 0x64) / temp_r20;
    } else {
        var_r21 = 0;
    }
    temp_r28 = fn_80126758(0x3C);
    temp_ret = fn_80126778(0x3C);
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    temp_r3_2 = temp_ret;
    var_r23 = &lbl_802562A4;
    var_r24 = 0;
loop_472:
    if (var_r24 < (s32) lbl_803854D0) {
        if ((u8) M2C_FIELD(var_r23, u8 *, 0xD) == 0) {
            var_f1 = M2C_FIELD(var_r23, f32 *, 0x18);
            if (var_f1 > lbl_80388FE8) {
                goto block_10;
            }
            var_r0 = 0;
        } else {
block_10:
            var_r0 = 1;
        }
        if (var_r0 == 0) {
            temp_r0 = M2C_FIELD(var_r23, u16 *, 4);
            switch ((s32) temp_r0) {                /* switch 1; irregular */
            case 0x4F4:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (var_f1 > lbl_80388FF0) {
                        var_f1 = fn_800C25B8(0x4F4);
                    }
                }
                break;
            case 0x4F5:                             /* switch 1 */
                temp_ret_2 = (void *) (fn_800C2D64(0x4F4));
                var_f1 = (*( f32 *)(void *)&(temp_ret_2));
                if ((u8) M2C_FIELD(temp_ret_2, u8 *, 0xD) == 5) {
                    var_f1 = fn_800C25B8(0x4F5);
                }
                break;
            case 0x4F6:                             /* switch 1 */
                temp_ret_3 = (void *) (fn_800C2D64(0x4F5));
                var_f1 = (*( f32 *)(void *)&(temp_ret_3));
                if ((u8) M2C_FIELD(temp_ret_3, u8 *, 0xD) == 5) {
                    var_f1 = fn_800C25B8(0x4F6);
                }
                break;
            case 0x50C:                             /* switch 1 */
                temp_ret_4 = (void *) (fn_800C2D64(0x4F6));
                var_f1 = (*( f32 *)(void *)&(temp_ret_4));
                if ((u8) M2C_FIELD(temp_ret_4, u8 *, 0xD) == 5) {
                    var_f1 = fn_800C25B8(0x50C);
                }
                break;
            case 0x514:                             /* switch 1 */
                temp_ret_5 = (void *) (fn_800C2D64(0x50C));
                var_f1 = (*( f32 *)(void *)&(temp_ret_5));
                if ((u8) M2C_FIELD(temp_ret_5, u8 *, 0xD) == 5) {
                    var_f1 = fn_800C25B8(0x514);
                }
                break;
            case 0x50D:                             /* switch 1 */
                temp_ret_6 = (void *) (fn_800C2D64(0x514));
                var_f1 = (*( f32 *)(void *)&(temp_ret_6));
                if ((u8) M2C_FIELD(temp_ret_6, u8 *, 0xD) == 5) {
                    var_f1 = fn_800C25B8(0x50D);
                }
                break;
            case 0x4F7:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (var_f1 > lbl_803890B8) {
                        var_f1 = fn_800C25B8(0x4F7);
                    }
                }
                break;
            case 0x4F8:                             /* switch 1 */
                temp_ret_7 = (void *) (fn_800C2D64(0x4F7));
                var_f1 = (*( f32 *)(void *)&(temp_ret_7));
                if ((u8) M2C_FIELD(temp_ret_7, u8 *, 0xD) == 5) {
                    var_f1 = fn_800C25B8(0x4F8);
                }
                break;
            case 0x4FC:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    if (temp_r27 == 0) {
                        temp_r3_3 = fn_80126E1C(0x32);
                        var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                        if (var_f1 < lbl_80388FE8) {
                            if (temp_r3_3 > 0) {
                                if ((s32) M2C_FIELD(var_r23, u8 *, 0xF) != (s32) (temp_r3_3 & 0xFF)) {
                                    var_f1 = fn_800C25B8(0x4FC);
                                    M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                    M2C_FIELD(var_r23, u16 *, 0x10) = (u16) (M2C_FIELD(var_r23, u16 *, 0x10) + 1);
                                }
                                M2C_FIELD(var_r23, u8 *, 0xF) = (temp_r3_3 & 0xFF);
                            }
                        } else if (var_f1 > lbl_80389074) {
                            if (temp_r3_3 > 0) {
                                M2C_FIELD(var_r23, u8 *, 0xF) = (u8) temp_r3_3;
                            }
                            M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80389038;
                        }
                    }
                }
                break;
            case 0x51C:                             /* switch 1 */
                temp_ret_8 = (void *) (fn_800C2D64(0x4FC));
                var_f1 = (*( f32 *)(void *)&(temp_ret_8));
                if ((u8) M2C_FIELD(temp_ret_8, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x51C);
                }
                break;
            case 0x4FD:                             /* switch 1 */
                temp_ret_9 = (void *) (fn_800C2D64(0x51C));
                var_f1 = (*( f32 *)(void *)&(temp_ret_9));
                if ((u8) M2C_FIELD(temp_ret_9, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x4FD);
                }
                break;
            case 0x511:                             /* switch 1 */
                temp_ret_10 = (void *) (fn_800C2D64(0x4FD));
                var_f1 = (*( f32 *)(void *)&(temp_ret_10));
                if ((u8) M2C_FIELD(temp_ret_10, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x511);
                }
                break;
            case 0x513:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_ret_11 = fn_80126B18(0U, 0x7D1U, var_f1, ((s32)0), ((s32)0));
                    var_f1 = (*( f32 *)(void *)&(temp_ret_11));
                    if (temp_ret_11 != 0) {
                        var_f1 = fn_800C25B8(0x513);
                    }
                }
                break;
            case 0x551:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_ret_12 = fn_80126B18(0U, 0xBEDU, var_f1, ((s32)0), ((s32)0));
                    var_f1 = (*( f32 *)(void *)&(temp_ret_12));
                    if (temp_ret_12 != 0) {
                        var_f1 = fn_800C25B8(0x551);
                    }
                }
                break;
            case 0x552:                             /* switch 1 */
                temp_ret_13 = (void *) (fn_800C2D64(0x551));
                var_f1 = (*( f32 *)(void *)&(temp_ret_13));
                if ((u8) M2C_FIELD(temp_ret_13, u8 *, 0xD) == 4) {
                    /* add `extern f32 fn_800C25B8(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    var_f1 = fn_800C25B8(0x552);
                }
                break;
            case 0x558:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_ret_14 = fn_80126B18(0U, 0x138BU, var_f1, ((s32)0), ((s32)0));
                    var_f1 = (*( f32 *)(void *)&(temp_ret_14));
                    if (temp_ret_14 != 0) {
                        var_f1 = fn_800C25B8(0x558);
                    }
                }
                break;
            case 0x559:                             /* switch 1 */
                temp_ret_15 = (void *) (fn_800C2D64(0x558));
                var_f1 = (*( f32 *)(void *)&(temp_ret_15));
                if ((u8) M2C_FIELD(temp_ret_15, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x559);
                }
                break;
            case 0x556:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_ret_16 = fn_80126B18(0U, 0x1786U, var_f1, ((s32)0), ((s32)0));
                    var_f1 = (*( f32 *)(void *)&(temp_ret_16));
                    if (temp_ret_16 != 0) {
                        var_f1 = fn_800C25B8(0x556);
                    }
                }
                break;
            case 0x557:                             /* switch 1 */
                temp_ret_17 = (void *) (fn_800C2D64(0x556));
                var_f1 = (*( f32 *)(void *)&(temp_ret_17));
                if ((u8) M2C_FIELD(temp_ret_17, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x557);
                }
                break;
            case 0x361:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_ret_18 = (void *) (fn_800C2D64(0x50D));
                    var_f1 = (*( f32 *)(void *)&(temp_ret_18));
                    if ((u8) M2C_FIELD(temp_ret_18, u8 *, 0xD) == 5) {
                        if ((s32) M2C_FIELD(var_r23, u8 *, 0xF) != temp_r27) {
                            M2C_FIELD(var_r23, u8 *, 0xF) = (u8) temp_r27;
                            if (fn_80015AB8(0) & 1) {
                                var_f1 = fn_800C25B8(0x361);
                            } else {
                                var_f1 = fn_800C25B8(0x383);
                            }
                        }
                    } else {
                        M2C_FIELD(var_r23, u8 *, 0xF) = (u8) temp_r27;
                    }
                } else {
                    temp_ret_19 = (void *) (fn_800C2D64(0x521));
                    var_f1 = (*( f32 *)(void *)&(temp_ret_19));
                    if ((u8) M2C_FIELD(temp_ret_19, u8 *, 0xD) == 5) {
                        if ((s32) M2C_FIELD(var_r23, u8 *, 0xF) != temp_r3_2) {
                            var_f1 = fn_800C25B8(0x383);
                            M2C_FIELD(var_r23, u8 *, 0xF) = (u8) temp_r3_2;
                        }
                    } else {
                        M2C_FIELD(var_r23, u8 *, 0xF) = (u8) temp_r3_2;
                    }
                }
                break;
            case 0x362:                             /* switch 1 */
                if ((u8) M2C_FIELD(var_r23, u8 *, 0xF) == 0) {
                    M2C_FIELD(var_r23, u8 *, 0xF) = temp_r22;
                }
                temp_ret_20 = (void *) (fn_800C2D64(0x361));
                var_f1 = (*( f32 *)(void *)&(temp_ret_20));
                if ((u8) M2C_FIELD(temp_ret_20, u8 *, 0xD) != 4) {
                    temp_ret_21 = (void *) (fn_800C2D64(0x383));
                    var_f1 = (*( f32 *)(void *)&(temp_ret_21));
                    if ((u8) M2C_FIELD(temp_ret_21, u8 *, 0xD) == 4) {
                        goto block_201;
                    }
                } else {
block_201:
                    if ((s32) M2C_FIELD(var_r23, u8 *, 0xF) != (s32) temp_r22) {
                        switch ((s32) temp_r22) {   /* switch 2; irregular */
                        case 1:                     /* switch 2 */
                            var_f1 = fn_800C25B8(0x362);
                            break;
                        case 2:                     /* switch 2 */
                            var_f1 = fn_800C25B8(0x363);
                            break;
                        case 3:                     /* switch 2 */
                            var_f1 = fn_800C25B8(0x364);
                            break;
                        }
                        M2C_FIELD(var_r23, u8 *, 0xF) = temp_r22;
                    }
                }
                break;
            case 0x50E:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_ret_22 = (void *) (fn_800C2D64(0x361));
                    var_f1 = (*( f32 *)(void *)&(temp_ret_22));
                    if ((u8) M2C_FIELD(temp_ret_22, u8 *, 0xD) != 4) {
                        temp_ret_23 = (void *) (fn_800C2D64(0x383));
                        var_f1 = (*( f32 *)(void *)&(temp_ret_23));
                        if ((u8) M2C_FIELD(temp_ret_23, u8 *, 0xD) == 4) {
                            goto block_215;
                        }
                    } else {
block_215:
                        if ((s32) M2C_FIELD(var_r23, u8 *, 0xF) != (s32) temp_r22) {
                            if (var_r21 >= 0x32) {
                                if ((s32) temp_r22 > 3) {
                                    var_f1 = fn_800C25B8(0x50E);
                                } else {
                                    goto block_219;
                                }
                            } else {
block_219:
                                if (var_r21 < 0x32) {
                                    if (fn_80015AB8(0) & 1) {
                                        var_f1 = fn_800C25B8(0x50F);
                                    } else {
                                        var_f1 = fn_800C25B8(0x510);
                                    }
                                }
                            }
                            M2C_FIELD(var_r23, u8 *, 0xF) = temp_r22;
                        }
                    }
                }
                break;
            case 0x392:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    if ((void *) M2C_FIELD(temp_r3, void **, 0x100) != NULL) {
                        var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                        if (var_f1 < lbl_80388FE8) {
                            M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        } else if (var_f1 > lbl_803890BC) {
                            var_f1 = fn_800C25B8(0x392);
                            M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80389038;
                        }
                    } else {
                        M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x504:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_ret_24 = fn_80126758(0x6F);
                    var_f1 = (*( f32 *)(void *)&(temp_ret_24));
                    M2C_FIELD(var_r23, u16 *, 0x10) = temp_ret_24;
                    temp_r0_2 = M2C_FIELD(var_r23, u8 *, 0xF);
                    switch ((s32) temp_r0_2) {      /* switch 3; irregular */
                    case 0:                         /* switch 3 */
                        if ((u16) M2C_FIELD(var_r23, u16 *, 0x10) >= 1U) {
                            var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                            if (var_f1 < lbl_80388FE8) {
                                M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            } else if (var_f1 > lbl_80388FE4) {
                                M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80389038;
                                var_f1 = fn_800C25B8(0x579);
                                M2C_FIELD(var_r23, u8 *, 0xF) = (u8) (M2C_FIELD(var_r23, u8 *, 0xF) + 1);
                            }
                        }
                        break;
                    case 1:                         /* switch 3 */
                        if ((u16) M2C_FIELD(var_r23, u16 *, 0x10) >= 3U) {
                            var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                            if (var_f1 < lbl_80388FE8) {
                                M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            } else if (var_f1 > lbl_80388FE4) {
                                M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80389038;
                                var_f1 = fn_800C25B8(0x566);
                                M2C_FIELD(var_r23, u8 *, 0xF) = (u8) (M2C_FIELD(var_r23, u8 *, 0xF) + 1);
                            }
                        }
                        break;
                    case 2:                         /* switch 3 */
                        if ((u16) M2C_FIELD(var_r23, u16 *, 0x10) >= 5U) {
                            var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                            if (var_f1 < lbl_80388FE8) {
                                M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            } else if (var_f1 > lbl_80388FE4) {
                                M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80389038;
                                var_f1 = fn_800C25B8(0x504);
                                M2C_FIELD(var_r23, u8 *, 0xF) = (u8) (M2C_FIELD(var_r23, u8 *, 0xF) + 1);
                            }
                        }
                        break;
                    }
                }
                break;
            case 0x397:                             /* switch 1 */
                temp_ret_25 = (void *) (fn_800C2D64(0x579));
                var_f1 = (*( f32 *)(void *)&(temp_ret_25));
                if ((u8) M2C_FIELD(temp_ret_25, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x397);
                }
                break;
            case 0x4F9:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (var_f1 > lbl_80388FEC) {
                        var_f1 = fn_800C25B8(0x4F9);
                    }
                }
                break;
            case 0x4FA:                             /* switch 1 */
                temp_ret_26 = (void *) (fn_800C2D64(0x4F9));
                var_f1 = (*( f32 *)(void *)&(temp_ret_26));
                if ((u8) M2C_FIELD(temp_ret_26, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x4FA);
                }
                break;
            case 0x4FB:                             /* switch 1 */
                temp_ret_27 = (void *) (fn_800C2D64(0x4FA));
                var_f1 = (*( f32 *)(void *)&(temp_ret_27));
                if ((u8) M2C_FIELD(temp_ret_27, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x4FB);
                }
                break;
            case 0x521:                             /* switch 1 */
                temp_ret_28 = (void *) (fn_800C2D64(0x4FB));
                var_f1 = (*( f32 *)(void *)&(temp_ret_28));
                if ((u8) M2C_FIELD(temp_ret_28, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x521);
                }
                break;
            case 0x522:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    if (temp_r3_2 == 0) {
                        if ((u8) M2C_FIELD(var_r23, u8 *, 0xF) == 0) {
                            if ((u8) M2C_FIELD(fn_800C2D64(0x521), u8 *, 0xD) == 4) {
                                M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                            var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                            if (var_f1 > lbl_80389068) {
                                var_f1 = fn_800C25B8(0x522);
                                M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80389038;
                                M2C_FIELD(var_r23, u8 *, 0xF) = (u8) (M2C_FIELD(var_r23, u8 *, 0xF) + 1);
                            }
                        } else {
                            var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                            if (var_f1 < lbl_80388FE8) {
                                M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            } else if (var_f1 > lbl_803890C0) {
                                var_f1 = fn_800C25B8(0x522);
                                M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80389038;
                            }
                        }
                    }
                }
                break;
            case 0x523:                             /* switch 1 */
                temp_ret_29 = (void *) (fn_800C2D64(0x522));
                var_f1 = (*( f32 *)(void *)&(temp_ret_29));
                if ((u8) M2C_FIELD(temp_ret_29, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x523);
                }
                break;
            case 0x527:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_r3_4 = M2C_FIELD(temp_r3, void **, 0x100);
                    if (temp_r3_4 != NULL) {
                        if ((u8) M2C_FIELD(temp_r3_4, u8 *, 4) == 6) {
                            var_f1 = fn_800C25B8(0x527);
                        }
                    }
                }
                break;
            case 0x538:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        if (temp_r27 == 1) {
                            temp_ret_30 = (void *) (fn_800C2D64(0x361));
                            var_f1 = (*( f32 *)(void *)&(temp_ret_30));
                            if ((u8) M2C_FIELD(temp_ret_30, u8 *, 0xD) != 4) {
                                temp_ret_31 = (void *) (fn_800C2D64(0x383));
                                var_f1 = (*( f32 *)(void *)&(temp_ret_31));
                                if ((u8) M2C_FIELD(temp_ret_31, u8 *, 0xD) == 4) {
                                    goto block_288;
                                }
                            } else {
block_288:
                                M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                        }
                    } else if (var_f1 > lbl_80389014) {
                        var_f1 = fn_800C25B8(0x538);
                    }
                }
                break;
            case 0x539:                             /* switch 1 */
                temp_ret_32 = (void *) (fn_800C2D64(0x538));
                var_f1 = (*( f32 *)(void *)&(temp_ret_32));
                if ((u8) M2C_FIELD(temp_ret_32, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x539);
                }
                break;
            case 0x53A:                             /* switch 1 */
                temp_ret_33 = (void *) (fn_800C2D64(0x539));
                var_f1 = (*( f32 *)(void *)&(temp_ret_33));
                if ((u8) M2C_FIELD(temp_ret_33, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x53A);
                }
                break;
            case 0x53B:                             /* switch 1 */
                temp_ret_34 = (void *) (fn_800C2D64(0x53A));
                var_f1 = (*( f32 *)(void *)&(temp_ret_34));
                if ((u8) M2C_FIELD(temp_ret_34, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x53B);
                }
                break;
            case 0x575:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    if (temp_r3_2 == 1) {
                        if (fn_80110780(1) != 1) {
                            if (fn_80110780(3) != 1) {
                                if (fn_80110780(2) != 1) {
                                    if ((u8) M2C_FIELD(fn_800C2D64(0x361), u8 *, 0xD) != 4) {
                                        if ((u8) M2C_FIELD(fn_800C2D64(0x383), u8 *, 0xD) == 4) {
                                            goto block_304;
                                        }
                                    } else {
block_304:
                                        if (M2C_FIELD(var_r23, f32 *, 0x1C) < lbl_80388FE8) {
                                            M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                        }
                                    }
                                } else {
                                    goto block_306;
                                }
                            } else {
                                goto block_306;
                            }
                        } else {
block_306:
                            M2C_FIELD(var_r23, u8 *, 0xD) = 5U;
                        }
                    }
                    var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                    if (var_f1 > lbl_80389054) {
                        var_f1 = fn_800C25B8(0x575);
                    }
                }
                break;
            case 0x576:                             /* switch 1 */
                temp_ret_35 = (void *) (fn_800C2D64(0x575));
                var_f1 = (*( f32 *)(void *)&(temp_ret_35));
                if ((u8) M2C_FIELD(temp_ret_35, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x576);
                }
                break;
            case 0x577:                             /* switch 1 */
                temp_ret_36 = (void *) (fn_800C2D64(0x576));
                var_f1 = (*( f32 *)(void *)&(temp_ret_36));
                if ((u8) M2C_FIELD(temp_ret_36, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x577);
                }
                break;
            case 0x578:                             /* switch 1 */
                temp_ret_37 = (void *) (fn_800C2D64(0x577));
                var_f1 = (*( f32 *)(void *)&(temp_ret_37));
                if ((u8) M2C_FIELD(temp_ret_37, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x578);
                }
                break;
            case 0x57A:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    if (temp_r3_2 == 4) {
                        if (fn_80110780(1) != 1) {
                            if (fn_80110780(3) != 1) {
                                if (fn_80110780(2) != 1) {
                                    if ((u8) M2C_FIELD(fn_800C2D64(0x361), u8 *, 0xD) != 4) {
                                        if ((u8) M2C_FIELD(fn_800C2D64(0x383), u8 *, 0xD) == 4) {
                                            goto block_322;
                                        }
                                    } else {
block_322:
                                        if (M2C_FIELD(var_r23, f32 *, 0x1C) < lbl_80388FE8) {
                                            M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                        }
                                    }
                                } else {
                                    goto block_324;
                                }
                            } else {
                                goto block_324;
                            }
                        } else {
block_324:
                            M2C_FIELD(var_r23, u8 *, 0xD) = 5U;
                        }
                    }
                    var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                    if (var_f1 > lbl_80389054) {
                        temp_ret_38 = (void *) (fn_800C2D64(0x578));
                        var_f1 = (*( f32 *)(void *)&(temp_ret_38));
                        if ((u8) M2C_FIELD(temp_ret_38, u8 *, 0xD) == 5) {
                            var_f1 = fn_800C25B8(0x57A);
                        }
                    }
                }
                break;
            case 0x57B:                             /* switch 1 */
                temp_ret_39 = (void *) (fn_800C2D64(0x57A));
                var_f1 = (*( f32 *)(void *)&(temp_ret_39));
                if ((u8) M2C_FIELD(temp_ret_39, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x57B);
                }
                break;
            case 0x57C:                             /* switch 1 */
                temp_ret_40 = (void *) (fn_800C2D64(0x57B));
                var_f1 = (*( f32 *)(void *)&(temp_ret_40));
                if ((u8) M2C_FIELD(temp_ret_40, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x57C);
                }
                break;
            case 0x57D:                             /* switch 1 */
                temp_ret_41 = (void *) (fn_800C2D64(0x57C));
                var_f1 = (*( f32 *)(void *)&(temp_ret_41));
                if ((u8) M2C_FIELD(temp_ret_41, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x57D);
                }
                break;
            case 0x57E:                             /* switch 1 */
                temp_ret_42 = (void *) (fn_800C2D64(0x57D));
                var_f1 = (*( f32 *)(void *)&(temp_ret_42));
                if ((u8) M2C_FIELD(temp_ret_42, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x57E);
                }
                break;
            case 0x50A:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    if (temp_r28 != 0) {
                        if ((s32) (temp_r28 - temp_r3_2) == 0) {
                            var_f1 = fn_800C25B8(0x50A);
                        }
                    }
                }
                break;
            case 0x50B:                             /* switch 1 */
                temp_ret_43 = (void *) (fn_800C2D64(0x50A));
                var_f1 = (*( f32 *)(void *)&(temp_ret_43));
                if ((u8) M2C_FIELD(temp_ret_43, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x50B);
                }
                break;
            case 0x512:                             /* switch 1 */
                temp_f2 = M2C_FIELD(var_r23, f32 *, 0x1C);
                var_f1 = lbl_80388FE8;
                if (temp_f2 < var_f1) {
                    if ((u8) M2C_FIELD(var_r23, u8 *, 0xF) != 0) {
                        if ((s16) M2C_FIELD(temp_r3, s16 *, 0xDE) < (s32) M2C_FIELD(var_r23, u16 *, 0x10)) {
                            temp_r3_5 = M2C_FIELD(temp_r3, void **, 0x100);
                            if (temp_r3_5 != NULL) {
                                if ((u8) M2C_FIELD(temp_r3_5, u8 *, 4) == 6) {
                                    if (M2C_FIELD(temp_r3_5, f32 *, 0x84) < var_f1) {
                                        var_f1 = fn_800C25B8(0x512);
                                        M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                    }
                                }
                            }
                        }
                        M2C_FIELD(var_r23, u16 *, 0x10) = (u16) M2C_FIELD(temp_r3, s16 *, 0xDE);
                    } else {
                        M2C_FIELD(var_r23, u16 *, 0x10) = (u16) M2C_FIELD(temp_r3, s16 *, 0xDE);
                        M2C_FIELD(var_r23, u8 *, 0xF) = (u8) (M2C_FIELD(var_r23, u8 *, 0xF) + 1);
                    }
                } else if (temp_f2 > lbl_80389074) {
                    M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80389038;
                    M2C_FIELD(var_r23, u8 *, 0xF) = 0U;
                }
                break;
            case 0x226:                             /* switch 1 */
                var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                if (var_f1 < lbl_80388FE8) {
                    temp_r31 = (s8) M2C_FIELD(&lbl_80385CC0, u8 *, 7);
                    if ((u16) M2C_FIELD(var_r23, u16 *, 0x10) == 0) {
                        M2C_FIELD(var_r23, u16 *, 0x10) = (u16) temp_r31;
                    }
                    if (temp_r31 != (s32) M2C_FIELD(var_r23, u16 *, 0x10)) {
                        if (fn_80015AB8(0) & 1) {
                            var_f1 = fn_800C25B8(0x3CB);
                        } else {
                            var_f1 = fn_800C25B8(0x226);
                        }
                        M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    }
                    M2C_FIELD(var_r23, u16 *, 0x10) = (u16) temp_r31;
                } else if (var_f1 > lbl_80389078) {
                    M2C_FIELD(var_r23, u16 *, 0x10) = 0U;
                    M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80389038;
                }
                break;
            case 0x637:                             /* switch 1 */
                var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                if (var_f1 < lbl_80388FE8) {
                    temp_ret_44 = fn_80126E1C(0x2D);
                    var_f1 = (*( f32 *)(void *)&(temp_ret_44));
                    temp_r3_6 = temp_ret_44;
                    if ((u8) M2C_FIELD(var_r23, u8 *, 0xF) == 0) {
                        M2C_FIELD(var_r23, u8 *, 0xF) = temp_r3_6;
                    }
                    if ((s32) M2C_FIELD(var_r23, u8 *, 0xF) != (s32) temp_r3_6) {
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0xA) == 6) {
                            if ((temp_ret_44 % 10) == 0) {
                                var_f1 = fn_800C25B8(0x637);
                                M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                        } else if ((temp_ret_44 % 5) == 0) {
                            var_f1 = fn_800C25B8(0x63E);
                            M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                    }
                    M2C_FIELD(var_r23, u8 *, 0xF) = temp_r3_6;
                } else if (var_f1 > lbl_803890C4) {
                    M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80389038;
                    M2C_FIELD(var_r23, u8 *, 0xF) = 0U;
                }
                break;
            case 0x53F:                             /* switch 1 */
                if ((void *) lbl_80386118 != NULL) {
                    var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        var_f1 = M2C_FIELD(lbl_80386118, f32 *, 0x6C);
                        if (var_f1 > lbl_803890C8) {
                            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                                temp_r0_3 = M2C_FIELD(var_r23, u8 *, 0xF);
                                switch (temp_r0_3) { /* switch 4 */
                                case 0:             /* switch 4 */
                                    var_f1 = fn_800C25B8(0x4FF);
                                    break;
                                case 1:             /* switch 4 */
                                    var_f1 = fn_800C25B8(0x507);
                                    break;
                                case 2:             /* switch 4 */
                                    var_f1 = fn_800C25B8(0x51D);
                                    break;
                                case 3:             /* switch 4 */
                                    var_f1 = fn_800C25B8(0x51E);
                                    break;
                                case 4:             /* switch 4 */
                                    var_f1 = fn_800C25B8(0x560);
                                    break;
                                case 5:             /* switch 4 */
                                    var_f1 = fn_800C25B8(0x56F);
                                    break;
                                case 6:             /* switch 4 */
                                    var_f1 = fn_800C25B8(0x553);
                                    break;
                                }
                                temp_r3_7 = M2C_FIELD(var_r23, u8 *, 0xF);
                                if (temp_r3_7 < 7U) {
                                    M2C_FIELD(var_r23, u8 *, 0xF) = (u8) (temp_r3_7 + 1);
                                }
                            } else {
                                temp_r0_4 = M2C_FIELD(var_r23, u16 *, 0x10);
                                switch ((s32) temp_r0_4) { /* switch 5; irregular */
                                case 0:             /* switch 5 */
                                    var_f1 = fn_800C25B8(0x53F);
                                    break;
                                case 1:             /* switch 5 */
                                    var_f1 = fn_800C25B8(0x573);
                                    break;
                                case 2:             /* switch 5 */
                                    var_f1 = fn_800C25B8(0x55A);
                                    break;
                                case 3:             /* switch 5 */
                                    var_f1 = fn_800C25B8(0x56A);
                                    break;
                                case 4:             /* switch 5 */
                                    var_f1 = fn_800C25B8(0x56C);
                                    break;
                                case 5:             /* switch 5 */
                                    var_f1 = fn_800C25B8(0x567);
                                    break;
                                }
                                temp_r3_8 = M2C_FIELD(var_r23, u16 *, 0x10);
                                if (temp_r3_8 < 6U) {
                                    M2C_FIELD(var_r23, u16 *, 0x10) = (u16) (temp_r3_8 + 1);
                                }
                            }
                            M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                    } else if (var_f1 > lbl_803890C4) {
                        M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x561:                             /* switch 1 */
                temp_ret_45 = (void *) (fn_800C2D64(0x560));
                var_f1 = (*( f32 *)(void *)&(temp_ret_45));
                if ((u8) M2C_FIELD(temp_ret_45, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x561);
                }
                break;
            case 0x570:                             /* switch 1 */
                temp_ret_46 = (void *) (fn_800C2D64(0x56F));
                var_f1 = (*( f32 *)(void *)&(temp_ret_46));
                if ((u8) M2C_FIELD(temp_ret_46, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x570);
                }
                break;
            case 0x571:                             /* switch 1 */
                temp_ret_47 = (void *) (fn_800C2D64(0x570));
                var_f1 = (*( f32 *)(void *)&(temp_ret_47));
                if ((u8) M2C_FIELD(temp_ret_47, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x571);
                }
                break;
            case 0x572:                             /* switch 1 */
                temp_ret_48 = (void *) (fn_800C2D64(0x571));
                var_f1 = (*( f32 *)(void *)&(temp_ret_48));
                if ((u8) M2C_FIELD(temp_ret_48, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x572);
                }
                break;
            case 0x554:                             /* switch 1 */
                temp_ret_49 = (void *) (fn_800C2D64(0x553));
                var_f1 = (*( f32 *)(void *)&(temp_ret_49));
                if ((u8) M2C_FIELD(temp_ret_49, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x554);
                }
                break;
            case 0x555:                             /* switch 1 */
                temp_ret_50 = (void *) (fn_800C2D64(0x554));
                var_f1 = (*( f32 *)(void *)&(temp_ret_50));
                if ((u8) M2C_FIELD(temp_ret_50, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x555);
                }
                break;
            case 0x540:                             /* switch 1 */
                temp_ret_51 = (void *) (fn_800C2D64(0x53F));
                var_f1 = (*( f32 *)(void *)&(temp_ret_51));
                if ((u8) M2C_FIELD(temp_ret_51, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x540);
                }
                break;
            case 0x541:                             /* switch 1 */
                temp_ret_52 = (void *) (fn_800C2D64(0x540));
                var_f1 = (*( f32 *)(void *)&(temp_ret_52));
                if ((u8) M2C_FIELD(temp_ret_52, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x541);
                }
                break;
            case 0x542:                             /* switch 1 */
                temp_ret_53 = (void *) (fn_800C2D64(0x541));
                var_f1 = (*( f32 *)(void *)&(temp_ret_53));
                if ((u8) M2C_FIELD(temp_ret_53, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x542);
                }
                break;
            case 0x543:                             /* switch 1 */
                temp_ret_54 = (void *) (fn_800C2D64(0x542));
                var_f1 = (*( f32 *)(void *)&(temp_ret_54));
                if ((u8) M2C_FIELD(temp_ret_54, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x543);
                }
                break;
            case 0x574:                             /* switch 1 */
                temp_ret_55 = (void *) (fn_800C2D64(0x573));
                var_f1 = (*( f32 *)(void *)&(temp_ret_55));
                if ((u8) M2C_FIELD(temp_ret_55, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x574);
                }
                break;
            case 0x55B:                             /* switch 1 */
                temp_ret_56 = (void *) (fn_800C2D64(0x55A));
                var_f1 = (*( f32 *)(void *)&(temp_ret_56));
                if ((u8) M2C_FIELD(temp_ret_56, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x55B);
                }
                break;
            case 0x56B:                             /* switch 1 */
                temp_ret_57 = (void *) (fn_800C2D64(0x56A));
                var_f1 = (*( f32 *)(void *)&(temp_ret_57));
                if ((u8) M2C_FIELD(temp_ret_57, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x56B);
                }
                break;
            case 0x56D:                             /* switch 1 */
                temp_ret_58 = (void *) (fn_800C2D64(0x56C));
                var_f1 = (*( f32 *)(void *)&(temp_ret_58));
                if ((u8) M2C_FIELD(temp_ret_58, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x56D);
                }
                break;
            case 0x56E:                             /* switch 1 */
                temp_ret_59 = (void *) (fn_800C2D64(0x56D));
                var_f1 = (*( f32 *)(void *)&(temp_ret_59));
                if ((u8) M2C_FIELD(temp_ret_59, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x56E);
                }
                break;
            case 0x568:                             /* switch 1 */
                temp_ret_60 = (void *) (fn_800C2D64(0x567));
                var_f1 = (*( f32 *)(void *)&(temp_ret_60));
                if ((u8) M2C_FIELD(temp_ret_60, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x568);
                }
                break;
            case 0x569:                             /* switch 1 */
                temp_ret_61 = (void *) (fn_800C2D64(0x568));
                var_f1 = (*( f32 *)(void *)&(temp_ret_61));
                if ((u8) M2C_FIELD(temp_ret_61, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x569);
                }
                break;
            case 0x31:                              /* switch 1 */
                temp_r3_9 = M2C_FIELD(temp_r3, void **, 0x100);
                if (temp_r3_9 != NULL) {
                    if ((u8) M2C_FIELD(temp_r3_9, u8 *, 4) != 6) {
                        goto block_447;
                    }
                } else {
block_447:
                    var_f1 = M2C_FIELD(var_r23, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        temp_r31_2 = (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x44);
                        if (temp_r31_2 > (s32) M2C_FIELD(var_r23, u8 *, 0xF)) {
                            temp_ret_62 = fn_80015AB8(0);
                            var_f1 = (*( f32 *)(void *)&(temp_ret_62));
                            if ((s32) (temp_ret_62 % 100) < 0x1E) {
                                if ((s32) (fn_80015AB8(0) % 100) < 0x32) {
                                    var_f1 = fn_800C25B8(0x31);
                                } else {
                                    temp_r0_5 = fn_80015AB8(0) % 5;
                                    switch (temp_r0_5) { /* switch 6; irregular */
                                    default:        /* switch 6 */
                                        var_f1 = fn_800C25B8(0x20A);
                                        break;
                                    case 1:         /* switch 6 */
                                        var_f1 = fn_800C25B8(0x20B);
                                        break;
                                    case 2:         /* switch 6 */
                                        var_f1 = fn_800C25B8(0x20C);
                                        break;
                                    case 3:         /* switch 6 */
                                        var_f1 = fn_800C25B8(0x20D);
                                        break;
                                    case 4:         /* switch 6 */
                                        var_f1 = fn_800C25B8(0x20E);
                                        break;
                                    }
                                }
                            }
                            M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                        M2C_FIELD(var_r23, u8 *, 0xF) = (u8) temp_r31_2;
                    } else if (var_f1 > lbl_803890C4) {
                        M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x162:                             /* switch 1 */
                temp_ret_63 = (void *) (fn_800C2D64(0x31));
                var_f1 = (*( f32 *)(void *)&(temp_ret_63));
                if ((u8) M2C_FIELD(temp_ret_63, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x162);
                }
                break;
            }
        }
        var_r24 += 1;
        var_r23 += 0x20;
        goto loop_472;
    }
    return 0;
}
