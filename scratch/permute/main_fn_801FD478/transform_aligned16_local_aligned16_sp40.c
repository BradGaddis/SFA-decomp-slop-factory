#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021CBE0;
extern s32 lbl_80386BE0;
extern const f64 lbl_8038B388;
extern const f64 lbl_8038B390;
extern f64 lbl_8038B3A0;
extern f64 lbl_8038B3A8;
extern const f64 lbl_8038B3B0;
extern const f64 lbl_8038B3B8;
extern const f64 lbl_8038B3C0;
extern const f64 lbl_8038B3C8;
extern f64 lbl_8038B3D0;
extern f64 lbl_8038B3D8;
extern f64 lbl_8038B3E0;
extern const f64 lbl_8038B3E8;
extern const f64 lbl_8038B3F0;
extern const f64 lbl_8038B3F8;
extern const f64 lbl_8038B400;
extern const f64 lbl_8038B408;
extern f64 lbl_8038B410;
extern f64 lbl_8038B418;
extern f64 lbl_8038B420;
extern f64 lbl_8038B438;
extern const f64 lbl_8038B448;
extern const f64 lbl_8038B450;
extern const f64 lbl_8038B458;
extern const f64 lbl_8038B460;
extern const f64 lbl_8038B468;
extern f64 lbl_8038B470;
extern f64 lbl_8038B478;
extern f64 lbl_8038B480;
extern f64 lbl_8038B488;

void fn_801FD478(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 __attribute__((aligned(16))) __m2c_bw1;
    u8 *unksp34;
    u8 *unkspC;
    u8 *unksp14;
    u8 *unksp54;
    u8 *unksp3C;
    u8 *unksp44;
    u8 *unksp1C;
    u8 *unksp24;
    u8 *unksp2C;
    f64 sp50;                                       /* compiler-managed */
    f64 sp48;                                       /* compiler-managed */
    f64 __attribute__((aligned(16))) sp40;
    f64 sp38;
    f64 sp30;
    f64 sp28;                                       /* compiler-managed */
    f64 sp20;
    f64 sp18;                                       /* compiler-managed */
    f64 sp10;
    f64 sp8;
    f64 temp_f0;
    f64 temp_f0_2;
    f64 temp_f0_3;
    f64 temp_f0_4;
    f64 temp_f0_5;
    f64 temp_f10;
    f64 temp_f10_2;
    f64 temp_f11;
    f64 temp_f12;
    f64 temp_f12_2;
    f64 temp_f12_3;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_5;
    f64 temp_f27;
    f64 temp_f27_2;
    f64 temp_f28;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f2_3;
    f64 temp_f30;
    f64 temp_f31;
    f64 temp_f3;
    f64 temp_f4;
    f64 temp_f4_2;
    f64 temp_f5;
    f64 temp_f6;
    f64 temp_f6_2;
    f64 temp_f7;
    f64 temp_f8;
    f64 temp_f9;
    f64 var_f0;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r8_4;
    s32 temp_r9_2;
    s32 temp_r9_3;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r11;
    s32 var_r3;
    s32 var_r4;
    s32 var_r6;
    s32 var_r7;
    u32 temp_r9;

    sp10 = (f64) farg1;
    temp_r5 = (*( s32 *)(void *)&(sp10));
    sp8 = (f64) farg0;
    temp_r7 = temp_r5 & 0x7FFFFFFF;
    temp_r0 = (*( s32 *)(void *)&(sp8));
    var_r6 = temp_r0 & 0x7FFFFFFF;
    if ((temp_r7 | (u32) unksp14) == 0) {
        return;
    }
    if (var_r6 <= 0x7FF00000) {
        if ((u32) (var_r6 + 0x80100000) == 0U) {
            if (unkspC == 0) {
                goto block_5;
            }
        } else {
block_5:
            if (temp_r7 <= 0x7FF00000) {
                if ((u32) (temp_r7 + 0x80100000) == 0U) {
                    if (unksp14 != 0) {

                    } else {
                        goto block_9;
                    }
                } else {
block_9:
                    var_r4 = 0;
                    if (temp_r0 < 0) {
                        if (temp_r7 >= 0x43400000) {
                            var_r4 = 2;
                        } else if (temp_r7 >= 0x3FF00000) {
                            temp_r8 = (temp_r7 >> 0x14) - 0x3FF;
                            if (temp_r8 > 0x14) {
                                temp_r8_2 = 0x34 - temp_r8;
                                temp_r9 = (u32) unksp14 >> temp_r8_2;
                                if ((u32) unksp14 == (u32) (temp_r9 << temp_r8_2)) {
                                    var_r4 = 2 - (temp_r9 & 1);
                                }
                            } else if (unksp14 == 0) {
                                temp_r8_3 = 0x14 - temp_r8;
                                temp_r9_2 = temp_r7 >> temp_r8_3;
                                if (temp_r7 == (s32) (temp_r9_2 << temp_r8_3)) {
                                    var_r4 = 2 - (temp_r9_2 & 1);
                                }
                            }
                        }
                    }
                    if (unksp14 == 0) {
                        if ((u32) (temp_r7 + 0x80100000) == 0U) {
                            if (((var_r6 + 0xC0100000) | (u32) unkspC) == 0) {
                                return;
                            }
                            if (var_r6 >= 0x3FF00000) {
                                if (temp_r5 >= 0) {
                                    return;
                                }
                                return;
                            }
                            if (temp_r5 < 0) {
                                return;
                            }
                            return;
                        }
                        if ((u32) (temp_r7 + 0xC0100000) == 0U) {
                            if (temp_r5 < 0) {
                                return;
                            }
                            return;
                        }
                        if ((u32) (temp_r5 + 0xC0000000) == 0U) {
                            return;
                        }
                        if ((u32) (temp_r5 + 0xC0200000) == 0U) {
                            if (temp_r0 >= 0) {
                                fn_801FFFF0((s32) &lbl_8021CBE0, var_r4, temp_r5, var_r6);
                                return;
                            }
                            goto block_39;
                        }
                        goto block_39;
                    }
block_39:
                    temp_f1 = fabs(sp8);
                    *((s32 *) &sp48) = temp_f1;
                    if (unkspC == 0) {
                        if ((u32) (var_r6 + 0x80100000) != 0U) {
                            if (var_r6 != 0) {
                                if ((u32) (var_r6 + 0xC0100000) == 0U) {
                                    goto block_43;
                                }
                                goto block_51;
                            }
                            goto block_43;
                        }
block_43:
                        *((s32 *) &sp50) = temp_f1;
                        if (temp_r5 < 0) {
                            sp50 = lbl_8038B388 / temp_f1;
                        }
                        if (temp_r0 < 0) {
                            if (((var_r6 + 0xC0100000) | var_r4) == 0) {
                                temp_f0 = sp50 - sp50;
                                sp50 = temp_f0 / temp_f0;
                            } else if (var_r4 == 1) {
                                sp50 = -sp50;
                            }
                        }
                        return;
                    }
block_51:
                    temp_r0_2 = (temp_r0 >> 0x1F) + 1;
                    if ((var_r4) | temp_r0_2 == 0) {
                        lbl_80386BE0 = 0x21;
                        return;
                    }
                    if (temp_r7 > 0x41E00000) {
                        if (temp_r7 > 0x43F00000) {
                            if (var_r6 <= 0x3FEFFFFF) {
                                if (temp_r5 < 0) {
                                    return;
                                }
                                return;
                            }
                            if (var_r6 >= 0x3FF00000) {
                                if (temp_r5 > 0) {
                                    return;
                                }
                                return;
                            }
                            goto block_63;
                        }
block_63:
                        if (var_r6 < 0x3FEFFFFF) {
                            if (temp_r5 < 0) {
                                return;
                            }
                            return;
                        }
                        if (var_r6 > 0x3FF00000) {
                            if (temp_r5 > 0) {
                                return;
                            }
                            return;
                        }
                        temp_f6 = sp8 - lbl_8038B388;
                        *((s32 *) &sp28) = temp_f6;
                        temp_f2 = lbl_8038B3B8 * temp_f6;
                        temp_f1_2 = (lbl_8038B3C0 * temp_f6) - (lbl_8038B3C8 * (temp_f6 * temp_f6 * -((temp_f6 * -((lbl_8038B3B0 * temp_f6) - lbl_8038B3A8)) - lbl_8038B3A0)));
                        temp_f0_2 = temp_f2 + temp_f1_2;
                        *((s32 *) &sp30) = temp_f0_2;
                        unksp34 = 0;
                        var_f0 = temp_f1_2 - (temp_f0_2 - temp_f2);
                        goto block_80;
                    }
                    var_r10 = 0;
                    if (var_r6 < 0x100000) {
                        var_r10 = -0x35;
                        sp48 *= lbl_8038B3D0;
                        var_r6 = (*( s32 *)(void *)&(sp48));
                    }
                    temp_r8_4 = var_r6 & 0xFFFFF;
                    var_r7 = temp_r8_4 | 0x3FF00000;
                    var_r10_2 = ((var_r6 >> 0x14) + var_r10) - 0x3FF;
                    if (temp_r8_4 <= 0x3988E) {
                        var_r11 = 0;
                    } else if (temp_r8_4 < 0xBB67A) {
                        var_r11 = 1;
                    } else {
                        var_r7 += 0xFFF00000;
                        var_r11 = 0;
                        var_r10_2 += 1;
                    }
                    sp48 = var_r7;
                    temp_r9_3 = var_r11 * 8;
                    temp_f30 = (*( f64 *)(void *)&(sp48));
                    temp_f5 = *((u8 *)&lbl_8021CBE0 + temp_r9_3);
                    temp_f31 = temp_f30 - temp_f5;
                    temp_f28 = lbl_8038B388 / (temp_f30 + temp_f5);
                    sp18 = lbl_8038B390;
                    temp_f1_3 = temp_f31 * temp_f28;
                    sp18 = ((var_r7 >> 1) | 0x20000000) + 0x80000 + (var_r11 << 0x12);
                    temp_f12 = (*( f64 *)(void *)&(sp18));
                    temp_f27 = temp_f1_3 * temp_f1_3;
                    sp20 = temp_f1_3;
                    unksp24 = 0;
                    temp_f0_3 = sp20 * sp20;
  temp_f27_2 = temp_f28 * -((sp20 * (temp_f30 - (temp_f12 - temp_f5))) - -((sp20 * temp_f12) - temp_f31));
                     temp_f2_2 = *((u8 *)&lbl_8021CBE0 + 0x10 + temp_r9_3);
                    temp_f3 = (f64) var_r10_2;
                    temp_f12_2 = (temp_f27_2 * (sp20 + temp_f1_3)) + (temp_f27 * temp_f27 * ((temp_f27 * ((temp_f27 * ((temp_f27 * ((temp_f27 * ((lbl_8038B400 * temp_f27) + lbl_8038B3F8)) + lbl_8038B3F0)) + lbl_8038B3E8)) + lbl_8038B3E0)) + lbl_8038B3D8));
                    *((s32 *) &sp28) = temp_f3;
                    sp18 = lbl_8038B408 + temp_f0_3 + temp_f12_2;
                    unksp1C = 0;
                    temp_f10 = sp20 * sp18;
                    temp_f4 = (temp_f27_2 * sp18) + ((temp_f12_2 - ((sp18 - lbl_8038B408) - temp_f0_3)) * temp_f1_3);
                    sp40 = temp_f10 + temp_f4;
                    unksp44 = 0;
                    temp_f8 = lbl_8038B410 * sp40;
                    temp_f1_4 = *((u8 *)&lbl_8021CBE0 + 0x20 + temp_r9_3) + ((lbl_8038B418 * sp40) + (lbl_8038B420 * (temp_f4 - (sp40 - temp_f10))));
                    temp_f0_4 = temp_f3 + (temp_f8 + temp_f1_4 + temp_f2_2);
                    *((s32 *) &sp30) = temp_f0_4;
                    unksp34 = 0;
                    var_f0 = temp_f1_4 - (((temp_f0_4 - temp_f3) - temp_f2_2) - temp_f8);
block_80:
                    if ((temp_r0_2 | (var_r4 - 1)) == 0) {

                    }
                    sp38 = sp10;
                    unksp3C = 0;
                    temp_f2_3 = sp38 * sp30;
                    temp_f12_3 = (sp30 * (sp10 - sp38)) + (sp10 * var_f0);
                    sp40 = temp_f2_3;
                    temp_f0_5 = temp_f12_3 + temp_f2_3;
                    sp50 = temp_f0_5;
                    temp_r6 = (*( s32 *)(void *)&(sp50));
                    if (temp_r6 >= 0x40900000) {
                        if (((temp_r6 + 0xBF700000) | (u32) unksp54) != 0) {
                            return;
                        }
                        if ((f32) (lbl_8038B438 + temp_f12_3) > (f32) (temp_f0_5 - temp_f2_3)) {
                            return;
                        }
                        goto block_92;
                    }
                    if ((s32) (temp_r6 & 0x7FFFFFFF) >= 0x4090CC00) {
                        if (((temp_r6 + 0x3F6F3400) | (u32) unksp54) != 0) {
                            return;
                        }
                        ((s32)0);
                        if ((f32) temp_f12_3 == (f32) (temp_f0_5 - temp_f2_3)) {
                            return;
                        }
                        goto block_92;
                    }
block_92:
                    var_r3 = 0;
                    if ((s32) (temp_r6 & 0x7FFFFFFF) > 0x3FE00000) {
                        temp_r7_2 = temp_r6 + (0x100000 >> ((((u32) temp_r6 >> 0x14U) & 0x7FF) - 0x3FE));
                        sp28 = lbl_8038B390;
                        temp_r5_2 = ((s32) (temp_r7_2 & 0x7FFFFFFF) >> 0x14) - 0x3FF;
                        sp28 = temp_r7_2 & ~(0xFFFFF >> temp_r5_2);
                        var_r3 = (s32) ((temp_r7_2 & 0xFFFFF) | 0x100000) >> (0x14 - temp_r5_2);
                        if (temp_r6 < 0) {
                            var_r3 = -var_r3;
                        }
                        sp40 -= (*( f64 *)(void *)&(sp28));
                    }
                    temp_r4 = var_r3 << 0x14;
                    sp28 = temp_f12_3 + sp40;
                    unksp2C = 0;
                    temp_f10_2 = lbl_8038B448 * sp28;
                    temp_f11 = (lbl_8038B450 * (temp_f12_3 - (sp28 - sp40))) + (lbl_8038B458 * sp28);
                    temp_f9 = temp_f10_2 + temp_f11;
                    temp_f7 = temp_f9 * temp_f9;
                    sp50 = temp_f9;
                    sp28 = temp_f7;
                    temp_f6_2 = temp_f11 - (temp_f9 - temp_f10_2);
                    temp_f4_2 = temp_f9 - (temp_f7 * ((temp_f7 * ((temp_f7 * ((temp_f7 * ((lbl_8038B480 * temp_f7) + lbl_8038B478)) + lbl_8038B470)) + lbl_8038B468)) + lbl_8038B460));
                    sp30 = temp_f4_2;
                    temp_f1_5 = lbl_8038B388 - ((((temp_f9 * temp_f4_2) / (temp_f4_2 - lbl_8038B488)) - ((temp_f9 * temp_f6_2) + temp_f6_2)) - temp_f9);
                    sp50 = temp_f1_5;
                    if (((s32) ((*( s32 *)(void *)&(sp50)) + temp_r4) >> 0x14) <= 0) {
                        __m2c_bw1 = (fn_801FF870((u32) var_r3, (f32) temp_f1_5));
                        sp50 = (*( f64 *)(void *)&__m2c_bw1);
                    } else {
                        sp50 = (*( s32 *)(void *)&(sp50)) + temp_r4;
                    }
                }
            }
        }
    }
}
