#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802134B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D2700;
__declspec(section ".data") extern M2C_UNK lbl_802D2740;
__declspec(section ".data") extern M2C_UNK lbl_802D2790;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern const f32 lbl_803854E0;
extern u8 lbl_803854E8;
extern s32 *lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern u8 lbl_8038618C;
extern s32 lbl_80386190;
extern u8 lbl_80386194;
extern s32 lbl_803862B4;
extern const s32 lbl_80389370;
extern const f32 lbl_8038938C;
extern const f32 lbl_80389394;
extern const f64 lbl_80389398;
extern const f32 lbl_803893BC;
extern const f32 lbl_803893CC;
extern const f32 lbl_803893D4;
extern const f64 lbl_80389430;
extern const f32 lbl_80389438;
extern const f32 lbl_80389440;
extern s32 lbl_8038B6A0;
extern u16 lbl_8038B6A4;
extern s32 lbl_8038B6A8;
extern u16 lbl_8038B6AC;

extern void *memcpy(...);
    extern M2C_UNK fn_800CA318;
void fn_800CDEF4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 *unkspC2;
    u8 *unkspCA;
    u8 *spE8;
    u8 sp_frame[16] __attribute__((aligned(16)));


    f32 spE4;
    f32 spE0;
    f32 spDC;
    f32 spD8;
    f32 spD4;
    f32 spD0;
    u16 spCC;
    s32 spC8;                                       /* compiler-managed */
    u16 spC4;
    s32 spC0;                                       /* compiler-managed */
    u32 spBC;
    u32 *spB8;                                      /* compiler-managed */
    u32 spB4;
    u32 *spB0;
    u32 spAC;
    u32 *spA8;
    u32 spA4;
    u32 *spA0;
    u32 sp9C;
    u32 *sp98;
    u32 sp94;
    u32 *sp90;
    u32 sp8C;
    u32 *sp88;
    u32 sp84;
    u32 *sp80;
    u32 sp7C;
    u32 *sp78;
    u32 sp74;
    u32 *sp70;
    u32 sp6C;
    u32 *sp68;
    u32 sp64;
    u32 *sp60;
    u32 sp5C;
    u32 *sp58;
    u32 sp54;
    u32 *sp50;
    u32 sp4C;
    u32 *sp48;
    u32 sp44;
    u32 *sp40;
    u32 sp3C;
    u32 *sp38;
    u32 sp34;
    u32 *sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    M2C_UNK *var_r6;
    M2C_UNK *var_r7_2;
    f32 temp_f0;
    f32 var_f1;
    f32 var_f2;
    f32 var_f3;
    f32 var_f4;
    f32 var_f5;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r27;
    s32 *temp_r23;
    s32 *temp_r23_2;
    s32 *temp_r3_10;
    s32 *temp_r4_2;
    s32 *temp_r6;
    s32 temp_r0;
    s32 temp_r28;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 var_ctr;
    s32 var_r0_11;
    s32 var_r0_4;
    s32 var_r0_8;
    s32 var_r25_2;
    s32 var_r3_4;
    s32 var_r5;
    s8 var_r26;
    u16 temp_r25;
    u16 temp_r27;
    u32 *temp_r3_11;
    u32 *temp_r3_3;
    u32 *temp_r3_4;
    u32 *temp_r3_5;
    u32 *temp_r3_7;
    u32 *temp_r3_9;
    u32 *var_r3_11;
    u32 *var_r3_12;
    u32 *var_r3_14;
    u32 *var_r3_16;
    u32 *var_r3_18;
    u32 *var_r3_20;
    u32 *var_r3_22;
    u32 *var_r3_24;
    u32 *var_r3_26;
    u32 *var_r3_28;
    u32 *var_r3_30;
    u32 *var_r3_32;
    u32 *var_r3_34;
    u32 *var_r3_36;
    u32 *var_r3_37;
    u32 *var_r3_3;
    u32 *var_r3_6;
    u32 *var_r5_4;
    u32 *var_r5_5;
    u32 *var_r5_6;
    u32 *var_r5_7;
    u32 *var_r6_2;
    u32 temp_r3_12;
    u32 temp_r3_13;
    u32 temp_r3_8;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r4_5;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r5_3;
    u32 temp_r5_4;
    u32 temp_r5_5;
    u32 temp_r5_6;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r0_10;
    u32 var_r0_6;
    u32 var_r0_7;
    u32 var_r0_9;
    u32 var_r24;
    u32 var_r24_2;
    u32 var_r25;
    u32 var_r30;
    u32 var_r3_13;
    u32 var_r7;
    u32 var_r7_3;
    u8 temp_r3;
    u8 temp_r3_2;
    u8 temp_r4;
    u8 var_r0_5;
    u8 var_r28;
    u8 var_r3;
    u8 var_r3_10;
    u8 var_r3_15;
    u8 var_r3_17;
    u8 var_r3_19;
    u8 var_r3_21;
    u8 var_r3_23;
    u8 var_r3_25;
    u8 var_r3_27;
    u8 var_r3_29;
    u8 var_r3_2;
    u8 var_r3_31;
    u8 var_r3_33;
    u8 var_r3_35;
    u8 var_r3_5;
    u8 var_r3_7;
    u8 var_r3_8;
    u8 var_r3_9;
    u8 var_r4;
    u8 var_r4_10;
    u8 var_r4_11;
    u8 var_r4_12;
    u8 var_r4_13;
    u8 var_r4_14;
    u8 var_r4_15;
    u8 var_r4_16;
    u8 var_r4_17;
    u8 var_r4_18;
    u8 var_r4_19;
    u8 var_r4_20;
    u8 var_r4_21;
    u8 var_r4_22;
    u8 var_r4_23;
    u8 var_r4_24;
    u8 var_r4_2;
    u8 var_r4_3;
    u8 var_r4_4;
    u8 var_r4_5;
    u8 var_r4_6;
    u8 var_r4_7;
    u8 var_r4_8;
    u8 var_r4_9;
    u8 var_r5_10;
    u8 var_r5_11;
    u8 var_r5_12;
    u8 var_r5_2;
    u8 var_r5_3;
    u8 var_r5_8;
    u8 var_r5_9;
    u8 *temp_r3_6;
    u8 *temp_r6_2;
    u8 *temp_r7;
    u8 *temp_r8;
    u8 *var_r31;

    var_r7 = arg4;
    var_f1 = farg0;
    var_f2 = farg1;
    var_r25 = arg0;
    if (arg5 != 0) {
        var_r0 = M2C_FIELD(((u8 *)&lbl_802A3050 + (arg1 * 0x28)), s16 *, 0x22);
    } else {
        var_r0 = (s16) arg1;
    }
    if (arg5 != 0) {
        var_f2 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (arg1 * 0x28)), s16 *, 0x24);
        var_f3 = var_f2 / lbl_80389394;
    } else {
        var_f3 = lbl_803893D4;
    }
    if (arg5 != 0) {
        var_f2 = (f32) lbl_80389430;
        var_f4 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (arg1 * 0x28)), s16 *, 6);
    } else {
        var_f4 = lbl_803893D4;
    }
    if (arg5 != 0) {
        temp_f0 = var_f4 * var_f1;
        var_f1 = lbl_803854E0;
        var_f5 = var_f1 * temp_f0;
    } else {
        var_f5 = lbl_803854E0;
    }
    M2C_STRUCT_COPY((s32) &spE4 + 4, (s32) (&lbl_802134B0 - 4) + 4, 0xF0);
    temp_r6 = (int *) (&(&spE8)[var_r0]);
    temp_r4 = M2C_FIELD(temp_r6, u8 *, 2);
    var_r27 = 0;
    var_r30 = 0U;
    var_r26 = 0;
    var_r28 = 0;
    if ((s32) temp_r4 != 3) {
        if ((s32) temp_r4 < 3) {
            if ((s32) temp_r4 < 0) {

            } else {
                if ((s32) (u16) arg2 != 0x1C) {
                    if ((s32) (u16) arg2 < 0x1C) {
                        if ((s32) (u16) arg2 != 0xD) {
                            if (((s32) (u16) arg2 < 0xD) && ((s32) (u16) arg2 < 6)) {
                                if ((s32) (u16) arg2 < 4) {
                                    goto block_35;
                                }
                                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1E) {
                                    var_r27 = 0xB7;
                                } else {
                                    var_r0_2 = 0x220;
                                    if (temp_r4 == 0) {
                                        var_r0_2 = 0x21F;
                                    }
                                    var_r27 = var_r0_2;
                                }
                            } else {
                                goto block_35;
                            }
                        } else {
                            goto block_25;
                        }
                    } else if ((s32) (u16) arg2 != 0x1E) {
                        if ((s32) (u16) arg2 < 0x1E) {
block_25:
                            var_r27 = 0x16E;
                        } else {
block_35:
                            var_r27 = M2C_FIELD(temp_r6, s16 *, 0);
                        }
                    } else {
                        var_r0_3 = 0x30;
                        if (temp_r4 == 2) {
                            var_r0_3 = 0x33;
                        }
                        var_r27 = var_r0_3;
                    }
                } else {
                    var_r27 = 0xA2;
                }
                temp_r3 = M2C_FIELD(temp_r6, u8 *, 3);
                if (temp_r3 != 0) {
                    var_f2 = (f32) lbl_80389398;
                    var_f1 = (f32) temp_r3;
                }
            }
        }
    } else {
        var_r30 = 1U;
        var_r27 = M2C_FIELD(temp_r6, s16 *, 0);
        if (lbl_8038938C != var_f5) {
            var_f1 = var_f5 / lbl_803893CC;
        } else {
            temp_r3_2 = M2C_FIELD(temp_r6, u8 *, 3);
            if (temp_r3_2 != 0) {
                var_f2 = (f32) lbl_80389398;
                var_f1 = (f32) temp_r3_2 / lbl_803893BC;
            } else {
                var_f1 = lbl_803893D4;
            }
        }
        if (var_r27 == 0x2A2) {

        }
    }
    if (var_r27 != 0x16E) {
        if (var_r27 < 0x16E) {
            switch (var_r27) {                      /* irregular */
            default:
                var_f2 = (f32) lbl_80389398;
                var_f1 = (f32) lbl_803854E8;
                var_r26 = (s8) ((var_f1 / lbl_80389438) * var_f4);
                break;
            case 0x1D:
                break;
            case 0xA2:
                var_r3 = 0;
                if ((var_r25 != 0) && (M2C_FIELD(var_r25, u8 *, 5) & 1)) {
                    var_r3 = 1;
                }
                var_r28 = var_r3;
                break;
            }
        } else if (var_r27 != 0x2A2) {
            if ((var_r27 < 0x2A2) && (var_r27 < 0x221)) {
                if (var_r27 < 0x21F) {

                } else {
                    var_r7 = 0;
                }
            }
        } else if (lbl_8038938C == var_f5) {

        }
    } else {
        var_r3_2 = 0;
        if ((var_r25 != 0) && (M2C_FIELD(var_r25, u8 *, 5) & 1)) {
            var_r3_2 = 1;
        }
        var_r28 = var_r3_2;
    }
    if (var_r28 == 0) {
        var_r25 = 0;
    }
    if (var_r27 != 0) {
        if ((var_r27 == 0x53) && ((s32 *) lbl_80386178 != NULL)) {
            spC8 = lbl_8038B6A0;
            *((s32 *) &spCC) = lbl_8038B6A4;
            spC8 = (s16) ((s32) (fn_801F9500() << 0x10) / 32768);
            unkspCA = (unsigned char *) ((s16) ((s32) (fn_801F9500() << 0x10) / 32768));
            spCC = (u16) ((s32) (fn_801F9500() << 0x10) / 32768);
            temp_r28 = (s32) (M2C_FIELD(lbl_80386178, f32 *, 0x50) / lbl_80389440);
            if ((s8) lbl_8038618C == 0) {
                fn_801EF254((u32) &lbl_802D2740, (u32) fn_800CA318, 0U, 8U, 0xAU);
                lbl_8038618C = 1;
            }
            var_r5 = 0;
            var_r6 = &lbl_802D2740;
            var_r7_2 = &lbl_802D2790;
            var_ctr = 5;
loop_81:
            temp_r3_3 = M2C_FIELD(var_r6, u32 **, 0);
            var_r4 = 0;
            if ((temp_r3_3 != NULL) && ((u32) *temp_r3_3 == (u32) M2C_FIELD(var_r6, u32 *, 4))) {
                var_r4 = 1;
            }
            if ((var_r4 != 0) && ((u32) var_r27 == (u32) M2C_FIELD(var_r7_2, u32 *, 0)) && (temp_r28 == (s32) M2C_FIELD(var_r7_2, s32 *, 4))) {
                var_r31 = (u8 *)&lbl_802D2740 + (var_r5 * 8);
            } else {
                temp_r3_4 = M2C_FIELD(var_r6, u32 **, 8);
                temp_r6_2 = (unsigned char *) (var_r6 + 8);
                var_r4_2 = 0;
                temp_r7 = (unsigned char *) (var_r7_2 + 8);
                temp_r5 = var_r5 + 1;
                if ((temp_r3_4 != NULL) && ((u32) *temp_r3_4 == (u32) M2C_FIELD(temp_r6_2, u32 *, 4))) {
                    var_r4_2 = 1;
                }
                if ((var_r4_2 != 0) && ((u32) var_r27 == (u32) M2C_FIELD(var_r7_2, u32 *, 8)) && (temp_r28 == (s32) M2C_FIELD(temp_r7, s32 *, 4))) {
                    var_r31 = (u8 *)&lbl_802D2740 + (temp_r5 * 8);
                } else {
                    var_r6 = (int *) (temp_r6_2 + 8);
                    var_r7_2 = (int *) (temp_r7 + 8);
                    var_r5 = temp_r5 + 1;
                    var_ctr -= 1;
                    if (var_ctr == 0) {
                        if ((s8) lbl_80386194 == 0) {
                            lbl_80386190 = 0;
                            lbl_80386194 = 1;
                        }
                        var_r7_3 = 0U;
loop_105:
                        var_r4_3 = 0;
                        temp_r8 = (u8 *)&lbl_802D2740 + (lbl_80386190 * 8);
                        temp_r3_5 = M2C_FIELD(temp_r8, u32 **, 0);
                        if ((temp_r3_5 != NULL) && ((u32) *temp_r3_5 == (u32) M2C_FIELD(temp_r8, u32 *, 4))) {
                            var_r4_3 = 1;
                        }
                        if (var_r4_3 != 0) {
                            temp_r0 = (lbl_80386190 + 1) % 10;
                            lbl_80386190 = temp_r0;
                            if (var_r7_3 == 0xAU) {
                                temp_r3_6 = (u8 *)&lbl_802D2740 + (temp_r0 * 8);
                                M2C_FIELD(temp_r3_6, s32 **, 0) = NULL;
                                temp_r4_2 = M2C_FIELD(temp_r3_6, s32 **, 0);
                                if (temp_r4_2 != NULL) {
                                    var_r0_4 = *temp_r4_2;
                                } else {
                                    var_r0_4 = -1;
                                }
                                M2C_FIELD(temp_r3_6, s32 *, 4) = var_r0_4;
                            }
                            var_r7_3 += 1;
                            goto loop_105;
                        }
                        temp_r5_2 = lbl_80386190 * 8;
                        *((u8 *)&lbl_802D2790 + temp_r5_2) = (s32) var_r27;
                        var_r31 = (u8 *)&lbl_802D2740 + temp_r5_2;
                        M2C_FIELD(((u8 *)&lbl_802D2790 + temp_r5_2), s32 *, 4) = temp_r28;
                    } else {
                        goto loop_81;
                    }
                }
            }
            var_r25_2 = 1;
loop_250:
            var_r3_3 = M2C_FIELD(var_r31, u32 **, 0);
            var_r4_4 = 0;
            temp_r5_3 = M2C_FIELD(var_r31, u32 *, 4);
            sp70 = var_r3_3;
            sp74 = temp_r5_3;
            spC = lbl_80389370;
            if ((var_r3_3 != NULL) && ((u32) *var_r3_3 == temp_r5_3)) {
                var_r4_4 = 1;
            }
            if (var_r4_4 == 0) {
                var_r3_4 = -1;
            } else {
                var_r5_2 = 0;
                sp8 = spC;
                if ((var_r3_3 != NULL) && ((u32) *var_r3_3 == sp74)) {
                    var_r5_2 = 1;
                }
                if (var_r5_2 != 0) {

                } else {
                    var_r3_3 = NULL;
                }
                var_r3_4 = fn_800D3944(var_r3_3, (s32) arg3, (s32) &spC8, 0, &sp8);
            }
            var_r0_5 = var_r3_4 == -1;
            if ((u8) (var_r3_4 == -1) != 0) {
                var_r0_5 = var_r25_2 != 0;
            }
            if (var_r0_5 != 0) {
                if (var_r31 != NULL) {
                    M2C_FIELD(var_r31, u32 **, 0) = NULL;
                    temp_r3_7 = M2C_FIELD(var_r31, u32 **, 0);
                    if (temp_r3_7 != NULL) {
                        var_r0_6 = *temp_r3_7;
                    } else {
                        var_r0_6 = -1U;
                    }
                    M2C_FIELD(var_r31, u32 *, 4) = var_r0_6;
                }
                temp_r23 = lbl_80386178;
                if (temp_r23 != NULL) {
                    temp_r25 = *((u8 *)&lbl_802D3FE0 + (var_r27 * 2));
                    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r23, -1, 0x400);
                    temp_r3_8 = temp_ret;
                    var_r24 = temp_r3_8;
                    if (var_r24 == 0) {
                        var_r24 = 0;
                    } else {
                        fn_800D664C(temp_r3_8, lbl_803862B4 + (temp_r25 * 4), (u32) (temp_r23 + 0x58), (u32) (temp_r23 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret)));
                        if ((u8) M2C_FIELD(var_r24, u8 *, 0x1D6) == 0) {
                            if (var_r24 != 0) {
                                fn_800D65BC(var_r24);
                            }
                            var_r24 = 0;
                        }
                    }
                    if (var_r24 != 0) {
                        if (var_r31 != NULL) {
                            M2C_FIELD(var_r31, u32 **, 0) = (u32 *) var_r24;
                            temp_r3_9 = M2C_FIELD(var_r31, u32 **, 0);
                            if (temp_r3_9 != NULL) {
                                var_r0_7 = *temp_r3_9;
                            } else {
                                var_r0_7 = -1U;
                            }
                            M2C_FIELD(var_r31, u32 *, 4) = var_r0_7;
                        }
                        fn_800D56C4(var_r24);
                        M2C_FIELD(var_r24, s32 **, 0x1AC) = (s32 *) lbl_80386178;
                        temp_r3_10 = M2C_FIELD(var_r24, s32 **, 0x1AC);
                        if (temp_r3_10 != NULL) {
                            var_r0_8 = *temp_r3_10;
                        } else {
                            var_r0_8 = -1;
                        }
                        M2C_FIELD(var_r24, s32 *, 0x1B0) = var_r0_8;
                        fn_800D637C((void *) var_r24, NULL);
                        fn_800D631C((void *) var_r24, 0, 0);
                        fn_800D624C((void *) var_r24, ((s32)0));
                        if ((u32) lbl_8038617C != 0U) {
                            M2C_FIELD(var_r24, u8 *, 0x46) = (u8) (M2C_FIELD(var_r24, u8 *, 0x46) | 1);
                        }
                        if ((u32) lbl_80386180 != 0U) {
                            fn_800D5B34((void *) var_r24, 0);
                        }
                        fn_800D59A0((void *) var_r24, 1, ((s32)0), ((s32)0));
                        M2C_FIELD(var_r24, u16 *, 0x44) = (u16) (M2C_FIELD(var_r24, u16 *, 0x44) | 0x100);
                    }
                }
                temp_r3_11 = M2C_FIELD(var_r31, u32 **, 0);
                var_r4_5 = 0;
                if ((temp_r3_11 != NULL) && ((u32) *temp_r3_11 == (u32) M2C_FIELD(var_r31, u32 *, 4))) {
                    var_r4_5 = 1;
                }
                if (var_r4_5 != 0) {
                    var_r6_2 = M2C_FIELD(var_r31, u32 **, 0);
                    var_r3_5 = 0;
                    temp_r4_3 = M2C_FIELD(var_r31, u32 *, 4);
                    spB0 = var_r6_2;
                    spB4 = temp_r4_3;
                    if ((var_r6_2 != NULL) && ((u32) *var_r6_2 == temp_r4_3)) {
                        var_r3_5 = 1;
                    }
                    if (var_r3_5 != 0) {
                        var_r4_6 = 0;
                        if ((var_r6_2 != NULL) && ((u32) *var_r6_2 == spB4)) {
                            var_r4_6 = 1;
                        }
                        if (var_r4_6 != 0) {

                        } else {
                            var_r6_2 = NULL;
                        }
                        M2C_FIELD(var_r6_2, s8 *, 0x48) = 1;
                    }
                    var_r3_6 = M2C_FIELD(var_r31, u32 **, 0);
                    var_r4_7 = 0;
                    temp_r5_4 = M2C_FIELD(var_r31, u32 *, 4);
                    spA8 = var_r3_6;
                    spAC = temp_r5_4;
                    if ((var_r3_6 != NULL) && ((u32) *var_r3_6 == temp_r5_4)) {
                        var_r4_7 = 1;
                    }
                    if (var_r4_7 != 0) {
                        var_r5_3 = 0;
                        if ((var_r3_6 != NULL) && ((u32) *var_r3_6 == spAC)) {
                            var_r5_3 = 1;
                        }
                        if (var_r5_3 != 0) {

                        } else {
                            var_r3_6 = NULL;
                        }
                        fn_800D58B8(var_r3_6, 1, -1);
                    }
                    var_r5_4 = M2C_FIELD(var_r31, u32 **, 0);
                    var_r3_7 = 0;
                    temp_r4_4 = M2C_FIELD(var_r31, u32 *, 4);
                    spA0 = var_r5_4;
                    spA4 = temp_r4_4;
                    if ((var_r5_4 != NULL) && ((u32) *var_r5_4 == temp_r4_4)) {
                        var_r3_7 = 1;
                    }
                    if (var_r3_7 != 0) {
                        var_r4_8 = 0;
                        if ((var_r5_4 != NULL) && ((u32) *var_r5_4 == spA4)) {
                            var_r4_8 = 1;
                        }
                        if (var_r4_8 != 0) {

                        } else {
                            var_r5_4 = NULL;
                        }
                        if (var_r30 != 0U) {
                            M2C_FIELD(var_r5_4, u16 *, 0x44) = (u16) (M2C_FIELD(var_r5_4, u16 *, 0x44) | 0x10);
                        } else {
                            M2C_FIELD(var_r5_4, u16 *, 0x44) = (u16) (M2C_FIELD(var_r5_4, u16 *, 0x44) & 0xFFFFFFEF);
                        }
                    }
                    var_r5_5 = M2C_FIELD(var_r31, u32 **, 0);
                    var_r3_8 = 0;
                    temp_r4_5 = M2C_FIELD(var_r31, u32 *, 4);
                    sp98 = var_r5_5;
                    sp9C = temp_r4_5;
                    if ((var_r5_5 != NULL) && ((u32) *var_r5_5 == temp_r4_5)) {
                        var_r3_8 = 1;
                    }
                    if (var_r3_8 != 0) {
                        var_r4_9 = 0;
                        if ((var_r5_5 != NULL) && ((u32) *var_r5_5 == sp9C)) {
                            var_r4_9 = 1;
                        }
                        if (var_r4_9 != 0) {

                        } else {
                            var_r5_5 = NULL;
                        }
                        if (var_r30 != 0U) {
                            M2C_FIELD(var_r5_5, u16 *, 0x44) = (u16) (M2C_FIELD(var_r5_5, u16 *, 0x44) | 0x20);
                        } else {
                            M2C_FIELD(var_r5_5, u16 *, 0x44) = (u16) (M2C_FIELD(var_r5_5, u16 *, 0x44) & 0xFFFFFFDF);
                        }
                    }
                    var_r5_6 = M2C_FIELD(var_r31, u32 **, 0);
                    var_r3_9 = 0;
                    temp_r4_6 = M2C_FIELD(var_r31, u32 *, 4);
                    sp90 = var_r5_6;
                    sp94 = temp_r4_6;
                    if ((var_r5_6 != NULL) && ((u32) *var_r5_6 == temp_r4_6)) {
                        var_r3_9 = 1;
                    }
                    if (var_r3_9 != 0) {
                        var_r4_10 = 0;
                        if ((var_r5_6 != NULL) && ((u32) *var_r5_6 == sp94)) {
                            var_r4_10 = 1;
                        }
                        if (var_r4_10 != 0) {

                        } else {
                            var_r5_6 = NULL;
                        }
                        M2C_FIELD(var_r5_6, s8 *, 0x4D) = var_r26;
                    }
                    var_r5_7 = M2C_FIELD(var_r31, u32 **, 0);
                    var_r3_10 = 0;
                    temp_r4_7 = M2C_FIELD(var_r31, u32 *, 4);
                    sp88 = var_r5_7;
                    sp8C = temp_r4_7;
                    if ((var_r5_7 != NULL) && ((u32) *var_r5_7 == temp_r4_7)) {
                        var_r3_10 = 1;
                    }
                    if (var_r3_10 != 0) {
                        var_r4_11 = 0;
                        if ((var_r5_7 != NULL) && ((u32) *var_r5_7 == sp8C)) {
                            var_r4_11 = 1;
                        }
                        if (var_r4_11 != 0) {

                        } else {
                            var_r5_7 = NULL;
                        }
                        if (var_r30 != 0U) {
                            M2C_FIELD(var_r5_7, u16 *, 0x44) = (u16) (M2C_FIELD(var_r5_7, u16 *, 0x44) | 8);
                        } else {
                            M2C_FIELD(var_r5_7, u16 *, 0x44) = (u16) (M2C_FIELD(var_r5_7, u16 *, 0x44) & 0xFFFFFFF7);
                        }
                    }
                    var_r3_11 = M2C_FIELD(var_r31, u32 **, 0);
                    var_r4_12 = 0;
                    temp_r5_5 = M2C_FIELD(var_r31, u32 *, 4);
                    sp80 = var_r3_11;
                    sp84 = temp_r5_5;
                    if ((var_r3_11 != NULL) && ((u32) *var_r3_11 == temp_r5_5)) {
                        var_r4_12 = 1;
                    }
                    if (var_r4_12 != 0) {
                        var_r5_8 = 0;
                        if (var_r3_11 != NULL) {
                            var_r4_12 = (u8) *var_r3_11;
                            if (var_r4_12 == sp84) {
                                var_r5_8 = 1;
                            }
                        }
                        if (var_r5_8 != 0) {

                        } else {
                            var_r3_11 = NULL;
                        }
                        fn_800D5B64(var_r3_11, (s32) var_r4_12);
                    }
                    var_r3_12 = M2C_FIELD(var_r31, u32 **, 0);
                    var_r4_13 = 0;
                    temp_r5_6 = M2C_FIELD(var_r31, u32 *, 4);
                    sp78 = var_r3_12;
                    sp7C = temp_r5_6;
                    if ((var_r3_12 != NULL) && ((u32) *var_r3_12 == temp_r5_6)) {
                        var_r4_13 = 1;
                    }
                    if (var_r4_13 != 0) {
                        var_r5_9 = 0;
                        if ((var_r3_12 != NULL) && ((u32) *var_r3_12 == sp7C)) {
                            var_r5_9 = 1;
                        }
                        if (var_r5_9 != 0) {

                        } else {
                            var_r3_12 = NULL;
                        }
                        var_r3_13 = fn_800D3B44(var_r3_12, 0x700);
                    } else {
                        var_r3_13 = 0;
                    }
                    if ((s32) !var_r3_13) {
                        var_r3_14 = M2C_FIELD(var_r31, u32 **, 0);
                        var_r5_10 = 0;
                        if ((var_r3_14 != NULL) && ((u32) *var_r3_14 == (u32) M2C_FIELD(var_r31, u32 *, 4))) {
                            var_r5_10 = 1;
                        }
                        if (var_r5_10 != 0) {
                            var_r5_11 = 0;
                            if ((var_r3_14 != NULL) && ((u32) *var_r3_14 == (u32) M2C_FIELD(var_r31, u32 *, 4))) {
                                var_r5_11 = 1;
                            }
                            if (var_r5_11 != 0) {

                            } else {
                                var_r3_14 = NULL;
                            }
                            fn_800D65BC((u32) var_r3_14);
                        }
                        M2C_FIELD(var_r31, u32 **, 0) = NULL;
                    }
                }
                var_r25_2 = 0;
                goto loop_250;
            }
            return;
        }
        sp14 = 0;
        sp10 = 0;
        if (var_r7 != 0) {
            fn_800319F0((u32) &sp14, (u32) &sp10, var_r7, var_f1, var_f2, var_f3, var_f4);
        }
        spC0 = lbl_8038B6A8;
        spC4 = lbl_8038B6AC;
        spC0 = (s16) sp14;
        unkspC2 = (unsigned char *) ((s16) sp10);
        spB8 = NULL;
        spBC = -1U;
        if (&spB8 != NULL) {
            spB8 = NULL;
            spBC = -1U;
        }
        temp_r23_2 = lbl_80386178;
        if (temp_r23_2 != NULL) {
            temp_r27 = *((u8 *)&lbl_802D3FE0 + (var_r27 * 2));
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r23_2, -1, 0x400);
            temp_r3_12 = temp_ret_2;
            var_r24_2 = temp_r3_12;
            if (var_r24_2 == 0) {
                var_r24_2 = 0;
            } else {
                fn_800D664C(temp_r3_12, lbl_803862B4 + (temp_r27 * 4), (u32) (temp_r23_2 + 0x58), (u32) (temp_r23_2 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret_2)));
                if ((u8) M2C_FIELD(var_r24_2, u8 *, 0x1D6) == 0) {
                    if (var_r24_2 != 0) {
                        fn_800D65BC(var_r24_2);
                    }
                    var_r24_2 = 0;
                }
            }
            if (var_r24_2 != 0) {
                if (&spB8 != NULL) {
                    spB8 = (unsigned int *) (var_r24_2);
                    if (var_r24_2 != 0) {
                        var_r0_9 = M2C_FIELD(var_r24_2, u32 *, 0);
                    } else {
                        var_r0_9 = -1U;
                    }
                    spBC = var_r0_9;
                }
                fn_800D56C4(var_r24_2);
                if (var_r25 != 0) {
                    var_r0_10 = var_r25;
                } else {
                    var_r0_10 = (u32) lbl_80386178;
                }
                M2C_FIELD(var_r24_2, u32 *, 0x1AC) = var_r0_10;
                temp_r3_13 = M2C_FIELD(var_r24_2, u32 *, 0x1AC);
                if (temp_r3_13 != 0) {
                    var_r0_11 = M2C_FIELD(temp_r3_13, M2C_UNK *, 0);
                } else {
                    var_r0_11 = -1;
                }
                M2C_FIELD(var_r24_2, s32 *, 0x1B0) = var_r0_11;
                fn_800D637C((void *) var_r24_2, (void *) arg3);
                fn_800D631C((void *) var_r24_2, (s32) &spC0, 4);
                fn_800D624C((void *) var_r24_2, ((s32)0));
                if ((u32) lbl_8038617C != 0U) {
                    M2C_FIELD(var_r24_2, u8 *, 0x46) = (u8) (M2C_FIELD(var_r24_2, u8 *, 0x46) | 1);
                }
                if ((u32) lbl_80386180 != 0U) {
                    fn_800D5B34((void *) var_r24_2, 0);
                }
                fn_800D59A0((void *) var_r24_2, 1, ((s32)0), ((s32)0));
                M2C_FIELD(var_r24_2, u16 *, 0x44) = (u16) (M2C_FIELD(var_r24_2, u16 *, 0x44) | 0x100);
            }
        }
        var_r3_15 = 0;
        sp68 = (u32 *) spB8;
        sp6C = spBC;
        if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
            var_r3_15 = 1;
        }
        if (var_r3_15 != 0) {
            var_r4_14 = 0;
            if ((sp68 != NULL) && ((u32) *sp68 == sp6C)) {
                var_r4_14 = 1;
            }
            if (var_r4_14 != 0) {
                var_r3_16 = sp68;
            } else {
                var_r3_16 = NULL;
            }
            M2C_FIELD(var_r3_16, s8 *, 0x48) = 1;
        }
        var_r3_17 = 0;
        sp60 = (u32 *) spB8;
        sp64 = spBC;
        if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
            var_r3_17 = 1;
        }
        if (var_r3_17 != 0) {
            var_r4_15 = 0;
            if ((sp60 != NULL) && ((u32) *sp60 == sp64)) {
                var_r4_15 = 1;
            }
            if (var_r4_15 != 0) {
                var_r3_18 = sp60;
            } else {
                var_r3_18 = NULL;
            }
            fn_800D58B8(var_r3_18, 1, -1);
        }
        var_r3_19 = 0;
        sp58 = (u32 *) spB8;
        sp5C = spBC;
        if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
            var_r3_19 = 1;
        }
        if (var_r3_19 != 0) {
            var_r4_16 = 0;
            if ((sp58 != NULL) && ((u32) *sp58 == sp5C)) {
                var_r4_16 = 1;
            }
            if (var_r4_16 != 0) {
                var_r3_20 = sp58;
            } else {
                var_r3_20 = NULL;
            }
            if (var_r30 != 0U) {
                M2C_FIELD(var_r3_20, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_20, u16 *, 0x44) | 0x10);
            } else {
                M2C_FIELD(var_r3_20, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_20, u16 *, 0x44) & 0xFFFFFFEF);
            }
        }
        var_r3_21 = 0;
        sp50 = (u32 *) spB8;
        sp54 = spBC;
        if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
            var_r3_21 = 1;
        }
        if (var_r3_21 != 0) {
            var_r4_17 = 0;
            if ((sp50 != NULL) && ((u32) *sp50 == sp54)) {
                var_r4_17 = 1;
            }
            if (var_r4_17 != 0) {
                var_r3_22 = sp50;
            } else {
                var_r3_22 = NULL;
            }
            if (var_r30 != 0U) {
                M2C_FIELD(var_r3_22, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_22, u16 *, 0x44) | 0x20);
            } else {
                M2C_FIELD(var_r3_22, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_22, u16 *, 0x44) & 0xFFFFFFDF);
            }
        }
        var_r3_23 = 0;
        sp48 = (u32 *) spB8;
        sp4C = spBC;
        if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
            var_r3_23 = 1;
        }
        if (var_r3_23 != 0) {
            var_r4_18 = 0;
            if ((sp48 != NULL) && ((u32) *sp48 == sp4C)) {
                var_r4_18 = 1;
            }
            if (var_r4_18 != 0) {
                var_r3_24 = sp48;
            } else {
                var_r3_24 = NULL;
            }
            M2C_FIELD(var_r3_24, s8 *, 0x4D) = var_r26;
        }
        var_r3_25 = 0;
        sp40 = (u32 *) spB8;
        sp44 = spBC;
        if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
            var_r3_25 = 1;
        }
        if (var_r3_25 != 0) {
            var_r4_19 = 0;
            if ((sp40 != NULL) && ((u32) *sp40 == sp44)) {
                var_r4_19 = 1;
            }
            if (var_r4_19 != 0) {
                var_r3_26 = sp40;
            } else {
                var_r3_26 = NULL;
            }
            if (var_r30 != 0U) {
                M2C_FIELD(var_r3_26, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_26, u16 *, 0x44) | 8);
            } else {
                M2C_FIELD(var_r3_26, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_26, u16 *, 0x44) & 0xFFFFFFF7);
            }
        }
        var_r3_27 = 0;
        sp38 = (u32 *) spB8;
        sp3C = spBC;
        if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
            var_r3_27 = 1;
        }
        if (var_r3_27 != 0) {
            var_r4_20 = 0;
            if ((sp38 != NULL) && ((u32) *sp38 == sp3C)) {
                var_r4_20 = 1;
            }
            if (var_r4_20 != 0) {
                var_r3_28 = sp38;
            } else {
                var_r3_28 = NULL;
            }
            fn_800D59A0(var_r3_28, 0, (s32) spB8, ((s32)0));
        }
        var_r3_29 = 0;
        sp30 = (u32 *) spB8;
        sp34 = spBC;
        if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
            var_r3_29 = 1;
        }
        if (var_r3_29 != 0) {
            var_r4_21 = 0;
            if ((sp30 != NULL) && ((u32) *sp30 == sp34)) {
                var_r4_21 = 1;
            }
            if (var_r4_21 != 0) {
                var_r3_30 = sp30;
            } else {
                var_r3_30 = NULL;
            }
            fn_800D59A0(var_r3_30, 1, (s32) spB8, ((s32)0));
        }
        var_r3_31 = 0;
        sp28 = (u32 *) spB8;
        sp2C = spBC;
        if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
            var_r3_31 = 1;
        }
        if (var_r3_31 != 0) {
            var_r4_22 = 0;
            if ((sp28 != NULL) && ((u32) *sp28 == sp2C)) {
                var_r4_22 = 1;
            }
            if (var_r4_22 != 0) {
                var_r3_32 = sp28;
            } else {
                var_r3_32 = NULL;
            }
            fn_800D5B64(var_r3_32, (s32) var_r4_22);
        }
        if (var_r28 != 0) {
            var_r3_33 = 0;
            spD0 = M2C_FIELD(arg3, f32 *, 0) - M2C_FIELD(var_r25, f32 *, 0x70);
            spD4 = M2C_FIELD(arg3, f32 *, 4) - M2C_FIELD(var_r25, f32 *, 0x74);
            spD8 = M2C_FIELD(arg3, f32 *, 8) - M2C_FIELD(var_r25, f32 *, 0x78);
            spDC = spD0;
            spE0 = spD4;
            spE4 = spD8;
            sp20 = (u32 *) spB8;
            sp24 = spBC;
            if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
                var_r3_33 = 1;
            }
            if (var_r3_33 != 0) {
                var_r5_12 = 0;
                if ((sp20 != NULL) && ((u32) *sp20 == sp24)) {
                    var_r5_12 = 1;
                }
                if (var_r5_12 != 0) {
                    var_r3_34 = sp20;
                } else {
                    var_r3_34 = NULL;
                }
                fn_800D6470((s32) var_r3_34, var_r25 + 0x70);
            }
            var_r3_35 = 0;
            sp18 = (u32 *) spB8;
            sp1C = spBC;
            if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
                var_r3_35 = 1;
            }
            if (var_r3_35 != 0) {
                if (&spDC != NULL) {
                    var_r4_23 = 0;
                    if ((sp18 != NULL) && ((u32) *sp18 == sp1C)) {
                        var_r4_23 = 1;
                    }
                    if (var_r4_23 != 0) {
                        var_r3_36 = sp18;
                    } else {
                        var_r3_36 = NULL;
                    }
                    fn_800D637C(var_r3_36, &spDC);
                    return;
                }
                var_r4_24 = 0;
                if ((sp18 != NULL) && ((u32) *sp18 == sp1C)) {
                    var_r4_24 = 1;
                }
                if (var_r4_24 != 0) {
                    var_r3_37 = sp18;
                } else {
                    var_r3_37 = NULL;
                }
                fn_800D637C(var_r3_37, &lbl_802D2700);
            }
        }
    }
}
