#include "types.h"

s32 fn_8006F1A8(M2C_UNK *);                         /* extern */
extern M2C_UNK fn_800C25B8(...);
s32 fn_80126758(M2C_UNK);                           /* extern */
s32 fn_80126778(M2C_UNK);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8024B2A4;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern s32 lbl_803854B4;
extern u8 lbl_80385C90;
extern void *lbl_80386118;
extern const f32 lbl_80388FE0;
extern const f32 lbl_80388FE4;
extern const f32 lbl_80388FE8;
extern const f32 lbl_80388FEC;
extern f32 lbl_80389014;
extern const f32 lbl_80389038;
extern const f32 lbl_80389054;
extern f32 lbl_80389068;
extern f32 lbl_80389074;
extern const f32 lbl_80389078;
extern f32 lbl_803890C4;
extern const f32 lbl_803890EC;
extern const f32 lbl_803890F0;

extern M2C_UNK fn_801269FC(...);
extern M2C_UNK fn_8001DBB8(...);
extern M2C_UNK fn_80126B18(...);
extern M2C_UNK fn_801266A4(...);
extern M2C_UNK fn_80110780(...);
extern M2C_UNK fn_80126E1C(...);
extern M2C_UNK fn_80110754(...);
extern M2C_UNK fn_801266C8(...);
extern M2C_UNK fn_800FCD0C(...);
extern M2C_UNK fn_80015AB8(...);
s32 fn_800BFA18(void) {
    M2C_UNK sp70;
    s32 sp6C;
    s32 sp68;
    f32 sp64;
    f32 sp60;
    s32 sp5C;
    M2C_UNK sp58;
    M2C_UNK sp54;
    M2C_UNK sp50;
    s32 sp4C;
    M2C_UNK sp48;
    M2C_UNK sp44;
    M2C_UNK sp40;
    M2C_UNK sp3C;
    M2C_UNK sp38;
    f32 sp34;
    M2C_UNK sp30;
    M2C_UNK sp2C;
    s32 sp28;
    M2C_UNK sp24;
    M2C_UNK sp20;
    M2C_UNK sp1C;
    M2C_UNK sp18;
    f32 sp14;
    M2C_UNK sp10;
    M2C_UNK *var_r31;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    s16 temp_ret_10;
    s16 temp_ret_8;
    s16 temp_ret_9;
    s32 temp_r22;
    s32 temp_r22_2;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r3_8;
    s32 temp_r4_2;
    s32 temp_ret;
    s32 temp_ret_14;
    s32 temp_ret_18;
    s32 temp_ret_19;
    s32 temp_ret_23;
    s32 temp_ret_25;
    s32 temp_ret_26;
    s32 temp_ret_27;
    s32 temp_ret_28;
    s32 temp_ret_29;
    s32 temp_ret_2;
    s32 temp_ret_30;
    s32 temp_ret_31;
    s32 temp_ret_32;
    s32 temp_ret_33;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r22;
    s32 var_r22_2;
    s32 var_r24;
    s32 var_r28;
    s32 var_r4_27;
    s32 var_r5;
    s32 var_r5_10;
    s32 var_r5_11;
    s32 var_r5_12;
    s32 var_r5_13;
    s32 var_r5_14;
    s32 var_r5_15;
    s32 var_r5_16;
    s32 var_r5_17;
    s32 var_r5_18;
    s32 var_r5_19;
    s32 var_r5_20;
    s32 var_r5_21;
    s32 var_r5_22;
    s32 var_r5_23;
    s32 var_r5_24;
    s32 var_r5_25;
    s32 var_r5_26;
    s32 var_r5_27;
    s32 var_r5_28;
    s32 var_r5_2;
    s32 var_r5_3;
    s32 var_r5_4;
    s32 var_r5_5;
    s32 var_r5_6;
    s32 var_r5_7;
    s32 var_r5_8;
    s32 var_r5_9;
    s32 var_r8;
    u16 temp_r0;
    u16 temp_r3_5;
    u16 temp_r3_9;
    u32 temp_r0_12;
    u32 temp_r0_13;
    u32 temp_r0_16;
    u32 temp_r0_17;
    u32 temp_r0_18;
    u32 temp_r0_19;
    u32 temp_r0_20;
    u32 temp_r0_21;
    u32 temp_r0_22;
    u32 temp_r0_23;
    u32 temp_r0_24;
    u32 temp_r0_25;
    u32 temp_r0_26;
    u32 temp_r0_27;
    u32 temp_r0_29;
    u32 temp_r0_2;
    u32 temp_r0_30;
    u32 temp_r0_31;
    u32 temp_r0_32;
    u32 temp_r0_33;
    u32 temp_r0_34;
    u32 temp_r0_35;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r0_9;
    u32 temp_r3;
    u32 temp_ret_11;
    u32 temp_ret_12;
    u32 temp_ret_13;
    u32 temp_ret_15;
    u32 temp_ret_16;
    u32 temp_ret_17;
    u32 temp_ret_21;
    u32 temp_ret_22;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 var_ctr;
    u32 var_ctr_10;
    u32 var_ctr_11;
    u32 var_ctr_12;
    u32 var_ctr_13;
    u32 var_ctr_14;
    u32 var_ctr_15;
    u32 var_ctr_16;
    u32 var_ctr_17;
    u32 var_ctr_18;
    u32 var_ctr_19;
    u32 var_ctr_20;
    u32 var_ctr_21;
    u32 var_ctr_22;
    u32 var_ctr_23;
    u32 var_ctr_24;
    u32 var_ctr_25;
    u32 var_ctr_26;
    u32 var_ctr_27;
    u32 var_ctr_28;
    u32 var_ctr_29;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_5;
    u32 var_ctr_6;
    u32 var_ctr_7;
    u32 var_ctr_8;
    u32 var_ctr_9;
    u8 temp_r0_10;
    u8 temp_r0_11;
    u8 temp_r0_14;
    u8 temp_r0_15;
    u8 temp_r0_28;
    u8 temp_r0_36;
    u8 temp_r3_2;
    u8 temp_r4;
    u8 temp_r4_3;
    u8 temp_r6;
    u8 temp_r6_10;
    u8 temp_r6_11;
    u8 temp_r6_12;
    u8 temp_r6_13;
    u8 temp_r6_14;
    u8 temp_r6_15;
    u8 temp_r6_16;
    u8 temp_r6_17;
    u8 temp_r6_18;
    u8 temp_r6_19;
    u8 temp_r6_20;
    u8 temp_r6_21;
    u8 temp_r6_22;
    u8 temp_r6_23;
    u8 temp_r6_24;
    u8 temp_r6_25;
    u8 temp_r6_26;
    u8 temp_r6_27;
    u8 temp_r6_2;
    u8 temp_r6_3;
    u8 temp_r6_4;
    u8 temp_r6_5;
    u8 temp_r6_6;
    u8 temp_r6_7;
    u8 temp_r6_8;
    u8 temp_r6_9;
    u8 temp_r9;
    u8 temp_ret_20;
    u8 temp_ret_24;
    u8 temp_ret_6;
    u8 temp_ret_7;
    void **var_r4;
    void **var_r4_10;
    void **var_r4_11;
    void **var_r4_12;
    void **var_r4_13;
    void **var_r4_14;
    void **var_r4_15;
    void **var_r4_16;
    void **var_r4_17;
    void **var_r4_18;
    void **var_r4_19;
    void **var_r4_20;
    void **var_r4_21;
    void **var_r4_22;
    void **var_r4_23;
    void **var_r4_24;
    void **var_r4_25;
    void **var_r4_26;
    void **var_r4_28;
    void **var_r4_29;
    void **var_r4_2;
    void **var_r4_3;
    void **var_r4_4;
    void **var_r4_5;
    void **var_r4_6;
    void **var_r4_7;
    void **var_r4_8;
    void **var_r4_9;
    void **var_r8_2;
    void *temp_r23;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_6;
    void *temp_r3_7;
    u8 *var_r3;
    u8 *var_r3_10;
    u8 *var_r3_11;
    u8 *var_r3_12;
    u8 *var_r3_13;
    u8 *var_r3_14;
    u8 *var_r3_15;
    u8 *var_r3_16;
    u8 *var_r3_17;
    u8 *var_r3_18;
    u8 *var_r3_19;
    u8 *var_r3_20;
    u8 *var_r3_21;
    u8 *var_r3_22;
    u8 *var_r3_23;
    u8 *var_r3_24;
    u8 *var_r3_25;
    u8 *var_r3_26;
    u8 *var_r3_27;
    u8 *var_r3_28;
    u8 *var_r3_29;
    u8 *var_r3_2;
    u8 *var_r3_3;
    u8 *var_r3_4;
    u8 *var_r3_5;
    u8 *var_r3_6;
    u8 *var_r3_7;
    u8 *var_r3_8;
    u8 *var_r3_9;
    u8 *var_r6;
    u8 *var_r7;
    u8 *var_r7_10;
    u8 *var_r7_11;
    u8 *var_r7_12;
    u8 *var_r7_13;
    u8 *var_r7_14;
    u8 *var_r7_15;
    u8 *var_r7_16;
    u8 *var_r7_17;
    u8 *var_r7_18;
    u8 *var_r7_19;
    u8 *var_r7_20;
    u8 *var_r7_21;
    u8 *var_r7_22;
    u8 *var_r7_23;
    u8 *var_r7_24;
    u8 *var_r7_25;
    u8 *var_r7_26;
    u8 *var_r7_27;
    u8 *var_r7_28;
    u8 *var_r7_2;
    u8 *var_r7_3;
    u8 *var_r7_4;
    u8 *var_r7_5;
    u8 *var_r7_6;
    u8 *var_r7_7;
    u8 *var_r7_8;
    u8 *var_r7_9;
    u32 b0;

    u32 saved_reg_lr;
    M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) saved_reg_lr;
    temp_r3 = fn_8001DBB8(0U);
    if (temp_r3 == 0) {
        return 0;
    }
    temp_r23 = M2C_FIELD(temp_r3, void **, 0x104);
    if ((s16) M2C_FIELD(temp_r3, s16 *, 0xDE) <= 0) {
        return 0;
    }
    temp_r26 = fn_80126758(0x2C);
    temp_r25 = fn_80126778(0x2C);
    temp_r22 = fn_80126758(0x32);
    temp_ret = fn_80126778(0x32);
    var_f1 = M2C_BITWISE(f32, temp_ret);
    if (temp_r22 != 0) {
        var_r28 = (s32) (temp_ret * 0x64) / temp_r22;
    } else {
        var_r28 = 0;
    }
    var_r31 = &lbl_8024B2A4;
    var_r24 = 0;
loop_748:
    if (var_r24 < (s32) lbl_803854B4) {
        if (((u8) M2C_FIELD(var_r31, u8 *, 0xD) != 0) || (var_f1 = M2C_FIELD(var_r31, f32 *, 0x18), ((var_f1 > lbl_80388FE8) != 0))) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            temp_r0 = M2C_FIELD(var_r31, u16 *, 4);
            switch ((s32) temp_r0) {                /* switch 1; irregular */
            case 0x119:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) <= 3U) {
                    temp_r3_2 = M2C_FIELD(var_r31, u8 *, 0xF);
                    switch ((s32) temp_r3_2) {      /* switch 2; irregular */
                    case 0:                         /* switch 2 */
                        if ((u16) M2C_FIELD(temp_r3, u16 *, 0x24E) > 0x3200U) {
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (temp_r3_2 + 1);
                        }
                        break;
                    case 1:                         /* switch 2 */
                        if ((u16) M2C_FIELD(temp_r3, u16 *, 0x24E) == 0) {
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (temp_r3_2 - 1);
                            M2C_FIELD(var_r31, u16 *, 0x10) = (u16) (M2C_FIELD(var_r31, u16 *, 0x10) + 1);
                            if ((u16) M2C_FIELD(var_r31, u16 *, 0x10) >= 2U) {
                                var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x119));
                            }
                        }
                        break;
                    }
                }
                break;
            case 0x10D:                             /* switch 1 */
                fn_801269FC(NULL, &sp70);
                temp_ret_2 = fn_8006F1A8(&sp70);
                var_f1 = M2C_BITWISE(f32, temp_ret_2);
                if (temp_ret_2 != 0) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x10D));
                    var_r7 = (unsigned char *) (lbl_80386118);
                    var_r5 = 0;
                    temp_r6 = M2C_FIELD(var_r7, u8 *, 0x68);
                    var_r4 = (void **) (var_r7 + 0x40);
loop_120:
                    if (var_r5 >= (s32) temp_r6) {
                        var_r3 = (unsigned char *) (NULL);
                    } else {
                        temp_r0_2 = M2C_FIELD(var_r7, u32 *, 0x58);
                        var_r3 = (unsigned char *) (*var_r4);
                        var_ctr = temp_r0_2;
                        if (temp_r0_2 > 0U) {
loop_116:
                            if ((s32) M2C_FIELD(var_r3, u16 *, 4) == 0x10E) {

                            } else {
                                var_r3 += 0x20;
                                var_ctr -= 1;
                                if (var_ctr == 0U) {
                                    goto block_119;
                                }
                                goto loop_116;
                            }
                        } else {
block_119:
                            var_r7 += 4;
                            var_r5 += 1;
                            var_r4 += 4;
                            goto loop_120;
                        }
                    }
                    var_r5_2 = 0;
                    M2C_FIELD(var_r3, s8 *, 0xD) = 0;
                    var_r7_2 = (unsigned char *) (lbl_80386118);
                    temp_r6_2 = M2C_FIELD(var_r7_2, u8 *, 0x68);
                    var_r4_2 = (void **) (var_r7_2 + 0x40);
loop_128:
                    if (var_r5_2 >= (s32) temp_r6_2) {
                        var_r3_2 = (unsigned char *) (NULL);
                    } else {
                        temp_r0_3 = M2C_FIELD(var_r7_2, u32 *, 0x58);
                        var_r3_2 = (unsigned char *) (*var_r4_2);
                        var_ctr_2 = temp_r0_3;
                        if (temp_r0_3 > 0U) {
loop_124:
                            if ((s32) M2C_FIELD(var_r3_2, u16 *, 4) == 0x10E) {

                            } else {
                                var_r3_2 += 0x20;
                                var_ctr_2 -= 1;
                                if (var_ctr_2 == 0U) {
                                    goto block_127;
                                }
                                goto loop_124;
                            }
                        } else {
block_127:
                            var_r7_2 += 4;
                            var_r5_2 += 1;
                            var_r4_2 += 4;
                            goto loop_128;
                        }
                    }
                    M2C_FIELD(var_r3_2, f32 *, 0x1C) = (f32) lbl_80388FE8;
                }
                break;
            case 0x10E:                             /* switch 1 */
                var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                if (var_f1 > lbl_80389014) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x10E));
                    M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                }
                break;
            case 0x104:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else {
                        ((s32)0);
                        if (var_f1 == lbl_80388FEC) {
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x104));
                        }
                    }
                }
                break;
            case 0x105:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x120) == 2) {
                        var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                        if (var_f1 < lbl_80388FE8) {
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        } else {
                            ((s32)0);
                            if (var_f1 == lbl_80389068) {
                                if ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xC0) == 0) {
                                    M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x105));
                                } else {
                                    M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                                    M2C_FIELD(var_r31, u8 *, 0xD) = 5U;
                                }
                            }
                        }
                    } else {
                        M2C_FIELD(var_r31, u8 *, 0xD) = 5U;
                    }
                } else {
                    M2C_FIELD(var_r31, u8 *, 0xD) = 5U;
                }
                break;
            case 0x107:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0xA) == 6) {
                        var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x107));
                    }
                } else {
                    M2C_FIELD(var_r31, u8 *, 0xD) = 5U;
                }
                break;
            case 0x108:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    var_r8 = 0;
                    if (((void *) M2C_FIELD(temp_r3, void **, 0x100) == NULL) && ((s8) M2C_FIELD(temp_r23, u8 *, 0x232) >= 2) && ((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0)) {
                        var_r8 = 1;
                        M2C_FIELD(var_r31, u8 *, 0xF) = 1U;
                    }
                    var_r7_3 = (unsigned char *) (lbl_80386118);
                    var_r5_3 = 0;
                    temp_r6_3 = M2C_FIELD(var_r7_3, u8 *, 0x68);
                    var_r4_3 = (void **) (var_r7_3 + 0x40);
loop_163:
                    if (var_r5_3 >= (s32) temp_r6_3) {
                        var_r3_3 = (unsigned char *) (NULL);
                    } else {
                        temp_r0_4 = M2C_FIELD(var_r7_3, u32 *, 0x58);
                        var_r3_3 = (unsigned char *) (*var_r4_3);
                        var_ctr_3 = temp_r0_4;
                        if (temp_r0_4 > 0U) {
loop_159:
                            if ((s32) M2C_FIELD(var_r3_3, u16 *, 4) == 0x637) {

                            } else {
                                var_r3_3 += 0x20;
                                var_ctr_3 -= 1;
                                if (var_ctr_3 == 0U) {
                                    goto block_162;
                                }
                                goto loop_159;
                            }
                        } else {
block_162:
                            var_r7_3 += 4;
                            var_r5_3 += 1;
                            var_r4_3 += 4;
                            goto loop_163;
                        }
                    }
                    if ((u8) M2C_FIELD(var_r3_3, u8 *, 0xD) == 4) {
                        var_r8 = 1;
                    }
                    if (var_r8 != 0) {
                        if ((temp_r3 != 0) && (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x120) == 0) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x120) == 1))) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x108));
                        } else if ((temp_r3 != 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x120) == 2)) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x109));
                        }
                    }
                }
                break;
            case 0x10A:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_ret_3 = fn_80126B18(0U, 0x25FU, var_f1, ((s32)0), ((s32)0));
                    var_f1 = M2C_BITWISE(f32, temp_ret_3);
                    if (temp_ret_3 != 0) {
                        var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x10A));
                    }
                }
                break;
            case 0x10B:                             /* switch 1 */
                var_r7_4 = (unsigned char *) (lbl_80386118);
                var_r5_4 = 0;
                temp_r6_4 = M2C_FIELD(var_r7_4, u8 *, 0x68);
                var_r4_4 = (void **) (var_r7_4 + 0x40);
loop_184:
                if (var_r5_4 >= (s32) temp_r6_4) {
                    var_r3_4 = (unsigned char *) (NULL);
                } else {
                    temp_r0_5 = M2C_FIELD(var_r7_4, u32 *, 0x58);
                    var_r3_4 = (unsigned char *) (*var_r4_4);
                    var_ctr_4 = temp_r0_5;
                    if (temp_r0_5 > 0U) {
loop_180:
                        if ((s32) M2C_FIELD(var_r3_4, u16 *, 4) == 0x10A) {

                        } else {
                            var_r3_4 += 0x20;
                            var_ctr_4 -= 1;
                            if (var_ctr_4 == 0U) {
                                goto block_183;
                            }
                            goto loop_180;
                        }
                    } else {
block_183:
                        var_r7_4 += 4;
                        var_r5_4 += 1;
                        var_r4_4 += 4;
                        goto loop_184;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_4, u8 *, 0xD) == 5) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x10B));
                }
                break;
            case 0x10C:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    temp_ret_4 = fn_80126B18(0U, 0xDFU, var_f1, ((s32)0), ((s32)0));
                    var_f1 = M2C_BITWISE(f32, temp_ret_4);
                    if (temp_ret_4 != 0) {
                        var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x10C));
                    }
                }
                break;
            case 0x116:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r26 > 0)) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x116));
                }
                break;
            case 0x117:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    var_r7_5 = (unsigned char *) (lbl_80386118);
                    var_r5_5 = 0;
                    temp_r6_5 = M2C_FIELD(var_r7_5, u8 *, 0x68);
                    var_r4_5 = (void **) (var_r7_5 + 0x40);
loop_201:
                    if (var_r5_5 >= (s32) temp_r6_5) {
                        var_r3_5 = (unsigned char *) (NULL);
                    } else {
                        temp_r0_6 = M2C_FIELD(var_r7_5, u32 *, 0x58);
                        var_r3_5 = (unsigned char *) (*var_r4_5);
                        var_ctr_5 = temp_r0_6;
                        if (temp_r0_6 > 0U) {
loop_197:
                            if ((s32) M2C_FIELD(var_r3_5, u16 *, 4) == 0x116) {

                            } else {
                                var_r3_5 += 0x20;
                                var_ctr_5 -= 1;
                                if (var_ctr_5 == 0U) {
                                    goto block_200;
                                }
                                goto loop_197;
                            }
                        } else {
block_200:
                            var_r7_5 += 4;
                            var_r5_5 += 1;
                            var_r4_5 += 4;
                            goto loop_201;
                        }
                    }
                    if (((u8) M2C_FIELD(var_r3_5, u8 *, 0xD) == 5) && (temp_r25 == 0)) {
                        temp_ret_5 = fn_80126B18(0U, 0x190U, var_f1, ((s32)0), ((s32)0));
                        if ((temp_ret_5 != 0) || (fn_80126B18(0U, 0x191U, M2C_BITWISE(f32, temp_ret_5), ((s32)0), ((s32)0)) != 0)) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x118));
                            var_r7_6 = (unsigned char *) (lbl_80386118);
                            var_r5_6 = 0;
                            temp_r6_6 = M2C_FIELD(var_r7_6, u8 *, 0x68);
                            var_r4_6 = (void **) (var_r7_6 + 0x40);
loop_213:
                            if (var_r5_6 >= (s32) temp_r6_6) {
                                var_r3_6 = (unsigned char *) (NULL);
                            } else {
                                temp_r0_7 = M2C_FIELD(var_r7_6, u32 *, 0x58);
                                var_r3_6 = (unsigned char *) (*var_r4_6);
                                var_ctr_6 = temp_r0_7;
                                if (temp_r0_7 > 0U) {
loop_209:
                                    if ((s32) M2C_FIELD(var_r3_6, u16 *, 4) == 0x117) {

                                    } else {
                                        var_r3_6 += 0x20;
                                        var_ctr_6 -= 1;
                                        if (var_ctr_6 == 0U) {
                                            goto block_212;
                                        }
                                        goto loop_209;
                                    }
                                } else {
block_212:
                                    var_r7_6 += 4;
                                    var_r5_6 += 1;
                                    var_r4_6 += 4;
                                    goto loop_213;
                                }
                            }
                            M2C_FIELD(var_r3_6, s8 *, 0xD) = 5;
                        } else {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x117));
                        }
                    }
                } else {
                    var_r7_7 = (unsigned char *) (lbl_80386118);
                    var_r5_7 = 0;
                    temp_r6_7 = M2C_FIELD(var_r7_7, u8 *, 0x68);
                    var_r4_7 = (void **) (var_r7_7 + 0x40);
loop_223:
                    if (var_r5_7 >= (s32) temp_r6_7) {
                        var_r3_7 = (unsigned char *) (NULL);
                    } else {
                        temp_r0_8 = M2C_FIELD(var_r7_7, u32 *, 0x58);
                        var_r3_7 = (unsigned char *) (*var_r4_7);
                        var_ctr_7 = temp_r0_8;
                        if (temp_r0_8 > 0U) {
loop_219:
                            if ((s32) M2C_FIELD(var_r3_7, u16 *, 4) == 0x117) {

                            } else {
                                var_r3_7 += 0x20;
                                var_ctr_7 -= 1;
                                if (var_ctr_7 == 0U) {
                                    goto block_222;
                                }
                                goto loop_219;
                            }
                        } else {
block_222:
                            var_r7_7 += 4;
                            var_r5_7 += 1;
                            var_r4_7 += 4;
                            goto loop_223;
                        }
                    }
                    var_r5_8 = 0;
                    M2C_FIELD(var_r3_7, s8 *, 0xD) = 5;
                    var_r7_8 = (unsigned char *) (lbl_80386118);
                    temp_r6_8 = M2C_FIELD(var_r7_8, u8 *, 0x68);
                    var_r4_8 = (void **) (var_r7_8 + 0x40);
loop_231:
                    if (var_r5_8 >= (s32) temp_r6_8) {
                        var_r3_8 = (unsigned char *) (NULL);
                    } else {
                        temp_r0_9 = M2C_FIELD(var_r7_8, u32 *, 0x58);
                        var_r3_8 = (unsigned char *) (*var_r4_8);
                        var_ctr_8 = temp_r0_9;
                        if (temp_r0_9 > 0U) {
loop_227:
                            if ((s32) M2C_FIELD(var_r3_8, u16 *, 4) == 0x118) {

                            } else {
                                var_r3_8 += 0x20;
                                var_ctr_8 -= 1;
                                if (var_ctr_8 == 0U) {
                                    goto block_230;
                                }
                                goto loop_227;
                            }
                        } else {
block_230:
                            var_r7_8 += 4;
                            var_r5_8 += 1;
                            var_r4_8 += 4;
                            goto loop_231;
                        }
                    }
                    M2C_FIELD(var_r3_8, s8 *, 0xD) = 5;
                }
                break;
            case 0x112:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    if (M2C_FIELD(var_r31, f32 *, 0x1C) < lbl_80388FE8) {
                        temp_r22_2 = fn_80126E1C(0x2C);
                        if ((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0) {
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) temp_r22_2;
                        }
                        if ((s32) M2C_FIELD(var_r31, u8 *, 0xF) != temp_r22_2) {
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0xA) == 6) {
                                if ((temp_r22_2 % 10) == 0) {
                                    fn_800C25B8(0x637);
                                    M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                }
                            } else if ((temp_r22_2 % 5) == 0) {
                                M2C_FIELD(var_r31, u16 *, 0x10) = (u16) (M2C_FIELD(var_r31, u16 *, 0x10) + 1);
                                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x120) == 2) {
                                    if (M2C_FIELD(var_r31, u16 *, 0x10) & 1) {
                                        fn_800C25B8(0x113);
                                    } else {
                                        fn_800C25B8(0x115);
                                    }
                                } else if (M2C_FIELD(var_r31, u16 *, 0x10) & 1) {
                                    fn_800C25B8(0x112);
                                } else {
                                    fn_800C25B8(0x114);
                                }
                                M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                        }
                        M2C_FIELD(var_r31, u8 *, 0xF) = (u8) temp_r22_2;
                    }
                    var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (var_f1 > lbl_80389014) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                        M2C_FIELD(var_r31, u8 *, 0xF) = 0U;
                    }
                }
                break;
            case 0x136:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_r0_10 = M2C_FIELD(var_r31, u8 *, 0xF);
                    var_r22 = 0;
                    switch ((s32) temp_r0_10) {     /* switch 3; irregular */
                    case 0:                         /* switch 3 */
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x120) == 0) {
                            temp_ret_6 = fn_80110780(3);
                            var_f1 = M2C_BITWISE(f32, temp_ret_6);
                            if (temp_ret_6 == 1) {
                                M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                                M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                            }
                        } else {
                            M2C_FIELD(var_r31, u8 *, 0xF) = 0xAU;
                        }
                        break;
                    case 1:                         /* switch 3 */
                        var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                        if (var_f1 > lbl_80389014) {
                            var_r22 = 1;
                        }
                        break;
                    case 2:                         /* switch 3 */
                        var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                        if (var_f1 > lbl_803890C4) {
                            var_r22 = 1;
                        }
                        break;
                    }
                    if (var_r22 != 0) {
                        temp_ret_7 = fn_80110780(3);
                        var_f1 = M2C_BITWISE(f32, temp_ret_7);
                        if (temp_ret_7 == 1) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x136));
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                        M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                    }
                }
                break;
            case 0x124:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) >= 2U) {
                    temp_r0_11 = M2C_FIELD(var_r31, u8 *, 0xF);
                    switch ((s32) temp_r0_11) {     /* switch 4; irregular */
                    case 0:                         /* switch 4 */
                        temp_ret_8 = fn_801266A4(3);
                        var_f1 = M2C_BITWISE(f32, temp_ret_8);
                        if (temp_ret_8 > 0) {
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                        }
                        break;
                    case 1:                         /* switch 4 */
                        temp_ret_9 = fn_801266A4(3);
                        var_f1 = M2C_BITWISE(f32, temp_ret_9);
                        if (temp_ret_9 == 0) {
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                        }
                        break;
                    case 2:                         /* switch 4 */
                        temp_ret_10 = fn_801266A4(3);
                        var_f1 = M2C_BITWISE(f32, temp_ret_10);
                        if (temp_ret_10 > 0) {
                            temp_r4 = M2C_FIELD(var_r31, u8 *, 0xF);
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (temp_r4 - 1);
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x124, temp_r4));
                        }
                        break;
                    }
                }
                break;
            case 0x11D:                             /* switch 1 */
                var_r7_9 = (unsigned char *) (lbl_80386118);
                var_r5_9 = 0;
                temp_r6_9 = M2C_FIELD(var_r7_9, u8 *, 0x68);
                var_r4_9 = (void **) (var_r7_9 + 0x40);
loop_292:
                if (var_r5_9 >= (s32) temp_r6_9) {
                    var_r3_9 = (unsigned char *) (NULL);
                } else {
                    temp_r0_12 = M2C_FIELD(var_r7_9, u32 *, 0x58);
                    var_r3_9 = (unsigned char *) (*var_r4_9);
                    var_ctr_9 = temp_r0_12;
                    if (temp_r0_12 > 0U) {
loop_288:
                        if ((s32) M2C_FIELD(var_r3_9, u16 *, 4) == 0x124) {

                        } else {
                            var_r3_9 += 0x20;
                            var_ctr_9 -= 1;
                            if (var_ctr_9 == 0U) {
                                goto block_291;
                            }
                            goto loop_288;
                        }
                    } else {
block_291:
                        var_r7_9 += 4;
                        var_r5_9 += 1;
                        var_r4_9 += 4;
                        goto loop_292;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_9, u8 *, 0xD) == 4) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x11D));
                }
                break;
            case 0x130:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    if ((u8) M2C_FIELD(var_r31, u8 *, 0xF) < 5U) {
                        temp_ret_11 = fn_80126B18(0U, 0x190U, var_f1, ((s32)0), ((s32)0));
                        if ((temp_ret_11 != 0) || (temp_ret_12 = fn_80126B18(0U, 0x193U, M2C_BITWISE(f32, temp_ret_11), ((s32)0), ((s32)0)), var_f1 = M2C_BITWISE(f32, temp_ret_12), ((temp_ret_12 == 0) == 0))) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x130));
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                        }
                    } else {
                        var_r7_10 = (unsigned char *) (lbl_80386118);
                        var_r5_10 = 0;
                        temp_r6_10 = M2C_FIELD(var_r7_10, u8 *, 0x68);
                        var_r4_10 = (void **) (var_r7_10 + 0x40);
loop_307:
                        if (var_r5_10 >= (s32) temp_r6_10) {
                            var_r3_10 = (unsigned char *) (NULL);
                        } else {
                            temp_r0_13 = M2C_FIELD(var_r7_10, u32 *, 0x58);
                            var_r3_10 = (unsigned char *) (*var_r4_10);
                            var_ctr_10 = temp_r0_13;
                            if (temp_r0_13 > 0U) {
loop_303:
                                if ((s32) M2C_FIELD(var_r3_10, u16 *, 4) == 0x130) {

                                } else {
                                    var_r3_10 += 0x20;
                                    var_ctr_10 -= 1;
                                    if (var_ctr_10 == 0U) {
                                        goto block_306;
                                    }
                                    goto loop_303;
                                }
                            } else {
block_306:
                                var_r7_10 += 4;
                                var_r5_10 += 1;
                                var_r4_10 += 4;
                                goto loop_307;
                            }
                        }
                        M2C_FIELD(var_r3_10, s8 *, 0xD) = 5;
                    }
                }
                break;
            case 0x11F:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if ((u8) M2C_FIELD(var_r31, u8 *, 0xF) != 0) {
                        if (var_r28 == 0) {
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x11F));
                        }
                    } else {
                        ((s32)0);
                        if (var_f1 == lbl_80389054) {
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x11F));
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                        }
                    }
                }
                break;
            case 0x122:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) && ((void *) M2C_FIELD(temp_r3, void **, 0x100) != NULL)) {
                    temp_ret_13 = fn_80126B18(0U, 0x1A0U, var_f1, ((s32)0), ((s32)0));
                    var_f1 = M2C_BITWISE(f32, temp_ret_13);
                    if (temp_ret_13 != 0) {
                        var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x122));
                    }
                }
                break;
            case 0x11A:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) <= 3U) {
                    var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        if (((s32) M2C_FIELD(var_r31, u16 *, 0x10) != (s16) M2C_FIELD(temp_r3, s16 *, 0xDE)) && ((void *) M2C_FIELD(temp_r3, void **, 0x100) == NULL) && ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) == 0x50)) {
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                            temp_r0_14 = M2C_FIELD(var_r31, u8 *, 0xF);
                            if ((s32) temp_r0_14 != 3) {
                                if ((s32) temp_r0_14 < 3) {
                                    if ((s32) temp_r0_14 != 1) {

                                    } else {
                                        goto block_333;
                                    }
                                } else if ((s32) temp_r0_14 != 6) {

                                } else {
                                    goto block_333;
                                }
                            } else {
block_333:
                                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x120) == 0) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x120) == 1)) {
                                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x11A));
                                }
                                M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                        }
                        M2C_FIELD(var_r31, u16 *, 0x10) = (u16) M2C_FIELD(temp_r3, s16 *, 0xDE);
                    } else if (var_f1 > lbl_80389014) {
                        M2C_FIELD(var_r31, u16 *, 0x10) = (u16) M2C_FIELD(temp_r3, s16 *, 0xDE);
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x123:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) <= 3U) {
                    if ((s32) M2C_FIELD(var_r31, u16 *, 0x10) != (s16) M2C_FIELD(temp_r3, s16 *, 0xDE)) {
                        temp_r3_3 = M2C_FIELD(temp_r3, void **, 0x100);
                        if ((temp_r3_3 != NULL) && ((u8) M2C_FIELD(temp_r3_3, u8 *, 4) == 7) && ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) == 0x50)) {
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                            temp_r0_15 = M2C_FIELD(var_r31, u8 *, 0xF);
                            if ((s32) temp_r0_15 != 3) {
                                if ((s32) temp_r0_15 < 3) {
                                    if ((s32) temp_r0_15 != 1) {

                                    } else {
                                        goto block_351;
                                    }
                                } else if ((s32) temp_r0_15 != 6) {

                                } else {
                                    goto block_351;
                                }
                            } else {
block_351:
                                var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x123));
                            }
                        }
                    }
                    M2C_FIELD(var_r31, u16 *, 0x10) = (u16) M2C_FIELD(temp_r3, s16 *, 0xDE);
                } else {
                    if ((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0) {
                        M2C_FIELD(var_r31, u16 *, 0x10) = (u16) M2C_FIELD(temp_r3, s16 *, 0xDE);
                        M2C_FIELD(var_r31, u8 *, 0xF) = 1U;
                    }
                    if (((s32) M2C_FIELD(var_r31, u16 *, 0x10) != (s16) M2C_FIELD(temp_r3, s16 *, 0xDE)) && ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) == 0x65)) {
                        temp_r3_4 = M2C_FIELD(temp_r3, void **, 0x100);
                        if ((temp_r3_4 != NULL) && ((u8) M2C_FIELD(temp_r3_4, u8 *, 4) == 7)) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x123));
                            M2C_FIELD(var_r31, u8 *, 0xF) = 0U;
                        }
                    }
                    M2C_FIELD(var_r31, u16 *, 0x10) = (u16) M2C_FIELD(temp_r3, s16 *, 0xDE);
                }
                break;
            case 0x13D:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    temp_ret_14 = fn_80126778(0x32);
                    var_f1 = M2C_BITWISE(f32, temp_ret_14);
                    if (temp_ret_14 > 0) {
                        var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x13D));
                    }
                }
                break;
            case 0x13E:                             /* switch 1 */
                var_r7_11 = (unsigned char *) (lbl_80386118);
                var_r5_11 = 0;
                temp_r6_11 = M2C_FIELD(var_r7_11, u8 *, 0x68);
                var_r4_11 = (void **) (var_r7_11 + 0x40);
loop_370:
                if (var_r5_11 >= (s32) temp_r6_11) {
                    var_r3_11 = (unsigned char *) (NULL);
                } else {
                    temp_r0_16 = M2C_FIELD(var_r7_11, u32 *, 0x58);
                    var_r3_11 = (unsigned char *) (*var_r4_11);
                    var_ctr_11 = temp_r0_16;
                    if (temp_r0_16 > 0U) {
loop_366:
                        if ((s32) M2C_FIELD(var_r3_11, u16 *, 4) == 0x13D) {

                        } else {
                            var_r3_11 += 0x20;
                            var_ctr_11 -= 1;
                            if (var_ctr_11 == 0U) {
                                goto block_369;
                            }
                            goto loop_366;
                        }
                    } else {
block_369:
                        var_r7_11 += 4;
                        var_r5_11 += 1;
                        var_r4_11 += 4;
                        goto loop_370;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_11, u8 *, 0xD) == 5) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x13E));
                }
                break;
            case 0x13F:                             /* switch 1 */
                var_r7_12 = (unsigned char *) (lbl_80386118);
                var_r5_12 = 0;
                temp_r6_12 = M2C_FIELD(var_r7_12, u8 *, 0x68);
                var_r4_12 = (void **) (var_r7_12 + 0x40);
loop_380:
                if (var_r5_12 >= (s32) temp_r6_12) {
                    var_r3_12 = (unsigned char *) (NULL);
                } else {
                    temp_r0_17 = M2C_FIELD(var_r7_12, u32 *, 0x58);
                    var_r3_12 = (unsigned char *) (*var_r4_12);
                    var_ctr_12 = temp_r0_17;
                    if (temp_r0_17 > 0U) {
loop_376:
                        if ((s32) M2C_FIELD(var_r3_12, u16 *, 4) == 0x13E) {

                        } else {
                            var_r3_12 += 0x20;
                            var_ctr_12 -= 1;
                            if (var_ctr_12 == 0U) {
                                goto block_379;
                            }
                            goto loop_376;
                        }
                    } else {
block_379:
                        var_r7_12 += 4;
                        var_r5_12 += 1;
                        var_r4_12 += 4;
                        goto loop_380;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_12, u8 *, 0xD) == 4) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x13F));
                }
                break;
            case 0x140:                             /* switch 1 */
                var_r7_13 = (unsigned char *) (lbl_80386118);
                var_r5_13 = 0;
                temp_r6_13 = M2C_FIELD(var_r7_13, u8 *, 0x68);
                var_r4_13 = (void **) (var_r7_13 + 0x40);
loop_390:
                if (var_r5_13 >= (s32) temp_r6_13) {
                    var_r3_13 = (unsigned char *) (NULL);
                } else {
                    temp_r0_18 = M2C_FIELD(var_r7_13, u32 *, 0x58);
                    var_r3_13 = (unsigned char *) (*var_r4_13);
                    var_ctr_13 = temp_r0_18;
                    if (temp_r0_18 > 0U) {
loop_386:
                        if ((s32) M2C_FIELD(var_r3_13, u16 *, 4) == 0x13F) {

                        } else {
                            var_r3_13 += 0x20;
                            var_ctr_13 -= 1;
                            if (var_ctr_13 == 0U) {
                                goto block_389;
                            }
                            goto loop_386;
                        }
                    } else {
block_389:
                        var_r7_13 += 4;
                        var_r5_13 += 1;
                        var_r4_13 += 4;
                        goto loop_390;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_13, u8 *, 0xD) == 4) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x140));
                }
                break;
            case 0x141:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) && (var_r28 > 0x14)) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x141));
                }
                break;
            case 0x126:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) && (var_r28 > 0x50)) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x126));
                }
                break;
            case 0x127:                             /* switch 1 */
                var_r7_14 = (unsigned char *) (lbl_80386118);
                var_r5_14 = 0;
                temp_r6_14 = M2C_FIELD(var_r7_14, u8 *, 0x68);
                var_r4_14 = (void **) (var_r7_14 + 0x40);
loop_406:
                if (var_r5_14 >= (s32) temp_r6_14) {
                    var_r3_14 = (unsigned char *) (NULL);
                } else {
                    temp_r0_19 = M2C_FIELD(var_r7_14, u32 *, 0x58);
                    var_r3_14 = (unsigned char *) (*var_r4_14);
                    var_ctr_14 = temp_r0_19;
                    if (temp_r0_19 > 0U) {
loop_402:
                        if ((s32) M2C_FIELD(var_r3_14, u16 *, 4) == 0x126) {

                        } else {
                            var_r3_14 += 0x20;
                            var_ctr_14 -= 1;
                            if (var_ctr_14 == 0U) {
                                goto block_405;
                            }
                            goto loop_402;
                        }
                    } else {
block_405:
                        var_r7_14 += 4;
                        var_r5_14 += 1;
                        var_r4_14 += 4;
                        goto loop_406;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_14, u8 *, 0xD) == 4) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x127));
                }
                /* fallthrough */
            case 0x128:                             /* switch 1 */
                var_r7_15 = (unsigned char *) (lbl_80386118);
                var_r5_15 = 0;
                temp_r6_15 = M2C_FIELD(var_r7_15, u8 *, 0x68);
                var_r4_15 = (void **) (var_r7_15 + 0x40);
loop_416:
                if (var_r5_15 >= (s32) temp_r6_15) {
                    var_r3_15 = (unsigned char *) (NULL);
                } else {
                    temp_r0_20 = M2C_FIELD(var_r7_15, u32 *, 0x58);
                    var_r3_15 = (unsigned char *) (*var_r4_15);
                    var_ctr_15 = temp_r0_20;
                    if (temp_r0_20 > 0U) {
loop_412:
                        if ((s32) M2C_FIELD(var_r3_15, u16 *, 4) == 0x127) {

                        } else {
                            var_r3_15 += 0x20;
                            var_ctr_15 -= 1;
                            if (var_ctr_15 == 0U) {
                                goto block_415;
                            }
                            goto loop_412;
                        }
                    } else {
block_415:
                        var_r7_15 += 4;
                        var_r5_15 += 1;
                        var_r4_15 += 4;
                        goto loop_416;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_15, u8 *, 0xD) == 4) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x128));
                }
                /* fallthrough */
            case 0x129:                             /* switch 1 */
                var_r7_16 = (unsigned char *) (lbl_80386118);
                var_r5_16 = 0;
                temp_r6_16 = M2C_FIELD(var_r7_16, u8 *, 0x68);
                var_r4_16 = (void **) (var_r7_16 + 0x40);
loop_426:
                if (var_r5_16 >= (s32) temp_r6_16) {
                    var_r3_16 = (unsigned char *) (NULL);
                } else {
                    temp_r0_21 = M2C_FIELD(var_r7_16, u32 *, 0x58);
                    var_r3_16 = (unsigned char *) (*var_r4_16);
                    var_ctr_16 = temp_r0_21;
                    if (temp_r0_21 > 0U) {
loop_422:
                        if ((s32) M2C_FIELD(var_r3_16, u16 *, 4) == 0x128) {

                        } else {
                            var_r3_16 += 0x20;
                            var_ctr_16 -= 1;
                            if (var_ctr_16 == 0U) {
                                goto block_425;
                            }
                            goto loop_422;
                        }
                    } else {
block_425:
                        var_r7_16 += 4;
                        var_r5_16 += 1;
                        var_r4_16 += 4;
                        goto loop_426;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_16, u8 *, 0xD) == 4) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x129));
                }
                /* fallthrough */
            case 0x12A:                             /* switch 1 */
                var_r7_17 = (unsigned char *) (lbl_80386118);
                var_r5_17 = 0;
                temp_r6_17 = M2C_FIELD(var_r7_17, u8 *, 0x68);
                var_r4_17 = (void **) (var_r7_17 + 0x40);
loop_436:
                if (var_r5_17 >= (s32) temp_r6_17) {
                    var_r3_17 = (unsigned char *) (NULL);
                } else {
                    temp_r0_22 = M2C_FIELD(var_r7_17, u32 *, 0x58);
                    var_r3_17 = (unsigned char *) (*var_r4_17);
                    var_ctr_17 = temp_r0_22;
                    if (temp_r0_22 > 0U) {
loop_432:
                        if ((s32) M2C_FIELD(var_r3_17, u16 *, 4) == 0x129) {

                        } else {
                            var_r3_17 += 0x20;
                            var_ctr_17 -= 1;
                            if (var_ctr_17 == 0U) {
                                goto block_435;
                            }
                            goto loop_432;
                        }
                    } else {
block_435:
                        var_r7_17 += 4;
                        var_r5_17 += 1;
                        var_r4_17 += 4;
                        goto loop_436;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_17, u8 *, 0xD) == 4) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x12A));
                }
                break;
            case 0x147:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) && ((u8) lbl_80385C90 != 0)) {
                    var_f1_2 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (var_f1_2 < lbl_80388FE8) {
                        if (((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0) && (var_r28 >= 0x32)) {
                            temp_ret_15 = fn_80126B18(0U, 0x190U, var_f1_2, ((s32)0), ((s32)0));
                            var_f1_2 = M2C_BITWISE(f32, temp_ret_15);
                            if (temp_ret_15 != 0) {
                                var_f1_2 = M2C_BITWISE(f32, fn_800C25B8(0x147));
                                M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                        }
                    } else if (var_f1_2 > lbl_80389078) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                    temp_ret_16 = fn_80126B18(0U, 0x195U, var_f1_2, ((s32)0), ((s32)0));
                    var_f1 = M2C_BITWISE(f32, temp_ret_16);
                    if (temp_ret_16 != 0) {
                        M2C_FIELD(var_r31, u8 *, 0xF) = 1U;
                    }
                }
                break;
            case 0x148:                             /* switch 1 */
                var_r7_18 = (unsigned char *) (lbl_80386118);
                var_r5_18 = 0;
                temp_r6_18 = M2C_FIELD(var_r7_18, u8 *, 0x68);
                var_r4_18 = (void **) (var_r7_18 + 0x40);
loop_457:
                if (var_r5_18 >= (s32) temp_r6_18) {
                    var_r3_18 = (unsigned char *) (NULL);
                } else {
                    temp_r0_23 = M2C_FIELD(var_r7_18, u32 *, 0x58);
                    var_r3_18 = (unsigned char *) (*var_r4_18);
                    var_ctr_18 = temp_r0_23;
                    if (temp_r0_23 > 0U) {
loop_453:
                        if ((s32) M2C_FIELD(var_r3_18, u16 *, 4) == 0x147) {

                        } else {
                            var_r3_18 += 0x20;
                            var_ctr_18 -= 1;
                            if (var_ctr_18 == 0U) {
                                goto block_456;
                            }
                            goto loop_453;
                        }
                    } else {
block_456:
                        var_r7_18 += 4;
                        var_r5_18 += 1;
                        var_r4_18 += 4;
                        goto loop_457;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_18, u8 *, 0xD) == 4) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x148));
                }
                break;
            case 0x14C:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    var_f1_3 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (var_f1_3 < lbl_80388FE8) {
                        if (((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0) && (var_r28 >= 0x32)) {
                            temp_ret_17 = fn_80126B18(0U, 0x1770U, var_f1_3, ((s32)0), ((s32)0));
                            var_f1_3 = M2C_BITWISE(f32, temp_ret_17);
                            if (temp_ret_17 != 0) {
                                temp_ret_18 = fn_800C25B8(0x14A);
                                var_f1_3 = M2C_BITWISE(f32, temp_ret_18);
                                if (temp_ret_18 < 0) {
                                    temp_ret_19 = fn_800C25B8(0x14B);
                                    var_f1_3 = M2C_BITWISE(f32, temp_ret_19);
                                    if (temp_ret_19 < 0) {
                                        var_f1_3 = M2C_BITWISE(f32, fn_800C25B8(0x14C));
                                    }
                                }
                                M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                        }
                    } else if (var_f1_3 > lbl_80389078) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                    if (fn_80126B18(0U, 0xE0U, var_f1_3, ((s32)0), ((s32)0)) != 0) {
                        M2C_FIELD(var_r31, u8 *, 0xF) = 1U;
                    }
                    var_r7_19 = (unsigned char *) (lbl_80386118);
                    var_r5_19 = 0;
                    temp_r6_19 = M2C_FIELD(var_r7_19, u8 *, 0x68);
                    var_r4_19 = (void **) (var_r7_19 + 0x40);
loop_480:
                    if (var_r5_19 >= (s32) temp_r6_19) {
                        var_r3_19 = (unsigned char *) (NULL);
                    } else {
                        temp_r0_24 = M2C_FIELD(var_r7_19, u32 *, 0x58);
                        var_r3_19 = (unsigned char *) (*var_r4_19);
                        var_ctr_19 = temp_r0_24;
                        if (temp_r0_24 > 0U) {
loop_476:
                            if ((s32) M2C_FIELD(var_r3_19, u16 *, 4) == 0x14A) {

                            } else {
                                var_r3_19 += 0x20;
                                var_ctr_19 -= 1;
                                if (var_ctr_19 == 0U) {
                                    goto block_479;
                                }
                                goto loop_476;
                            }
                        } else {
block_479:
                            var_r7_19 += 4;
                            var_r5_19 += 1;
                            var_r4_19 += 4;
                            goto loop_480;
                        }
                    }
                    if ((u8) M2C_FIELD(var_r3_19, u8 *, 0xD) == 4) {
                        fn_800C25B8(0x14B);
                    }
                    temp_ret_20 = fn_80110754(2);
                    var_f1 = M2C_BITWISE(f32, temp_ret_20);
                    if (temp_ret_20 != 0) {
                        var_r7_20 = (unsigned char *) (lbl_80386118);
                        var_r5_20 = 0;
                        temp_r6_20 = M2C_FIELD(var_r7_20, u8 *, 0x68);
                        var_r4_20 = (void **) (var_r7_20 + 0x40);
loop_491:
                        if (var_r5_20 >= (s32) temp_r6_20) {
                            var_r3_20 = (unsigned char *) (NULL);
                        } else {
                            temp_r0_25 = M2C_FIELD(var_r7_20, u32 *, 0x58);
                            var_r3_20 = (unsigned char *) (*var_r4_20);
                            var_ctr_20 = temp_r0_25;
                            if (temp_r0_25 > 0U) {
loop_487:
                                if ((s32) M2C_FIELD(var_r3_20, u16 *, 4) == 0x14A) {

                                } else {
                                    var_r3_20 += 0x20;
                                    var_ctr_20 -= 1;
                                    if (var_ctr_20 == 0U) {
                                        goto block_490;
                                    }
                                    goto loop_487;
                                }
                            } else {
block_490:
                                var_r7_20 += 4;
                                var_r5_20 += 1;
                                var_r4_20 += 4;
                                goto loop_491;
                            }
                        }
                        if ((u8) M2C_FIELD(var_r3_20, u8 *, 0xD) == 4) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x14C));
                        }
                    } else {
                        var_r7_21 = (unsigned char *) (lbl_80386118);
                        var_r5_21 = 0;
                        temp_r6_21 = M2C_FIELD(var_r7_21, u8 *, 0x68);
                        var_r4_21 = (void **) (var_r7_21 + 0x40);
loop_501:
                        if (var_r5_21 >= (s32) temp_r6_21) {
                            var_r3_21 = (unsigned char *) (NULL);
                        } else {
                            temp_r0_26 = M2C_FIELD(var_r7_21, u32 *, 0x58);
                            var_r3_21 = (unsigned char *) (*var_r4_21);
                            var_ctr_21 = temp_r0_26;
                            if (temp_r0_26 > 0U) {
loop_497:
                                if ((s32) M2C_FIELD(var_r3_21, u16 *, 4) == 0x14B) {

                                } else {
                                    var_r3_21 += 0x20;
                                    var_ctr_21 -= 1;
                                    if (var_ctr_21 == 0U) {
                                        goto block_500;
                                    }
                                    goto loop_497;
                                }
                            } else {
block_500:
                                var_r7_21 += 4;
                                var_r5_21 += 1;
                                var_r4_21 += 4;
                                goto loop_501;
                            }
                        }
                        if ((u8) M2C_FIELD(var_r3_21, u8 *, 0xD) == 4) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x14C));
                        }
                    }
                }
                break;
            case 0x142:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) && (var_r28 >= 0x64)) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x142));
                }
                break;
            case 0x12E:                             /* switch 1 */
                var_r7_22 = (unsigned char *) (lbl_80386118);
                var_r5_22 = 0;
                temp_r6_22 = M2C_FIELD(var_r7_22, u8 *, 0x68);
                var_r4_22 = (void **) (var_r7_22 + 0x40);
loop_514:
                if (var_r5_22 >= (s32) temp_r6_22) {
                    var_r3_22 = (unsigned char *) (NULL);
                } else {
                    temp_r0_27 = M2C_FIELD(var_r7_22, u32 *, 0x58);
                    var_r3_22 = (unsigned char *) (*var_r4_22);
                    var_ctr_22 = temp_r0_27;
                    if (temp_r0_27 > 0U) {
loop_510:
                        if ((s32) M2C_FIELD(var_r3_22, u16 *, 4) == 0x142) {

                        } else {
                            var_r3_22 += 0x20;
                            var_ctr_22 -= 1;
                            if (var_ctr_22 == 0U) {
                                goto block_513;
                            }
                            goto loop_510;
                        }
                    } else {
block_513:
                        var_r7_22 += 4;
                        var_r5_22 += 1;
                        var_r4_22 += 4;
                        goto loop_514;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_22, u8 *, 0xD) == 4) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x12E));
                }
                break;
            case 0x125:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_r0_28 = M2C_FIELD(var_r31, u8 *, 0xF);
                    temp_r3_5 = M2C_FIELD(var_r31, u16 *, 0x10);
                    temp_r4_2 = temp_r26 - temp_r3_5;
                    switch ((s32) temp_r0_28) {     /* switch 5; irregular */
                    case 0:                         /* switch 5 */
                        M2C_FIELD(var_r31, u16 *, 0x10) = (u16) temp_r26;
                        M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                        break;
                    case 1:                         /* switch 5 */
                        if (temp_r4_2 != 0) {
                            var_r0_2 = (s32) ((temp_r25 - temp_r3_5) * 0x64) / temp_r4_2;
                        } else {
                            var_r0_2 = 0;
                        }
                        if (var_r0_2 > 0x28) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x12F));
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                        }
                        break;
                    case 2:                         /* switch 5 */
                        if (temp_r4_2 != 0) {
                            var_r0_3 = (s32) ((temp_r25 - temp_r3_5) * 0x64) / temp_r4_2;
                        } else {
                            var_r0_3 = 0;
                        }
                        if (var_r0_3 > 0x50) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x125));
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                        }
                        break;
                    }
                }
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) && ((u8) M2C_FIELD(var_r31, u8 *, 0xF) != 0xFF) && (var_r28 > 0x28)) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x125));
                    M2C_FIELD(var_r31, u8 *, 0xF) = 0xFFU;
                }
                break;
            case 0x134:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else {
                        ((s32)0);
                        if (var_f1 == lbl_80389068) {
                            if ((void *) M2C_FIELD(temp_r3, void **, 0x100) == NULL) {
                                M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                                var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x134));
                            } else {
                                M2C_FIELD(var_r31, u8 *, 0xD) = 5U;
                            }
                        }
                    }
                }
                break;
            case 0x131:                             /* switch 1 */
                var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                if (var_f1 < lbl_80388FE8) {
                    M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                } else if (var_f1 > lbl_80389014) {
                    temp_r3_6 = M2C_FIELD(temp_r3, void **, 0x100);
                    if ((temp_r3_6 != NULL) && ((u8) M2C_FIELD(temp_r3_6, u8 *, 4) == 7) && ((temp_ret_21 = fn_80126B18(0U, 0x4B0U, var_f1, ((s32)0), ((s32)0)), var_f1 = M2C_BITWISE(f32, temp_ret_21), ((temp_ret_21 == 0) == 0)) || (temp_ret_22 = fn_80126B18(0U, 0x4B1U, var_f1, ((s32)0), ((s32)0)), var_f1 = M2C_BITWISE(f32, temp_ret_22), ((temp_ret_22 == 0) == 0)))) {
                        switch ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x120)) { /* switch 6; irregular */
                        case 2:                     /* switch 6 */
                        case 0:                     /* switch 6 */
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x131));
                            break;
                        case 1:                     /* switch 6 */
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x146));
                            break;
                        }
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x132:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_r3_7 = M2C_FIELD(temp_r3, void **, 0x100);
                    if ((temp_r3_7 != NULL) && ((u8) M2C_FIELD(temp_r3_7, u8 *, 4) == 7)) {
                        var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x132));
                    }
                }
                break;
            case 0x13B:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                    if (var_f1 < lbl_80388FE8) {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else {
                        ((s32)0);
                        if (var_f1 == lbl_80389078) {
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x13B));
                        }
                    }
                }
                break;
            case 0x143:                             /* switch 1 */
                var_r7_23 = (unsigned char *) (lbl_80386118);
                var_r5_23 = 0;
                temp_r6_23 = M2C_FIELD(var_r7_23, u8 *, 0x68);
                var_r4_23 = (void **) (var_r7_23 + 0x40);
loop_575:
                if (var_r5_23 >= (s32) temp_r6_23) {
                    var_r3_23 = (unsigned char *) (NULL);
                } else {
                    temp_r0_29 = M2C_FIELD(var_r7_23, u32 *, 0x58);
                    var_r3_23 = (unsigned char *) (*var_r4_23);
                    var_ctr_23 = temp_r0_29;
                    if (temp_r0_29 > 0U) {
loop_571:
                        if ((s32) M2C_FIELD(var_r3_23, u16 *, 4) == 0x13B) {

                        } else {
                            var_r3_23 += 0x20;
                            var_ctr_23 -= 1;
                            if (var_ctr_23 == 0U) {
                                goto block_574;
                            }
                            goto loop_571;
                        }
                    } else {
block_574:
                        var_r7_23 += 4;
                        var_r5_23 += 1;
                        var_r4_23 += 4;
                        goto loop_575;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_23, u8 *, 0xD) == 5) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x143));
                }
                break;
            case 0x13C:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 3) {
                    temp_ret_23 = fn_80126E1C(0x23);
                    var_f1 = M2C_BITWISE(f32, temp_ret_23);
                    temp_r3_8 = temp_ret_23;
                    temp_r4_3 = M2C_FIELD(var_r31, u8 *, 0xF);
                    switch ((s32) temp_r4_3) {      /* switch 7; irregular */
                    case 0:                         /* switch 7 */
                        if ((temp_r3_8 > 0) && (temp_r3_8 < 0x64)) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x13C));
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                        }
                        break;
                    case 1:                         /* switch 7 */
                        if (temp_r3_8 < 0) {
                            M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (temp_r4_3 - 1);
                        }
                        break;
                    }
                }
                break;
            case 0x14:                              /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    fn_800FCD0C(1);
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x14));
                }
                break;
            case 0xFD:                              /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    temp_ret_24 = fn_80110754(2);
                    var_f1 = M2C_BITWISE(f32, temp_ret_24);
                    if (temp_ret_24 != 0) {
                        var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xFD));
                    } else {
                        M2C_FIELD(var_r31, u8 *, 0xD) = 5U;
                    }
                }
                break;
            case 0xFC:                              /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    temp_ret_25 = fn_801266C8(&sp6C, &sp68, &sp64, &sp60);
                    var_f1 = M2C_BITWISE(f32, temp_ret_25);
                    if (temp_ret_25 != 0) {
                        var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                        if (var_f1 < lbl_80388FE8) {
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        } else if (sp68 != 0) {
                            var_r7_24 = (unsigned char *) (lbl_80386118);
                            var_r5_24 = 0;
                            temp_r6_24 = M2C_FIELD(var_r7_24, u8 *, 0x68);
                            var_r4_24 = (void **) (var_r7_24 + 0x40);
loop_606:
                            if (var_r5_24 >= (s32) temp_r6_24) {
                                var_r3_24 = (unsigned char *) (NULL);
                            } else {
                                temp_r0_30 = M2C_FIELD(var_r7_24, u32 *, 0x58);
                                var_r3_24 = (unsigned char *) (*var_r4_24);
                                var_ctr_24 = temp_r0_30;
                                if (temp_r0_30 > 0U) {
loop_602:
                                    if ((s32) M2C_FIELD(var_r3_24, u16 *, 4) == 0xF5) {

                                    } else {
                                        var_r3_24 += 0x20;
                                        var_ctr_24 -= 1;
                                        if (var_ctr_24 == 0U) {
                                            goto block_605;
                                        }
                                        goto loop_602;
                                    }
                                } else {
block_605:
                                    var_r7_24 += 4;
                                    var_r5_24 += 1;
                                    var_r4_24 += 4;
                                    goto loop_606;
                                }
                            }
                            var_r5_25 = 0;
                            M2C_FIELD(var_r3_24, s8 *, 0xD) = 5;
                            var_r7_25 = (unsigned char *) (lbl_80386118);
                            temp_r6_25 = M2C_FIELD(var_r7_25, u8 *, 0x68);
                            var_r4_25 = (void **) (var_r7_25 + 0x40);
loop_614:
                            if (var_r5_25 >= (s32) temp_r6_25) {
                                var_r3_25 = (unsigned char *) (NULL);
                            } else {
                                temp_r0_31 = M2C_FIELD(var_r7_25, u32 *, 0x58);
                                var_r3_25 = (unsigned char *) (*var_r4_25);
                                var_ctr_25 = temp_r0_31;
                                if (temp_r0_31 > 0U) {
loop_610:
                                    if ((s32) M2C_FIELD(var_r3_25, u16 *, 4) == 0xFC) {

                                    } else {
                                        var_r3_25 += 0x20;
                                        var_ctr_25 -= 1;
                                        if (var_ctr_25 == 0U) {
                                            goto block_613;
                                        }
                                        goto loop_610;
                                    }
                                } else {
block_613:
                                    var_r7_25 += 4;
                                    var_r5_25 += 1;
                                    var_r4_25 += 4;
                                    goto loop_614;
                                }
                            }
                            M2C_FIELD(var_r3_25, s8 *, 0xD) = 5;
                        } else {
                            ((s32)0);
                            if ((var_f1 == lbl_803890C4) && (sp6C <= 2)) {
                                var_f1 = lbl_80388FE4;
                                if ((var_f1 == sp64) && (lbl_80388FE8 == sp60)) {
                                    if (fn_80110754(3) != 0) {
                                        var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xFC));
                                    } else {
                                        if (fn_80015AB8(0U) & 1) {
                                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xF5));
                                        } else {
                                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xFC));
                                        }
                                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                                    }
                                }
                            }
                        }
                    }
                }
                break;
            case 0x139:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) && ((u16) M2C_FIELD(var_r31, u16 *, 0x10) < 2U)) {
                    temp_ret_26 = fn_801266C8(&sp5C, &sp58, &sp54, &sp50);
                    var_f1 = M2C_BITWISE(f32, temp_ret_26);
                    if (temp_ret_26 != 0) {
                        if (sp5C == 3) {
                            if ((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0) {
                                temp_ret_27 = fn_800C25B8(0x139);
                                var_f1 = M2C_BITWISE(f32, temp_ret_27);
                                if (temp_ret_27 < 0) {
                                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xF6));
                                }
                                M2C_FIELD(var_r31, u8 *, 0xF) = 1U;
                                M2C_FIELD(var_r31, u16 *, 0x10) = (u16) (M2C_FIELD(var_r31, u16 *, 0x10) + 1);
                            }
                        } else {
                            M2C_FIELD(var_r31, u8 *, 0xF) = 0U;
                        }
                    }
                }
                break;
            case 0xF7:                              /* switch 1 */
                var_r7_26 = (unsigned char *) (lbl_80386118);
                var_r5_26 = 0;
                var_r8_2 = (void **) (var_r7_26 + 0x40);
                temp_r9 = M2C_FIELD(var_r7_26, u8 *, 0x68);
                var_r4_26 = var_r8_2;
                var_r6 = var_r7_26;
loop_642:
                if (var_r5_26 >= (s32) temp_r9) {
                    var_r3_26 = (unsigned char *) (NULL);
                } else {
                    temp_r0_32 = M2C_FIELD(var_r6, u32 *, 0x58);
                    var_r3_26 = (unsigned char *) (*var_r4_26);
                    var_ctr_26 = temp_r0_32;
                    if (temp_r0_32 > 0U) {
loop_638:
                        if ((s32) M2C_FIELD(var_r3_26, u16 *, 4) == 0x139) {

                        } else {
                            var_r3_26 += 0x20;
                            var_ctr_26 -= 1;
                            if (var_ctr_26 == 0U) {
                                goto block_641;
                            }
                            goto loop_638;
                        }
                    } else {
block_641:
                        var_r6 += 4;
                        var_r5_26 += 1;
                        var_r4_26 += 4;
                        goto loop_642;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_26, u8 *, 0xD) != 4) {
                    var_r4_27 = 0;
loop_651:
                    if (var_r4_27 >= (s32) temp_r9) {
                        var_r3_27 = (unsigned char *) (NULL);
                    } else {
                        temp_r0_33 = M2C_FIELD(var_r7_26, u32 *, 0x58);
                        var_r3_27 = (unsigned char *) (*var_r8_2);
                        var_ctr_27 = temp_r0_33;
                        if (temp_r0_33 > 0U) {
loop_647:
                            if ((s32) M2C_FIELD(var_r3_27, u16 *, 4) == 0xF6) {

                            } else {
                                var_r3_27 += 0x20;
                                var_ctr_27 -= 1;
                                if (var_ctr_27 == 0U) {
                                    goto block_650;
                                }
                                goto loop_647;
                            }
                        } else {
block_650:
                            var_r7_26 += 4;
                            var_r4_27 += 1;
                            var_r8_2 += 4;
                            goto loop_651;
                        }
                    }
                    if ((u8) M2C_FIELD(var_r3_27, u8 *, 0xD) == 4) {
                        goto block_654;
                    }
                } else {
block_654:
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xF7));
                }
                break;
            case 0x138:                             /* switch 1 */
                var_r7_27 = (unsigned char *) (lbl_80386118);
                var_r5_27 = 0;
                temp_r6_26 = M2C_FIELD(var_r7_27, u8 *, 0x68);
                var_r4_28 = (void **) (var_r7_27 + 0x40);
loop_661:
                if (var_r5_27 >= (s32) temp_r6_26) {
                    var_r3_28 = (unsigned char *) (NULL);
                } else {
                    temp_r0_34 = M2C_FIELD(var_r7_27, u32 *, 0x58);
                    var_r3_28 = (unsigned char *) (*var_r4_28);
                    var_ctr_28 = temp_r0_34;
                    if (temp_r0_34 > 0U) {
loop_657:
                        if ((s32) M2C_FIELD(var_r3_28, u16 *, 4) == 0xF7) {

                        } else {
                            var_r3_28 += 0x20;
                            var_ctr_28 -= 1;
                            if (var_ctr_28 == 0U) {
                                goto block_660;
                            }
                            goto loop_657;
                        }
                    } else {
block_660:
                        var_r7_27 += 4;
                        var_r5_27 += 1;
                        var_r4_28 += 4;
                        goto loop_661;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_28, u8 *, 0xD) == 5) {
                    temp_ret_28 = fn_801266C8(&sp4C, &sp48, &sp44, &sp40);
                    var_f1 = M2C_BITWISE(f32, temp_ret_28);
                    if (temp_ret_28 != 0) {
                        if ((u8) M2C_FIELD(var_r31, u8 *, 0xF) == 0) {
                            if (sp4C == 3) {
                                temp_r3_9 = M2C_FIELD(var_r31, u16 *, 0x10);
                                if (temp_r3_9 != 0) {
                                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x138));
                                } else {
                                    M2C_FIELD(var_r31, u16 *, 0x10) = (u16) (temp_r3_9 + 1);
                                }
                                M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                            }
                        } else if (sp4C != 3) {
                            M2C_FIELD(var_r31, u8 *, 0xF) = 0U;
                        }
                    }
                }
                break;
            case 0xFA:                              /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    temp_ret_29 = fn_801266C8(&sp3C, &sp38, &sp34, &sp30);
                    var_f1 = M2C_BITWISE(f32, temp_ret_29);
                    if (temp_ret_29 != 0) {
                        var_f1 = sp34;
                        if ((var_f1 < lbl_80388FE4) && (lbl_80388FE8 != var_f1)) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xFA));
                        }
                    }
                }
                break;
            case 0xF8:                              /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    temp_ret_30 = fn_801266C8(&sp2C, &sp28, &sp24, &sp20);
                    var_f1 = M2C_BITWISE(f32, temp_ret_30);
                    if (temp_ret_30 != 0) {
                        if (sp28 != 0) {
                            M2C_FIELD(var_r31, u8 *, 0xF) = 1U;
                        } else if ((u8) M2C_FIELD(var_r31, u8 *, 0xF) != 0) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xF8));
                            M2C_FIELD(var_r31, u8 *, 0xF) = 0U;
                        }
                    }
                }
                break;
            case 0xF9:                              /* switch 1 */
                var_r7_28 = (unsigned char *) (lbl_80386118);
                var_r5_28 = 0;
                temp_r6_27 = M2C_FIELD(var_r7_28, u8 *, 0x68);
                var_r4_29 = (void **) (var_r7_28 + 0x40);
loop_690:
                if (var_r5_28 >= (s32) temp_r6_27) {
                    var_r3_29 = (unsigned char *) (NULL);
                } else {
                    temp_r0_35 = M2C_FIELD(var_r7_28, u32 *, 0x58);
                    var_r3_29 = (unsigned char *) (*var_r4_29);
                    var_ctr_29 = temp_r0_35;
                    if (temp_r0_35 > 0U) {
loop_686:
                        if ((s32) M2C_FIELD(var_r3_29, u16 *, 4) == 0xF8) {

                        } else {
                            var_r3_29 += 0x20;
                            var_ctr_29 -= 1;
                            if (var_ctr_29 == 0U) {
                                goto block_689;
                            }
                            goto loop_686;
                        }
                    } else {
block_689:
                        var_r7_28 += 4;
                        var_r5_28 += 1;
                        var_r4_29 += 4;
                        goto loop_690;
                    }
                }
                if ((u8) M2C_FIELD(var_r3_29, u8 *, 0xD) == 5) {
                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xF9));
                }
                break;
            case 0xF4:                              /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    if ((u8) M2C_FIELD(var_r31, u8 *, 0xF) != 0) {
                        var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                        if (var_f1 < lbl_80388FE8) {
                            var_r22_2 = fn_80015AB8(0U) % 5;
                            if (var_r22_2 == (s32) M2C_FIELD(var_r31, u16 *, 0x10)) {
                                var_r22_2 = (var_r22_2 + 1) % 5;
                            }
                            switch (var_r22_2) {    /* switch 8; irregular */
                            default:                /* switch 8 */
                                var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xF4));
                                break;
                            case 1:                 /* switch 8 */
                                var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x100));
                                break;
                            case 2:                 /* switch 8 */
                                var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x101));
                                break;
                            case 3:                 /* switch 8 */
                                var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x102));
                                break;
                            case 4:                 /* switch 8 */
                                var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xA1));
                                break;
                            }
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            M2C_FIELD(var_r31, u16 *, 0x10) = (u16) var_r22_2;
                        } else if (var_f1 > lbl_80389078) {
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                        }
                    } else {
                        var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                        if (var_f1 < lbl_80388FE8) {
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        } else {
                            ((s32)0);
                            if (var_f1 == lbl_80389074) {
                                M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                                M2C_FIELD(var_r31, u8 *, 0xF) = 1U;
                            }
                        }
                    }
                }
                break;
            case 0x103:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    if ((void *) M2C_FIELD(temp_r3, void **, 0x100) == NULL) {
                        var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                        if (var_f1 < lbl_80388FE8) {
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        } else if (var_f1 > lbl_80389074) {
                            var_f1 = M2C_BITWISE(f32, fn_800C25B8(0x103));
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                        }
                    } else {
                        M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0xFE:                              /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 4) {
                    temp_ret_31 = fn_801266C8(&sp1C, &sp18, &sp14, &sp10);
                    var_f1 = M2C_BITWISE(f32, temp_ret_31);
                    if (temp_ret_31 != 0) {
                        temp_r0_36 = M2C_FIELD(var_r31, u8 *, 0xF);
                        switch ((s32) temp_r0_36) { /* switch 9; irregular */
                        case 0:                     /* switch 9 */
                            var_f1 = sp14;
                            if ((var_f1 < lbl_803890EC) && (lbl_80388FE8 != var_f1)) {
                                temp_ret_32 = fn_800C25B8(0x13A);
                                var_f1 = M2C_BITWISE(f32, temp_ret_32);
                                if (temp_ret_32 < 0) {
                                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xFB));
                                }
                                M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                            }
                            break;
                        case 1:                     /* switch 9 */
                            var_f1 = sp14;
                            if ((var_f1 < lbl_80388FE0) && (lbl_80388FE8 != var_f1)) {
                                temp_ret_33 = fn_800C25B8(0x13A);
                                var_f1 = M2C_BITWISE(f32, temp_ret_33);
                                if (temp_ret_33 < 0) {
                                    var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xFB));
                                }
                                M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                            }
                            break;
                        case 2:                     /* switch 9 */
                            var_f1 = sp14;
                            if ((var_f1 < lbl_803890F0) && (lbl_80388FE8 != var_f1)) {
                                var_f1 = M2C_BITWISE(f32, fn_800C25B8(0xFE));
                                M2C_FIELD(var_r31, u8 *, 0xF) = (u8) (M2C_FIELD(var_r31, u8 *, 0xF) + 1);
                            }
                            break;
                        }
                    }
                }
                break;
            }
        }
        var_r24 += 1;
        var_r31 += 0x20;
        goto loop_748;
    }
    return 0;
}
