#include "types.h"

extern s32 fn_80015AB8(s32);
extern s32 fn_8001DBB8(s32);
extern s32 fn_801266A4(s32);
extern s32 fn_80126758(s32);
extern s32 fn_80126778(s32);
extern s32 fn_80126B18();
extern s32 fn_80126E1C(s32);
extern void * fn_800C2D64(s32);
extern u32 fn_80126D64(void);
extern void fn_800C25B8(s32);
extern void fn_800FCD0C(s32);
extern void fn_80106DBC(s32, s32, s32, s32);
extern const f32 lbl_80388FE8;
extern const f32 lbl_80388FEC;
extern const f32 lbl_80388FF0;
extern const f32 lbl_80389010;
extern const f32 lbl_80389014;
extern const f32 lbl_80389038;
extern const f32 lbl_80389068;
extern const f32 lbl_80389074;
extern const f32 lbl_80389078;
extern const f32 lbl_80389080;
extern const f32 lbl_80389098;
extern const f32 lbl_803890B8;
extern const f32 lbl_803890C4;
extern const f32 lbl_803890C8;
extern const f32 lbl_803890CC;
extern const f32 lbl_803890D8;
extern const f32 lbl_803890E0;
extern const f32 lbl_803890E4;
extern const f64 lbl_80389058;
extern s32 lbl_803854BC;
extern s32 lbl_80385F88;
extern s32 lbl_80385F8C;
extern u8 lbl_8024E584[];
extern u8 lbl_802A2B60[];
extern u8 lbl_80385E10;

s32 fn_800BB370(void) {
    s32 spC;
    f32 sp8;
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
    f32 temp_f1_21;
    f32 temp_f1_22;
    f32 temp_f1_23;
    f32 temp_f1_24;
    f32 temp_f1_25;
    f32 temp_f1_26;
    f32 temp_f1_27;
    f32 temp_f1_28;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f31;
    s16 var_r4;
    s32 temp_r0_11;
    s32 temp_r0_6;
    s32 temp_r23;
    s32 temp_r24;
    s32 temp_r24_2;
    s32 temp_r24_3;
    s32 temp_r24_5;
    s32 temp_r27;
    s32 temp_r3;
    s32 temp_r3_12;
    s32 temp_r3_7;
    s32 temp_r5;
    s32 temp_ret_10;
    s32 temp_ret_15;
    s32 temp_ret_16;
    s32 temp_ret_18;
    s32 temp_ret_19;
    s32 temp_ret_23;
    s32 temp_ret_24;
    s32 temp_ret_31;
    s32 temp_ret_32;
    s32 temp_ret_37;
    s32 temp_ret_38;
    s32 temp_ret_3;
    s32 temp_ret_42;
    s32 temp_ret_45;
    s32 temp_ret_49;
    s32 temp_ret_51;
    s32 temp_ret_52;
    s32 temp_ret_53;
    s32 temp_ret_70;
    s32 temp_ret_8;
    s32 temp_ret_9;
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
    u16 temp_r0_10;
    u16 temp_r0_2;
    u16 temp_r0_7;
    u16 temp_r24_4;
    u32 var_r24;
    u8 *var_r25;
    u8 temp_r0_12;
    u8 temp_r0_13;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_8;
    u8 temp_r0_9;
    u8 temp_r3_13;
    u8 temp_r4;
    u8 temp_r4_2;
    void *temp_r3_10;
    void *temp_r3_11;
    void *temp_r3_14;
    void *temp_r3_15;
    void *temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    void *temp_r3_8;
    void *temp_r3_9;
    void *temp_r6;
    void *temp_ret;
    void *temp_ret_11;
    void *temp_ret_12;
    void *temp_ret_13;
    void *temp_ret_14;
    void *temp_ret_17;
    void *temp_ret_20;
    void *temp_ret_21;
    void *temp_ret_22;
    void *temp_ret_25;
    void *temp_ret_26;
    void *temp_ret_27;
    void *temp_ret_28;
    void *temp_ret_29;
    void *temp_ret_2;
    void *temp_ret_30;
    void *temp_ret_33;
    void *temp_ret_34;
    void *temp_ret_35;
    void *temp_ret_36;
    void *temp_ret_39;
    void *temp_ret_40;
    void *temp_ret_41;
    void *temp_ret_43;
    void *temp_ret_44;
    u32 temp_ret_46;
    u32 temp_ret_47;
    void *temp_ret_48;
    void *temp_ret_4;
    void *temp_ret_50;
    void *temp_ret_54;
    void *temp_ret_55;
    void *temp_ret_56;
    void *temp_ret_57;
    void *temp_ret_58;
    void *temp_ret_59;
    void *temp_ret_5;
    void *temp_ret_60;
    void *temp_ret_61;
    void *temp_ret_62;
    void *temp_ret_63;
    void *temp_ret_64;
    void *temp_ret_65;
    void *temp_ret_66;
    void *temp_ret_67;
    void *temp_ret_68;
    void *temp_ret_69;
    void *temp_ret_6;
    void *temp_ret_71;
    void *temp_ret_72;
    void *temp_ret_73;
    void *temp_ret_74;
    void *temp_ret_75;
    void *temp_ret_76;
    void *temp_ret_77;
    void *temp_ret_78;
    void *temp_ret_79;
    void *temp_ret_7;

    temp_r3 = fn_8001DBB8(0);
    if (temp_r3 == 0) {
        return 0;
    }
    if ((s16) M2C_FIELD(temp_r3, s16 *, 0xDE) <= 0) {
        return 0;
    }
    temp_r27 = lbl_80385F88;
    temp_r29 = (s8) lbl_80385E10;
    if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) == 0xE) && ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x142) >= 5U)) {
        if ((u32) temp_r27 != 0U) {
            var_r5 = M2C_FIELD(temp_r27, s32 *, 0x184);
        } else {
            var_r5 = 0;
        }
        if ((u32) temp_r27 != 0U) {
            var_r0 = M2C_FIELD(temp_r27, s32 *, 0x180);
        } else {
            var_r0 = 0;
        }
        var_r6 = var_r0;
        if (var_r5 != 0) {
            var_f31 = (lbl_80389098 * (f32) (var_r5 - var_r0)) / (f32) var_r5;
        } else {
            var_f31 = lbl_80389098;
        }
    } else {
        var_f31 = lbl_80389098;
        var_r5 = 0;
        var_r6 = 0;
    }
    var_r25 = lbl_8024E584;
    var_r26 = 0;
loop_738:
    if (var_r26 < (s32) lbl_803854BC) {
        if (((u8) M2C_FIELD(var_r25, u8 *, 0xD) != 0) || (M2C_FIELD(var_r25, f32 *, 0x18) > lbl_80388FE8)) {
            var_r0_2 = 1;
        } else {
            var_r0_2 = 0;
        }
        if (var_r0_2 == 0) {
            temp_r0 = M2C_FIELD(var_r25, u16 *, 4);
            if ((s32) temp_r0 != 0x271) {
                if ((s32) temp_r0 < 0x271) {
                    if ((s32) temp_r0 != 0x24F) {
                        if ((s32) temp_r0 < 0x24F) {
                            if ((s32) temp_r0 != 0x23F) {
                                if ((s32) temp_r0 < 0x23F) {
                                    if ((s32) temp_r0 != 0x238) {
                                        if ((s32) temp_r0 < 0x238) {
                                            if ((s32) temp_r0 != 0x232) {
                                                if ((s32) temp_r0 < 0x232) {
                                                    if ((s32) temp_r0 != 0x14) {
                                                        if ((s32) temp_r0 >= 0x14) {
                                                            if ((s32) temp_r0 < 0x231) {

                                                            } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                                                var_r24 = 0;
                                                                if (!(M2C_FIELD(var_r25, u16 *, 0x10) & 1) && (fn_80126B18(0, 0x4B0) != 0)) {
                                                                    var_r24 = 1;
                                                                }
                                                                if (!(M2C_FIELD(var_r25, u16 *, 0x10) & 2) && (fn_80126B18(0, 0x578) != 0)) {
                                                                    var_r24 |= 2;
                                                                }
                                                                if (!(M2C_FIELD(var_r25, u16 *, 0x10) & 4) && (fn_80126B18(0, 0x640) != 0)) {
                                                                    var_r24 |= 4;
                                                                }
                                                                temp_r0_2 = M2C_FIELD(var_r25, u16 *, 0x10);
                                                                if (temp_r0_2 == 0) {
                                                                    M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (temp_r0_2 | var_r24);
                                                                } else if ((var_r24 != 0) && ((s32) M2C_FIELD(var_r25, u8 *, 0xF) != temp_r29)) {
                                                                    if (temp_r29 == 2) {
                                                                        temp_ret = fn_800C2D64(0x238);
                                                                        if ((u8) M2C_FIELD(temp_ret, u8 *, 0xD) == 5) {
                                                                            fn_800C25B8(0x231);
                                                                            M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                                                                            M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) | var_r24);
                                                                        }
                                                                    } else if (temp_r29 == 1) {
                                                                        temp_ret_2 = fn_800C2D64(0x253);
                                                                        if ((u8) M2C_FIELD(temp_ret_2, u8 *, 0xD) == 5) {
                                                                            fn_800C25B8(0x231);
                                                                            M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                                                                            M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) | var_r24);
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    } else if ((u8) M2C_FIELD(fn_800C2D64(0x2B6), u8 *, 0xD) == 4) {
                                                        fn_800FCD0C(1);
                                                        fn_800C25B8(0x14);
                                                    }
                                                } else if ((s32) temp_r0 != 0x234) {
                                                    if ((s32) temp_r0 < 0x234) {
                                                        if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r29 > 0)) {
                                                            temp_ret_3 = fn_80126B18(0, 0x3E8);
                                                            if (temp_ret_3 != 0) {
                                                                fn_800C25B8(0x233);
                                                            }
                                                        }
                                                    }
                                                } else {
                                                    temp_ret_4 = fn_800C2D64(0x233);
                                                    if ((u8) M2C_FIELD(temp_ret_4, u8 *, 0xD) == 4) {
                                                        fn_800C25B8(0x234);
                                                    }
                                                }
                                            } else {
                                                temp_ret_5 = fn_800C2D64(0x245);
                                                if ((u8) M2C_FIELD(temp_ret_5, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x232);
                                                }
                                            }
                                        } else if ((s32) temp_r0 != 0x23C) {
                                            if ((s32) temp_r0 < 0x23C) {
                                                if ((s32) temp_r0 != 0x23A) {
                                                    if ((s32) temp_r0 < 0x23A) {
                                                        if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                                            temp_f1 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                            if (temp_f1 < lbl_80388FE8) {
                                                                M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                            } else if (temp_f1 > lbl_803890D8) {
                                                                if (temp_r29 >= 1) {
                                                                    fn_800C25B8(0x239);
                                                                } else {
                                                                    M2C_FIELD(fn_800C2D64(0x239), s8 *, 0xD) = 5;
                                                                }
                                                            }
                                                        }
                                                    } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                                        temp_ret_6 = fn_800C2D64(0x23A);
                                                        if ((u8) M2C_FIELD(temp_ret_6, u8 *, 0xD) == 4) {
                                                            fn_800C25B8(0x23B);
                                                        }
                                                    }
                                                } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                                    temp_ret_7 = fn_800C2D64(0x239);
                                                    if ((u8) M2C_FIELD(temp_ret_7, u8 *, 0xD) == 4) {
                                                        fn_800C25B8(0x23A);
                                                    }
                                                }
                                            } else if ((s32) temp_r0 < 0x23E) {
                                                if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) && ((temp_ret_8 = fn_80126B18(0, 0xC8), var_f1 = M2C_BITWISE(f32, temp_ret_8), ((temp_ret_8 == 0) == 0)) || (temp_ret_9 = fn_80126B18(0, 0x190, var_f1), var_f1 = M2C_BITWISE(f32, temp_ret_9), ((temp_ret_9 == 0) == 0)) || (temp_ret_10 = fn_80126B18(0, 0x258, var_f1), var_f1 = M2C_BITWISE(f32, temp_ret_10), ((temp_ret_10 == 0) == 0)))) {
                                                    fn_800C25B8(0x23D);
                                                }
                                            } else {
                                                temp_ret_11 = fn_800C2D64(0x23D);
                                                if ((u8) M2C_FIELD(temp_ret_11, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x23E);
                                                }
                                            }
                                        } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                            temp_f1_2 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                            if (temp_f1_2 < lbl_80388FE8) {
                                                M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                            } else if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) == 0) {
                                                if (temp_f1_2 < lbl_803890B8) {
                                                    if ((u8) M2C_FIELD(fn_800C2D64(0x25A), u8 *, 0xD) == 4) {
                                                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                        M2C_FIELD(var_r25, u8 *, 0xF) = 1U;
                                                    }
                                                } else {
                                                    M2C_FIELD(fn_800C2D64(0x23C), s8 *, 0xD) = 5;
                                                }
                                            } else if (temp_f1_2 > lbl_80389068) {
                                                fn_800C25B8(0x23C);
                                            }
                                        }
                                    } else {
                                        temp_ret_12 = fn_800C2D64(0x24E);
                                        if ((u8) M2C_FIELD(temp_ret_12, u8 *, 0xD) == 4) {
                                            fn_800C25B8(0x238);
                                        }
                                    }
                                } else if ((s32) temp_r0 != 0x247) {
                                    if ((s32) temp_r0 < 0x247) {
                                        if ((s32) temp_r0 != 0x243) {
                                            if ((s32) temp_r0 < 0x243) {
                                                if ((s32) temp_r0 != 0x241) {
                                                    if ((s32) temp_r0 < 0x241) {
                                                        if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                                            temp_r0_3 = M2C_FIELD(var_r25, u8 *, 0xF);
                                                            if (temp_r0_3 != 0) {
                                                                if (((s32) temp_r0_3 != temp_r29) && (temp_r29 == 2)) {
                                                                    fn_800C25B8(0x240);
                                                                }
                                                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                                                            } else {
                                                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                                                            }
                                                        }
                                                    } else {
                                                        temp_ret_13 = fn_800C2D64(0x250);
                                                        if ((u8) M2C_FIELD(temp_ret_13, u8 *, 0xD) == 4) {
                                                            fn_800C25B8(0x242);
                                                        }
                                                    }
                                                } else {
                                                    temp_ret_14 = fn_800C2D64(0x240);
                                                    if ((u8) M2C_FIELD(temp_ret_14, u8 *, 0xD) == 4) {
                                                        fn_800C25B8(0x241);
                                                    }
                                                }
                                            } else if ((s32) temp_r0 != 0x245) {
                                                if ((s32) temp_r0 < 0x245) {
                                                    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                                        temp_f1_3 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                        if (temp_f1_3 < lbl_80388FE8) {
                                                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                        } else if (temp_f1_3 > lbl_80388FF0) {
                                                            fn_800C25B8(0x244);
                                                        }
                                                    }
                                                } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                                    temp_f1_4 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                    if (temp_f1_4 < lbl_80388FE8) {
                                                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                    }
                                                    temp_ret_15 = fn_80126B18(0, 0xC8, temp_f1_4);
                                                    if ((temp_ret_15 != 0) || (temp_ret_16 = fn_80126B18(0, 0x190), ((temp_ret_16 == 0) == 0)) || (fn_80126B18(0, 0x258) != 0)) {
                                                        M2C_FIELD(fn_800C2D64(0x246), s8 *, 0xD) = 5;
                                                    } else {
                                                        temp_f1_5 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                        if (temp_f1_5 > lbl_80389078) {
                                                            fn_800C25B8(0x246);
                                                        }
                                                    }
                                                }
                                            } else {
                                                temp_ret_17 = fn_800C2D64(0x244);
                                                if ((u8) M2C_FIELD(temp_ret_17, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x245);
                                                }
                                            }
                                        } else if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r29 == 0)) {
                                            temp_ret_18 = fn_80126B18(0, 0x3E8);
                                            if (temp_ret_18 != 0) {
                                                temp_ret_19 = fn_80126B18(0, 0x3ED);
                                                if (temp_ret_19 == 0) {
                                                    fn_800C25B8(0x243);
                                                }
                                            }
                                        }
                                    } else if ((s32) temp_r0 != 0x24B) {
                                        if ((s32) temp_r0 < 0x24B) {
                                            if ((s32) temp_r0 != 0x249) {
                                                if ((s32) temp_r0 < 0x249) {
                                                    temp_ret_20 = fn_800C2D64(0x247);
                                                    if ((u8) M2C_FIELD(temp_ret_20, u8 *, 0xD) == 4) {
                                                        fn_800C25B8(0x248);
                                                    }
                                                } else {
                                                    temp_ret_21 = fn_800C2D64(0x249);
                                                    if ((u8) M2C_FIELD(temp_ret_21, u8 *, 0xD) == 4) {
                                                        fn_800C25B8(0x24A);
                                                    }
                                                }
                                            } else {
                                                temp_ret_22 = fn_800C2D64(0x248);
                                                if ((u8) M2C_FIELD(temp_ret_22, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x249);
                                                }
                                            }
                                        } else if ((s32) temp_r0 != 0x24D) {
                                            if ((s32) temp_r0 < 0x24D) {
                                                if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                                    if ((u32) lbl_80385F8C != 0U) {
                                                        var_r0_3 = (s8) M2C_FIELD(lbl_80385F8C, u8 *, 0x148);
                                                    } else {
                                                        var_r0_3 = 0;
                                                    }
                                                    if (var_r0_3 != 0) {
                                                        fn_800C25B8(0x24C);
                                                    }
                                                }
                                            } else {
                                                if (((u8) M2C_FIELD(fn_800C2D64(0x241), u8 *, 0xD) == 4) && (M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
                                                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                }
                                                temp_f1_6 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                if (temp_f1_6 > lbl_80389014) {
                                                    fn_800C25B8(0x24E);
                                                }
                                            }
                                        }
                                    } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                        if (temp_r29 == 3) {
                                            if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) == 0) {
                                                temp_ret_23 = fn_80126B18(0, 0xC8);
                                                if ((temp_ret_23 != 0) || (temp_ret_24 = fn_80126B18(0, 0x190), ((temp_ret_24 == 0) == 0)) || (fn_80126B18(0, 0x258) != 0)) {
                                                    M2C_FIELD(var_r25, u8 *, 0xF) = 1U;
                                                }
                                            } else {
                                                temp_f1_7 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                if (temp_f1_7 < lbl_80388FE8) {
                                                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                } else if (temp_f1_7 > lbl_80389078) {
                                                    fn_800C25B8(0x24B);
                                                }
                                            }
                                        } else {
                                            M2C_FIELD(fn_800C2D64(0x24B), s8 *, 0xD) = 5;
                                        }
                                    }
                                } else {
                                    temp_ret_25 = fn_800C2D64(0x231);
                                    if (((u8) M2C_FIELD(temp_ret_25, u8 *, 0xD) == 4) && (temp_r29 == 2)) {
                                        fn_800C25B8(0x247);
                                    }
                                }
                            } else {
                                temp_ret_26 = fn_800C2D64(0x23E);
                                if ((u8) M2C_FIELD(temp_ret_26, u8 *, 0xD) == 4) {
                                    fn_800C25B8(0x23F);
                                }
                            }
                        } else if ((s32) temp_r0 != 0x261) {
                            if ((s32) temp_r0 < 0x261) {
                                if ((s32) temp_r0 != 0x259) {
                                    if ((s32) temp_r0 < 0x259) {
                                        if ((s32) temp_r0 != 0x253) {
                                            if ((s32) temp_r0 < 0x253) {
                                                if ((s32) temp_r0 != 0x251) {
                                                    if ((s32) temp_r0 < 0x251) {
                                                        if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                                            temp_r0_4 = M2C_FIELD(var_r25, u8 *, 0xF);
                                                            if (temp_r0_4 != 0) {
                                                                if (((s32) temp_r0_4 != temp_r29) && (temp_r29 == 1)) {
                                                                    fn_800C25B8(0x250);
                                                                }
                                                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                                                            } else {
                                                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                                                            }
                                                        }
                                                    }
                                                } else {
                                                    if (((u8) M2C_FIELD(fn_800C2D64(0x242), u8 *, 0xD) == 4) && (M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
                                                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                    }
                                                    temp_f1_8 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                    if (temp_f1_8 > lbl_80389068) {
                                                        fn_800C25B8(0x251);
                                                    }
                                                }
                                            } else if ((s32) temp_r0 < 0x258) {
                                                if ((s32) temp_r0 < 0x255) {
                                                    temp_ret_27 = fn_800C2D64(0x231);
                                                    if (((u8) M2C_FIELD(temp_ret_27, u8 *, 0xD) == 4) && (temp_r29 == 1)) {
                                                        fn_800C25B8(0x254);
                                                    }
                                                }
                                            } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                                temp_r0_5 = M2C_FIELD(var_r25, u8 *, 0xF);
                                                if (temp_r0_5 != 0) {
                                                    if (((s32) temp_r0_5 != temp_r29) && (temp_r29 == 0)) {
                                                        fn_800C25B8(0x258);
                                                    }
                                                    M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                                                } else {
                                                    M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r29;
                                                }
                                            }
                                        } else {
                                            temp_ret_28 = fn_800C2D64(0x251);
                                            if ((u8) M2C_FIELD(temp_ret_28, u8 *, 0xD) == 4) {
                                                fn_800C25B8(0x253);
                                            }
                                        }
                                    } else if ((s32) temp_r0 != 0x25D) {
                                        if ((s32) temp_r0 < 0x25D) {
                                            if ((s32) temp_r0 != 0x25B) {
                                                if ((s32) temp_r0 < 0x25B) {
                                                    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                                        if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) == 0) {
                                                            temp_ret_29 = fn_800C2D64(0x259);
                                                            if ((u8) M2C_FIELD(temp_ret_29, u8 *, 0xD) == 4) {
                                                                fn_800C25B8(0x25A);
                                                                M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                                                            }
                                                        } else if (fn_80126B18(0, 0x3E8) == 0) {
                                                            temp_f1_9 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                            if (temp_f1_9 > lbl_80389074) {
                                                                fn_800C25B8(0x25A);
                                                            }
                                                        } else {
                                                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                        }
                                                    }
                                                } else {
                                                    temp_ret_30 = fn_800C2D64(0x234);
                                                    if ((u8) M2C_FIELD(temp_ret_30, u8 *, 0xD) == 4) {
                                                        fn_800C25B8(0x25C);
                                                    }
                                                }
                                            } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                                temp_r3_2 = M2C_FIELD(temp_r3, void **, 0x100);
                                                if ((temp_r3_2 != NULL) && ((u8) M2C_FIELD(temp_r3_2, u8 *, 4) == 7) && ((temp_ret_31 = fn_80126B18(0, 0x3E9), var_f1_2 = M2C_BITWISE(f32, temp_ret_31), ((temp_ret_31 == 0) == 0)) || (temp_ret_32 = fn_80126B18(0, 0x3EA, var_f1_2), var_f1_2 = M2C_BITWISE(f32, temp_ret_32), ((temp_ret_32 == 0) == 0)))) {
                                                    fn_800C25B8(0x25B);
                                                }
                                            }
                                        } else if ((s32) temp_r0 != 0x25F) {
                                            if ((s32) temp_r0 < 0x25F) {
                                                temp_ret_33 = fn_800C2D64(0x246);
                                                if ((u8) M2C_FIELD(temp_ret_33, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x25E);
                                                }
                                                temp_ret_34 = fn_800C2D64(0x25D);
                                                if ((u8) M2C_FIELD(temp_ret_34, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x25E);
                                                }
                                            } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                                temp_ret_35 = fn_800C2D64(0x25F);
                                                if ((u8) M2C_FIELD(temp_ret_35, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x260);
                                                }
                                            }
                                        } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                            temp_ret_36 = fn_800C2D64(0x23C);
                                            if ((u8) M2C_FIELD(temp_ret_36, u8 *, 0xD) == 4) {
                                                fn_800C25B8(0x25F);
                                            }
                                        }
                                    } else if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r29 > 0)) {
                                        temp_f1_10 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                        if (temp_f1_10 < lbl_80388FE8) {
                                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                        } else if (temp_f1_10 > lbl_80389074) {
                                            fn_800C25B8(0x25D);
                                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                                        }
                                        temp_ret_37 = fn_80126B18(0, 0xC8);
                                        if ((temp_ret_37 != 0) || (temp_ret_38 = fn_80126B18(0, 0x190), ((temp_ret_38 == 0) == 0)) || (fn_80126B18(0, 0x258) != 0)) {
                                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                                        }
                                    }
                                } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 1) {
                                    temp_ret_39 = fn_800C2D64(0x258);
                                    if ((u8) M2C_FIELD(temp_ret_39, u8 *, 0xD) == 4) {
                                        fn_800C25B8(0x259);
                                    }
                                }
                            } else if ((s32) temp_r0 != 0x269) {
                                if ((s32) temp_r0 < 0x269) {
                                    if ((s32) temp_r0 != 0x265) {
                                        if ((s32) temp_r0 < 0x265) {
                                            if ((s32) temp_r0 != 0x263) {
                                                if ((s32) temp_r0 < 0x263) {
                                                    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 2) {
                                                        temp_f1_11 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                        if (temp_f1_11 < lbl_80388FE8) {
                                                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                        } else if (temp_f1_11 > lbl_80388FF0) {
                                                            fn_800C25B8(0x262);
                                                        }
                                                    }
                                                } else {
                                                    temp_ret_40 = fn_800C2D64(0x263);
                                                    if ((u8) M2C_FIELD(temp_ret_40, u8 *, 0xD) == 4) {
                                                        fn_800C25B8(0x264);
                                                    }
                                                }
                                            } else {
                                                if (((u8) M2C_FIELD(fn_800C2D64(0x262), u8 *, 0xD) == 4) && (M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
                                                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                }
                                                temp_f1_12 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                if (temp_f1_12 > lbl_80388FEC) {
                                                    fn_800C25B8(0x263);
                                                }
                                            }
                                        } else if ((s32) temp_r0 != 0x267) {
                                            if ((s32) temp_r0 < 0x267) {

                                            } else {
                                                if (((u8) M2C_FIELD(fn_800C2D64(0x264), u8 *, 0xD) == 4) && (M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
                                                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                }
                                                temp_f1_13 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                if (temp_f1_13 > lbl_80388FF0) {
                                                    fn_800C25B8(0x268);
                                                }
                                            }
                                        } else {
                                            temp_ret_41 = fn_800C2D64(0x266);
                                            if ((u8) M2C_FIELD(temp_ret_41, u8 *, 0xD) == 4) {
                                                fn_800C25B8(0x267);
                                            }
                                        }
                                    } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 2) {
                                        temp_r3_3 = fn_80126D64();
                                        if ((temp_r3_3 != 0) && ((u32) ((s32) temp_r3_3 & 0xF) == 2)) {
                                            if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) == 0) {
                                                M2C_FIELD(var_r25, u8 *, 0xF) = fn_80126778(0x33);
                                            }
                                            temp_r24 = fn_80126758(0x33) - M2C_FIELD(var_r25, u8 *, 0xF);
                                            temp_ret_42 = fn_80126778(0x33);
                                            temp_f1_14 = M2C_BITWISE(f32, temp_ret_42);
                                            temp_r0_6 = (s32) ((temp_ret_42 - M2C_FIELD(var_r25, u8 *, 0xF)) * 0x64) / temp_r24;
                                            if ((u16) M2C_FIELD(var_r25, u16 *, 0x10) == 0) {
                                                if (temp_r0_6 >= 0x32) {
                                                    fn_800C25B8(0x266);
                                                    M2C_FIELD(var_r25, u16 *, 0x10) = 1U;
                                                }
                                            } else if (temp_r0_6 >= 0x50) {
                                                fn_800C25B8(0x265);
                                            }
                                        }
                                    }
                                } else if ((s32) temp_r0 != 0x26D) {
                                    if ((s32) temp_r0 < 0x26D) {
                                        if ((s32) temp_r0 != 0x26B) {
                                            if ((s32) temp_r0 < 0x26B) {
                                                if (((u8) M2C_FIELD(fn_800C2D64(0x26F), u8 *, 0xD) == 4) && (M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
                                                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                }
                                                temp_f1_15 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                if (temp_f1_15 > lbl_80388FF0) {
                                                    fn_800C25B8(0x26A);
                                                }
                                            } else {
                                                temp_ret_43 = fn_800C2D64(0x26B);
                                                if ((u8) M2C_FIELD(temp_ret_43, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x26C);
                                                }
                                            }
                                        } else {
                                            temp_ret_44 = fn_800C2D64(0x26A);
                                            if ((u8) M2C_FIELD(temp_ret_44, u8 *, 0xD) == 4) {
                                                fn_800C25B8(0x26B);
                                            }
                                        }
                                    } else if ((s32) temp_r0 != 0x26F) {
                                        if ((s32) temp_r0 < 0x26F) {
                                            if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 2) {
                                                temp_r3_4 = fn_80126D64();
                                                if ((temp_r3_4 != 0) && ((u32) ((s32) temp_r3_4 & 0xF) == 1)) {
                                                    temp_r24_2 = fn_80126758(0x33);
                                                    temp_ret_45 = fn_80126778(0x33);
                                                    if ((s32) ((s32) (temp_ret_45 * 0x64) / temp_r24_2) > 0x32) {
                                                        fn_800C25B8(0x26E);
                                                    }
                                                }
                                            }
                                        } else {
                                            if (((u8) M2C_FIELD(fn_800C2D64(0x26D), u8 *, 0xD) == 4) && (M2C_FIELD(var_r25, f32 *, 0x1C) < lbl_80388FE8)) {
                                                M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                            }
                                            temp_f1_16 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                            if (temp_f1_16 > lbl_80389014) {
                                                fn_800C25B8(0x270);
                                            }
                                        }
                                    } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 2) {
                                        temp_ret_46 = fn_80126D64();
                                        temp_r3_5 = temp_ret_46;
                                        if ((temp_r3_5 != 0) && ((u32) ((s32) temp_r3_5 & 0xF) == 2)) {
                                            fn_800C25B8(0x26F);
                                        }
                                    }
                                } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 2) {
                                    temp_ret_47 = fn_80126D64();
                                    temp_r3_6 = temp_ret_47;
                                    if ((temp_r3_6 != 0) && ((u32) ((s32) temp_r3_6 & 0xF) == 3)) {
                                        fn_800C25B8(0x26D);
                                    }
                                }
                            } else {
                                temp_ret_48 = fn_800C2D64(0x268);
                                if ((u8) M2C_FIELD(temp_ret_48, u8 *, 0xD) == 4) {
                                    fn_800C25B8(0x269);
                                }
                            }
                        } else if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 2) && (fn_80126D64() <= 0x22U)) {
                            temp_f1_17 = M2C_FIELD(var_r25, f32 *, 0x1C);
                            if (temp_f1_17 < lbl_80388FE8) {
                                temp_ret_49 = fn_80126E1C(0x33);
                                if ((temp_ret_49 % 20) == 0) {
                                    fn_800C25B8(0x261);
                                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                }
                            } else if (temp_f1_17 > lbl_803890C4) {
                                M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                            }
                        }
                    }
                } else if ((s32) temp_r0 != 0x2B0) {
                    if ((s32) temp_r0 < 0x2B0) {
                        if ((s32) temp_r0 != 0x2A0) {
                            if ((s32) temp_r0 < 0x2A0) {
                                if ((s32) temp_r0 != 0x28D) {
                                    if ((s32) temp_r0 < 0x28D) {
                                        if ((s32) temp_r0 != 0x27E) {
                                            if ((s32) temp_r0 < 0x27E) {
                                                if ((s32) temp_r0 != 0x273) {

                                                } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 3) {
                                                    temp_f1_18 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                    if (temp_f1_18 < lbl_80388FE8) {
                                                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                    } else if (temp_f1_18 > lbl_80388FEC) {
                                                        fn_800C25B8(0x273);
                                                    }
                                                }
                                            } else if ((s32) temp_r0 != 0x287) {

                                            } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 3) {
                                                temp_f1_19 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                if (temp_f1_19 < lbl_80388FE8) {
                                                    if (((u8) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), u8 *, 0x10D) >> 7U) & 1) {
                                                        temp_r0_7 = M2C_FIELD(var_r25, u16 *, 0x10);
                                                        if ((s32) temp_r0_7 != 2) {
                                                            if ((s32) temp_r0_7 < 2) {
                                                                if ((s32) temp_r0_7 != 0) {
                                                                    if ((s32) temp_r0_7 < 0) {
                                                                        goto block_478;
                                                                    }
                                                                    fn_800C25B8(0x2CC);
                                                                } else {
                                                                    goto block_478;
                                                                }
                                                            } else if ((s32) temp_r0_7 != 4) {
                                                                if ((s32) temp_r0_7 < 4) {
                                                                    fn_800C25B8(0x289);
                                                                } else {
block_478:
                                                                    fn_800C25B8(0x287);
                                                                }
                                                            } else {
                                                                fn_800C25B8(0x28A);
                                                            }
                                                        } else {
                                                            fn_800C25B8(0x288);
                                                        }
                                                        M2C_FIELD(var_r25, u16 *, 0x10) = (u16) ((M2C_FIELD(var_r25, u16 *, 0x10) + 1) % 5);
                                                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                    }
                                                } else if (temp_f1_19 > lbl_80389014) {
                                                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                                                }
                                            }
                                        } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 3) {
                                            temp_r6 = M2C_FIELD(temp_r3, void **, 0x100);
                                            temp_r5 = M2C_FIELD(temp_r6, u16 *, 0xEA) * 0x64;
                                            temp_r24_3 = temp_r5 / (s32) M2C_FIELD(temp_r6, u16 *, 0xEC);
                                            fn_80106DBC((s32) &spC, (s32) &sp8, temp_r5, (s32) temp_r6);
                                            temp_r0_8 = M2C_FIELD(var_r25, u8 *, 0xF);
                                            temp_r3_7 = (s32) (lbl_80389098 * sp8) + (spC * 0x64);
                                            spC = temp_r3_7;
                                            if ((s32) temp_r0_8 != 1) {
                                                if ((s32) temp_r0_8 < 1) {
                                                    if ((s32) temp_r0_8 < 0) {

                                                    } else if (temp_r3_7 > 0x92E) {
                                                        fn_800C25B8(0x29A);
                                                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                                                    }
                                                } else if ((s32) temp_r0_8 < 3) {
                                                    M2C_FIELD(fn_800C2D64(0x27E), s8 *, 0xD) = 5;
                                                }
                                            } else if (temp_r3_7 > 0xBEA) {
                                                if (temp_r24_3 < 0x1E) {
                                                    fn_800C25B8(0x27B);
                                                } else if (temp_r24_3 < 0x3C) {
                                                    fn_800C25B8(0x27C);
                                                } else if (temp_r24_3 < 0x5A) {
                                                    fn_800C25B8(0x27D);
                                                } else {
                                                    fn_800C25B8(0x27E);
                                                }
                                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                                            }
                                        }
                                    } else if ((s32) temp_r0 != 0x29C) {
                                        if ((s32) temp_r0 < 0x29C) {
                                            if ((s32) temp_r0 != 0x299) {

                                            } else {
                                                temp_ret_50 = fn_800C2D64(0x29A);
                                                if ((u8) M2C_FIELD(temp_ret_50, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x299);
                                                }
                                            }
                                        } else if ((s32) temp_r0 != 0x29E) {
                                            if ((s32) temp_r0 < 0x29E) {
                                                if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                                    if (var_f31 == lbl_80389078) {
                                                        fn_800C25B8(0x29D);
                                                    }
                                                }
                                            } else if ((u8) M2C_FIELD(fn_800C2D64(0x2BC), u8 *, 0xD) == 4) {
                                                temp_f1_20 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                if (temp_f1_20 < lbl_80388FE8) {
                                                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                } else if ((temp_f1_20 > lbl_80388FF0) && ((temp_r3_8 = M2C_FIELD(temp_r3, void **, 0x100), ((temp_r3_8 == NULL) != 0)) || ((u8) M2C_FIELD(temp_r3_8, u8 *, 4) != 6))) {
                                                    fn_800C25B8(0x29F);
                                                }
                                            }
                                        } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                            if (var_f31 == lbl_80389014) {
                                                fn_800C25B8(0x29E);
                                            }
                                        }
                                    } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                        if (var_f31 == lbl_803890C8) {
                                            fn_800C25B8(0x29C);
                                        }
                                    }
                                } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 3) {
                                    temp_r3_9 = M2C_FIELD(temp_r3, void **, 0x100);
                                    if (temp_r3_9 != NULL) {
                                        temp_r24_4 = M2C_FIELD(temp_r3_9, u16 *, 0xEA);
                                        temp_r23 = (s32) (temp_r24_4 * 0x64) / (s32) M2C_FIELD(temp_r3_9, u16 *, 0xEC);
                                        if ((s32) M2C_FIELD(var_r25, u8 *, 0xF) != temp_r23) {
                                            if ((s32) (M2C_FIELD(var_r25, u16 *, 0x10) - temp_r24_4) > 0x64) {
                                                temp_ret_51 = fn_80015AB8(0);
                                                temp_f1_21 = M2C_BITWISE(f32, temp_ret_51);
                                                if ((s32) (temp_ret_51 & 1) != 1) {
                                                    fn_800C25B8(0x27F);
                                                } else {
                                                    fn_800C25B8(0x280);
                                                }
                                            }
                                            if ((temp_r23 < 0x32) && ((u8) M2C_FIELD(var_r25, u8 *, 0xF) >= 0x32U)) {
                                                temp_ret_52 = fn_80015AB8(0);
                                                temp_f1_22 = M2C_BITWISE(f32, temp_ret_52);
                                                if ((s32) (temp_ret_52 & 1) != 1) {
                                                    fn_800C25B8(0x281);
                                                } else {
                                                    fn_800C25B8(0x282);
                                                }
                                            }
                                            if ((temp_r23 < 0x14) && ((u8) M2C_FIELD(var_r25, u8 *, 0xF) >= 0x14U)) {
                                                temp_ret_53 = fn_80015AB8(0);
                                                temp_f1_23 = M2C_BITWISE(f32, temp_ret_53);
                                                if ((s32) (temp_ret_53 & 1) != 1) {
                                                    fn_800C25B8(0x283);
                                                } else {
                                                    fn_800C25B8(0x286);
                                                }
                                            }
                                        }
                                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r23;
                                        M2C_FIELD(var_r25, u16 *, 0x10) = temp_r24_4;
                                    }
                                }
                            } else if ((s32) temp_r0 != 0x2A8) {
                                if ((s32) temp_r0 < 0x2A8) {
                                    if ((s32) temp_r0 != 0x2A4) {
                                        if ((s32) temp_r0 < 0x2A4) {
                                            if ((s32) temp_r0 != 0x2A2) {
                                                if ((s32) temp_r0 < 0x2A2) {
                                                    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                                        temp_r0_9 = M2C_FIELD(var_r25, u8 *, 0xF);
                                                        if ((s32) temp_r0_9 != 1) {
                                                            if ((s32) temp_r0_9 < 1) {
                                                                if ((s32) temp_r0_9 < 0) {

                                                                } else {
                                                                    if (var_f31 == lbl_80389010) {
                                                                        temp_r3_10 = M2C_FIELD(temp_r3, void **, 0x100);
                                                                        if ((temp_r3_10 != NULL) && ((u8) M2C_FIELD(temp_r3_10, u8 *, 4) == 6)) {
                                                                            fn_800C25B8(0x2A1);
                                                                            M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        } else {
                                                            temp_ret_54 = fn_800C2D64(0x2C6);
                                                            if ((u8) M2C_FIELD(temp_ret_54, u8 *, 0xD) == 5) {
                                                                temp_r3_11 = M2C_FIELD(temp_r3, void **, 0x100);
                                                                if ((temp_r3_11 != NULL) && ((u8) M2C_FIELD(temp_r3_11, u8 *, 4) == 6)) {
                                                                    fn_800C25B8(0x2A1);
                                                                }
                                                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                                                            }
                                                        }
                                                    }
                                                } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                                    temp_f1_24 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                    if (temp_f1_24 < lbl_80388FE8) {
                                                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                    } else if (temp_f1_24 > lbl_80388FF0) {
                                                        fn_800C25B8(0x2A3);
                                                    }
                                                }
                                            } else if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) && (var_f31 > lbl_80389078)) {
                                                if ((u32) lbl_80385F88 != 0U) {
                                                    var_r4 = M2C_FIELD(lbl_80385F88, s16 *, 0x3A0);
                                                } else {
                                                    var_r4 = 0;
                                                }
                                                if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) == 0) {
                                                    M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (var_r4 & 0x7F);
                                                    M2C_FIELD(var_r25, u16 *, 0x10) = 0U;
                                                }
                                                temp_r3_12 = var_r4 & 0x7F;
                                                if (temp_r3_12 != (s32) M2C_FIELD(var_r25, u8 *, 0xF)) {
                                                    M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r3_12;
                                                    M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) + 1);
                                                }
                                                temp_r0_10 = M2C_FIELD(var_r25, u16 *, 0x10);
                                                if (temp_r0_10 != 0) {
                                                    temp_f1_25 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                                    if (temp_f1_25 < lbl_80388FE8) {
                                                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                                    } else if (temp_f1_25 < lbl_80389014) {
                                                        if (temp_r0_10 > 0xFU) {
                                                            fn_800C25B8(0x2A2);
                                                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                                                            M2C_FIELD(var_r25, u8 *, 0xF) = 0U;
                                                        }
                                                    } else {
                                                        M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                                                        M2C_FIELD(var_r25, u8 *, 0xF) = 0U;
                                                    }
                                                }
                                            }
                                        } else if ((s32) temp_r0 != 0x2A6) {
                                            if ((s32) temp_r0 < 0x2A6) {
                                                temp_ret_55 = fn_800C2D64(0x2B7);
                                                if ((u8) M2C_FIELD(temp_ret_55, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x2A5);
                                                }
                                            } else {
                                                temp_ret_56 = fn_800C2D64(0x2CB);
                                                if ((u8) M2C_FIELD(temp_ret_56, u8 *, 0xD) == 4) {
                                                    if (((void *) M2C_FIELD(temp_r3, void **, 0x100) != NULL) && ((s8) M2C_FIELD(lbl_802A2B60, u8 *, 0xB) <= 3)) {
                                                        fn_800C25B8(0x2A7);
                                                    } else {
                                                        M2C_FIELD(var_r25, u8 *, 0xD) = 5U;
                                                    }
                                                }
                                            }
                                        } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                            if (var_f31 == lbl_803890E0) {
                                                if (((void *) M2C_FIELD(temp_r3, void **, 0x100) != NULL) && ((s8) M2C_FIELD(lbl_802A2B60, u8 *, 0xB) <= 3)) {
                                                    fn_800C25B8(0x2A6);
                                                } else {
                                                    M2C_FIELD(var_r25, u8 *, 0xD) = 5U;
                                                }
                                            }
                                        }
                                    } else {
                                        temp_ret_57 = fn_800C2D64(0x2A3);
                                        if ((u8) M2C_FIELD(temp_ret_57, u8 *, 0xD) == 4) {
                                            fn_800C25B8(0x2A4);
                                        }
                                    }
                                } else if ((s32) temp_r0 != 0x2AC) {
                                    if ((s32) temp_r0 < 0x2AC) {
                                        if ((s32) temp_r0 != 0x2AA) {
                                            if ((s32) temp_r0 < 0x2AA) {
                                                if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                                    if (var_f31 == lbl_803890CC) {
                                                        fn_800C25B8(0x2A9);
                                                    }
                                                }
                                            } else {
                                                temp_ret_58 = fn_800C2D64(0x2AA);
                                                if ((u8) M2C_FIELD(temp_ret_58, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x2AB);
                                                }
                                            }
                                        } else {
                                            temp_ret_59 = fn_800C2D64(0x29C);
                                            if ((u8) M2C_FIELD(temp_ret_59, u8 *, 0xD) == 4) {
                                                fn_800C25B8(0x2AA);
                                            }
                                        }
                                    } else if ((s32) temp_r0 != 0x2AE) {
                                        if ((s32) temp_r0 < 0x2AE) {
                                            temp_ret_60 = fn_800C2D64(0x2A4);
                                            if ((u8) M2C_FIELD(temp_ret_60, u8 *, 0xD) == 4) {
                                                fn_800C25B8(0x2AD);
                                            }
                                        }
                                    } else {
                                        temp_ret_61 = fn_800C2D64(0x2A2);
                                        if ((u8) M2C_FIELD(temp_ret_61, u8 *, 0xD) == 4) {
                                            temp_r3_13 = M2C_FIELD(var_r25, u8 *, 0xF);
                                            if ((s32) (temp_r3_13 & 1) != 1) {
                                                fn_800C25B8(0x2AE);
                                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                                            } else {
                                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (temp_r3_13 + 1);
                                            }
                                        }
                                    }
                                } else {
                                    temp_ret_62 = fn_800C2D64(0x2A8);
                                    if ((u8) M2C_FIELD(temp_ret_62, u8 *, 0xD) == 5) {
                                        fn_800C25B8(0x2AC);
                                    }
                                }
                            } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                if (var_f31 == lbl_80389080) {
                                    if (((void *) M2C_FIELD(temp_r3, void **, 0x100) != NULL) && ((s8) M2C_FIELD(lbl_802A2B60, u8 *, 0xB) <= 3)) {
                                        fn_800C25B8(0x2A8);
                                    } else {
                                        M2C_FIELD(var_r25, u8 *, 0xD) = 5U;
                                    }
                                }
                            }
                        } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                            temp_f1_26 = M2C_FIELD(var_r25, f32 *, 0x1C);
                            if (temp_f1_26 < lbl_80388FE8) {
                                if ((void *) M2C_FIELD(temp_r3, void **, 0x100) == NULL) {
                                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                }
                            } else {
                                temp_r3_14 = M2C_FIELD(temp_r3, void **, 0x100);
                                if ((temp_r3_14 != NULL) && ((u8) M2C_FIELD(temp_r3_14, u8 *, 4) == 6)) {
                                    M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                                } else if (temp_f1_26 > lbl_80389078) {
                                    fn_800C25B8(0x2A0);
                                }
                            }
                        }
                    } else if ((s32) temp_r0 != 0x2C0) {
                        if ((s32) temp_r0 < 0x2C0) {
                            if ((s32) temp_r0 != 0x2B8) {
                                if ((s32) temp_r0 < 0x2B8) {
                                    if ((s32) temp_r0 != 0x2B4) {
                                        if ((s32) temp_r0 < 0x2B4) {
                                            if ((s32) temp_r0 != 0x2B2) {
                                                if ((s32) temp_r0 < 0x2B2) {

                                                } else {
                                                    temp_ret_63 = fn_800C2D64(0x2B4);
                                                    if ((u8) M2C_FIELD(temp_ret_63, u8 *, 0xD) == 4) {
                                                        fn_800C25B8(0x2B3);
                                                    }
                                                }
                                            } else {
                                                temp_ret_64 = fn_800C2D64(0x2A6);
                                                if ((u8) M2C_FIELD(temp_ret_64, u8 *, 0xD) == 5) {
                                                    fn_800C25B8(0x2B2);
                                                }
                                            }
                                        } else if ((s32) temp_r0 != 0x2B6) {
                                            if ((s32) temp_r0 < 0x2B6) {
                                                temp_ret_65 = fn_800C2D64(0x2AD);
                                                if ((u8) M2C_FIELD(temp_ret_65, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x2B5);
                                                }
                                            } else {
                                                temp_ret_66 = fn_800C2D64(0x29D);
                                                if ((u8) M2C_FIELD(temp_ret_66, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x2B7);
                                                }
                                            }
                                        } else {
                                            temp_ret_67 = fn_800C2D64(0x2B5);
                                            if ((u8) M2C_FIELD(temp_ret_67, u8 *, 0xD) == 4) {
                                                fn_800C25B8(0x2B6);
                                            }
                                        }
                                    } else if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) && (var_f31 > lbl_80389078)) {
                                        if ((u16) M2C_FIELD(var_r25, u16 *, 0x10) == 0) {
                                            if ((u32) lbl_80385F88 != 0U) {
                                                var_r0_4 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AC);
                                            } else {
                                                var_r0_4 = 0;
                                            }
                                            if (var_r0_4 != 0) {
                                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                                                temp_r4 = M2C_FIELD(var_r25, u8 *, 0xF);
                                                if ((temp_r4 != 0) && (temp_r4 != 1)) {
                                                    if (temp_r4 == 2) {
                                                        fn_800C25B8(0x2CA);
                                                    } else {
                                                        temp_r0_11 = M2C_FIELD(var_r25, u8 *, 0xF) % 6;
                                                        if (temp_r0_11 == 0) {
                                                            fn_800C25B8(0x2B4);
                                                        } else if (temp_r0_11 == 2) {
                                                            fn_800C25B8(0x2B1);
                                                        } else if (temp_r0_11 == 4) {
                                                            fn_800C25B8(0x2AF);
                                                        }
                                                    }
                                                }
                                                M2C_FIELD(var_r25, u16 *, 0x10) = 1U;
                                            }
                                        } else {
                                            if ((u32) lbl_80385F88 != 0U) {
                                                var_r0_5 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AC);
                                            } else {
                                                var_r0_5 = 0;
                                            }
                                            if (var_r0_5 == 0) {
                                                M2C_FIELD(var_r25, u16 *, 0x10) = 0U;
                                            }
                                        }
                                    }
                                } else if ((s32) temp_r0 != 0x2BC) {
                                    if ((s32) temp_r0 < 0x2BC) {
                                        if ((s32) temp_r0 != 0x2BA) {
                                            if ((s32) temp_r0 < 0x2BA) {
                                                if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) && ((s32) (var_r5 - var_r6) < 0x16800)) {
                                                    fn_800C25B8(0x2B9);
                                                }
                                            }
                                        } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                            if ((u32) temp_r27 != 0U) {
                                                var_f1_3 = (lbl_80389098 * (f32) M2C_FIELD(temp_r27, s16 *, 0xDE)) / (f32) M2C_FIELD(temp_r27, s16 *, 0xE0);
                                            } else {
                                                var_f1_3 = lbl_80388FE8;
                                            }
                                            if (var_f1_3 < lbl_80389080) {
                                                fn_800C25B8(0x2BA);
                                            } else if (var_f1_3 < lbl_803890E0) {
                                                fn_800C25B8(0x2BB);
                                            }
                                        }
                                    } else if ((s32) temp_r0 != 0x2BE) {
                                        if ((s32) temp_r0 < 0x2BE) {
                                            if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                                if (var_f31 == lbl_803890E4) {
                                                    fn_800C25B8(0x2BD);
                                                }
                                            }
                                        } else {
                                            temp_ret_68 = fn_800C2D64(0x2CA);
                                            if ((u8) M2C_FIELD(temp_ret_68, u8 *, 0xD) == 4) {
                                                fn_800C25B8(0x2BF);
                                            }
                                        }
                                    } else {
                                        temp_ret_69 = fn_800C2D64(0x2BA);
                                        if ((u8) M2C_FIELD(temp_ret_69, u8 *, 0xD) == 4) {
                                            fn_800C25B8(0x2BE);
                                        }
                                    }
                                } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                    if ((u8) M2C_FIELD(var_r25, u8 *, 0xF) == 0) {
                                        temp_f1_27 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                        if (temp_f1_27 < lbl_80388FE8) {
                                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                        } else if ((temp_f1_27 > lbl_80388FEC) && (fn_801266A4(1) == 0)) {
                                            M2C_FIELD(var_r25, u8 *, 0xF) = 1U;
                                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                                        }
                                    } else {
                                        temp_f1_28 = M2C_FIELD(var_r25, f32 *, 0x1C);
                                        if (temp_f1_28 < lbl_80388FE8) {
                                            M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                        } else if (temp_f1_28 > lbl_80388FEC) {
                                            temp_ret_70 = fn_801266A4(1);
                                            if (temp_ret_70 > 0) {
                                                fn_800C25B8(0x2BC);
                                                M2C_FIELD(var_r25, u8 *, 0xF) = 0U;
                                                M2C_FIELD(var_r25, f32 *, 0x1C) = (f32) lbl_80389038;
                                            }
                                        }
                                    }
                                }
                            } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                if (var_f31 == lbl_803890C4) {
                                    fn_800C25B8(0x2B8);
                                }
                            }
                        } else if ((s32) temp_r0 != 0x2C8) {
                            if ((s32) temp_r0 < 0x2C8) {
                                if ((s32) temp_r0 != 0x2C4) {
                                    if ((s32) temp_r0 < 0x2C4) {
                                        if ((s32) temp_r0 != 0x2C2) {
                                            if ((s32) temp_r0 < 0x2C2) {
                                                temp_ret_71 = fn_800C2D64(0x2B8);
                                                if ((u8) M2C_FIELD(temp_ret_71, u8 *, 0xD) == 4) {
                                                    fn_800C25B8(0x2C1);
                                                }
                                            } else if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) && (var_f31 > lbl_80389078)) {
                                                temp_r0_12 = M2C_FIELD(var_r25, u8 *, 0xF);
                                                if ((s32) temp_r0_12 != 2) {
                                                    if ((s32) temp_r0_12 < 2) {
                                                        if ((s32) temp_r0_12 != 0) {
                                                            if ((s32) temp_r0_12 < 0) {

                                                            } else {
                                                                if ((u32) lbl_80385F88 != 0U) {
                                                                    var_r0_6 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AE);
                                                                } else {
                                                                    var_r0_6 = 0;
                                                                }
                                                                if (var_r0_6 == 0) {
                                                                    M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                                                                }
                                                            }
                                                        } else {
                                                            if ((u32) lbl_80385F88 != 0U) {
                                                                var_r0_7 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AE);
                                                            } else {
                                                                var_r0_7 = 0;
                                                            }
                                                            if (var_r0_7 != 0) {
                                                                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                                                            }
                                                        }
                                                    } else if ((s32) temp_r0_12 < 4) {
                                                        temp_r3_15 = M2C_FIELD(temp_r3, void **, 0x100);
                                                        if ((temp_r3_15 != NULL) && ((u8) M2C_FIELD(temp_r3_15, u8 *, 4) == 6)) {
                                                            if (M2C_FIELD(var_r25, u16 *, 0x10) & 1) {
                                                                fn_800C25B8(0x2C3);
                                                            } else {
                                                                fn_800C25B8(0x2C5);
                                                            }
                                                        }
                                                        M2C_FIELD(var_r25, u8 *, 0xF) = 1U;
                                                    }
                                                } else {
                                                    if ((u32) lbl_80385F88 != 0U) {
                                                        var_r0_8 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AE);
                                                    } else {
                                                        var_r0_8 = 0;
                                                    }
                                                    if (var_r0_8 != 0) {
                                                        M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                                                        M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) + 1);
                                                    }
                                                }
                                            }
                                        } else {
                                            temp_ret_72 = fn_800C2D64(0x2C5);
                                            if ((u8) M2C_FIELD(temp_ret_72, u8 *, 0xD) == 4) {
                                                fn_800C25B8(0x2C2);
                                            }
                                        }
                                    } else if ((s32) temp_r0 != 0x2C6) {
                                        if ((s32) temp_r0 < 0x2C6) {

                                        } else {
                                            temp_ret_73 = fn_800C2D64(0x2C3);
                                            if ((u8) M2C_FIELD(temp_ret_73, u8 *, 0xD) == 4) {
                                                fn_800C25B8(0x2C7);
                                            }
                                        }
                                    } else {
                                        temp_ret_74 = fn_800C2D64(0x2A9);
                                        if ((u8) M2C_FIELD(temp_ret_74, u8 *, 0xD) == 4) {
                                            if (((void *) M2C_FIELD(temp_r3, void **, 0x100) != NULL) && ((s8) M2C_FIELD(lbl_802A2B60, u8 *, 0xB) <= 3)) {
                                                fn_800C25B8(0x2C6);
                                            } else {
                                                M2C_FIELD(var_r25, u8 *, 0xD) = 5U;
                                            }
                                        }
                                    }
                                } else {
                                    temp_ret_75 = fn_800C2D64(0x2C1);
                                    if ((u8) M2C_FIELD(temp_ret_75, u8 *, 0xD) == 4) {
                                        fn_800C25B8(0x2C4);
                                    }
                                }
                            } else if ((s32) temp_r0 != 0x2CB) {
                                if ((s32) temp_r0 < 0x2CB) {
                                    if ((s32) temp_r0 < 0x2CA) {
                                        if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                            temp_ret_76 = fn_800C2D64(0x2BD);
                                            if ((u8) M2C_FIELD(temp_ret_76, u8 *, 0xD) == 4) {
                                                fn_800C25B8(0x2C9);
                                            }
                                        }
                                    }
                                } else if ((s32) temp_r0 != 0x63A) {

                                } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 3) {
                                    temp_ret_77 = fn_800C2D64(0x278);
                                    if ((u8) M2C_FIELD(temp_ret_77, u8 *, 0xD) == 4) {
                                        fn_800C25B8(0x63A);
                                    }
                                }
                            } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                                if (var_f31 == lbl_80389074) {
                                    fn_800C25B8(0x2CB);
                                }
                            }
                        } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 4) {
                            temp_r0_13 = M2C_FIELD(var_r25, u8 *, 0xF);
                            if ((s32) temp_r0_13 != 1) {
                                if ((s32) temp_r0_13 < 1) {
                                    if ((s32) temp_r0_13 < 0) {

                                    } else {
                                        if ((u32) lbl_80385F88 != 0U) {
                                            var_r0_9 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AF);
                                        } else {
                                            var_r0_9 = 0;
                                        }
                                        if (var_r0_9 != 0) {
                                            M2C_FIELD(var_r25, u8 *, 0xF) = (u8) (M2C_FIELD(var_r25, u8 *, 0xF) + 1);
                                        }
                                    }
                                }
                            } else {
                                if ((u32) lbl_80385F88 != 0U) {
                                    var_r0_10 = (s8) M2C_FIELD(lbl_80385F88, u8 *, 0x3AF);
                                } else {
                                    var_r0_10 = 0;
                                }
                                if (var_r0_10 == 0) {
                                    M2C_FIELD(var_r25, u8 *, 0xF) = 0U;
                                    M2C_FIELD(var_r25, u16 *, 0x10) = (u16) (M2C_FIELD(var_r25, u16 *, 0x10) + 1);
                                    if ((u16) M2C_FIELD(var_r25, u16 *, 0x10) >= 2U) {
                                        fn_800C25B8(0x2C8);
                                    }
                                }
                            }
                        }
                    } else {
                        temp_ret_78 = fn_800C2D64(0x2A7);
                        if ((u8) M2C_FIELD(temp_ret_78, u8 *, 0xD) == 5) {
                            fn_800C25B8(0x2C0);
                        }
                    }
                } else {
                    temp_ret_79 = fn_800C2D64(0x2B1);
                    if ((u8) M2C_FIELD(temp_ret_79, u8 *, 0xD) == 4) {
                        fn_800C25B8(0x2B0);
                    }
                }
            } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x141) == 2) {
                temp_r4_2 = M2C_FIELD(var_r25, u8 *, 0xF);
                temp_r24_5 = (s32) (M2C_FIELD(temp_r3, s16 *, 0xDE) * 0x64) / (s16) M2C_FIELD(temp_r3, s16 *, 0xE0);
                if (temp_r4_2 != 0) {
                    if ((temp_r24_5 < 0x32) && (temp_r4_2 >= 0x32U)) {
                        fn_800C25B8(0x271);
                    }
                    if ((temp_r24_5 < 0x19) && ((u8) M2C_FIELD(var_r25, u8 *, 0xF) >= 0x19U)) {
                        fn_800C25B8(0x272);
                    }
                }
                M2C_FIELD(var_r25, u8 *, 0xF) = (u8) temp_r24_5;
            }
        }
        var_r26 += 1;
        var_r25 += 0x20;
        goto loop_738;
    }
    return 0;
}

