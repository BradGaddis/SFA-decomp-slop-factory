#include "types.h"

extern s32 fn_80015AB8();                           /* extern */
extern s32 fn_8001CFEC();                                  /* extern */
void *fn_8001DBB8(M2C_UNK);                         /* extern */
extern M2C_UNK fn_800C25B8();                       /* extern */
void *fn_800C2D64(M2C_UNK);                         /* extern */
extern s32 fn_8012670C();                                   /* extern */
extern s32 fn_80126758();                           /* extern */
extern s32 fn_80126778();                            /* extern */
extern s32 fn_80126B18();                  /* extern */
extern s32 fn_80126E1C();                            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8024C6A4;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern s32 lbl_803854B8;
extern M2C_UNK lbl_80385CC0;
extern void *lbl_80386118;
extern const f32 lbl_80388FE8;
extern const f32 lbl_80388FEC;
extern const f32 lbl_80388FF0;
extern const f32 lbl_80389014;
extern f32 lbl_80389038;
extern const f32 lbl_80389074;
extern const f32 lbl_80389078;
extern f32 lbl_803890C4;
extern f32 lbl_803890C8;
extern const f32 lbl_803890DC;
extern f32 lbl_803890E8;

s32 fn_800BD640(void) {
    M2C_UNK *var_r22;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f1_15;
    f32 temp_f1_16;
    f32 temp_f1_17;
    f32 temp_f1_18;
    f32 temp_f1_19;
    f32 temp_f1_20;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    s16 temp_r31_3;
    s16 temp_r5;
    s32 temp_r0;
    s32 temp_r0_10;
    s32 temp_r0_13;
    s32 temp_r0_15;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r0_9;
    s32 temp_r18;
    s32 temp_r18_5;
    s32 temp_r27;
    s32 temp_r31;
    s32 var_r0;
    s32 var_r20;
    s32 var_r23;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s8 temp_r18_10;
    s8 temp_r18_3;
    s8 temp_r18_4;
    s8 temp_r31_2;
    u16 temp_r0_17;
    u16 temp_r3_2;
    u16 temp_r3_8;
    u32 temp_r0_14;
    s32 temp_r3_3;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u8 temp_r0_11;
    u8 temp_r0_12;
    u8 temp_r0_16;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    s32 temp_r18_2;
    s32 temp_r18_6;
    s32 temp_r18_7;
    s32 temp_r18_8;
    s32 temp_r18_9;
    u8 temp_r19;
    s32 temp_r21;
    s32 temp_r28;
    s32 temp_r31_10;
    s32 temp_r31_11;
    s32 temp_r31_12;
    s32 temp_r31_13;
    s32 temp_r31_14;
    s32 temp_r31_15;
    s32 temp_r31_16;
    s32 temp_r31_17;
    s32 temp_r31_18;
    s32 temp_r31_19;
    s32 temp_pct;
    s32 temp_r31_4;
    s32 temp_r31_5;
    s32 temp_r31_6;
    s32 temp_r31_7;
    s32 temp_r31_8;
    s32 temp_r31_9;
    s32 temp_r3_4;
    u8 temp_r3_7;
    void *temp_r26;
    void *temp_r3;

    temp_r3 = fn_8001DBB8(0);
    if (temp_r3 == NULL) {
        return 0;
    }
    temp_r26 = M2C_FIELD(temp_r3, void **, 0x104);
    if (M2C_FIELD(temp_r3, s16 *, 0xDE) <= 0) {
        return 0;
    }
    temp_r19 = fn_8012670C();
    temp_r27 = fn_80126758(0x4B);
    temp_r28 = fn_80126778(0x4B);
    temp_r21 = temp_r27 - temp_r28;
    if (temp_r27 != 0) {
        var_r20 = (s32) (temp_r28 * 0x64) / temp_r27;
    } else {
        var_r20 = 0;
    }
    var_r22 = &lbl_8024C6A4;
    var_r23 = 0;
    while (var_r23 < (s32) lbl_803854B8) {
        if (((u8) M2C_FIELD(var_r22, u8 *, 0xD) != 0) || (M2C_FIELD(var_r22, f32 *, 0x18) > lbl_80388FE8)) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            temp_r3_2 = M2C_FIELD(var_r22, u16 *, 4);
            switch ((s32) temp_r3_2) {              /* switch 1; irregular */
            case 0x1B2:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    if (temp_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1 > lbl_80388FF0) {
                        fn_800C25B8(0x1B2);
                    }
                }
                break;
            case 0x1B3:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x1B2), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x1B3);
                }
                break;
            case 0x1B8:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x1B3), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x1B8);
                }
                break;
            case 0x152:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x1B8), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x152);
                }
                break;
            case 0xA2:                              /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x152), u8 *, 0xD) == 4) {
                    fn_800C25B8(0xA2);
                }
                break;
            case 0x1EA:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1_2 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    if (temp_f1_2 < lbl_80388FE8) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_2 > lbl_80389078) {
                        fn_800C25B8(0x1EA);
                    }
                }
                break;
            case 0x1EB:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x1EA), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x1EB);
                }
                break;
            case 0x18B:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1_3 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    if (temp_f1_3 < lbl_80388FE8) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_3 > lbl_80389074) {
                        temp_r18 = fn_80126758(0x57);
                        temp_r31 = fn_80126758(0x56) + temp_r18;
                        temp_r18_2 = fn_80126778(0x57);
                        if ((temp_r31 - (fn_80126778(0x56) + temp_r18_2)) != 0) {
                            fn_800C25B8(0x18B);
                        } else {
                            M2C_FIELD(var_r22, u8 *, 0xD) = 5U;
                        }
                    }
                }
                break;
            case 0x18C:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x18B), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x18C);
                }
                break;
            case 0x163:                             /* switch 1 */
                temp_f1_4 = M2C_FIELD(var_r22, f32 *, 0x1C);
                temp_r18_3 = (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xB);
                if (temp_f1_4 < lbl_80388FE8) {
                    M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                } else if ((temp_f1_4 > lbl_80389014) && (temp_r18_3 > (s32) M2C_FIELD(var_r22, u8 *, 0xF))) {
                    if ((s32) (fn_80015AB8(0) & 1) != 1) {
                        fn_800C25B8(0x163);
                    } else {
                        fn_800C25B8(0x168);
                    }
                    M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                }
                M2C_FIELD(var_r22, u8 *, 0xF) = (u8) temp_r18_3;
                break;
            case 0x63F:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x120) == 0) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x120) == 1))) {
                    if (!(M2C_FIELD(var_r22, u8 *, 0xF) & 1) && ((fn_80126B18(0, 0x1B63) != 0) || (fn_80126B18(0, 0x1B64) != 0))) {
                        fn_800C25B8(0x63F);
                        M2C_FIELD(var_r22, u8 *, 0xF) = (u8) (M2C_FIELD(var_r22, u8 *, 0xF) | 1);
                    }
                    if (!(M2C_FIELD(var_r22, u8 *, 0xF) & 2) && (fn_80126B18(0, 0x1B65) != 0)) {
                        fn_800C25B8(0x63F);
                        M2C_FIELD(var_r22, u8 *, 0xF) = (u8) (M2C_FIELD(var_r22, u8 *, 0xF) | 2);
                    }
                }
                break;
            case 0x165:                             /* switch 1 */
                temp_f1_5 = M2C_FIELD(var_r22, f32 *, 0x1C);
                temp_r18_4 = (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0xE);
                if (temp_f1_5 < lbl_80388FE8) {
                    M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                } else if ((temp_f1_5 > lbl_80389014) && (temp_r18_4 > (s32) M2C_FIELD(var_r22, u8 *, 0xF))) {
                    fn_800C25B8(0x165);
                    M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                }
                M2C_FIELD(var_r22, u8 *, 0xF) = (u8) temp_r18_4;
                break;
            case 0x166:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x120) == 0) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x120) == 1))) {
                    if ((s32) M2C_FIELD(temp_r26, u8 *, 0x233) == 1) {
                        if ((u8) M2C_FIELD(var_r22, u8 *, 0xF) == 0) {
                            fn_800C25B8(0x166);
                            M2C_FIELD(var_r22, u8 *, 0xF) = (u8) (M2C_FIELD(var_r22, u8 *, 0xF) + 1);
                        }
                    } else {
                        M2C_FIELD(var_r22, u8 *, 0xF) = 0U;
                    }
                }
                break;
            case 0x34B:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    if ((s32) M2C_FIELD(temp_r26, u8 *, 0x233) == 3) {
                        if ((u8) M2C_FIELD(var_r22, u8 *, 0xF) == 0) {
                            fn_800C25B8(0x34B);
                            M2C_FIELD(var_r22, u8 *, 0xF) = (u8) (M2C_FIELD(var_r22, u8 *, 0xF) + 1);
                        }
                    } else {
                        M2C_FIELD(var_r22, u8 *, 0xF) = 0U;
                    }
                }
                break;
            case 0x31:                              /* switch 1 */
                temp_f1_6 = M2C_FIELD(var_r22, f32 *, 0x1C);
                if (temp_f1_6 < lbl_80388FE8) {
                    temp_r31_2 = (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x44);
                    if (temp_r31_2 > (s32) M2C_FIELD(var_r22, u8 *, 0xF)) {
                        if ((u32) M2C_FIELD(temp_r3, u32 *, 0x100) != 0U) {
                            if ((u16) M2C_FIELD(var_r22, u16 *, 0x10) == 0) {
                                fn_800C25B8(0x31);
                                M2C_FIELD(var_r22, u16 *, 0x10) = 1U;
                            } else if ((s32) (fn_80015AB8(0) % 100) < 0x1E) {
                                if ((s32) (fn_80015AB8(0) % 100) < 0x32) {
                                    fn_800C25B8(0x31);
                                } else {
                                    temp_r0 = fn_80015AB8(0) % 5;
                                    switch (temp_r0) { /* switch 2; irregular */
                                    case 0:         /* switch 2 */
                                    default:        /* switch 2 */
                                        fn_800C25B8(0x20A);
                                        break;
                                    case 1:         /* switch 2 */
                                        fn_800C25B8(0x20B);
                                        break;
                                    case 2:         /* switch 2 */
                                        fn_800C25B8(0x20C);
                                        break;
                                    case 3:         /* switch 2 */
                                        fn_800C25B8(0x20D);
                                        break;
                                    case 4:         /* switch 2 */
                                        fn_800C25B8(0x20E);
                                        break;
                                    }
                                }
                            }
                        }
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    }
                    M2C_FIELD(var_r22, u8 *, 0xF) = (u8) temp_r31_2;
                } else if (temp_f1_6 > lbl_803890C4) {
                    M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                }
                break;
            case 0x162:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x31), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x162);
                }
                break;
            case 0x187:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1_7 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    if (temp_f1_7 < lbl_80388FE8) {
                        if ((u16) M2C_FIELD(var_r22, u16 *, 0x10) == 0) {
                            M2C_FIELD(var_r22, u8 *, 0xF) = temp_r28;
                            M2C_FIELD(var_r22, u16 *, 0x10) = 1U;
                        } else if (((s32) M2C_FIELD(var_r22, u8 *, 0xF) != (s32) temp_r28) && (temp_r27 != (s32) temp_r28)) {
                            temp_r0_2 = fn_80015AB8(0) & 1;
                            switch (temp_r0_2) {    /* switch 3; irregular */
                            case 0:                 /* switch 3 */
                                fn_800C25B8(0x187);
                                break;
                            case 1:                 /* switch 3 */
                                fn_800C25B8(0x1BA);
                                break;
                            }
                            M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            M2C_FIELD(var_r22, u8 *, 0xF) = temp_r28;
                        }
                    } else if (temp_f1_7 > lbl_80388FEC) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x188:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    if ((u8) M2C_FIELD(var_r22, u8 *, 0xF) == 0) {
                        M2C_FIELD(var_r22, u8 *, 0xF) = temp_r21;
                    }
                    if ((((u8) M2C_FIELD(fn_800C2D64(0x187), u8 *, 0xD) == 4) || ((u8) M2C_FIELD(fn_800C2D64(0x1BA), u8 *, 0xD) == 4)) && ((s32) M2C_FIELD(var_r22, u8 *, 0xF) != (s32) temp_r21)) {
                        switch ((s32) temp_r21) {   /* switch 4; irregular */
                        case 1:                     /* switch 4 */
                            fn_800C25B8(0x188);
                            break;
                        case 2:                     /* switch 4 */
                            fn_800C25B8(0x189);
                            break;
                        case 3:                     /* switch 4 */
                            fn_800C25B8(0x18A);
                            break;
                        }
                        M2C_FIELD(var_r22, u8 *, 0xF) = temp_r21;
                    }
                }
                break;
            case 0x1BB:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (((u8) M2C_FIELD(fn_800C2D64(0x187), u8 *, 0xD) == 4) || ((u8) M2C_FIELD(fn_800C2D64(0x1BA), u8 *, 0xD) == 4)) && ((s32) M2C_FIELD(var_r22, u8 *, 0xF) != (s32) temp_r21)) {
                    if ((var_r20 >= 0x32) && ((s32) temp_r21 > 3)) {
                        fn_800C25B8(0x1BB);
                    } else if (var_r20 < 0x32) {
                        if ((s32) (fn_80015AB8(0) & 1) != 1) {
                            fn_800C25B8(0x1BC);
                        } else {
                            fn_800C25B8(0x1BD);
                        }
                    }
                    M2C_FIELD(var_r22, u8 *, 0xF) = temp_r21;
                }
                break;
            case 0x1BE:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && ((u8) M2C_FIELD(var_r22, u8 *, 0xF) == 0)) {
                    if (((u32) M2C_FIELD(temp_r3, u32 *, 0x100) == 0U) && (M2C_FIELD(temp_r3, f32 *, 0x84) > lbl_803890E8)) {
                        M2C_FIELD(var_r22, u8 *, 0xF) = 1U;
                    }
                    if ((u8) M2C_FIELD(var_r22, u8 *, 0xF) == 0) {
                        temp_f1_8 = M2C_FIELD(var_r22, f32 *, 0x1C);
                        if (temp_f1_8 < lbl_80388FE8) {
                            if ((s32) temp_r21 <= 2) {
                                if ((u32) M2C_FIELD(temp_r3, u32 *, 0x100) == 0U) {
                                    fn_800C25B8(0x1BE);
                                }
                                M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                        } else if (temp_f1_8 > lbl_803890C8) {
                            M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                        }
                    }
                }
                break;
            case 0x1BF:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x1BE), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x1BF);
                }
                break;
            case 0x1EC:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (fn_8001CFEC() == 0) && (var_r20 >= 0x64)) {
                    fn_800C25B8(0x1EC);
                    fn_800C25B8(0x1ED);
                }
                break;
            case 0x15C:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r19 >= 0x64U)) {
                    temp_f1_9 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    if (temp_f1_9 < lbl_80388FE8) {
                        var_r3 = fn_80015AB8(0) % 3;
                        if (var_r3 == (s32) M2C_FIELD(var_r22, u16 *, 0x10)) {
                            var_r3 = (var_r3 + 1) % 3;
                        }
                        M2C_FIELD(var_r22, u16 *, 0x10) = (u16) var_r3;
                        switch (var_r3) {           /* switch 5; irregular */
                        case 0:  /* switch 5 */
                        default:                    /* switch 5 */
                            fn_800C25B8(0x15C);
                            break;
                        case 1:                     /* switch 5 */
                            fn_800C25B8(0x15D);
                            break;
                        case 2:                     /* switch 5 */
                            fn_800C25B8(0x18D);
                            break;
                        }
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_9 > lbl_803890DC) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x1C2:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    if (temp_r19 >= 0x46U) {
                        M2C_FIELD(var_r22, u8 *, 0xF) = temp_r19;
                        M2C_FIELD(fn_800C2D64(0x1C2), s8 *, 0xD) = 0;
                        M2C_FIELD(fn_800C2D64(0x1C3), s8 *, 0xD) = 0;
                        M2C_FIELD(fn_800C2D64(0x1C4), s8 *, 0xD) = 0;
                        M2C_FIELD(fn_800C2D64(0x15F), s8 *, 0xD) = 0;
                        M2C_FIELD(fn_800C2D64(0x160), s8 *, 0xD) = 0;
                    } else if (((u8) M2C_FIELD(var_r22, u8 *, 0xF) >= 0x46U) && (temp_r19 < 0x14U)) {
                        if ((u32) M2C_FIELD(temp_r3, u32 *, 0x100) != 0U) {
                            temp_r0_3 = fn_80015AB8(0) % 5;
                            switch (temp_r0_3) {    /* switch 6; irregular */
                            case 0:  /* switch 6 */
                            default:                /* switch 6 */
                                fn_800C25B8(0x1C2);
                                break;
                            case 1:                 /* switch 6 */
                                fn_800C25B8(0x1C3);
                                break;
                            case 2:                 /* switch 6 */
                                fn_800C25B8(0x1C4);
                                break;
                            case 3:                 /* switch 6 */
                                fn_800C25B8(0x15F);
                                break;
                            case 4:                 /* switch 6 */
                                fn_800C25B8(0x160);
                                break;
                            }
                        }
                        M2C_FIELD(var_r22, u8 *, 0xF) = temp_r19;
                    }
                }
                break;
            case 0x18E:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_r0_4 = M2C_FIELD(var_r22, u8 *, 0xF);
                    if (temp_r0_4 != 0) {
                        if ((temp_r0_4 < 0x5AU) && (temp_r19 >= 0x5AU) && (temp_r19 < 0x64U)) {
                            fn_800C25B8(0x18E);
                            M2C_FIELD(var_r22, u8 *, 0xF) = temp_r19;
                        }
                    } else {
                        M2C_FIELD(var_r22, u8 *, 0xF) = temp_r19;
                    }
                }
                break;
            case 0x18D:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_r0_5 = M2C_FIELD(var_r22, u8 *, 0xF);
                    if (temp_r0_5 != 0) {
                        if ((temp_r0_5 < 0x46U) && (temp_r19 >= 0x46U) && (temp_r19 < 0x5AU)) {
                            fn_800C25B8(0x18D);
                            M2C_FIELD(var_r22, u8 *, 0xF) = temp_r19;
                        }
                    } else {
                        M2C_FIELD(var_r22, u8 *, 0xF) = temp_r19;
                    }
                }
                break;
            case 0x1B9:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_r0_6 = M2C_FIELD(var_r22, u8 *, 0xF);
                    if (temp_r0_6 != 0) {
                        if ((temp_r0_6 < 0x3CU) && (temp_r19 >= 0x3CU) && (temp_r19 < 0x46U)) {
                            fn_800C25B8(0x1B9);
                            M2C_FIELD(var_r22, u8 *, 0xF) = temp_r19;
                        }
                    } else {
                        M2C_FIELD(var_r22, u8 *, 0xF) = temp_r19;
                    }
                }
                break;
            case 0x191:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1_10 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    if (temp_f1_10 < lbl_80388FE8) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if ((temp_f1_10 > lbl_803890C4) && ((u32) M2C_FIELD(temp_r3, u32 *, 0x100) == 0U) && (temp_r19 <= 0x14U)) {
                        if ((s32) (fn_80015AB8(0) % 100) < 0xA) {
                            temp_r0_7 = fn_80015AB8(0) % 3;
                            switch (temp_r0_7) {    /* switch 7; irregular */
                            case 0:  /* switch 7 */
                            default:                /* switch 7 */
                                fn_800C25B8(0x191);
                                break;
                            case 1:                 /* switch 7 */
                                fn_800C25B8(0x176);
                                break;
                            case 2:                 /* switch 7 */
                                fn_800C25B8(0x197);
                                break;
                            }
                        }
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x194:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1_11 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    if (temp_f1_11 < lbl_80388FE8) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if ((temp_f1_11 > lbl_803890C4) && ((u32) M2C_FIELD(temp_r3, u32 *, 0x100) == 0U) && (temp_r19 >= 0x50U)) {
                        if ((s32) (fn_80015AB8(0) % 100) < 0x1E) {
                            temp_r0_8 = fn_80015AB8(0) & 3;
                            switch (temp_r0_8) {    /* switch 8; irregular */
                            default:                /* switch 8 */
                            case 0:                 /* switch 8 */
                                fn_800C25B8(0x194);
                                break;
                            case 1:                 /* switch 8 */
                                fn_800C25B8(0x17D);
                                break;
                            case 2:                 /* switch 8 */
                                fn_800C25B8(0x19A);
                                break;
                            case 3:                 /* switch 8 */
                                fn_800C25B8(0x17E);
                                break;
                            }
                        }
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x192:                             /* switch 1 */
            case 0x195:                             /* switch 1 */
                if ((u8) M2C_FIELD(var_r22, u8 *, 0xF) == 0) {
                    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && ((u32) M2C_FIELD(temp_r3, u32 *, 0x100) != 0U)) {
                        M2C_FIELD(var_r22, u8 *, 0xF) = 1U;
                    }
                } else {
                    temp_f1_12 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    if (temp_f1_12 < lbl_80388FE8) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (((u32) M2C_FIELD(temp_r3, u32 *, 0x100) == 0U) && (temp_f1_12 > lbl_803890C4)) {
                        if (temp_r19 <= 0x32U) {
                            if ((temp_r3_2 == 0x192) && ((s32) (fn_80015AB8(0) % 100) < 0xA)) {
                                temp_r0_9 = fn_80015AB8(0) % 3;
                                switch (temp_r0_9) { /* switch 9; irregular */
                                case 0:  /* switch 9 */
                                default:            /* switch 9 */
                                    fn_800C25B8(0x192);
                                    break;
                                case 1:             /* switch 9 */
                                    fn_800C25B8(0x198);
                                    break;
                                case 2:             /* switch 9 */
                                    fn_800C25B8(0x178);
                                    break;
                                }
                                M2C_FIELD(var_r22, u8 *, 0xF) = 0U;
                                M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                            }
                        } else if ((temp_r19 >= 0x50U) && (temp_r3_2 == 0x195) && ((s32) (fn_80015AB8(0) % 100) < 0x1E)) {
                            temp_r0_10 = fn_80015AB8(0) & 3;
                            switch (temp_r0_10) {   /* switch 10; irregular */
                            default:                /* switch 10 */
                            case 0:                 /* switch 10 */
                                fn_800C25B8(0x195);
                                break;
                            case 1:                 /* switch 10 */
                                fn_800C25B8(0x180);
                                break;
                            case 2:                 /* switch 10 */
                                fn_800C25B8(0x19B);
                                break;
                            case 3:                 /* switch 10 */
                                fn_800C25B8(0x181);
                                break;
                            }
                            M2C_FIELD(var_r22, u8 *, 0xF) = 0U;
                            M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                        }
                        M2C_FIELD(var_r22, u8 *, 0xF) = 0U;
                    }
                }
                break;
            case 0x19D:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1_13 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    if (temp_f1_13 < lbl_80388FE8) {
                        if (((u32) M2C_FIELD(temp_r3, u32 *, 0x100) != 0U) && ((u8) M2C_FIELD(var_r22, u8 *, 0xF) == 0) && (var_r20 >= 0x3C) && ((s32) ((s32) (M2C_FIELD(&lbl_802A2B60, s16 *, 0x60) * 0x64) / (s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x62)) >= 0x3C)) {
                            if ((s32) (fn_80015AB8(0) % 100) < 0xA) {
                                fn_800C25B8(0x19D);
                            }
                            M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                    } else if (temp_f1_13 > lbl_80389074) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x1A0:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1_14 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    if (temp_f1_14 < lbl_80388FE8) {
                        if ((u32) M2C_FIELD(temp_r3, u32 *, 0x100) != 0U) {
                            if (((u16) M2C_FIELD(var_r22, u16 *, 0x10) == 0) && (var_r20 <= 0x28) && (temp_r19 <= 0x1EU)) {
                                if ((s32) (fn_80015AB8(0) % 100) < 0x1E) {
                                    if ((s32) (fn_80015AB8(0) & 1) != 1) {
                                        fn_800C25B8(0x1A0);
                                    } else {
                                        fn_800C25B8(0x182);
                                    }
                                }
                                M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                            M2C_FIELD(var_r22, u16 *, 0x10) = 1U;
                        }
                    } else if (temp_f1_14 > lbl_803890C4) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x100) == 0U) {
                        M2C_FIELD(var_r22, u16 *, 0x10) = 0U;
                    }
                }
                break;
            case 0x18F:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) != 0) && (temp_r19 >= 0x64U)) {
                    fn_800C25B8(0x18F);
                }
                break;
            case 0x1C5:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1_15 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    temp_r31_3 = M2C_FIELD(temp_r3, s16 *, 0xDE);
                    if (temp_f1_15 < lbl_80388FE8) {
                        if ((s32) M2C_FIELD(var_r22, u16 *, 0x10) != temp_r31_3) {
                            if (((u8) M2C_FIELD(var_r22, u8 *, 0xF) == 0) && ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) == 0x67)) {
                                if ((s32) (fn_80015AB8(0) % 100) < 0x32) {
                                    if (fn_80015AB8(0) & 1) {
                                        fn_800C25B8(0x1C5);
                                    } else {
                                        fn_800C25B8(0x1D7);
                                    }
                                }
                                M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                M2C_FIELD(var_r22, u8 *, 0xF) = 1U;
                            }
                            M2C_FIELD(var_r22, u16 *, 0x10) = (u16) temp_r31_3;
                        }
                    } else if (temp_f1_15 > lbl_80389078) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                    if ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) != 0x67) {
                        M2C_FIELD(var_r22, u8 *, 0xF) = 0U;
                    }
                }
                break;
            case 0x1D7:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x1C5), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x1D7);
                }
                break;
            case 0x637:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1_16 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    if (temp_f1_16 < lbl_80388FE8) {
                        temp_r31_4 = fn_80126E1C(0x42);
                        if ((u8) M2C_FIELD(var_r22, u8 *, 0xF) == 0) {
                            M2C_FIELD(var_r22, u8 *, 0xF) = temp_r31_4;
                        }
                        if ((s32) M2C_FIELD(var_r22, u8 *, 0xF) != (s32) temp_r31_4) {
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0xA) == 6) {
                                if ((temp_r31_4 % 10) == 0) {
                                    fn_800C25B8(0x637);
                                    M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                }
                            } else if ((temp_r31_4 % 5) == 0) {
                                fn_800C25B8(0x63E);
                                M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                        }
                        M2C_FIELD(var_r22, u8 *, 0xF) = temp_r31_4;
                    } else if (temp_f1_16 > lbl_803890C4) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                        M2C_FIELD(var_r22, u8 *, 0xF) = 0U;
                    }
                }
                break;
            case 0x1A1:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_r18_5 = fn_80126758(0x57);
                    temp_r18_6 = fn_80126758(0x56) + temp_r18_5;
                    temp_r0_11 = M2C_FIELD(var_r22, u8 *, 0xF);
                    if (temp_r0_11 == 0) {
                        M2C_FIELD(var_r22, u8 *, 0xF) = temp_r18_6;
                        M2C_FIELD(var_r22, u16 *, 0x10) = 0U;
                    } else if ((s32) temp_r0_11 != (s32) temp_r18_6) {
                        temp_r3_3 = fn_80015AB8(0);
                        M2C_FIELD(var_r22, u8 *, 0xF) = temp_r18_6;
                        var_r3_2 = temp_r3_3 % 6;
                        if (var_r3_2 == (s32) M2C_FIELD(var_r22, u16 *, 0x10)) {
                            var_r3_2 = (var_r3_2 + 1) % 6;
                        }
                        M2C_FIELD(var_r22, u16 *, 0x10) = (u16) var_r3_2;
                        switch (var_r3_2) {         /* switch 11; irregular */
                        case 0:  /* switch 11 */
                        default:                    /* switch 11 */
                            fn_800C25B8(0x1A1);
                            break;
                        case 1:                     /* switch 11 */
                            fn_800C25B8(0x1D4);
                            break;
                        case 2:                     /* switch 11 */
                            fn_800C25B8(0x1A2);
                            break;
                        case 3:                     /* switch 11 */
                            fn_800C25B8(0x1D5);
                            break;
                        case 4:                     /* switch 11 */
                            fn_800C25B8(0x1A3);
                            break;
                        case 5:                     /* switch 11 */
                            fn_800C25B8(0x1D6);
                            break;
                        }
                    }
                }
                break;
            case 0x161:                             /* switch 1 */
                temp_r18_7 = fn_80126778(0x57);
                temp_r18_8 = fn_80126778(0x56) + temp_r18_7;
                if ((u8) M2C_FIELD(var_r22, u8 *, 0xF) == 0) {
                    M2C_FIELD(var_r22, u8 *, 0xF) = temp_r18_8;
                }
                if ((s32) M2C_FIELD(var_r22, u8 *, 0xF) != (s32) temp_r18_8) {
                    if (fn_80015AB8(0) & 1) {
                        fn_800C25B8(0x161);
                    } else {
                        fn_800C25B8(0x164);
                    }
                    M2C_FIELD(var_r22, u8 *, 0xF) = temp_r18_8;
                }
                break;
            case 0x1C0:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (fn_80126B18(0, 0x1B59) != 0)) {
                    fn_800C25B8(0x1C0);
                }
                break;
            case 0x1CB:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (fn_80126B18(0, 0x1B5C) != 0)) {
                    fn_800C25B8(0x1CB);
                }
                break;
            case 0x1C8:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (fn_80126B18(0, 0x1B5D) != 0)) {
                    fn_800C25B8(0x1C8);
                }
                break;
            case 0x1C9:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x1C8), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x1C9);
                }
                break;
            case 0x1D3:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (fn_80126B18(0, 0x1B5E) != 0)) {
                    fn_800C25B8(0x1D3);
                }
                break;
            case 0x1CA:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (fn_80126B18(0, 0x1394) != 0)) {
                    fn_800C25B8(0x1CA);
                }
                break;
            case 0x1CC:                             /* switch 1 */
                temp_r18_9 = fn_80126778(0x42);
                temp_r31_5 = fn_80126778(0x41);
                temp_r3_4 = temp_r31_5 + (temp_r18_9 + fn_80126778(0x45));
                temp_r0_12 = M2C_FIELD(var_r22, u8 *, 0xF);
                if (temp_r0_12 == 0) {
                    M2C_FIELD(var_r22, u8 *, 0xF) = temp_r3_4;
                    M2C_FIELD(var_r22, u16 *, 0x10) = 0U;
                } else if ((s32) temp_r0_12 != (s32) temp_r3_4) {
                    M2C_FIELD(var_r22, u8 *, 0xF) = temp_r3_4;
                    if ((s32) (fn_80015AB8(0) % 100) < 0x14) {
                        var_r3_3 = fn_80015AB8(0) % 6;
                        if (var_r3_3 == (s32) M2C_FIELD(var_r22, u16 *, 0x10)) {
                            var_r3_3 = (var_r3_3 + 1) % 6;
                        }
                        M2C_FIELD(var_r22, u16 *, 0x10) = (u16) var_r3_3;
                        switch (var_r3_3) {         /* switch 12; irregular */
                        case 0:  /* switch 12 */
                        default:                    /* switch 12 */
                            fn_800C25B8(0x1CC);
                            break;
                        case 1:                     /* switch 12 */
                            fn_800C25B8(0x1CE);
                            break;
                        case 2:                     /* switch 12 */
                            fn_800C25B8(0x1CF);
                            break;
                        case 3:                     /* switch 12 */
                            fn_800C25B8(0x1D0);
                            break;
                        case 4:                     /* switch 12 */
                            fn_800C25B8(0x1D1);
                            break;
                        case 5:                     /* switch 12 */
                            fn_800C25B8(0x1D2);
                            break;
                        }
                    }
                }
                break;
            case 0x1EE:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_f1_17 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    if (temp_f1_17 < lbl_80388FE8) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_17 > lbl_80388FF0) {
                        fn_800C25B8(0x1EE);
                    }
                }
                break;
            case 0x1EF:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x1EE), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x1EF);
                }
                break;
            case 0x1F0:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x1EF), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x1F0);
                }
                break;
            case 0x1F1:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x1F0), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x1F1);
                }
                break;
            case 0x1F2:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) && ((u8) M2C_FIELD(fn_800C2D64(0x1F1), u8 *, 0xD) == 5)) {
                    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x100) == 0U) {
                        if ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14) != 0) {
                            fn_800C25B8(0x1F2);
                        }
                    } else {
                        M2C_FIELD(var_r22, u8 *, 0xD) = 5U;
                    }
                }
                break;
            case 0x1F3:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x1F2), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x1F3);
                }
                break;
            case 0x221:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    if (M2C_FIELD(var_r22, f32 *, 0x1C) < lbl_80388FE8) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    }
                    temp_r31_6 = fn_80126778(0x59);
                    if ((fn_80126778(0xD) + temp_r31_6) == 0) {
                        if ((u32) M2C_FIELD(temp_r3, u32 *, 0x100) == 0U) {
                            if (M2C_FIELD(var_r22, f32 *, 0x1C) > lbl_803890C8) {
                                fn_800C25B8(0x221);
                            }
                        } else {
                            M2C_FIELD(var_r22, u8 *, 0xD) = 5U;
                        }
                    } else {
                        M2C_FIELD(var_r22, u8 *, 0xD) = 5U;
                    }
                }
                break;
            case 0x1AB:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_r31_7 = fn_80126778(0x59);
                    if ((fn_80126778(0xD) + temp_r31_7) == 0) {
                        temp_f1_18 = M2C_FIELD(var_r22, f32 *, 0x1C);
                        if (temp_f1_18 < lbl_80388FE8) {
                            if (((u32) M2C_FIELD(temp_r3, u32 *, 0x100) != 0U) && ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) > 0)) {
                                temp_r0_13 = fn_80015AB8(0) % 3;
                                switch (temp_r0_13) { /* switch 13; irregular */
                                case 0:  /* switch 13 */
                                default:            /* switch 13 */
                                    fn_800C25B8(0x1AB);
                                    break;
                                case 1:             /* switch 13 */
                                    fn_800C25B8(0x1FE);
                                    break;
                                case 2:             /* switch 13 */
                                    fn_800C25B8(0x1FF);
                                    break;
                                }
                                M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                        } else if (temp_f1_18 > lbl_803890C4) {
                            M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                        }
                    }
                }
                break;
            case 0x1F9:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_r5 = M2C_FIELD(temp_r3, s16 *, 0xDE);
                    temp_pct = (s32) ((s32) (temp_r5 * 0x64) / (s16) M2C_FIELD(temp_r3, s16 *, 0xE0));
                    if ((u16) M2C_FIELD(var_r22, u16 *, 0x10) == 0) {
                        M2C_FIELD(var_r22, u16 *, 0x10) = (u16) temp_r5;
                    }
                    if (temp_pct < 0x32) {
                        if (((s32) M2C_FIELD(var_r22, u16 *, 0x10) != temp_r5) && ((u8) M2C_FIELD(var_r22, u8 *, 0xF) == 0)) {
                            temp_r31_8 = fn_80126778(0x59);
                            if ((fn_80126778(0xD) + temp_r31_8) == 0) {
                                fn_800C25B8(0x1F9);
                            }
                            M2C_FIELD(var_r22, u8 *, 0xF) = 1U;
                        }
                    } else {
                        M2C_FIELD(var_r22, u8 *, 0xF) = 0U;
                        M2C_FIELD(var_r22, u16 *, 0x10) = (u16) temp_r5;
                    }
                }
                break;
            case 0x1A4:                             /* switch 1 */
                if ((u8) M2C_FIELD(var_r22, u8 *, 0xF) != 0) {
                    M2C_FIELD(var_r22, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                    M2C_FIELD(var_r22, u8 *, 0xF) = 0U;
                }
                if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) == 5) {
                    if ((s32) M2C_FIELD(var_r22, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20)) {
                        temp_r31_9 = fn_80126778(0x59);
                        if ((fn_80126778(0xD) + temp_r31_9) == 0) {
                            temp_r0_15 = fn_80015AB8(0) % 4;
                            switch (temp_r0_15) {   /* switch 14; irregular */
                            default:                /* switch 14 */
                            case 0:                 /* switch 14 */
                                fn_800C25B8(0x1A4);
                                break;
                            case 1:                 /* switch 14 */
                                fn_800C25B8(0x1FB);
                                break;
                            case 2:                 /* switch 14 */
                                fn_800C25B8(0x1FC);
                                break;
                            case 3:                 /* switch 14 */
                                fn_800C25B8(0x1FD);
                                break;
                            }
                            M2C_FIELD(var_r22, u8 *, 0xF) = (u8) (M2C_FIELD(var_r22, u8 *, 0xF) + 1);
                        }
                    }
                    M2C_FIELD(var_r22, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                } else {
                    M2C_FIELD(var_r22, u16 *, 0x10) = 0U;
                }
                break;
            case 0x1A6:                             /* switch 1 */
                if ((u8) M2C_FIELD(var_r22, u8 *, 0xF) != 0) {
                    M2C_FIELD(var_r22, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                    M2C_FIELD(var_r22, u8 *, 0xF) = 0U;
                }
                if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) == 6) {
                    if ((s32) M2C_FIELD(var_r22, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20)) {
                        temp_r31_10 = fn_80126778(0x5A);
                        if ((fn_80126778(0xE) + temp_r31_10) == 0) {
                            fn_800C25B8(0x1A6);
                            M2C_FIELD(var_r22, u8 *, 0xF) = (u8) (M2C_FIELD(var_r22, u8 *, 0xF) + 1);
                        }
                    }
                    M2C_FIELD(var_r22, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                } else {
                    M2C_FIELD(var_r22, u16 *, 0x10) = 0U;
                }
                break;
            case 0x1A5:                             /* switch 1 */
                if ((u8) M2C_FIELD(var_r22, u8 *, 0xF) != 0) {
                    M2C_FIELD(var_r22, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                    M2C_FIELD(var_r22, u8 *, 0xF) = 0U;
                }
                if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) == 7) {
                    if ((s32) M2C_FIELD(var_r22, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20)) {
                        temp_r31_11 = fn_80126778(0x5B);
                        if ((fn_80126778(0xF) + temp_r31_11) == 0) {
                            fn_800C25B8(0x1A5);
                            M2C_FIELD(var_r22, u8 *, 0xF) = (u8) (M2C_FIELD(var_r22, u8 *, 0xF) + 1);
                        }
                    }
                    M2C_FIELD(var_r22, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                } else {
                    M2C_FIELD(var_r22, u16 *, 0x10) = 0U;
                }
                break;
            case 0x638:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    if (!(M2C_FIELD(var_r22, u8 *, 0xF) & 1)) {
                        temp_r31_12 = fn_80126778(0x59);
                        if ((fn_80126778(0xD) + temp_r31_12) != 0) {
                            fn_800C25B8(0x1A7);
                            M2C_FIELD(var_r22, u8 *, 0xF) = (u8) (M2C_FIELD(var_r22, u8 *, 0xF) | 1);
                        }
                    }
                    if (!(M2C_FIELD(var_r22, u8 *, 0xF) & 2)) {
                        temp_r31_13 = fn_80126778(0x5A);
                        if ((fn_80126778(0xE) + temp_r31_13) != 0) {
                            fn_800C25B8(0x1A9);
                            M2C_FIELD(var_r22, u8 *, 0xF) = (u8) (M2C_FIELD(var_r22, u8 *, 0xF) | 2);
                        }
                    }
                    if (!(M2C_FIELD(var_r22, u8 *, 0xF) & 4)) {
                        temp_r31_14 = fn_80126778(0x5B);
                        if ((fn_80126778(0xF) + temp_r31_14) != 0) {
                            fn_800C25B8(0x1A8);
                            M2C_FIELD(var_r22, u8 *, 0xF) = (u8) (M2C_FIELD(var_r22, u8 *, 0xF) | 4);
                        }
                    }
                    if (((u8) M2C_FIELD(var_r22, u8 *, 0xF) == 7) && ((u8) M2C_FIELD(fn_800C2D64(0x1A7), u8 *, 0xD) == 5) && ((u8) M2C_FIELD(fn_800C2D64(0x1A8), u8 *, 0xD) == 5) && ((u8) M2C_FIELD(fn_800C2D64(0x1A9), u8 *, 0xD) == 5)) {
                        fn_800C25B8(0x638);
                    }
                }
                break;
            case 0x210:                             /* switch 1 */
                if ((void *) lbl_80386118 != NULL) {
                    temp_f1_19 = M2C_FIELD(var_r22, f32 *, 0x1C);
                    if (temp_f1_19 < lbl_80388FE8) {
                        if (M2C_FIELD(lbl_80386118, f32 *, 0x6C) > lbl_803890C8) {
                            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                                temp_r0_16 = M2C_FIELD(var_r22, u8 *, 0xF);
                                switch ((s32) temp_r0_16) { /* switch 15; irregular */
                                case 0:             /* switch 15 */
                                    fn_800C25B8(0x210);
                                    break;
                                case 1:             /* switch 15 */
                                    fn_800C25B8(0x212);
                                    break;
                                case 2:             /* switch 15 */
                                    fn_800C25B8(0x216);
                                    break;
                                case 3:             /* switch 15 */
                                    fn_800C25B8(0x219);
                                    break;
                                }
                                temp_r3_7 = M2C_FIELD(var_r22, u8 *, 0xF);
                                if (temp_r3_7 < 4U) {
                                    M2C_FIELD(var_r22, u8 *, 0xF) = (u8) (temp_r3_7 + 1);
                                }
                            } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                                temp_r0_17 = M2C_FIELD(var_r22, u16 *, 0x10);
                                switch (temp_r0_17) { /* switch 16 */
                                case 0:             /* switch 16 */
                                    fn_800C25B8(0x202);
                                    break;
                                case 1:             /* switch 16 */
                                    temp_r31_15 = fn_80126778(0x5A);
                                    if ((fn_80126778(0xE) + temp_r31_15) == 0) {
                                        fn_800C25B8(0x203);
                                    }
                                    break;
                                case 2:             /* switch 16 */
                                    fn_800C25B8(0x204);
                                    break;
                                case 3:             /* switch 16 */
                                    fn_800C25B8(0x205);
                                    break;
                                case 4:             /* switch 16 */
                                    fn_800C25B8(0x207);
                                    break;
                                case 5:             /* switch 16 */
                                    temp_r31_16 = fn_80126778(0x59);
                                    if ((fn_80126778(0xD) + temp_r31_16) == 0) {
                                        fn_800C25B8(0x21C);
                                    }
                                    break;
                                case 6:             /* switch 16 */
                                    temp_r31_17 = fn_80126778(0x59);
                                    if ((fn_80126778(0xD) + temp_r31_17) == 0) {
                                        fn_800C25B8(0x21F);
                                    }
                                    break;
                                case 7:             /* switch 16 */
                                    fn_800C25B8(0x222);
                                    break;
                                }
                                temp_r3_8 = M2C_FIELD(var_r22, u16 *, 0x10);
                                if (temp_r3_8 < 8U) {
                                    M2C_FIELD(var_r22, u16 *, 0x10) = (u16) (temp_r3_8 + 1);
                                }
                            }
                            M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                    } else if (temp_f1_19 > lbl_803890C4) {
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x211:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x210), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x211);
                }
                break;
            case 0x213:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x212), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x213);
                }
                break;
            case 0x214:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x213), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x214);
                }
                break;
            case 0x215:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x214), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x215);
                }
                break;
            case 0x217:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x216), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x217);
                }
                break;
            case 0x218:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x217), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x218);
                }
                break;
            case 0x21A:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x219), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x21A);
                }
                break;
            case 0x21B:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x21A), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x21B);
                }
                break;
            case 0x21D:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x21C), u8 *, 0xD) == 4) {
                    temp_r31_18 = fn_80126778(0x59);
                    if ((fn_80126778(0xD) + temp_r31_18) == 0) {
                        fn_800C25B8(0x21D);
                    }
                }
                break;
            case 0x21E:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x21D), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x21E);
                }
                break;
            case 0x220:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x21F), u8 *, 0xD) == 4) {
                    temp_r31_19 = fn_80126778(0x59);
                    if ((fn_80126778(0xD) + temp_r31_19) == 0) {
                        fn_800C25B8(0x220);
                    }
                }
                break;
            case 0x223:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x222), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x223);
                }
                break;
            case 0x224:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x223), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x224);
                }
                break;
            case 0xA5:                              /* switch 1 */
                temp_f1_20 = M2C_FIELD(var_r22, f32 *, 0x1C);
                if (temp_f1_20 < lbl_80388FE8) {
                    temp_r18_10 = (s8) M2C_FIELD(&lbl_80385CC0, u8 *, 7);
                    if ((u16) M2C_FIELD(var_r22, u16 *, 0x10) == 0) {
                        M2C_FIELD(var_r22, u16 *, 0x10) = (u16) temp_r18_10;
                    }
                    if (temp_r18_10 != (s32) M2C_FIELD(var_r22, u16 *, 0x10)) {
                        if (fn_80015AB8(0) & 1) {
                            fn_800C25B8(0xA5);
                        } else {
                            fn_800C25B8(0x226);
                        }
                        M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    }
                    M2C_FIELD(var_r22, u16 *, 0x10) = (u16) temp_r18_10;
                } else if (temp_f1_20 > lbl_80389078) {
                    M2C_FIELD(var_r22, u16 *, 0x10) = 0U;
                    M2C_FIELD(var_r22, f32 *, 0x1C) = (f32) lbl_80389038;
                }
                break;
            }
        }
        var_r23 += 1;
        var_r22 = (M2C_UNK *)((u8 *) var_r22 + 0x20);
    }
    return 0;
}