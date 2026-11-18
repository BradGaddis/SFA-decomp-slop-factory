#include "types.h"

__declspec(section ".data") extern u8 lbl_8021CA30;
__declspec(section ".data") extern M2C_UNK lbl_802986F0;
__declspec(section ".data") extern M2C_UNK lbl_80298858;
__declspec(section ".data") extern M2C_UNK lbl_80298958;
extern f32 lbl_80385AAC;
extern f64 lbl_80385AB8;
extern const f64 lbl_8038B0D0;

f64 fn_801F2A4C(u8 *arg0, s32 arg1) {
    u16 sp1C8;
    s32 sp1C4;
    s32 sp1C0;
    s32 sp1BC;
    s32 sp1B8;
    s32 sp1B4;
    s32 sp1B0;
    s32 sp1AC;
    s32 sp1A8;
    u8 sp1A5;
    u8 sp1A4;
    s32 sp1A0;
    u8 sp179;
    s8 sp178;
    s16 sp176;
    s8 sp174;
    u16 sp170;
    s32 sp16C;
    s32 sp168;
    s32 sp164;
    s32 sp160;
    s32 sp15C;
    s32 sp158;
    s32 sp154;
    s32 sp150;
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u8 sp14C;                                       /* compiler-managed */
    s16 sp148;                                      /* compiler-managed */
    s16 sp11C;
    M2C_UNK spF0;
    M2C_UNK spC4;
    s16 sp98;
    M2C_UNK sp6C;
    M2C_UNK sp40;
    s32 sp3C;
    s32 sp38;
    f64 sp30;
    f64 sp28;                                       /* compiler-managed */
    f64 sp20;                                       /* compiler-managed */
    f64 sp18;
    f64 sp10;
    f64 sp8;
    M2C_UNK *var_r4_12;
    M2C_UNK *var_r4_16;
    M2C_UNK *var_r5_5;
    M2C_UNK *var_r5_7;
    f64 temp_f0;
    f64 temp_f0_2;
    f64 temp_f0_3;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 var_f1;
    s16 *var_r4_14;
    s16 *var_r5_3;
    s16 *var_r5_4;
    s16 var_ctr_5;
    s16 var_r31_2;
    s16 var_r4_4;
    s32 *var_r4_10;
    s32 *var_r4_6;
    s32 *var_r4_8;
    s32 *var_r5_6;
    s32 temp_r0_3;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r31;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_8;
    s32 temp_r4_3;
    s32 temp_r4_6;
    s32 var_ctr;
    s32 var_ctr_11;
    s32 var_ctr_13;
    s32 var_ctr_15;
    s32 var_ctr_17;
    s32 var_ctr_7;
    s32 var_ctr_9;
    s32 var_r0;
    s32 var_r0_11;
    s32 var_r0_12;
    s32 var_r0_14;
    s32 var_r0_2;
    s32 var_r0_4;
    s32 var_r0_6;
    s32 var_r0_7;
    s32 var_r0_9;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_5;
    s32 var_r3_6;
    s32 var_r3_7;
    s32 var_r6_2;
    s32 var_r8;
    s32 var_r9;
    s32 var_r9_2;
    s8 *var_r5_2;
    s8 var_r5;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_r4_3;
    u8 *temp_r0_4;
    u8 *var_r31;
    u8 *var_r3;
    u8 *var_r4_5;
    u8 *var_r6_3;
    u8 *var_r7;
    u8 *var_r8_2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r3_6;
    u8 temp_r3_7;
    u8 temp_r4_4;
    u8 temp_r4_5;
    u8 temp_r6;
    u8 temp_r7;
    u8 temp_r7_2;
    u8 temp_r7_3;
    u8 temp_r7_4;
    u8 temp_r7_5;
    u8 temp_r7_6;
    u8 temp_r8;
    u8 temp_r8_2;
    u8 temp_r8_3;
    u8 temp_r8_4;
    u8 temp_r8_5;
    u8 temp_r8_6;
    u8 var_ctr_10;
    u8 var_ctr_12;
    u8 var_ctr_14;
    u8 var_ctr_16;
    u8 var_ctr_6;
    u8 var_ctr_8;
    u8 var_r0_10;
    u8 var_r0_13;
    u8 var_r0_15;
    u8 var_r0_3;
    u8 var_r0_5;
    u8 var_r0_8;
    u8 var_r4;
    u8 var_r4_2;
    u8 var_r6;
    u8 *var_r4_11;
    u8 *var_r4_13;
    u8 *var_r4_15;
    u8 *var_r4_17;
    u8 *var_r4_7;
    u8 *var_r4_9;

    if ((u8) M2C_FIELD(arg0, u8 *, 4) == 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0) == 0) {

        }
        return copysign((s32) arg0, arg1);
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 5);
    switch ((s32) temp_r0) {                        /* switch 1; irregular */
    case 0x30:                                      /* switch 1 */
        if ((s8) M2C_FIELD(arg0, u8 *, 0) == 0) {

        }
        return copysign((s32) arg0, arg1);
    case 0x49:                                      /* switch 1 */
        if ((s8) M2C_FIELD(arg0, u8 *, 0) == 0) {

        }
        return copysign((s32) &lbl_80385AAC, arg1);
    case 0x4E:                                      /* switch 1 */
        sp3C = 0;
        sp38 = 0x7FF00000;
        if ((s8) M2C_FIELD(arg0, u8 *, 0) != 0) {
            sp3C = 0;
            sp38 = 0x7FF00000 | 0x80000000;
        }
        temp_r0_2 = M2C_FIELD(arg0, u8 *, 4);
        if (temp_r0_2 == 1) {
            sp38 |= 0x80000;
        } else {
            var_r6 = temp_r0_2;
            var_r7 = &unksp39;
            var_r8 = 0;
            var_r9 = 1;
            if ((s32) temp_r0_2 > 0xE) {
                var_r6 = 0xE;
            }
            var_r10 = 1;
            var_ctr = var_r6 - 1;
            if ((s32) var_r6 > 1) {
                do {
                    temp_r6 = *(arg0 + (var_r10 + 5));
                    if (*((u8 *)&lbl_80298858 + temp_r6) & 0x10) {
                        var_r4 = temp_r6 - 0x30;
                    } else {
                        if ((s32) temp_r6 == -1) {
                            var_r4_2 = -1U;
                        } else {
                            var_r4_2 = *((u8 *)&lbl_80298958 + temp_r6);
                        }
                        var_r4 = var_r4_2 - 0x57;
                    }
                    if (var_r4 != 0) {
                        var_r8 = 1;
                    }
                    if (var_r9 != 0) {
                        *var_r7 |= var_r4;
                        var_r7 += 1;
                    } else {
                        *var_r7 = (var_r4 * 0x10) & 0xF0;
                    }
                    var_r10 += 1;
                    var_r9 = var_r9 == 0;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
            if (var_r8 == 0) {
                sp38 |= 0x80000;
            }
        }
        return (*( f64 *)(void *)&(sp38));
    default:                                        /* switch 1 */
        temp_r0_3 = (s32) M2C_FIELD(arg0, u8 *, 4);
        var_r31 = &sp1A5;
        sp1A4 = temp_r0_3;
        temp_r0_4 = &(&sp1A5)[temp_r0_3];
        var_r10_2 = M2C_FIELD(arg0, s32 *, 0x10);
        var_r9_2 = M2C_FIELD(arg0, s32 *, 0x14);
        var_r4_3 = temp_r0_4 - &sp1A5;
        var_r6_2 = M2C_FIELD(arg0, s32 *, 0x20);
        sp1A0 = (s32) M2C_FIELD(arg0, u8 *, 0);
        sp1A8 = M2C_FIELD(arg0, s32 *, 8);
        sp1AC = M2C_FIELD(arg0, s32 *, 0xC);
        sp1B0 = var_r10_2;
        sp1B4 = var_r9_2;
        sp1B8 = M2C_FIELD(arg0, s32 *, 0x18);
        sp1BC = M2C_FIELD(arg0, s32 *, 0x1C);
        sp1C0 = var_r6_2;
        sp1C4 = M2C_FIELD(arg0, s32 *, 0x24);
        sp1C8 = M2C_FIELD(arg0, u16 *, 0x28);
        if (&sp1A5 < temp_r0_4) {
            temp_r3 = var_r4_3 >> 3U;
            var_ctr_2 = temp_r3;
            if (temp_r3 != 0) {
                do {
                    M2C_FIELD(var_r31, u8 *, 0) -= 0x30;
                    M2C_FIELD(var_r31, u8 *, 1) = (u8) (M2C_FIELD(var_r31, u8 *, 1) - 0x30);
                    M2C_FIELD(var_r31, u8 *, 2) = (u8) (M2C_FIELD(var_r31, u8 *, 2) - 0x30);
                    M2C_FIELD(var_r31, u8 *, 3) = (u8) (M2C_FIELD(var_r31, u8 *, 3) - 0x30);
                    M2C_FIELD(var_r31, u8 *, 4) = (u8) (M2C_FIELD(var_r31, u8 *, 4) - 0x30);
                    M2C_FIELD(var_r31, u8 *, 5) = (u8) (M2C_FIELD(var_r31, u8 *, 5) - 0x30);
                    M2C_FIELD(var_r31, u8 *, 6) = (u8) (M2C_FIELD(var_r31, u8 *, 6) - 0x30);
                    M2C_FIELD(var_r31, u8 *, 7) = (u8) (M2C_FIELD(var_r31, u8 *, 7) - 0x30);
                    var_r31 += 8;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
                var_r4_3 &= 7;
                if (var_r4_3 != 0) {
                    goto block_45;
                }
            } else {
block_45:
                var_ctr_3 = var_r4_3;
                do {
                    *var_r31 -= 0x30;
                    var_r31 += 1;
                    var_ctr_3 -= 1;
                } while (var_ctr_3 != 0);
            }
        }
        var_r8_2 = &sp1A5 + 1;
        var_r4_4 = (sp1A4 + unksp1A2) - 1;
        unksp1A2 = var_r4_4;
        var_r31_2 = var_r4_4;
        sp30 = (f64) sp1A5;
loop_59:
        if (var_r8_2 < temp_r0_4) {
            temp_r4 = temp_r0_4 - var_r8_2;
            var_r9_2 = 0;
            temp_r4_2 = temp_r4 >> 0x1FU;
            temp_r3_2 = (temp_r4 << 0x1D) - temp_r4_2;
            var_r10_2 = ((temp_r3_2 << 3) | (temp_r3_2 >> 0x1DU)) + temp_r4_2;
            if (var_r10_2 == 0) {
                var_r10_2 = 8;
            }
            var_r4_4 = (s16) var_r10_2;
            if (var_r10_2 > 0) {
                temp_r3_3 = (u32) var_r10_2 >> 3U;
                var_ctr_4 = temp_r3_3;
                if (temp_r3_3 != 0) {
                    do {
                        var_r6_2 = (s32) M2C_FIELD(var_r8_2, u8 *, 7);
                        temp_r3_4 = (M2C_FIELD(var_r8_2, u8 *, 6) + ((M2C_FIELD(var_r8_2, u8 *, 5) + ((M2C_FIELD(var_r8_2, u8 *, 4) + ((M2C_FIELD(var_r8_2, u8 *, 3) + ((M2C_FIELD(var_r8_2, u8 *, 2) + ((M2C_FIELD(var_r8_2, u8 *, 1) + ((M2C_FIELD(var_r8_2, u8 *, 0) + (var_r9_2 * 0xA)) * 0xA)) * 0xA)) * 0xA)) * 0xA)) * 0xA)) * 0xA)) * 0xA;
                        var_r8_2 += 8;
                        var_r9_2 = var_r6_2 + temp_r3_4;
                        var_ctr_4 -= 1;
                    } while (var_ctr_4 != 0);
                    var_r4_4 &= 7;
                    if (var_r4_4 != 0) {
                        goto block_54;
                    }
                } else {
block_54:
                    var_ctr_5 = var_r4_4;
                    do {
                        var_r6_2 = (s32) *var_r8_2;
                        var_r8_2 += 1;
                        var_r9_2 = var_r6_2 + (var_r9_2 * 0xA);
                        var_ctr_5 -= 1;
                    } while (var_ctr_5 != 0);
                }
            }
            temp_f1 = sp30 * M2C_FIELD(((u8 *)&lbl_802986F0 + (var_r10_2 * 8)), f64 *, -8);
            temp_f0 = temp_f1 + (f64) var_r9_2;
            if (((u32) var_r9_2 == 0U) || ((f32) temp_f1 != (f32) temp_f0)) {
                sp30 = temp_f0;
                var_r31_2 -= var_r10_2;
                goto loop_59;
            }
        }
        if (var_r31_2 < 0) {
            fn_801FFD40(-var_r31_2 ^ 0x80000000, (s32) var_r4_4, (s32) &lbl_802986F0, var_r6_2, 0x43300000, (s32) var_r8_2, var_r9_2, var_r10_2);
            var_f1 = sp30 / M2C_ERROR(/* Read from unset register $f1 */);
        } else {
            fn_801FFD40(var_r31_2 ^ 0x80000000, (s32) var_r4_4, (s32) &lbl_802986F0, var_r6_2, 0x43300000, (s32) var_r8_2, var_r9_2, var_r10_2);
            var_f1 = sp30 * M2C_ERROR(/* Read from unset register $f1 */);
        }
        sp30 = var_f1;
        __m2c_bw1 = (fn_801FF870((u32) var_r31_2, (f32) var_f1));
        temp_f1_2 = (*( f64 *)(void *)&__m2c_bw1);
        sp18 = temp_f1_2;
        temp_r4_3 = (*( s32 *)(void *)&(sp18));
        sp30 = temp_f1_2;
        temp_r3_5 = temp_r4_3 & 0x7FF00000;
        switch (temp_r3_5) {                        /* switch 2; irregular */
        case 0x7FF00000:                            /* switch 2 */
            if ((temp_r4_3 & 0xFFFFF) || (unksp1C != 0)) {
                var_r0 = 1;
            } else {
                var_r0 = 2;
            }
            break;
        case 0x0:                                   /* switch 2 */
            if ((temp_r4_3 & 0xFFFFF) || (unksp1C != 0)) {
                var_r0 = 5;
            } else {
                var_r0 = 3;
            }
            break;
        default:                                    /* switch 2 */
            var_r0 = 4;
            break;
        }
        if (var_r0 == 2) {
            var_r5 = 0;
            sp174 = 0;
            var_r6_3 = &lbl_8021CA30;
            sp176 = 0x134;
loop_79:
            if ((var_r5 < 0x24) && ((s8) *var_r6_3 != 0)) {
                temp_r4_4 = *var_r6_3;
                temp_r0_5 = var_r5 + 5;
                var_r6_3 += 1;
                var_r5 += 1;
                (&sp174)[temp_r0_5] = temp_r4_4 - 0x30;
                goto loop_79;
            }
            temp_r3_6 = *var_r6_3;
            sp178 = var_r5;
            switch ((s8) temp_r3_6) {               /* switch 3; irregular */
            case 0:                                 /* switch 3 */
                break;
            case 5:                                 /* switch 3 */
                var_r3 = var_r6_3 + 1;
loop_87:
                temp_r4_5 = *var_r3;
                if ((s8) temp_r4_5 == 0) {
                    if ((u8) (&sp178)[var_r5] & 1) {
                        goto block_89;
                    }
                } else {
                    if ((s8) temp_r4_5 == 0x30) {
                        var_r3 += 1;
                        goto loop_87;
                    }
                default:                            /* switch 3 */
block_89:
                    var_r4_5 = &M2C_FIELD(&(&sp179)[(u8) sp178], u8 *, -1);
loop_90:
                    temp_r3_7 = *var_r4_5;
                    if (temp_r3_7 < 9U) {
                        *var_r4_5 = temp_r3_7 + 1;
                    } else if (var_r4_5 == &sp179) {
                        *var_r4_5 = 1;
                        sp176 += 1;
                    } else {
                        *var_r4_5 = 0;
                        var_r4_5 -= 1;
                        goto loop_90;
                    }
                }
                break;
            }
            if (sp179 == 0) {
                if (sp1A5 != 0) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 0;
                }
            } else if (sp1A5 == 0) {
                var_r0_2 = 0;
            } else if (sp176 == unksp1A2) {
                var_r0_3 = (u8) sp178;
                if ((s32) (u8) sp178 > (s32) sp1A4) {
                    var_r0_3 = sp1A4;
                }
                var_r4_6 = &sp1A0;
                var_r5_2 = &sp174;
                var_r3_2 = 0;
                var_ctr_6 = var_r0_3;
                if ((s32) var_r0_3 > 0) {
loop_105:
                    temp_r7 = M2C_FIELD(var_r5_2, u8 *, 5);
                    temp_r8 = M2C_FIELD(var_r4_6, u8 *, 5);
                    if (temp_r7 < temp_r8) {
                        var_r0_2 = 1;
                    } else if (temp_r8 < temp_r7) {
                        var_r0_2 = 0;
                    } else {
                        var_r4_6 += 1;
                        var_r5_2 += 1;
                        var_r3_2 += 1;
                        var_ctr_6 -= 1;
                        if (var_ctr_6 == 0) {
                            goto block_110;
                        }
                        goto loop_105;
                    }
                } else {
block_110:
                    if (((s32) var_r0_3 == (s32) (u8) sp178) && (var_r4_7 = &sp1A0 + var_r3_2, var_ctr_7 = sp1A4 - var_r3_2, ((var_r3_2 < (s32) sp1A4) != 0))) {
loop_112:
                        if ((u8) M2C_FIELD(var_r4_7, u8 *, 5) != 0) {
                            var_r0_2 = 1;
                        } else {
                            var_r4_7 += 1;
                            var_ctr_7 -= 1;
                            if (var_ctr_7 == 0) {
                                goto block_115;
                            }
                            goto loop_112;
                        }
                    } else {
block_115:
                        var_r0_2 = 0;
                    }
                }
            } else {
                var_r0_2 = sp176 < unksp1A2;
            }
            if (var_r0_2 == 0) {
                sp30 = lbl_80385AB8;
                goto block_119;
            }
        } else {
block_119:
            fn_801F3C70((u32) &sp148, (f32) sp30);
            if (__equals_dec(&sp148, &sp1A0) == 0) {
                if (sp14D == 0) {
                    if (sp1A5 != 0) {
                        var_r0_4 = 1;
                    } else {
                        var_r0_4 = 0;
                    }
                } else if (sp1A5 == 0) {
                    var_r0_4 = 0;
                } else if (sp14A == unksp1A2) {
                    var_r0_5 = sp14C;
                    if ((s32) sp14C > (s32) sp1A4) {
                        var_r0_5 = sp1A4;
                    }
                    var_r4_8 = &sp1A0;
                    var_r5_3 = &sp148;
                    var_r3_3 = 0;
                    var_ctr_8 = var_r0_5;
                    if ((s32) var_r0_5 > 0) {
loop_130:
                        temp_r7_2 = M2C_FIELD(var_r5_3, u8 *, 5);
                        temp_r8_2 = M2C_FIELD(var_r4_8, u8 *, 5);
                        if (temp_r7_2 < temp_r8_2) {
                            var_r0_4 = 1;
                        } else if (temp_r8_2 < temp_r7_2) {
                            var_r0_4 = 0;
                        } else {
                            var_r4_8 += 1;
                            var_r5_3 += 1;
                            var_r3_3 += 1;
                            var_ctr_8 -= 1;
                            if (var_ctr_8 == 0) {
                                goto block_135;
                            }
                            goto loop_130;
                        }
                    } else {
block_135:
                        if (((s32) var_r0_5 == (s32) sp14C) && (var_r4_9 = &sp1A0 + var_r3_3, var_ctr_9 = sp1A4 - var_r3_3, ((var_r3_3 < (s32) sp1A4) != 0))) {
loop_137:
                            if ((u8) M2C_FIELD(var_r4_9, u8 *, 5) != 0) {
                                var_r0_4 = 1;
                            } else {
                                var_r4_9 += 1;
                                var_ctr_9 -= 1;
                                if (var_ctr_9 == 0) {
                                    goto block_140;
                                }
                                goto loop_137;
                            }
                        } else {
block_140:
                            var_r0_4 = 0;
                        }
                    }
                } else {
                    var_r0_4 = sp14A < unksp1A2;
                }
                if (var_r0_4 != 0) {
                    sp28 = sp30;
                    unksp2C += 1;
                    sp28 = (*( s32 *)(void *)&(sp28)) + M2C_CARRY;
                    temp_f1_3 = (*( f64 *)(void *)&(sp28));
                    sp10 = temp_f1_3;
                    temp_r4_6 = (*( s32 *)(void *)&(sp10));
                    temp_r3_8 = temp_r4_6 & 0x7FF00000;
                    switch (temp_r3_8) {            /* switch 4; irregular */
                    case 0x7FF00000:                /* switch 4 */
                        if ((temp_r4_6 & 0xFFFFF) || (unksp14 != 0)) {
                            var_r0_6 = 1;
                        } else {
                            var_r0_6 = 2;
                        }
                        break;
                    case 0x0:                       /* switch 4 */
                        if ((temp_r4_6 & 0xFFFFF) || (unksp14 != 0)) {
                            var_r0_6 = 5;
                        } else {
                            var_r0_6 = 3;
                        }
                        break;
                    default:                        /* switch 4 */
                        var_r0_6 = 4;
                        break;
                    }
                    if (var_r0_6 == 2) {
                        sp30 = temp_f1_3;
                    } else {
                        fn_801F3C70((u32) &sp11C, (f32) temp_f1_3);
loop_175:
                        if (sp121 == 0) {
                            if (sp1A5 != 0) {
                                var_r0_7 = 1;
                            } else {
                                var_r0_7 = 0;
                            }
                        } else if (sp1A5 == 0) {
                            var_r0_7 = 0;
                        } else if (sp11E == unksp1A2) {
                            var_r0_8 = sp120;
                            if ((s32) sp120 > (s32) sp1A4) {
                                var_r0_8 = sp1A4;
                            }
                            var_r4_10 = &sp1A0;
                            var_r5_4 = &sp11C;
                            var_r3_4 = 0;
                            var_ctr_10 = var_r0_8;
                            if ((s32) var_r0_8 > 0) {
loop_185:
                                temp_r7_3 = M2C_FIELD(var_r5_4, u8 *, 5);
                                temp_r8_3 = M2C_FIELD(var_r4_10, u8 *, 5);
                                if (temp_r7_3 < temp_r8_3) {
                                    var_r0_7 = 1;
                                } else if (temp_r8_3 < temp_r7_3) {
                                    var_r0_7 = 0;
                                } else {
                                    var_r4_10 += 1;
                                    var_r5_4 += 1;
                                    var_r3_4 += 1;
                                    var_ctr_10 -= 1;
                                    if (var_ctr_10 == 0) {
                                        goto block_190;
                                    }
                                    goto loop_185;
                                }
                            } else {
block_190:
                                if (((s32) var_r0_8 == (s32) sp120) && (var_r4_11 = &sp1A0 + var_r3_4, var_ctr_11 = sp1A4 - var_r3_4, ((var_r3_4 < (s32) sp1A4) != 0))) {
loop_192:
                                    if ((u8) M2C_FIELD(var_r4_11, u8 *, 5) != 0) {
                                        var_r0_7 = 1;
                                    } else {
                                        var_r4_11 += 1;
                                        var_ctr_11 -= 1;
                                        if (var_ctr_11 == 0) {
                                            goto block_195;
                                        }
                                        goto loop_192;
                                    }
                                } else {
block_195:
                                    var_r0_7 = 0;
                                }
                            }
                        } else {
                            var_r0_7 = sp11E < unksp1A2;
                        }
                        if (var_r0_7 == 0) {
                            fn_801F4024(&spF0, &sp1A0, &sp148);
                            fn_801F4024(&spC4, &sp11C, &sp1A0);
                            if (__equals_dec(&spF0, &spC4) != 0) {
                                if ((((unksp34 & 1) ^ 0) | (((*( s32 *)(void *)&(sp30)) & 0) ^ 0)) != 0) {
                                    sp30 = (*( f64 *)(void *)&(sp28));
                                }
                            } else {
                                if (spF5 == 0) {
                                    if (spC9 != 0) {
                                        var_r0_9 = 1;
                                    } else {
                                        var_r0_9 = 0;
                                    }
                                } else if (spC9 == 0) {
                                    var_r0_9 = 0;
                                } else if (spF2 == spC6) {
                                    var_r0_10 = spF4;
                                    if ((s32) spF4 > (s32) spC8) {
                                        var_r0_10 = spC8;
                                    }
                                    var_r4_12 = &spC4;
                                    var_r5_5 = &spF0;
                                    var_r3_5 = 0;
                                    var_ctr_12 = var_r0_10;
                                    if ((s32) var_r0_10 > 0) {
loop_211:
                                        temp_r7_4 = M2C_FIELD(var_r5_5, u8 *, 5);
                                        temp_r8_4 = M2C_FIELD(var_r4_12, u8 *, 5);
                                        if (temp_r7_4 < temp_r8_4) {
                                            var_r0_9 = 1;
                                        } else if (temp_r8_4 < temp_r7_4) {
                                            var_r0_9 = 0;
                                        } else {
                                            var_r4_12 += 1;
                                            var_r5_5 += 1;
                                            var_r3_5 += 1;
                                            var_ctr_12 -= 1;
                                            if (var_ctr_12 == 0) {
                                                goto block_216;
                                            }
                                            goto loop_211;
                                        }
                                    } else {
block_216:
                                        if (((s32) var_r0_10 == (s32) spF4) && (var_r4_13 = &spC4 + var_r3_5, var_ctr_13 = spC8 - var_r3_5, ((var_r3_5 < (s32) spC8) != 0))) {
loop_218:
                                            if ((u8) M2C_FIELD(var_r4_13, u8 *, 5) != 0) {
                                                var_r0_9 = 1;
                                            } else {
                                                var_r4_13 += 1;
                                                var_ctr_13 -= 1;
                                                if (var_ctr_13 == 0) {
                                                    goto block_221;
                                                }
                                                goto loop_218;
                                            }
                                        } else {
block_221:
                                            var_r0_9 = 0;
                                        }
                                    }
                                } else {
                                    var_r0_9 = spF2 < spC6;
                                }
                                if (var_r0_9 == 0) {
                                    sp30 = (*( f64 *)(void *)&(sp28));
                                }
                            }
                        } else {
                            temp_f0_2 = (*( f64 *)(void *)&(sp28));
                            unksp2C += 1;
                            sp28 += M2C_CARRY;
                            temp_f1_4 = (*( f64 *)(void *)&(sp28));
                            sp8 = temp_f1_4;
                            temp_r31 = (*( s32 *)(void *)&(sp8));
                            temp_r0_6 = temp_r31 & 0x7FF00000;
                            sp148 = (s32) sp11C;
                            sp14C = (s32) sp120;
                            sp150 = sp124;
                            sp154 = sp128;
                            sp158 = sp12C;
                            sp15C = sp130;
                            sp160 = sp134;
                            sp164 = sp138;
                            sp168 = sp13C;
                            sp16C = sp140;
                            sp170 = sp144;
                            sp30 = temp_f0_2;
                            switch (temp_r0_6) {    /* switch 5; irregular */
                            case 0x7FF00000:        /* switch 5 */
                                if ((temp_r31 & 0xFFFFF) || (unkspC != 0)) {
                                    var_r0_11 = 1;
                                } else {
                                    var_r0_11 = 2;
                                }
                                break;
                            case 0x0:               /* switch 5 */
                                if ((temp_r31 & 0xFFFFF) || (unkspC != 0)) {
                                    var_r0_11 = 5;
                                } else {
                                    var_r0_11 = 3;
                                }
                                break;
                            default:                /* switch 5 */
                                var_r0_11 = 4;
                                break;
                            }
                            if (var_r0_11 == 2) {
                                sp30 = temp_f1_4;
                            } else {
                                fn_801F3C70((u32) &sp11C, (f32) temp_f1_4);
                                goto loop_175;
                            }
                        }
                    }
                } else {
                    sp20 = sp30;
                    unksp24 -= 1;
                    sp20 = (*( s32 *)(void *)&(sp20)) - 1 + M2C_CARRY;
                    fn_801F3C70((u32) &sp98, (f32) (*( f64 *)(void *)&(sp20)));
loop_227:
                    if (sp1A5 == 0) {
                        if (sp9D != 0) {
                            var_r0_12 = 1;
                        } else {
                            var_r0_12 = 0;
                        }
                    } else if (sp9D == 0) {
                        var_r0_12 = 0;
                    } else if (unksp1A2 == sp9A) {
                        var_r0_13 = sp1A4;
                        if ((s32) sp1A4 > (s32) sp9C) {
                            var_r0_13 = sp9C;
                        }
                        var_r4_14 = &sp98;
                        var_r5_6 = &sp1A0;
                        var_r3_6 = 0;
                        var_ctr_14 = var_r0_13;
                        if ((s32) var_r0_13 > 0) {
loop_237:
                            temp_r7_5 = M2C_FIELD(var_r5_6, u8 *, 5);
                            temp_r8_5 = M2C_FIELD(var_r4_14, u8 *, 5);
                            if (temp_r7_5 < temp_r8_5) {
                                var_r0_12 = 1;
                            } else if (temp_r8_5 < temp_r7_5) {
                                var_r0_12 = 0;
                            } else {
                                var_r4_14 += 1;
                                var_r5_6 += 1;
                                var_r3_6 += 1;
                                var_ctr_14 -= 1;
                                if (var_ctr_14 == 0) {
                                    goto block_242;
                                }
                                goto loop_237;
                            }
                        } else {
block_242:
                            if (((s32) var_r0_13 == (s32) sp1A4) && (var_r4_15 = &sp98 + var_r3_6, var_ctr_15 = sp9C - var_r3_6, ((var_r3_6 < (s32) sp9C) != 0))) {
loop_244:
                                if ((u8) M2C_FIELD(var_r4_15, u8 *, 5) != 0) {
                                    var_r0_12 = 1;
                                } else {
                                    var_r4_15 += 1;
                                    var_ctr_15 -= 1;
                                    if (var_ctr_15 == 0) {
                                        goto block_247;
                                    }
                                    goto loop_244;
                                }
                            } else {
block_247:
                                var_r0_12 = 0;
                            }
                        }
                    } else {
                        var_r0_12 = unksp1A2 < sp9A;
                    }
                    if (var_r0_12 != 0) {
                        temp_f0_3 = (*( f64 *)(void *)&(sp20));
                        unksp24 -= 1;
                        sp20 = sp20 - 1 + M2C_CARRY;
                        sp148 = (s32) sp98;
                        sp14C = (s32) sp9C;
                        sp150 = spA0;
                        sp154 = spA4;
                        sp158 = spA8;
                        sp15C = spAC;
                        sp160 = spB0;
                        sp164 = spB4;
                        sp168 = spB8;
                        sp16C = spBC;
                        sp170 = spC0;
                        sp30 = temp_f0_3;
                        fn_801F3C70((u32) &sp98, (f32) (*( f64 *)(void *)&(sp20)));
                        goto loop_227;
                    }
                    fn_801F4024(&sp6C, &sp1A0, &sp98);
                    fn_801F4024(&sp40, &sp148, &sp1A0);
                    if (__equals_dec(&sp6C, &sp40) != 0) {
                        if ((((unksp34 & 1) ^ 0) | (((*( s32 *)(void *)&(sp30)) & 0) ^ 0)) != 0) {
                            sp30 = (*( f64 *)(void *)&(sp20));
                        }
                    } else {
                        if (sp71 == 0) {
                            if (sp45 != 0) {
                                var_r0_14 = 1;
                            } else {
                                var_r0_14 = 0;
                            }
                        } else if (sp45 == 0) {
                            var_r0_14 = 0;
                        } else if (sp6E == sp42) {
                            var_r0_15 = sp70;
                            if ((s32) sp70 > (s32) sp44) {
                                var_r0_15 = sp44;
                            }
                            var_r4_16 = &sp40;
                            var_r5_7 = &sp6C;
                            var_r3_7 = 0;
                            var_ctr_16 = var_r0_15;
                            if ((s32) var_r0_15 > 0) {
loop_263:
                                temp_r7_6 = M2C_FIELD(var_r5_7, u8 *, 5);
                                temp_r8_6 = M2C_FIELD(var_r4_16, u8 *, 5);
                                if (temp_r7_6 < temp_r8_6) {
                                    var_r0_14 = 1;
                                } else if (temp_r8_6 < temp_r7_6) {
                                    var_r0_14 = 0;
                                } else {
                                    var_r4_16 += 1;
                                    var_r5_7 += 1;
                                    var_r3_7 += 1;
                                    var_ctr_16 -= 1;
                                    if (var_ctr_16 == 0) {
                                        goto block_268;
                                    }
                                    goto loop_263;
                                }
                            } else {
block_268:
                                if (((s32) var_r0_15 == (s32) sp70) && (var_r4_17 = &sp40 + var_r3_7, var_ctr_17 = sp44 - var_r3_7, ((var_r3_7 < (s32) sp44) != 0))) {
loop_270:
                                    if ((u8) M2C_FIELD(var_r4_17, u8 *, 5) != 0) {
                                        var_r0_14 = 1;
                                    } else {
                                        var_r4_17 += 1;
                                        var_ctr_17 -= 1;
                                        if (var_ctr_17 == 0) {
                                            goto block_273;
                                        }
                                        goto loop_270;
                                    }
                                } else {
block_273:
                                    var_r0_14 = 0;
                                }
                            }
                        } else {
                            var_r0_14 = sp6E < sp42;
                        }
                        if (var_r0_14 != 0) {
                            sp30 = (*( f64 *)(void *)&(sp20));
                        }
                    }
                }
            }
        }
        if ((s8) (u8) sp1A0 != 0) {
            sp30 = -sp30;
        }
        return sp30;
    }
}

u32 fn_801F3ACC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 var_r30;
    s32 temp_r4_2;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r5;
    u32 temp_r3;
    u32 temp_r5_2;
    u32 var_r3;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 temp_r0;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 temp_r4;
    u8 *temp_r5;

    var_r30 = M2C_FIELD(arg0, s16 *, 2);
    var_r3 = fn_801F3C70(arg1);
    if ((u8) M2C_FIELD(arg1, u8 *, 5) <= 9U) {
        if (var_r30 > 0x24) {
            var_r30 = 0x24;
        }
        if ((var_r30 > 0) && (var_r30 < (s32) M2C_FIELD(arg1, u8 *, 4))) {
            temp_r5 = arg1 + var_r30;
            temp_r0 = M2C_FIELD(temp_r5, u8 *, 5);
            if (temp_r0 > 5U) {
                var_r0 = 1;
            } else if (temp_r0 < 5U) {
                var_r0 = -1;
            } else {
                var_r4 = temp_r5 + 6;
                temp_r3 = arg1 + (M2C_FIELD(arg1, u8 *, 4) + 5);
                var_ctr = temp_r3 - var_r4;
                if (var_r4 < temp_r3) {
loop_10:
                    if ((u8) *var_r4 != 0) {
                        var_r0 = 1;
                    } else {
                        var_r4 += 1;
                        var_ctr -= 1;
                        if (var_ctr == 0) {
                            goto block_13;
                        }
                        goto loop_10;
                    }
                } else {
block_13:
                    if (M2C_FIELD(temp_r5, u8 *, 4) & 1) {
                        var_r0 = 1;
                    } else {
                        var_r0 = -1;
                    }
                }
            }
            M2C_FIELD(arg1, u8 *, 4) = (u8) var_r30;
            if (var_r0 >= 0) {
                temp_r5_2 = arg1 + 5;
                var_r4_2 = temp_r5_2 + (var_r30 - 1);
loop_18:
                temp_r3_2 = *var_r4_2;
                if (temp_r3_2 < 9U) {
                    *var_r4_2 = temp_r3_2 + 1;
                } else if (var_r4_2 == temp_r5_2) {
                    *var_r4_2 = 1;
                    M2C_FIELD(arg1, s16 *, 2) = (s16) (M2C_FIELD(arg1, s16 *, 2) + 1);
                } else {
                    *var_r4_2 = 0;
                    var_r4_2 -= 1;
                    goto loop_18;
                }
            }
        }
loop_25:
        temp_r3_3 = M2C_FIELD(arg1, u8 *, 4);
        if ((s32) temp_r3_3 < var_r30) {
            temp_r4 = M2C_FIELD(arg1, u8 *, 4);
            M2C_FIELD(arg1, u8 *, 4) = (u8) (temp_r4 + 1);
            *(arg1 + (temp_r4 + 5)) = 0;
            goto loop_25;
        }
        var_r3 = temp_r3_3 - 1;
        var_r5 = 0;
        M2C_FIELD(arg1, s16 *, 2) = (s16) (M2C_FIELD(arg1, s16 *, 2) - var_r3);
loop_28:
        if (var_r5 < (s32) M2C_FIELD(arg1, u8 *, 4)) {
            temp_r4_2 = var_r5 + 5;
            var_r5 += 1;
            var_r3 = (u32) *(arg1 + temp_r4_2);
            *(arg1 + temp_r4_2) = var_r3 + 0x30;
            goto loop_28;
        }
    }
    return var_r3;
}

u32 fn_801F3C70(u32 arg0, f32 farg0) {
    u8 sp69;
    u8 sp68;
    s16 sp66;
    s8 sp64;
    M2C_UNK sp38;
    f64 sp30;
    f64 sp28;
    f64 sp20;
    f64 sp18;
    s32 sp10;
    f64 sp8;
    f64 temp_f1;
    s32 temp_r0_2;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r7;
    s32 var_r7_2;
    s8 var_r0_3;
    u32 temp_r0;
    u32 temp_r26;
    u32 temp_r3;
    u32 temp_r3_4;
    u32 temp_r4_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r26;
    u32 var_r27;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r8;
    u32 var_r8_2;
    u8 *var_r4_3;
    u8 *var_r5_3;
    u8 temp_r3_5;
    u8 temp_r7;
    u8 temp_r8;

    sp8 = (f64) farg0;
    temp_r0 = (*( u32 *)(void *)&(sp8)) >> 0x1FU;
    if ((f32) lbl_8038B0D0 == farg0) {
        M2C_FIELD(arg0, s8 *, 0) = (s8) temp_r0;
        M2C_FIELD(arg0, s16 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 4) = 1;
        M2C_FIELD(arg0, s8 *, 5) = 0;
        return 0U;
    }
    sp28 = (f64) farg0;
    temp_r4 = (*( s32 *)(void *)&(sp28));
    temp_r3_3 = temp_r4 & 0x7FF00000;
    switch (temp_r3_3) {                            /* switch 1; irregular */
    case 0x7FF00000:                                /* switch 1 */
        if ((temp_r4 & 0xFFFFF) || (unksp2C != 0)) {
            var_r0 = 1;
        } else {
            var_r0 = 2;
        }
        break;
    case 0x0:                                       /* switch 1 */
        if ((temp_r4 & 0xFFFFF) || (unksp2C != 0)) {
            var_r0 = 5;
        } else {
            var_r0 = 3;
        }
        break;
    default:                                        /* switch 1 */
        var_r0 = 4;
        break;
    }
    if (var_r0 <= 2) {
        M2C_FIELD(arg0, s8 *, 0) = (s8) temp_r0;
        sp20 = sp8;
        temp_r5 = (*( s32 *)(void *)&(sp20));
        M2C_FIELD(arg0, s16 *, 2) = 0;
        temp_r3_2 = temp_r5 & 0x7FF00000;
        M2C_FIELD(arg0, s8 *, 4) = 1;
        switch (temp_r3_2) {                        /* switch 2; irregular */
        case 0x7FF00000:                            /* switch 2 */
            if ((temp_r5 & 0xFFFFF) || (unksp24 != 0)) {
                var_r0_2 = 1;
            } else {
                var_r0_2 = 2;
            }
            break;
        case 0x0:                                   /* switch 2 */
            if ((temp_r5 & 0xFFFFF) || (unksp24 != 0)) {
                var_r0_2 = 5;
            } else {
                var_r0_2 = 3;
            }
            break;
        default:                                    /* switch 2 */
            var_r0_2 = 4;
            break;
        }
        var_r0_3 = 0x49;
        if (var_r0_2 == 1) {
            var_r0_3 = 0x4E;
        }
        M2C_FIELD(arg0, s8 *, 5) = var_r0_3;
        return (u32) temp_r3_2;
    }
    if ((s8) temp_r0 != 0) {
        sp8 = -farg0;
    }
    temp_f1 = fn_801FF7E4((s32) &sp10);
    sp18 = temp_f1;
    var_r8 = unksp1C;
    if (var_r8 != 0) {
        var_r5 = 0x10;
        var_r7 = 0;
        var_r6 = 0x20;
        var_r4 = 0x10;
        var_r3 = 0xFFFF;
loop_43:
        if (var_r6 == 0) {

        } else {
            if (!(var_r8 & var_r3)) {
                var_r7 += var_r4;
                var_r8 = var_r8 >> var_r4;
                var_r6 -= var_r4;
                goto block_39;
            }
            if (var_r3 != 1) {
block_39:
                if (var_r5 > 1) {
                    var_r5 = (s32) (((u32) var_r5 >> 0x1FU) + var_r5) >> 1;
                }
                if (var_r3 > 1U) {
                    var_r3 = var_r3 >> var_r5;
                    var_r4 -= var_r5;
                }
                goto loop_43;
            }
        }
    } else {
        var_r5_2 = 0x10;
        var_r7_2 = 0;
        var_r4_2 = 0x10;
        var_r8_2 = (*( s32 *)(void *)&(sp18)) | 0x100000;
        var_r3_2 = 0xFFFF;
        var_r6_2 = 0x20;
loop_53:
        if (var_r6_2 != 0) {
            if (!(var_r8_2 & var_r3_2)) {
                var_r7_2 += var_r4_2;
                var_r8_2 = var_r8_2 >> var_r4_2;
                var_r6_2 -= var_r4_2;
                goto block_49;
            }
            if (var_r3_2 != 1) {
block_49:
                if (var_r5_2 > 1) {
                    var_r5_2 = (s32) (((u32) var_r5_2 >> 0x1FU) + var_r5_2) >> 1;
                }
                if (var_r3_2 > 1U) {
                    var_r3_2 = var_r3_2 >> var_r5_2;
                    var_r4_2 -= var_r5_2;
                }
                goto loop_53;
            }
        }
        var_r7 = var_r7_2 + 0x20;
    }
    temp_r26 = 0x35 - var_r7;
    fn_801F462C(&sp38, sp10 - temp_r26);
    __m2c_bw2 = (fn_801FF870(temp_r26, (f32) temp_f1));
    temp_ret = fn_801F01E0(fn_801FFA34((u32) &sp30, (*( f32 *)(void *)&__m2c_bw2)), (f32) sp30);
    var_r27 = temp_ret;
    var_r26 = (u32) (u64) temp_ret;
    sp64 = 0;
    if (((var_r26 ^ 0) | (var_r27 ^ 0)) == 0) {
        sp66 = 0;
        sp68 = 1;
        sp69 = 0;
    } else {
        sp68 = 0;
loop_59:
        if (((var_r26 ^ 0) | (var_r27 ^ 0)) != 0) {
            temp_r4_2 = (u32) (u64) __mod2u(var_r27, var_r26, 0U, 0xAU);
            temp_r8 = sp68;
            temp_r7 = temp_r8 + 1;
            temp_r0_2 = temp_r8 + 5;
            sp68 = temp_r7;
            (&sp64)[temp_r0_2] = (s8) temp_r4_2;
            temp_ret_2 = __div2u(var_r27, var_r26, 0U, 0xAU, (u32) temp_r7, (u32) temp_r8);
            temp_r3_4 = temp_ret_2;
            var_r26 = (u32) (u64) temp_ret_2;
            var_r27 = temp_r3_4;
            goto loop_59;
        }
        var_r5_3 = &sp69;
        var_r4_3 = &M2C_FIELD(&(&sp64)[sp68], u8 *, 5);
loop_62:
        var_r4_3 -= 1;
        if (var_r5_3 < var_r4_3) {
            temp_r3_5 = *var_r5_3;
            *var_r5_3 = *var_r4_3;
            var_r5_3 += 1;
            *var_r4_3 = temp_r3_5;
            goto loop_62;
        }
        sp66 = sp68 - 1;
    }
    temp_r3 = fn_801F5DB0(arg0, (u32) &sp64, (u32) &sp38);
    M2C_FIELD(arg0, s8 *, 0) = (s8) temp_r0;
    return temp_r3;
}