#include "types.h"

f32 fn_800C25B8(M2C_UNK);                           /* extern */
M2C_UNK fn_80106DBC(s32 *, f32 *, s32, void *);     /* extern */
s32 fn_80126758(M2C_UNK);                           /* extern */
u8 fn_80126778(M2C_UNK);                            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8024E584;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_803854BC;
extern u8 lbl_80385E10;
extern void *__restrict lbl_80385F88;
extern void *__restrict lbl_80385F8C;
extern const f32 lbl_80388FE8;
extern const f32 lbl_80388FEC;
extern const f32 lbl_80388FF0;
extern f32 lbl_80389010;
extern f32 lbl_80389014;
extern const f32 lbl_80389038;
extern const f32 lbl_80389068;
extern const f32 lbl_80389074;
extern const f32 lbl_80389078;
extern f32 lbl_80389080;
extern f32 lbl_80389098;
extern f32 lbl_803890B8;
extern const f32 lbl_803890C4;
extern const f32 lbl_803890C8;
extern const f32 lbl_803890CC;
extern const f32 lbl_803890D8;
extern const f32 lbl_803890E0;
extern f32 lbl_803890E4;

u32 fn_800BB370(u32 arg0, u32 arg1, f32 farg0) {
    s32 spC;
    f32 sp8;
    M2C_UNK *var_r25;
    f32 temp_f1;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f31;
    s16 temp_ret_72;
    s16 temp_ret_73;
    s16 var_r4;
    s32 temp_r0_10;
    s32 temp_r0_6;
    s32 temp_r23;
    s32 temp_r24;
    s32 temp_r24_2;
    s32 temp_r24_3;
    s32 temp_r24_4;
    s32 temp_r3_13;
    s32 temp_r3_7;
    s32 temp_r5;
    s32 temp_ret_54;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r26;
    s32 var_r5;
    s32 var_r6;
    s8 temp_r29;
    s8 var_r0_10;
    s8 var_r0_3;
    s8 var_r0_4;
    s8 var_r0_5;
    s8 var_r0_6;
    s8 var_r0_7;
    s8 var_r0_8;
    s8 var_r0_9;
    u16 temp_r0;
    u16 temp_r0_11;
    u16 temp_r0_3;
    u16 temp_r0_8;
    u16 temp_r24_5;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_10;
    u32 temp_ret_11;
    u32 temp_ret_12;
    u32 temp_ret_13;
    u32 temp_ret_14;
    u32 temp_ret_15;
    u32 temp_ret_16;
    u32 temp_ret_17;
    u32 temp_ret_18;
    u32 temp_ret_19;
    u32 temp_ret_20;
    u32 temp_ret_21;
    u32 temp_ret_22;
    u32 temp_ret_23;
    u32 temp_ret_24;
    u32 temp_ret_25;
    u32 temp_ret_26;
    u32 temp_ret_27;
    u32 temp_ret_28;
    u32 temp_ret_29;
    u32 temp_ret_2;
    u32 temp_ret_30;
    u32 temp_ret_31;
    u32 temp_ret_32;
    u32 temp_ret_33;
    u32 temp_ret_34;
    u32 temp_ret_35;
    u32 temp_ret_36;
    u32 temp_ret_37;
    u32 temp_ret_38;
    u32 temp_ret_39;
    u32 temp_ret_3;
    u32 temp_ret_40;
    u32 temp_ret_41;
    u32 temp_ret_42;
    u32 temp_ret_43;
    u32 temp_ret_44;
    u32 temp_ret_45;
    u32 temp_ret_46;
    u32 temp_ret_47;
    u32 temp_ret_48;
    u32 temp_ret_49;
    u32 temp_ret_4;
    u32 temp_ret_50;
    u32 temp_ret_51;
    u32 temp_ret_52;
    u32 temp_ret_58;
    u32 temp_ret_59;
    u32 temp_ret_5;
    u32 temp_ret_62;
    u32 temp_ret_64;
    u32 temp_ret_65;
    u32 temp_ret_66;
    u32 temp_ret_67;
    u32 temp_ret_68;
    u32 temp_ret_69;
    u32 temp_ret_6;
    u32 temp_ret_70;
    u32 temp_ret_71;
    u32 temp_ret_74;
    u32 temp_ret_75;
    u32 temp_ret_76;
    u32 temp_ret_77;
    u32 temp_ret_78;
    u32 temp_ret_79;
    u32 temp_ret_7;
    u32 temp_ret_80;
    u32 temp_ret_81;
    u32 temp_ret_82;
    u32 temp_ret_83;
    u32 temp_ret_84;
    u32 temp_ret_85;
    u32 temp_ret_86;
    u32 temp_ret_87;
    u32 temp_ret_88;
    u32 temp_ret_89;
    u32 temp_ret_8;
    u32 temp_ret_90;
    u32 temp_ret_91;
    u32 temp_ret_92;
    u32 temp_ret_93;
    u32 temp_ret_94;
    u32 temp_ret_9;
    u32 var_r24;
    u8 temp_r0_12;
    u8 temp_r0_13;
    u8 temp_r0_2;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_7;
    u8 temp_r0_9;
    u8 temp_r3_14;
    u8 temp_r3_3;
    u8 temp_r3_4;
    u8 temp_r3_5;
    u8 temp_r3_6;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 temp_ret_53;
    u8 temp_ret_55;
    u8 temp_ret_56;
    u8 temp_ret_57;
    u8 temp_ret_60;
    u8 temp_ret_61;
    u8 temp_ret_63;
    void *__restrict temp_r27;
    void *__restrict temp_r3_10;
    void *__restrict temp_r3_11;
    void *__restrict temp_r3_12;
    void *__restrict temp_r3_15;
    void *__restrict temp_r3_2;
    void *__restrict temp_r3_8;
    void *__restrict temp_r3_9;
    void *__restrict temp_r6;

    temp_ret = fn_8001DBB8(0U);
    var_f1 = M2C_BITWISE(f32, temp_ret);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        return 0U;
    }
    if ((s16) M2C_FIELD(temp_r3, s16 *, 0xDE) <= 0) {
        return 0U;
    }
    temp_r27 = lbl_80385F88;
    temp_r29 = (s8) lbl_80385E10;
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xE) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 5U)) {
        if (temp_r27 != NULL) {
            var_r5 = M2C_FIELD(temp_r27, s32 *, 0x184);
        } else {
            var_r5 = 0;
        }
        if (temp_r27 != NULL) {
            var_r0 = M2C_FIELD(temp_r27, s32 *, 0x180);
        } else {
            var_r0 = 0;
        }
        var_r6 = var_r0;
        if (var_r5 != 0) {
            var_f1 = lbl_80389098 * (f32) (var_r5 - var_r0);
            var_f31 = var_f1 / (f32) var_r5;
        } else {
            var_f31 = lbl_80389098;
        }
    } else {
        var_f31 = lbl_80389098;
        var_r5 = 0;
        var_r6 = 0;
    }
    var_r25 = &lbl_8024E584;
    var_r26 = 0;
loop_738:
    if (var_r26 < (s32) lbl_803854BC) {
        if (((u8) M2C_FIELD(var_r25, u8 *, 0xD) != 0) || (var_f1 = M2C_FIELD(var_r25, f32 *, 0x18), ((var_f1 > lbl_80388FE8) != 0))) {
            var_r0_2 = 1;
        } else {
            var_r0_2 = 0;
        }
        if (var_r0_2 == 0) {
            temp_r0 = M2C_FIELD(var_r25, u16 *, 4);
            switch ((s32) temp_r0) {                /* switch 1; irregular */
            case 0x244:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (var_f1 > lbl_80388FF0) {
                        var_f1 = fn_800C25B8(0x244);
                    }
                }
                break;
            case 0x245:                             /* switch 1 */
                temp_ret_2 = fn_800C2D64(0x244U);
                var_f1 = M2C_BITWISE(f32, temp_ret_2);
                if ((u8) M2C_FIELD(temp_ret_2, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x245);
                }
                break;
            case 0x232:                             /* switch 1 */
                temp_ret_3 = fn_800C2D64(0x245U);
                var_f1 = M2C_BITWISE(f32, temp_ret_3);
                if ((u8) M2C_FIELD(temp_ret_3, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x232);
                }
                break;
            case 0x246:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                    if (temp_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    }
                    temp_ret_4 = fn_80126B18(0U, 0xC8U, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
                    if ((temp_ret_4 != 0) || (temp_ret_5 = fn_80126B18(0U, 0x190U, M2C_BITWISE(f32, temp_ret_4), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)), ((temp_ret_5 == 0) == 0)) || (fn_80126B18(0U, 0x258U, M2C_BITWISE(f32, temp_ret_5), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)) != 0)) {
                        temp_ret_6 = fn_800C2D64(0x246U);
                        var_f1 = M2C_BITWISE(f32, temp_ret_6);
                        M2C_FIELD(temp_ret_6, s8 *, 0xD) = 5;
                    } else {
                        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                        if (var_f1 > lbl_80389078) {
                            var_f1 = fn_800C25B8(0x246);
                        }
                    }
                }
                break;
            case 0x25E:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x246U), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x25E);
                }
                temp_ret_7 = fn_800C2D64(0x25DU);
                var_f1 = M2C_BITWISE(f32, temp_ret_7);
                if ((u8) M2C_FIELD(temp_ret_7, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x25E);
                }
                break;
            case 0x25D:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r29 > 0)) {
                    var_f1_2 = M2C_FIELD(var_r25, f32 *, 0x1C);
                    if (var_f1_2 < lbl_80388FE8) {
                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (var_f1_2 > lbl_80389074) {
                        var_f1_2 = fn_800C25B8(0x25D);
                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                    temp_ret_8 = fn_80126B18(0U, 0xC8U, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
                    var_f1 = M2C_BITWISE(f32, temp_ret_8);
                    if ((temp_ret_8 != 0) || (temp_ret_9 = fn_80126B18(0U, 0x190U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)), var_f1 = M2C_BITWISE(f32, temp_ret_9), ((temp_ret_9 == 0) == 0)) || (temp_ret_10 = fn_80126B18(0U, 0x258U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)), var_f1 = M2C_BITWISE(f32, temp_ret_10), ((temp_ret_10 == 0) == 0))) {
                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x23D:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && ((temp_ret_11 = fn_80126B18(0U, 0xC8U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)), ((temp_ret_11 == 0) == 0)) || (temp_ret_12 = fn_80126B18(0U, 0x190U, M2C_BITWISE(f32, temp_ret_11), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)), ((temp_ret_12 == 0) == 0)) || (temp_ret_13 = fn_80126B18(0U, 0x258U, M2C_BITWISE(f32, temp_ret_12), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)), var_f1 = M2C_BITWISE(f32, temp_ret_13), ((temp_ret_13 == 0) == 0)))) {
                    var_f1 = fn_800C25B8(0x23D);
                }
                break;
            case 0x23E:                             /* switch 1 */
                temp_ret_14 = fn_800C2D64(0x23DU);
                var_f1 = M2C_BITWISE(f32, temp_ret_14);
                if ((u8) M2C_FIELD(temp_ret_14, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x23E);
                }
                break;
            case 0x23F:                             /* switch 1 */
                temp_ret_15 = fn_800C2D64(0x23EU);
                var_f1 = M2C_BITWISE(f32, temp_ret_15);
                if ((u8) M2C_FIELD(temp_ret_15, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x23F);
                }
                break;
            case 0x24B:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    if (temp_r29 == 3) {
                        if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) == 0) {
                            temp_ret_16 = fn_80126B18(0U, 0xC8U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
                            var_f1 = M2C_BITWISE(f32, temp_ret_16);
                            if ((temp_ret_16 != 0) || (temp_ret_17 = fn_80126B18(0U, 0x190U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)), var_f1 = M2C_BITWISE(f32, temp_ret_17), ((temp_ret_17 == 0) == 0)) || (temp_ret_18 = fn_80126B18(0U, 0x258U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)), var_f1 = M2C_BITWISE(f32, temp_ret_18), ((temp_ret_18 == 0) == 0))) {
                                M2C_FIELD(var_r25, u8 *, 0xF) = 1U;
                            }
                        } else {
                            var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                            if (var_f1 < lbl_80388FE8) {
                                M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            } else if (var_f1 > lbl_80389078) {
                                var_f1 = fn_800C25B8(0x24B);
                            }
                        }
                    } else {
                        temp_ret_19 = fn_800C2D64(0x24BU);
                        var_f1 = M2C_BITWISE(f32, temp_ret_19);
                        M2C_FIELD(temp_ret_19, s8 *, 0xD) = 5;
                    }
                }
                break;
            case 0x24C:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    if ((void *) lbl_80385F8C != NULL) {
                        var_r0_3 = (s8) M2C_FIELD(lbl_80385F8C, u8 *, 0x148);
                    } else {
                        var_r0_3 = 0;
                    }
                    if (var_r0_3 != 0) {
                        var_f1 = fn_800C25B8(0x24C);
                    }
                }
                break;
            case 0x240:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_r0_2 = M2C_FIELD(var_r25, u8 *, 0xF);
                    if (temp_r0_2 != 0) {
                        if (((s32) temp_r0_2 != temp_r29) && (temp_r29 == 2)) {
                            var_f1 = fn_800C25B8(0x240);
                        }
                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                    } else {
                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                    }
                }
                break;
            case 0x241:                             /* switch 1 */
                temp_ret_20 = fn_800C2D64(0x240U);
                var_f1 = M2C_BITWISE(f32, temp_ret_20);
                if ((u8) M2C_FIELD(temp_ret_20, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x241);
                }
                break;
            case 0x24E:                             /* switch 1 */
                if (((u8) M2C_FIELD(fn_800C2D64(0x241U), u8 *, 0xD) == 4) && (M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                }
                var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                if (var_f1 > lbl_80389014) {
                    var_f1 = fn_800C25B8(0x24E);
                }
                break;
            case 0x238:                             /* switch 1 */
                temp_ret_21 = fn_800C2D64(0x24EU);
                var_f1 = M2C_BITWISE(f32, temp_ret_21);
                if ((u8) M2C_FIELD(temp_ret_21, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x238);
                }
                break;
            case 0x231:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    var_r24 = 0;
                    if (!(M2C_FIELD(var_r25, u16 *, 0x10) & 1)) {
                        temp_ret_22 = fn_80126B18(0U, 0x4B0U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
                        var_f1 = M2C_BITWISE(f32, temp_ret_22);
                        if (temp_ret_22 != 0) {
                            var_r24 = 1;
                        }
                    }
                    if (!(M2C_FIELD(var_r25, u16 *, 0x10) & 2)) {
                        temp_ret_23 = fn_80126B18(0U, 0x578U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
                        var_f1 = M2C_BITWISE(f32, temp_ret_23);
                        if (temp_ret_23 != 0) {
                            var_r24 |= 2;
                        }
                    }
                    if (!(M2C_FIELD(var_r25, u16 *, 0x10) & 4)) {
                        temp_ret_24 = fn_80126B18(0U, 0x640U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
                        var_f1 = M2C_BITWISE(f32, temp_ret_24);
                        if (temp_ret_24 != 0) {
                            var_r24 |= 4;
                        }
                    }
                    temp_r0_3 = M2C_FIELD(var_r25, u16 *, 0x10);
                    if (temp_r0_3 == 0) {
                        M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (temp_r0_3 | var_r24);
                    } else if ((var_r24 != 0) && ((s32) M2C_FIELD(var_r25, u8 *, 0xF) != temp_r29)) {
                        if (temp_r29 == 2) {
                            temp_ret_25 = fn_800C2D64(0x238U);
                            var_f1 = M2C_BITWISE(f32, temp_ret_25);
                            if ((u8) M2C_FIELD(temp_ret_25, u8 *, 0xD) == 5) {
                                var_f1 = fn_800C25B8(0x231);
                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                                M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) | var_r24);
                            }
                        } else if (temp_r29 == 1) {
                            temp_ret_26 = fn_800C2D64(0x253U);
                            var_f1 = M2C_BITWISE(f32, temp_ret_26);
                            if ((u8) M2C_FIELD(temp_ret_26, u8 *, 0xD) == 5) {
                                var_f1 = fn_800C25B8(0x231);
                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                                M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) | var_r24);
                            }
                        }
                    }
                }
                break;
            case 0x247:                             /* switch 1 */
                temp_ret_27 = fn_800C2D64(0x231U);
                var_f1 = M2C_BITWISE(f32, temp_ret_27);
                if (((u8) M2C_FIELD(temp_ret_27, u8 *, 0xD) == 4) && (temp_r29 == 2)) {
                    var_f1 = fn_800C25B8(0x247);
                }
                break;
            case 0x248:                             /* switch 1 */
                temp_ret_28 = fn_800C2D64(0x247U);
                var_f1 = M2C_BITWISE(f32, temp_ret_28);
                if ((u8) M2C_FIELD(temp_ret_28, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x248);
                }
                break;
            case 0x249:                             /* switch 1 */
                temp_ret_29 = fn_800C2D64(0x248U);
                var_f1 = M2C_BITWISE(f32, temp_ret_29);
                if ((u8) M2C_FIELD(temp_ret_29, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x249);
                }
                break;
            case 0x24A:                             /* switch 1 */
                temp_ret_30 = fn_800C2D64(0x249U);
                var_f1 = M2C_BITWISE(f32, temp_ret_30);
                if ((u8) M2C_FIELD(temp_ret_30, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x24A);
                }
                break;
            case 0x254:                             /* switch 1 */
                temp_ret_31 = fn_800C2D64(0x231U);
                var_f1 = M2C_BITWISE(f32, temp_ret_31);
                if (((u8) M2C_FIELD(temp_ret_31, u8 *, 0xD) == 4) && (temp_r29 == 1)) {
                    var_f1 = fn_800C25B8(0x254);
                }
                break;
            case 0x250:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_r0_4 = M2C_FIELD(var_r25, u8 *, 0xF);
                    if (temp_r0_4 != 0) {
                        if (((s32) temp_r0_4 != temp_r29) && (temp_r29 == 1)) {
                            var_f1 = fn_800C25B8(0x250);
                        }
                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                    } else {
                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                    }
                }
                break;
            case 0x242:                             /* switch 1 */
                temp_ret_32 = fn_800C2D64(0x250U);
                var_f1 = M2C_BITWISE(f32, temp_ret_32);
                if ((u8) M2C_FIELD(temp_ret_32, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x242);
                }
                break;
            case 0x251:                             /* switch 1 */
                if (((u8) M2C_FIELD(fn_800C2D64(0x242U), u8 *, 0xD) == 4) && (M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                }
                var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                if (var_f1 > lbl_80389068) {
                    var_f1 = fn_800C25B8(0x251);
                }
                break;
            case 0x253:                             /* switch 1 */
                temp_ret_33 = fn_800C2D64(0x251U);
                var_f1 = M2C_BITWISE(f32, temp_ret_33);
                if ((u8) M2C_FIELD(temp_ret_33, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x253);
                }
                break;
            case 0x239:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (var_f1 > lbl_803890D8) {
                        if (temp_r29 >= 1) {
                            var_f1 = fn_800C25B8(0x239);
                        } else {
                            temp_ret_34 = fn_800C2D64(0x239U);
                            var_f1 = M2C_BITWISE(f32, temp_ret_34);
                            M2C_FIELD(temp_ret_34, s8 *, 0xD) = 5;
                        }
                    }
                }
                break;
            case 0x23A:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_ret_35 = fn_800C2D64(0x239U);
                    var_f1 = M2C_BITWISE(f32, temp_ret_35);
                    if ((u8) M2C_FIELD(temp_ret_35, u8 *, 0xD) == 4) {
                        var_f1 = fn_800C25B8(0x23A);
                    }
                }
                break;
            case 0x23B:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_ret_36 = fn_800C2D64(0x23AU);
                    var_f1 = M2C_BITWISE(f32, temp_ret_36);
                    if ((u8) M2C_FIELD(temp_ret_36, u8 *, 0xD) == 4) {
                        var_f1 = fn_800C25B8(0x23B);
                    }
                }
                break;
            case 0x258:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_r0_5 = M2C_FIELD(var_r25, u8 *, 0xF);
                    if (temp_r0_5 != 0) {
                        if (((s32) temp_r0_5 != temp_r29) && (temp_r29 == 0)) {
                            var_f1 = fn_800C25B8(0x258);
                        }
                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                    } else {
                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                    }
                }
                break;
            case 0x259:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_ret_37 = fn_800C2D64(0x258U);
                    var_f1 = M2C_BITWISE(f32, temp_ret_37);
                    if ((u8) M2C_FIELD(temp_ret_37, u8 *, 0xD) == 4) {
                        var_f1 = fn_800C25B8(0x259);
                    }
                }
                break;
            case 0x25A:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) == 0) {
                        temp_ret_38 = fn_800C2D64(0x259U);
                        var_f1 = M2C_BITWISE(f32, temp_ret_38);
                        if ((u8) M2C_FIELD(temp_ret_38, u8 *, 0xD) == 4) {
                            var_f1 = fn_800C25B8(0x25A);
                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                        }
                    } else {
                        temp_ret_39 = fn_80126B18(0U, 0x3E8U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
                        var_f1 = M2C_BITWISE(f32, temp_ret_39);
                        if (temp_ret_39 == 0) {
                            var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                            if (var_f1 > lbl_80389074) {
                                var_f1 = fn_800C25B8(0x25A);
                            }
                        } else {
                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                    }
                }
                break;
            case 0x23C:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) == 0) {
                        if (var_f1 < lbl_803890B8) {
                            temp_ret_40 = fn_800C2D64(0x25AU);
                            var_f1 = M2C_BITWISE(f32, temp_ret_40);
                            if ((u8) M2C_FIELD(temp_ret_40, u8 *, 0xD) == 4) {
                                M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                M2C_FIELD(var_r25, u8 *, 0xF) = 1U;
                            }
                        } else {
                            temp_ret_41 = fn_800C2D64(0x23CU);
                            var_f1 = M2C_BITWISE(f32, temp_ret_41);
                            M2C_FIELD(temp_ret_41, s8 *, 0xD) = 5;
                        }
                    } else if (var_f1 > lbl_80389068) {
                        var_f1 = fn_800C25B8(0x23C);
                    }
                }
                break;
            case 0x25F:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_ret_42 = fn_800C2D64(0x23CU);
                    var_f1 = M2C_BITWISE(f32, temp_ret_42);
                    if ((u8) M2C_FIELD(temp_ret_42, u8 *, 0xD) == 4) {
                        var_f1 = fn_800C25B8(0x25F);
                    }
                }
                break;
            case 0x260:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_ret_43 = fn_800C2D64(0x25FU);
                    var_f1 = M2C_BITWISE(f32, temp_ret_43);
                    if ((u8) M2C_FIELD(temp_ret_43, u8 *, 0xD) == 4) {
                        var_f1 = fn_800C25B8(0x260);
                    }
                }
                break;
            case 0x243:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r29 == 0)) {
                    temp_ret_44 = fn_80126B18(0U, 0x3E8U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
                    var_f1 = M2C_BITWISE(f32, temp_ret_44);
                    if (temp_ret_44 != 0) {
                        temp_ret_45 = fn_80126B18(0U, 0x3EDU, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
                        var_f1 = M2C_BITWISE(f32, temp_ret_45);
                        if (temp_ret_45 == 0) {
                            var_f1 = fn_800C25B8(0x243);
                        }
                    }
                }
                break;
            case 0x25B:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_r3_2 = M2C_FIELD(temp_r3, void **, 0x100);
                    if ((temp_r3_2 != NULL) && ((u8) M2C_FIELD(temp_r3_2, u8 *, 4) == 7) && ((temp_ret_46 = fn_80126B18(0U, 0x3E9U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)), ((temp_ret_46 == 0) == 0)) || (temp_ret_47 = fn_80126B18(0U, 0x3EAU, M2C_BITWISE(f32, temp_ret_46), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)), var_f1 = M2C_BITWISE(f32, temp_ret_47), ((temp_ret_47 == 0) == 0)))) {
                        var_f1 = fn_800C25B8(0x25B);
                    }
                }
                break;
            case 0x233:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r29 > 0)) {
                    temp_ret_48 = fn_80126B18(0U, 0x3E8U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
                    var_f1 = M2C_BITWISE(f32, temp_ret_48);
                    if (temp_ret_48 != 0) {
                        var_f1 = fn_800C25B8(0x233);
                    }
                }
                break;
            case 0x234:                             /* switch 1 */
                temp_ret_49 = fn_800C2D64(0x233U);
                var_f1 = M2C_BITWISE(f32, temp_ret_49);
                if ((u8) M2C_FIELD(temp_ret_49, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x234);
                }
                break;
            case 0x25C:                             /* switch 1 */
                temp_ret_50 = fn_800C2D64(0x234U);
                var_f1 = M2C_BITWISE(f32, temp_ret_50);
                if ((u8) M2C_FIELD(temp_ret_50, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x25C);
                }
                break;
            case 0x262:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (var_f1 > lbl_80388FF0) {
                        var_f1 = fn_800C25B8(0x262);
                    }
                }
                break;
            case 0x263:                             /* switch 1 */
                if (((u8) M2C_FIELD(fn_800C2D64(0x262U), u8 *, 0xD) == 4) && (M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                }
                var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                if (var_f1 > lbl_80388FEC) {
                    var_f1 = fn_800C25B8(0x263);
                }
                break;
            case 0x264:                             /* switch 1 */
                temp_ret_51 = fn_800C2D64(0x263U);
                var_f1 = M2C_BITWISE(f32, temp_ret_51);
                if ((u8) M2C_FIELD(temp_ret_51, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x264);
                }
                break;
            case 0x268:                             /* switch 1 */
                if (((u8) M2C_FIELD(fn_800C2D64(0x264U), u8 *, 0xD) == 4) && (M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                }
                var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                if (var_f1 > lbl_80388FF0) {
                    var_f1 = fn_800C25B8(0x268);
                }
                break;
            case 0x269:                             /* switch 1 */
                temp_ret_52 = fn_800C2D64(0x268U);
                var_f1 = M2C_BITWISE(f32, temp_ret_52);
                if ((u8) M2C_FIELD(temp_ret_52, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x269);
                }
                break;
            case 0x261:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_ret_53 = fn_80126D64();
                    var_f1 = M2C_BITWISE(f32, temp_ret_53);
                    if (temp_ret_53 <= 0x22U) {
                        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                        if (var_f1 < lbl_80388FE8) {
                            temp_ret_54 = fn_80126E1C(0x33);
                            var_f1 = M2C_BITWISE(f32, temp_ret_54);
                            if ((temp_ret_54 % 20) == 0) {
                                var_f1 = fn_800C25B8(0x261);
                                M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                        } else if (var_f1 > lbl_803890C4) {
                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                        }
                    }
                }
                break;
            case 0x26E:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_ret_55 = fn_80126D64();
                    var_f1 = M2C_BITWISE(f32, temp_ret_55);
                    temp_r3_3 = temp_ret_55;
                    if ((temp_r3_3 != 0) && ((u32) (temp_r3_3 & 0xF) == 1)) {
                        temp_r24 = fn_80126758(0x33);
                        temp_ret_56 = fn_80126778(0x33);
                        var_f1 = M2C_BITWISE(f32, temp_ret_56);
                        if ((s32) ((s32) (temp_ret_56 * 0x64) / temp_r24) > 0x32) {
                            var_f1 = fn_800C25B8(0x26E);
                        }
                    }
                }
                break;
            case 0x26F:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_ret_57 = fn_80126D64();
                    var_f1 = M2C_BITWISE(f32, temp_ret_57);
                    temp_r3_4 = temp_ret_57;
                    if ((temp_r3_4 != 0) && ((u32) (temp_r3_4 & 0xF) == 2)) {
                        var_f1 = fn_800C25B8(0x26F);
                    }
                }
                break;
            case 0x26A:                             /* switch 1 */
                if (((u8) M2C_FIELD(fn_800C2D64(0x26FU), u8 *, 0xD) == 4) && (M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                }
                var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                if (var_f1 > lbl_80388FF0) {
                    var_f1 = fn_800C25B8(0x26A);
                }
                break;
            case 0x26B:                             /* switch 1 */
                temp_ret_58 = fn_800C2D64(0x26AU);
                var_f1 = M2C_BITWISE(f32, temp_ret_58);
                if ((u8) M2C_FIELD(temp_ret_58, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x26B);
                }
                break;
            case 0x26C:                             /* switch 1 */
                temp_ret_59 = fn_800C2D64(0x26BU);
                var_f1 = M2C_BITWISE(f32, temp_ret_59);
                if ((u8) M2C_FIELD(temp_ret_59, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x26C);
                }
                break;
            case 0x265:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_ret_60 = fn_80126D64();
                    var_f1 = M2C_BITWISE(f32, temp_ret_60);
                    temp_r3_5 = temp_ret_60;
                    if ((temp_r3_5 != 0) && ((u32) (temp_r3_5 & 0xF) == 2)) {
                        if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) == 0) {
                            M2C_FIELD(var_r25, u8 *, 0xF) = fn_80126778(0x33);
                        }
                        temp_r24_2 = fn_80126758(0x33) - M2C_FIELD(var_r25, u8 *, 0xF);
                        temp_ret_61 = fn_80126778(0x33);
                        var_f1 = M2C_BITWISE(f32, temp_ret_61);
                        temp_r0_6 = (s32) ((temp_ret_61 - M2C_FIELD(var_r25, u8 *, 0xF)) * 0x64) / temp_r24_2;
                        if ((u16) M2C_FIELD(var_r25, u16 *, 0x10) == 0) {
                            if (temp_r0_6 >= 0x32) {
                                var_f1 = fn_800C25B8(0x266);
                                M2C_FIELD(var_r25, u16 *, 0x10) = 1U;
                            }
                        } else if (temp_r0_6 >= 0x50) {
                            var_f1 = fn_800C25B8(0x265);
                        }
                    }
                }
                break;
            case 0x267:                             /* switch 1 */
                temp_ret_62 = fn_800C2D64(0x266U);
                var_f1 = M2C_BITWISE(f32, temp_ret_62);
                if ((u8) M2C_FIELD(temp_ret_62, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x267);
                }
                break;
            case 0x26D:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_ret_63 = fn_80126D64();
                    var_f1 = M2C_BITWISE(f32, temp_ret_63);
                    temp_r3_6 = temp_ret_63;
                    if ((temp_r3_6 != 0) && ((u32) (temp_r3_6 & 0xF) == 3)) {
                        var_f1 = fn_800C25B8(0x26D);
                    }
                }
                break;
            case 0x270:                             /* switch 1 */
                if (((u8) M2C_FIELD(fn_800C2D64(0x26DU), u8 *, 0xD) == 4) && (M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                }
                var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                if (var_f1 > lbl_80389014) {
                    var_f1 = fn_800C25B8(0x270);
                }
                break;
            case 0x271:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_r4 = M2C_FIELD(var_r25, u8 *, 0xF);
                    temp_r24_3 = (s32) (M2C_FIELD(temp_r3, s16 *, 0xDE) * 0x64) / (s16) M2C_FIELD(temp_r3, s16 *, 0xE0);
                    if (temp_r4 != 0) {
                        if ((temp_r24_3 < 0x32) && (temp_r4 >= 0x32U)) {
                            var_f1 = fn_800C25B8(0x271);
                        }
                        if ((temp_r24_3 < 0x19) && ((u8) M2C_FIELD(var_r25, u8 *, 0xF) >= 0x19U)) {
                            var_f1 = fn_800C25B8(0x272);
                        }
                    }
                    M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r24_3;
                }
                break;
            case 0x273:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (var_f1 > lbl_80388FEC) {
                        var_f1 = fn_800C25B8(0x273);
                    }
                }
                break;
            case 0x63A:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    temp_ret_64 = fn_800C2D64(0x278U);
                    var_f1 = M2C_BITWISE(f32, temp_ret_64);
                    if ((u8) M2C_FIELD(temp_ret_64, u8 *, 0xD) == 4) {
                        var_f1 = fn_800C25B8(0x63A);
                    }
                }
                break;
            case 0x27E:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    temp_r6 = M2C_FIELD(temp_r3, void **, 0x100);
                    temp_r5 = M2C_FIELD(temp_r6, u16 *, 0xEA) * 0x64;
                    temp_r24_4 = temp_r5 / (s32) M2C_FIELD(temp_r6, u16 *, 0xEC);
                    fn_80106DBC(&spC, &sp8, temp_r5, temp_r6);
                    var_f1 = lbl_80389098;
                    temp_r0_7 = M2C_FIELD(var_r25, u8 *, 0xF);
                    temp_r3_7 = (s32) (var_f1 * sp8) + (spC * 0x64);
                    spC = temp_r3_7;
                    switch ((s32) temp_r0_7) {      /* switch 2; irregular */
                    case 0:                         /* switch 2 */
                        if (temp_r3_7 > 0x92E) {
                            var_f1 = fn_800C25B8(0x29A);
                            M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                        }
                        break;
                    case 1:                         /* switch 2 */
                        if (temp_r3_7 > 0xBEA) {
                            if (temp_r24_4 < 0x1E) {
                                var_f1 = fn_800C25B8(0x27B);
                            } else if (temp_r24_4 < 0x3C) {
                                var_f1 = fn_800C25B8(0x27C);
                            } else if (temp_r24_4 < 0x5A) {
                                var_f1 = fn_800C25B8(0x27D);
                            } else {
                                var_f1 = fn_800C25B8(0x27E);
                            }
                            M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                        }
                        break;
                    case 2:                         /* switch 2 */
                        temp_ret_65 = fn_800C2D64(0x27EU);
                        var_f1 = M2C_BITWISE(f32, temp_ret_65);
                        M2C_FIELD(temp_ret_65, s8 *, 0xD) = 5;
                        break;
                    }
                }
                break;
            case 0x299:                             /* switch 1 */
                temp_ret_66 = fn_800C2D64(0x29AU);
                var_f1 = M2C_BITWISE(f32, temp_ret_66);
                if ((u8) M2C_FIELD(temp_ret_66, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x299);
                }
                break;
            case 0x287:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        if (((u8) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), u8 *, 0x10D) >> 7U) & 1) {
                            temp_r0_8 = M2C_FIELD(var_r25, u16 *, 0x10);
                            switch ((s32) temp_r0_8) { /* switch 3; irregular */
                            default:                /* switch 3 */
                                var_f1 = fn_800C25B8(0x287);
                                break;
                            case 1:                 /* switch 3 */
                                var_f1 = fn_800C25B8(0x2CC);
                                break;
                            case 2:                 /* switch 3 */
                                var_f1 = fn_800C25B8(0x288);
                                break;
                            case 3:                 /* switch 3 */
                                var_f1 = fn_800C25B8(0x289);
                                break;
                            case 4:                 /* switch 3 */
                                var_f1 = fn_800C25B8(0x28A);
                                break;
                            }
                            M2C_FIELD(var_r25, u16 *, 0x10) = (u16) ((M2C_FIELD(var_r25, u16 *, 0x10) + 1) % 5);
                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                    } else if (var_f1 > lbl_80389014) {
                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x28D:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    temp_r3_8 = M2C_FIELD(temp_r3, void **, 0x100);
                    if (temp_r3_8 != NULL) {
                        temp_r24_5 = M2C_FIELD(temp_r3_8, u16 *, 0xEA);
                        temp_r23 = (s32) (temp_r24_5 * 0x64) / (s32) M2C_FIELD(temp_r3_8, u16 *, 0xEC);
                        if ((s32) M2C_FIELD(var_r25, u8 *, 0xF) != temp_r23) {
                            if ((s32) (M2C_FIELD(var_r25, u16 *, 0x10) - temp_r24_5) > 0x64) {
                                if ((s32) (fn_80015AB8(0U) & 1) != 1) {
                                    var_f1 = fn_800C25B8(0x27F);
                                } else {
                                    var_f1 = fn_800C25B8(0x280);
                                }
                            }
                            if ((temp_r23 < 0x32) && ((u8) M2C_FIELD(var_r25, u8 *, 0xF) >= 0x32U)) {
                                if ((s32) (fn_80015AB8(0U) & 1) != 1) {
                                    var_f1 = fn_800C25B8(0x281);
                                } else {
                                    var_f1 = fn_800C25B8(0x282);
                                }
                            }
                            if ((temp_r23 < 0x14) && ((u8) M2C_FIELD(var_r25, u8 *, 0xF) >= 0x14U)) {
                                if ((s32) (fn_80015AB8(0U) & 1) != 1) {
                                    var_f1 = fn_800C25B8(0x283);
                                } else {
                                    var_f1 = fn_800C25B8(0x286);
                                }
                            }
                        }
                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r23;
                        M2C_FIELD(var_r25, u16 *, 0x10) = temp_r24_5;
                    }
                }
                break;
            case 0x2A3:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (var_f1 > lbl_80388FF0) {
                        var_f1 = fn_800C25B8(0x2A3);
                    }
                }
                break;
            case 0x2A4:                             /* switch 1 */
                temp_ret_67 = fn_800C2D64(0x2A3U);
                var_f1 = M2C_BITWISE(f32, temp_ret_67);
                if ((u8) M2C_FIELD(temp_ret_67, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2A4);
                }
                break;
            case 0x2AD:                             /* switch 1 */
                temp_ret_68 = fn_800C2D64(0x2A4U);
                var_f1 = M2C_BITWISE(f32, temp_ret_68);
                if ((u8) M2C_FIELD(temp_ret_68, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2AD);
                }
                break;
            case 0x2B5:                             /* switch 1 */
                temp_ret_69 = fn_800C2D64(0x2ADU);
                var_f1 = M2C_BITWISE(f32, temp_ret_69);
                if ((u8) M2C_FIELD(temp_ret_69, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2B5);
                }
                break;
            case 0x2B6:                             /* switch 1 */
                temp_ret_70 = fn_800C2D64(0x2B5U);
                var_f1 = M2C_BITWISE(f32, temp_ret_70);
                if ((u8) M2C_FIELD(temp_ret_70, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2B6);
                }
                break;
            case 0x14:                              /* switch 1 */
                temp_ret_71 = fn_800C2D64(0x2B6U);
                var_f1 = M2C_BITWISE(f32, temp_ret_71);
                if ((u8) M2C_FIELD(temp_ret_71, u8 *, 0xD) == 4) {
                    fn_800FCD0C(1);
                    var_f1 = fn_800C25B8(0x14);
                }
                break;
            case 0x2BC:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) == 0) {
                        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                        if (var_f1 < lbl_80388FE8) {
                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        } else if (var_f1 > lbl_80388FEC) {
                            temp_ret_72 = fn_801266A4(1);
                            var_f1 = M2C_BITWISE(f32, temp_ret_72);
                            if (temp_ret_72 == 0) {
                                M2C_FIELD(var_r25, u8 *, 0xF) = 1U;
                                M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                            }
                        }
                    } else {
                        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                        if (var_f1 < lbl_80388FE8) {
                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        } else if (var_f1 > lbl_80388FEC) {
                            temp_ret_73 = fn_801266A4(1);
                            var_f1 = M2C_BITWISE(f32, temp_ret_73);
                            if (temp_ret_73 > 0) {
                                var_f1 = fn_800C25B8(0x2BC);
                                M2C_FIELD(var_r25, u8 *, 0xF) = 0U;
                                M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                            }
                        }
                    }
                }
                break;
            case 0x29F:                             /* switch 1 */
                temp_ret_74 = fn_800C2D64(0x2BCU);
                var_f1 = M2C_BITWISE(f32, temp_ret_74);
                if ((u8) M2C_FIELD(temp_ret_74, u8 *, 0xD) == 4) {
                    var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if ((var_f1 > lbl_80388FF0) && ((temp_r3_9 = M2C_FIELD(temp_r3, void **, 0x100), ((temp_r3_9 == NULL) != 0)) || ((u8) M2C_FIELD(temp_r3_9, u8 *, 4) != 6))) {
                        var_f1 = fn_800C25B8(0x29F);
                    }
                }
                break;
            case 0x2A0:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        if ((void *) M2C_FIELD(temp_r3, void **, 0x100) == NULL) {
                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                    } else {
                        temp_r3_10 = M2C_FIELD(temp_r3, void **, 0x100);
                        if ((temp_r3_10 != NULL) && ((u8) M2C_FIELD(temp_r3_10, u8 *, 4) == 6)) {
                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                        } else if (var_f1 > lbl_80389078) {
                            var_f1 = fn_800C25B8(0x2A0);
                        }
                    }
                }
                break;
            case 0x29C:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (var_f31 == lbl_803890C8) {
                        var_f1 = fn_800C25B8(0x29C);
                    }
                }
                break;
            case 0x2AA:                             /* switch 1 */
                temp_ret_75 = fn_800C2D64(0x29CU);
                var_f1 = M2C_BITWISE(f32, temp_ret_75);
                if ((u8) M2C_FIELD(temp_ret_75, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2AA);
                }
                break;
            case 0x2AB:                             /* switch 1 */
                temp_ret_76 = fn_800C2D64(0x2AAU);
                var_f1 = M2C_BITWISE(f32, temp_ret_76);
                if ((u8) M2C_FIELD(temp_ret_76, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2AB);
                }
                break;
            case 0x2A1:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    temp_r0_9 = M2C_FIELD(var_r25, u8 *, 0xF);
                    switch ((s32) temp_r0_9) {      /* switch 4; irregular */
                    case 0:                         /* switch 4 */
                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                        if (var_f31 == lbl_80389010) {
                            temp_r3_11 = M2C_FIELD(temp_r3, void **, 0x100);
                            if ((temp_r3_11 != NULL) && ((u8) M2C_FIELD(temp_r3_11, u8 *, 4) == 6)) {
                                var_f1 = fn_800C25B8(0x2A1);
                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                            }
                        }
                        break;
                    case 1:                         /* switch 4 */
                        temp_ret_77 = fn_800C2D64(0x2C6U);
                        var_f1 = M2C_BITWISE(f32, temp_ret_77);
                        if ((u8) M2C_FIELD(temp_ret_77, u8 *, 0xD) == 5) {
                            temp_r3_12 = M2C_FIELD(temp_r3, void **, 0x100);
                            if ((temp_r3_12 != NULL) && ((u8) M2C_FIELD(temp_r3_12, u8 *, 4) == 6)) {
                                var_f1 = fn_800C25B8(0x2A1);
                            }
                            M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                        }
                        break;
                    }
                }
                break;
            case 0x2A6:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (var_f31 == lbl_803890E0) {
                        if (((void *) M2C_FIELD(temp_r3, void **, 0x100) != NULL) && ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xB) <= 3)) {
                            var_f1 = fn_800C25B8(0x2A6);
                        } else {
                            M2C_FIELD(var_r25, u8 *, 0xD) = 5U;
                        }
                    }
                }
                break;
            case 0x2B2:                             /* switch 1 */
                temp_ret_78 = fn_800C2D64(0x2A6U);
                var_f1 = M2C_BITWISE(f32, temp_ret_78);
                if ((u8) M2C_FIELD(temp_ret_78, u8 *, 0xD) == 5) {
                    var_f1 = fn_800C25B8(0x2B2);
                }
                break;
            case 0x2CB:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (var_f31 == lbl_80389074) {
                        var_f1 = fn_800C25B8(0x2CB);
                    }
                }
                break;
            case 0x2A7:                             /* switch 1 */
                temp_ret_79 = fn_800C2D64(0x2CBU);
                var_f1 = M2C_BITWISE(f32, temp_ret_79);
                if ((u8) M2C_FIELD(temp_ret_79, u8 *, 0xD) == 4) {
                    if (((void *) M2C_FIELD(temp_r3, void **, 0x100) != NULL) && ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xB) <= 3)) {
                        var_f1 = fn_800C25B8(0x2A7);
                    } else {
                        M2C_FIELD(var_r25, u8 *, 0xD) = 5U;
                    }
                }
                break;
            case 0x2C0:                             /* switch 1 */
                temp_ret_80 = fn_800C2D64(0x2A7U);
                var_f1 = M2C_BITWISE(f32, temp_ret_80);
                if ((u8) M2C_FIELD(temp_ret_80, u8 *, 0xD) == 5) {
                    var_f1 = fn_800C25B8(0x2C0);
                }
                break;
            case 0x2A9:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (var_f31 == lbl_803890CC) {
                        var_f1 = fn_800C25B8(0x2A9);
                    }
                }
                break;
            case 0x2C6:                             /* switch 1 */
                temp_ret_81 = fn_800C2D64(0x2A9U);
                var_f1 = M2C_BITWISE(f32, temp_ret_81);
                if ((u8) M2C_FIELD(temp_ret_81, u8 *, 0xD) == 4) {
                    if (((void *) M2C_FIELD(temp_r3, void **, 0x100) != NULL) && ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xB) <= 3)) {
                        var_f1 = fn_800C25B8(0x2C6);
                    } else {
                        M2C_FIELD(var_r25, u8 *, 0xD) = 5U;
                    }
                }
                break;
            case 0x2A8:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (var_f31 == lbl_80389080) {
                        if (((void *) M2C_FIELD(temp_r3, void **, 0x100) != NULL) && ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xB) <= 3)) {
                            var_f1 = fn_800C25B8(0x2A8);
                        } else {
                            M2C_FIELD(var_r25, u8 *, 0xD) = 5U;
                        }
                    }
                }
                break;
            case 0x2AC:                             /* switch 1 */
                temp_ret_82 = fn_800C2D64(0x2A8U);
                var_f1 = M2C_BITWISE(f32, temp_ret_82);
                if ((u8) M2C_FIELD(temp_ret_82, u8 *, 0xD) == 5) {
                    var_f1 = fn_800C25B8(0x2AC);
                }
                break;
            case 0x29D:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (var_f31 == lbl_80389078) {
                        var_f1 = fn_800C25B8(0x29D);
                    }
                }
                break;
            case 0x2B7:                             /* switch 1 */
                temp_ret_83 = fn_800C2D64(0x29DU);
                var_f1 = M2C_BITWISE(f32, temp_ret_83);
                if ((u8) M2C_FIELD(temp_ret_83, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2B7);
                }
                break;
            case 0x2A5:                             /* switch 1 */
                temp_ret_84 = fn_800C2D64(0x2B7U);
                var_f1 = M2C_BITWISE(f32, temp_ret_84);
                if ((u8) M2C_FIELD(temp_ret_84, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2A5);
                }
                break;
            case 0x2B8:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (var_f31 == lbl_803890C4) {
                        var_f1 = fn_800C25B8(0x2B8);
                    }
                }
                break;
            case 0x2C1:                             /* switch 1 */
                temp_ret_85 = fn_800C2D64(0x2B8U);
                var_f1 = M2C_BITWISE(f32, temp_ret_85);
                if ((u8) M2C_FIELD(temp_ret_85, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2C1);
                }
                break;
            case 0x2C4:                             /* switch 1 */
                temp_ret_86 = fn_800C2D64(0x2C1U);
                var_f1 = M2C_BITWISE(f32, temp_ret_86);
                if ((u8) M2C_FIELD(temp_ret_86, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2C4);
                }
                break;
            case 0x29E:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (var_f31 == lbl_80389014) {
                        var_f1 = fn_800C25B8(0x29E);
                    }
                }
                break;
            case 0x2B9:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) && ((s32) (var_r5 - var_r6) < 0x16800)) {
                    var_f1 = fn_800C25B8(0x2B9);
                }
                break;
            case 0x2BD:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (var_f31 == lbl_803890E4) {
                        var_f1 = fn_800C25B8(0x2BD);
                    }
                }
                break;
            case 0x2C9:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    temp_ret_87 = fn_800C2D64(0x2BDU);
                    var_f1 = M2C_BITWISE(f32, temp_ret_87);
                    if ((u8) M2C_FIELD(temp_ret_87, u8 *, 0xD) == 4) {
                        var_f1 = fn_800C25B8(0x2C9);
                    }
                }
                break;
            case 0x2B4:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) && (var_f31 > lbl_80389078)) {
                    if ((u16) M2C_FIELD(var_r25, u16 *, 0x10) == 0) {
                        if ((void *) lbl_80385F88 != NULL) {
                            var_r0_4 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AC);
                        } else {
                            var_r0_4 = 0;
                        }
                        if (var_r0_4 != 0) {
                            M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                            temp_r4_2 = M2C_FIELD(var_r25, u8 *, 0xF);
                            switch (temp_r4_2) {    /* switch 5; irregular */
                            case 0:                 /* switch 5 */
                            case 1:                 /* switch 5 */
                                break;
                            case 2:                 /* switch 5 */
                                var_f1 = fn_800C25B8(0x2CA);
                                break;
                            default:                /* switch 5 */
                                temp_r0_10 = M2C_FIELD(var_r25, u8 *, 0xF) % 6;
                                switch (temp_r0_10) { /* switch 6; irregular */
                                case 0:             /* switch 6 */
                                    var_f1 = fn_800C25B8(0x2B4);
                                    break;
                                case 2:             /* switch 6 */
                                    var_f1 = fn_800C25B8(0x2B1);
                                    break;
                                case 4:             /* switch 6 */
                                    var_f1 = fn_800C25B8(0x2AF);
                                    break;
                                }
                                break;
                            }
                            M2C_FIELD(var_r25, u16 *, 0x10) = 1U;
                        }
                    } else {
                        if ((void *) lbl_80385F88 != NULL) {
                            var_r0_5 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AC);
                        } else {
                            var_r0_5 = 0;
                        }
                        if (var_r0_5 == 0) {
                            M2C_FIELD(var_r25, u16 *, 0x10) = 0U;
                        }
                    }
                }
                break;
            case 0x2BF:                             /* switch 1 */
                temp_ret_88 = fn_800C2D64(0x2CAU);
                var_f1 = M2C_BITWISE(f32, temp_ret_88);
                if ((u8) M2C_FIELD(temp_ret_88, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2BF);
                }
                break;
            case 0x2B3:                             /* switch 1 */
                temp_ret_89 = fn_800C2D64(0x2B4U);
                var_f1 = M2C_BITWISE(f32, temp_ret_89);
                if ((u8) M2C_FIELD(temp_ret_89, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2B3);
                }
                break;
            case 0x2B0:                             /* switch 1 */
                temp_ret_90 = fn_800C2D64(0x2B1U);
                var_f1 = M2C_BITWISE(f32, temp_ret_90);
                if ((u8) M2C_FIELD(temp_ret_90, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2B0);
                }
                break;
            case 0x2BA:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    if (temp_r27 != NULL) {
                        var_f1 = (lbl_80389098 * (f32) M2C_FIELD(temp_r27, s16 *, 0xDE)) / (f32) M2C_FIELD(temp_r27, s16 *, 0xE0);
                    } else {
                        var_f1 = lbl_80388FE8;
                    }
                    if (var_f1 < lbl_80389080) {
                        var_f1 = fn_800C25B8(0x2BA);
                    } else if (var_f1 < lbl_803890E0) {
                        var_f1 = fn_800C25B8(0x2BB);
                    }
                }
                break;
            case 0x2BE:                             /* switch 1 */
                temp_ret_91 = fn_800C2D64(0x2BAU);
                var_f1 = M2C_BITWISE(f32, temp_ret_91);
                if ((u8) M2C_FIELD(temp_ret_91, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2BE);
                }
                break;
            case 0x2A2:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) && (var_f31 > lbl_80389078)) {
                    if ((void *) lbl_80385F88 != NULL) {
                        var_r4 = M2C_FIELD(lbl_80385F88, s16 *, 0x3A0);
                    } else {
                        var_r4 = 0;
                    }
                    if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) == 0) {
                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (var_r4 & 0x7F);
                        M2C_FIELD(var_r25, u16 *, 0x10) = 0U;
                    }
                    temp_r3_13 = var_r4 & 0x7F;
                    if (temp_r3_13 != (s32) M2C_FIELD(var_r25, u8 *, 0xF)) {
                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r3_13;
                        M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) + 1);
                    }
                    temp_r0_11 = M2C_FIELD(var_r25, u16 *, 0x10);
                    if (temp_r0_11 != 0) {
                        var_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                        if (var_f1 < lbl_80388FE8) {
                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        } else if (var_f1 < lbl_80389014) {
                            if (temp_r0_11 > 0xFU) {
                                var_f1 = fn_800C25B8(0x2A2);
                                M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                                M2C_FIELD(var_r25, u8 *, 0xF) = 0U;
                            }
                        } else {
                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                            M2C_FIELD(var_r25, u8 *, 0xF) = 0U;
                        }
                    }
                }
                break;
            case 0x2AE:                             /* switch 1 */
                temp_ret_92 = fn_800C2D64(0x2A2U);
                var_f1 = M2C_BITWISE(f32, temp_ret_92);
                if ((u8) M2C_FIELD(temp_ret_92, u8 *, 0xD) == 4) {
                    temp_r3_14 = M2C_FIELD(var_r25, u8 *, 0xF);
                    if ((s32) (temp_r3_14 & 1) != 1) {
                        var_f1 = fn_800C25B8(0x2AE);
                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                    } else {
                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (temp_r3_14 + 1);
                    }
                }
                break;
            case 0x2C3:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) && (var_f31 > lbl_80389078)) {
                    temp_r0_12 = M2C_FIELD(var_r25, u8 *, 0xF);
                    switch ((s32) temp_r0_12) {     /* switch 7; irregular */
                    case 0:                         /* switch 7 */
                        if ((void *) lbl_80385F88 != NULL) {
                            var_r0_6 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AE);
                        } else {
                            var_r0_6 = 0;
                        }
                        if (var_r0_6 != 0) {
                            M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                        }
                        break;
                    case 1:                         /* switch 7 */
                        if ((void *) lbl_80385F88 != NULL) {
                            var_r0_7 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AE);
                        } else {
                            var_r0_7 = 0;
                        }
                        if (var_r0_7 == 0) {
                            M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                        }
                        break;
                    case 2:                         /* switch 7 */
                        if ((void *) lbl_80385F88 != NULL) {
                            var_r0_8 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AE);
                        } else {
                            var_r0_8 = 0;
                        }
                        if (var_r0_8 != 0) {
                            M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                            M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) + 1);
                        }
                        break;
                    case 3:                         /* switch 7 */
                        temp_r3_15 = M2C_FIELD(temp_r3, void **, 0x100);
                        if ((temp_r3_15 != NULL) && ((u8) M2C_FIELD(temp_r3_15, u8 *, 4) == 6)) {
                            if (M2C_FIELD(var_r25, u16 *, 0x10) & 1) {
                                var_f1 = fn_800C25B8(0x2C3);
                            } else {
                                var_f1 = fn_800C25B8(0x2C5);
                            }
                        }
                        M2C_FIELD(var_r25, u8 *, 0xF) = 1U;
                        break;
                    }
                }
                break;
            case 0x2C7:                             /* switch 1 */
                temp_ret_93 = fn_800C2D64(0x2C3U);
                var_f1 = M2C_BITWISE(f32, temp_ret_93);
                if ((u8) M2C_FIELD(temp_ret_93, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2C7);
                }
                break;
            case 0x2C2:                             /* switch 1 */
                temp_ret_94 = fn_800C2D64(0x2C5U);
                var_f1 = M2C_BITWISE(f32, temp_ret_94);
                if ((u8) M2C_FIELD(temp_ret_94, u8 *, 0xD) == 4) {
                    var_f1 = fn_800C25B8(0x2C2);
                }
                break;
            case 0x2C8:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    temp_r0_13 = M2C_FIELD(var_r25, u8 *, 0xF);
                    switch ((s32) temp_r0_13) {     /* switch 8; irregular */
                    case 0:                         /* switch 8 */
                        if ((void *) lbl_80385F88 != NULL) {
                            var_r0_9 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AF);
                        } else {
                            var_r0_9 = 0;
                        }
                        if (var_r0_9 != 0) {
                            M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                        }
                        break;
                    case 1:                         /* switch 8 */
                        if ((void *) lbl_80385F88 != NULL) {
                            var_r0_10 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AF);
                        } else {
                            var_r0_10 = 0;
                        }
                        if (var_r0_10 == 0) {
                            M2C_FIELD(var_r25, u8 *, 0xF) = 0U;
                            M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) + 1);
                            if ((u16) M2C_FIELD(var_r25, u16 *, 0x10) >= 2U) {
                                var_f1 = fn_800C25B8(0x2C8);
                            }
                        }
                        break;
                    }
                }
                break;
            }
        }
        var_r26 += 1;
        var_r25 += 0x20;
        goto loop_738;
    }
    return 0U;
}
