#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80227990;
extern f32 lbl_80385B00;
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern f32 lbl_80387810;
extern f32 lbl_80387814;
extern const f32 lbl_8038781C;
extern const f32 lbl_80387830;
extern const f32 lbl_80387880;
extern const f32 lbl_80387884;
extern f32 lbl_803878A0;
extern f32 lbl_80387908;

u32 fn_8004F0FC(u32 arg0, u32 arg1) {
    M2C_UNK spF8;
    M2C_UNK spC4;
    M2C_UNK sp90;
    M2C_UNK sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp20;
    f32 sp1C;
    s32 sp18;
    s32 sp14;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f3_2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_10;
    f32 temp_f3_11;
    f32 temp_f3_12;
    f32 temp_f3_13;
    f32 temp_f3_14;
    f32 temp_f3_15;
    f32 temp_f3_16;
    f32 temp_f3_17;
    f32 temp_f3_18;
    f32 temp_f3_19;
    f32 temp_f2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f3_7;
    f32 temp_f3_8;
    f32 temp_f3_9;
    f32 temp_f4;
    f32 temp_f4_10;
    f32 temp_f4_11;
    f32 temp_f4_12;
    f32 temp_f4_13;
    f32 temp_f4_14;
    f32 temp_f4_15;
    f32 temp_f4_16;
    f32 temp_f4_17;
    f32 temp_f4_18;
    f32 temp_f4_19;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f4_7;
    f32 temp_f4_8;
    f32 temp_f4_9;
    f32 temp_f5;
    f32 temp_f5_10;
    f32 temp_f5_11;
    f32 temp_f5_12;
    f32 temp_f5_13;
    f32 temp_f5_14;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f5_5;
    f32 temp_f5_6;
    f32 temp_f5_7;
    f32 temp_f5_8;
    f32 temp_f5_9;
    f32 var_f3;
    f32 var_f3_2;
    f32 var_f3_3;
    f32 var_f3_4;
    f32 var_f3_5;
    f32 var_f3_6;
    f32 var_f3_7;
    f32 var_f3_8;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f4_3;
    f32 var_f4_4;
    f32 var_f4_5;
    f32 var_f4_6;
    f32 var_f4_7;
    f32 var_f5;
    f32 var_f5_2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r6;
    u8 temp_r6_2;
    u8 temp_r6_3;
    u8 temp_r6_4;

    u8 *sp10;
    u8 *spC;
    u8 *sp40;
    u8 *sp3C;
    u8 *sp28;
    u8 *sp24;
    temp_f27 = M2C_FIELD(&lbl_80227990, f32 *, 0) + M2C_FIELD(&lbl_80227990, f32 *, 0x18);
    sp50 = lbl_8038780C;
    *((s32 *) &sp54) = lbl_80387808;
    sp58 = lbl_8038780C;
    temp_f28 = M2C_BITWISE(f32, fn_80061F84(arg0 + 0x80, (u32) &sp50, (u32) &spF8, arg0, 2U, M2C_FIELD(&lbl_80227990, f32 *, 4), temp_f27, lbl_8038780C, ((s32)0), ((s32)0)));
    sp44 = lbl_8038780C;
    sp48 = lbl_80387810;
    sp4C = lbl_8038780C;
    temp_f29 = M2C_BITWISE(f32, fn_80061F84(arg0 + 0x80, (u32) &sp44, (u32) &spC4, arg0, 2U, M2C_FIELD(&lbl_80227990, f32 *, 0x1C), temp_f27, lbl_8038780C, ((s32)0), ((s32)0)));
    ((s32)0);
    if (temp_f28 == lbl_8038780C) {
        ((s32)0);
        if (temp_f29 == lbl_8038780C) {
            ((s32)0);
            if ((((lbl_80387814 * temp_f27) - temp_f28) - temp_f29) == temp_f27) {
                fn_8015E8DC(&sp20, (void *) arg1, ((s32)0));
                M2C_FIELD(arg0, s32 *, 0x304) = 1;
                M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) lbl_80387908;
                M2C_FIELD(arg0, f32 *, 0x2D8) = sp20;
                M2C_FIELD(arg0, f32 *, 0x2DC) = (float)(u32) (sp24);
                M2C_FIELD(arg0, f32 *, 0x2E0) = (float)(u32) (sp28);
                if ((u8) M2C_FIELD(arg0, u8 *, 0x334) > 2U) {
                    M2C_FIELD(arg0, u8 *, 0x334) = 2U;
                }
                temp_r0 = M2C_FIELD(arg0, u8 *, 0x336);
                if ((temp_r0 == 1) || (temp_r0 == 2)) {
                    M2C_FIELD(arg0, u8 *, 0x336) = 0U;
                    fn_800421E4((s32) M2C_FIELD(arg0, u8 *, 0xE6), 0, 6, ((s32)0));
                }
                temp_f1 = M2C_FIELD(arg0, f32 *, 0x2E4);
                if (temp_f1 > lbl_8038780C) {
                    M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2D8) * (temp_f1 * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x80));
                    M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2DC) * (M2C_FIELD(arg0, f32 *, 0x2E4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x84));
                    M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2E0) * (M2C_FIELD(arg0, f32 *, 0x2E4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x88));
                    M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_8038780C;
                    M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) -((lbl_803878A0 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x2E4));
                }
                temp_r6 = M2C_FIELD(arg0, u8 *, 0xE6);
                if (temp_r6 < 4U) {
                    fn_8004600C(arg0, 2U, 0x46U, (u32) temp_r6, -1U);
                } else {
                    fn_8004600C(arg0, 2U, 0x2BCU, (u32) temp_r6, -1U);
                }
                return 1U;
            }
        }
    }
    sp18 = 0;
    temp_f26 = lbl_80387814 * M2C_FIELD(&lbl_80227990, f32 *, 0x30);
    sp1C = lbl_80387808;
    sp14 = (s32) (lbl_8038781C * (lbl_80387884 + M2C_FIELD(arg0, f32 *, 0x2C4)));
    fn_8003C754(&sp38, &sp14);
    temp_f30 = M2C_BITWISE(f32, fn_80061F84(arg0 + 0x80, (u32) &sp38, (u32) &sp90, arg0, 2U, M2C_FIELD(&lbl_80227990, f32 *, 0x34), temp_f26, ((s32)0), ((s32)0), ((s32)0)));
    temp_f4 = lbl_80387810 * sp38;
    temp_f3 = lbl_80387810 * (u32) sp3C;
    sp2C = temp_f4;
    sp30 = temp_f3;
    sp34 = lbl_80387810 * (u32) sp40;
    temp_f31 = M2C_BITWISE(f32, fn_80061F84(arg0 + 0x80, (u32) &sp2C, (u32) &sp5C, arg0, 2U, M2C_FIELD(&lbl_80227990, f32 *, 0x34), temp_f26, temp_f3, temp_f4, lbl_80387810));
    ((s32)0);
    if (temp_f30 == lbl_8038780C) {
        ((s32)0);
        if (temp_f31 == lbl_8038780C) {
            ((s32)0);
            if ((((lbl_80387814 * temp_f26) - temp_f30) - temp_f31) == temp_f26) {
                fn_8015E8DC(&sp8, (void *) arg1, ((s32)0));
                M2C_FIELD(arg0, s32 *, 0x304) = 1;
                M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) lbl_80387908;
                M2C_FIELD(arg0, f32 *, 0x2D8) = sp8;
                M2C_FIELD(arg0, f32 *, 0x2DC) = (float)(u32) (spC);
                M2C_FIELD(arg0, f32 *, 0x2E0) = (float)(u32) (sp10);
                if ((u8) M2C_FIELD(arg0, u8 *, 0x334) > 2U) {
                    M2C_FIELD(arg0, u8 *, 0x334) = 2U;
                }
                temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x336);
                if ((temp_r0_2 == 1) || (temp_r0_2 == 2)) {
                    M2C_FIELD(arg0, u8 *, 0x336) = 0U;
                    fn_800421E4((s32) M2C_FIELD(arg0, u8 *, 0xE6), 0, 6, ((s32)0));
                }
                temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x2E4);
                if (temp_f1_2 > lbl_8038780C) {
                    M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2D8) * (temp_f1_2 * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x80));
                    M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2DC) * (M2C_FIELD(arg0, f32 *, 0x2E4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x84));
                    M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2E0) * (M2C_FIELD(arg0, f32 *, 0x2E4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x88));
                    M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_8038780C;
                    M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) -((lbl_803878A0 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x2E4));
                }
                temp_r6_2 = M2C_FIELD(arg0, u8 *, 0xE6);
                if (temp_r6_2 < 4U) {
                    fn_8004600C(arg0, 2U, 0x46U, (u32) temp_r6_2, -1U);
                } else {
                    fn_8004600C(arg0, 2U, 0x2BCU, (u32) temp_r6_2, -1U);
                }
                return 1U;
            }
        }
    }
    var_f4 = lbl_8038780C;
    if ((temp_f30 > var_f4) && (temp_f31 > var_f4)) {
        if (temp_f30 > temp_f31) {
            temp_f0 = -((lbl_80387830 * (temp_f30 + temp_f31)) - temp_f30);
            if (temp_f0 > var_f4) {
                temp_f0_2 = temp_f26 - temp_f0;
                if (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_2) {
                    temp_f5 = (M2C_FIELD(&lbl_80227990, f32 *, 0x3C) / lbl_80387880) * lbl_80385B00;
                    if (M2C_FIELD(&lbl_80227990, f32 *, 0x38) > temp_f0_2) {
                        var_f4 = temp_f5 * (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_2);
                    } else {
                        temp_f4_2 = M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_2;
                        temp_f3_2 = (M2C_FIELD(&lbl_80227990, f32 *, 0x44) / lbl_80387880) * lbl_80385B00;
                        var_f4 = temp_f4_2 * (((temp_f4_2 / (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - M2C_FIELD(&lbl_80227990, f32 *, 0x38))) * (temp_f5 - temp_f3_2)) + temp_f3_2);
                    }
                }
                var_f3 = lbl_8038780C;
                M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((sp2C * var_f4) + M2C_FIELD(arg0, f32 *, 0x80));
                if (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_2) {
                    temp_f5_2 = (M2C_FIELD(&lbl_80227990, f32 *, 0x3C) / lbl_80387880) * lbl_80385B00;
                    if (M2C_FIELD(&lbl_80227990, f32 *, 0x38) > temp_f0_2) {
                        var_f3 = temp_f5_2 * (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_2);
                    } else {
                        temp_f4_3 = M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_2;
                        temp_f3_3 = (M2C_FIELD(&lbl_80227990, f32 *, 0x44) / lbl_80387880) * lbl_80385B00;
                        var_f3 = temp_f4_3 * (((temp_f4_3 / (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - M2C_FIELD(&lbl_80227990, f32 *, 0x38))) * (temp_f5_2 - temp_f3_3)) + temp_f3_3);
                    }
                }
                var_f4_2 = lbl_8038780C;
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((sp30 * var_f3) + M2C_FIELD(arg0, f32 *, 0x84));
                if (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_2) {
                    temp_f4_4 = (M2C_FIELD(&lbl_80227990, f32 *, 0x3C) / lbl_80387880) * lbl_80385B00;
                    if (M2C_FIELD(&lbl_80227990, f32 *, 0x38) > temp_f0_2) {
                        var_f4_2 = temp_f4_4 * (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_2);
                    } else {
                        temp_f3_4 = M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_2;
                        temp_f2 = (M2C_FIELD(&lbl_80227990, f32 *, 0x44) / lbl_80387880) * lbl_80385B00;
                        var_f4_2 = temp_f3_4 * (((temp_f3_4 / (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - M2C_FIELD(&lbl_80227990, f32 *, 0x38))) * (temp_f4_4 - temp_f2)) + temp_f2);
                    }
                }
                M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((sp34 * var_f4_2) + M2C_FIELD(arg0, f32 *, 0x88));
            }
        } else {
            temp_f0_3 = -((lbl_80387830 * (temp_f30 + temp_f31)) - temp_f31);
            if (temp_f0_3 > var_f4) {
                temp_f0_4 = temp_f26 - temp_f0_3;
                if (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_4) {
                    temp_f5_3 = (M2C_FIELD(&lbl_80227990, f32 *, 0x3C) / lbl_80387880) * lbl_80385B00;
                    if (M2C_FIELD(&lbl_80227990, f32 *, 0x38) > temp_f0_4) {
                        var_f4 = temp_f5_3 * (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_4);
                    } else {
                        temp_f4_5 = M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_4;
                        temp_f3_5 = (M2C_FIELD(&lbl_80227990, f32 *, 0x44) / lbl_80387880) * lbl_80385B00;
                        var_f4 = temp_f4_5 * (((temp_f4_5 / (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - M2C_FIELD(&lbl_80227990, f32 *, 0x38))) * (temp_f5_3 - temp_f3_5)) + temp_f3_5);
                    }
                }
                var_f3_2 = lbl_8038780C;
                M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((sp38 * var_f4) + M2C_FIELD(arg0, f32 *, 0x80));
                if (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_4) {
                    temp_f5_4 = (M2C_FIELD(&lbl_80227990, f32 *, 0x3C) / lbl_80387880) * lbl_80385B00;
                    if (M2C_FIELD(&lbl_80227990, f32 *, 0x38) > temp_f0_4) {
                        var_f3_2 = temp_f5_4 * (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_4);
                    } else {
                        temp_f4_6 = M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_4;
                        temp_f3_6 = (M2C_FIELD(&lbl_80227990, f32 *, 0x44) / lbl_80387880) * lbl_80385B00;
                        var_f3_2 = temp_f4_6 * (((temp_f4_6 / (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - M2C_FIELD(&lbl_80227990, f32 *, 0x38))) * (temp_f5_4 - temp_f3_6)) + temp_f3_6);
                    }
                }
                var_f4_3 = lbl_8038780C;
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) (((u32) sp3C * var_f3_2) + M2C_FIELD(arg0, f32 *, 0x84));
                if (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_4) {
                    temp_f4_7 = (M2C_FIELD(&lbl_80227990, f32 *, 0x3C) / lbl_80387880) * lbl_80385B00;
                    if (M2C_FIELD(&lbl_80227990, f32 *, 0x38) > temp_f0_4) {
                        var_f4_3 = temp_f4_7 * (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_4);
                    } else {
                        temp_f3_7 = M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_4;
                        temp_f2_2 = (M2C_FIELD(&lbl_80227990, f32 *, 0x44) / lbl_80387880) * lbl_80385B00;
                        var_f4_3 = temp_f3_7 * (((temp_f3_7 / (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - M2C_FIELD(&lbl_80227990, f32 *, 0x38))) * (temp_f4_7 - temp_f2_2)) + temp_f2_2);
                    }
                }
                M2C_FIELD(arg0, f32 *, 0x88) = (f32) (((u32) sp40 * var_f4_3) + M2C_FIELD(arg0, f32 *, 0x88));
            }
        }
    } else {
        var_f3_3 = lbl_8038780C;
        if (temp_f30 > var_f3_3) {
            temp_f0_5 = temp_f26 - temp_f30;
            if (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_5) {
                temp_f5_5 = (M2C_FIELD(&lbl_80227990, f32 *, 0x3C) / lbl_80387880) * lbl_80385B00;
                if (M2C_FIELD(&lbl_80227990, f32 *, 0x38) > temp_f0_5) {
                    var_f3_3 = temp_f5_5 * (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_5);
                } else {
                    temp_f4_8 = M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_5;
                    temp_f3_8 = (M2C_FIELD(&lbl_80227990, f32 *, 0x44) / lbl_80387880) * lbl_80385B00;
                    var_f3_3 = temp_f4_8 * (((temp_f4_8 / (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - M2C_FIELD(&lbl_80227990, f32 *, 0x38))) * (temp_f5_5 - temp_f3_8)) + temp_f3_8);
                }
            }
            var_f4_4 = lbl_8038780C;
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((sp2C * var_f3_3) + M2C_FIELD(arg0, f32 *, 0x80));
            if (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_5) {
                temp_f5_6 = (M2C_FIELD(&lbl_80227990, f32 *, 0x3C) / lbl_80387880) * lbl_80385B00;
                if (M2C_FIELD(&lbl_80227990, f32 *, 0x38) > temp_f0_5) {
                    var_f4_4 = temp_f5_6 * (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_5);
                } else {
                    temp_f4_9 = M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_5;
                    temp_f3_9 = (M2C_FIELD(&lbl_80227990, f32 *, 0x44) / lbl_80387880) * lbl_80385B00;
                    var_f4_4 = temp_f4_9 * (((temp_f4_9 / (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - M2C_FIELD(&lbl_80227990, f32 *, 0x38))) * (temp_f5_6 - temp_f3_9)) + temp_f3_9);
                }
            }
            var_f5 = lbl_8038780C;
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((sp30 * var_f4_4) + M2C_FIELD(arg0, f32 *, 0x84));
            if (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_5) {
                temp_f5_7 = (M2C_FIELD(&lbl_80227990, f32 *, 0x3C) / lbl_80387880) * lbl_80385B00;
                if (M2C_FIELD(&lbl_80227990, f32 *, 0x38) > temp_f0_5) {
                    var_f5 = temp_f5_7 * (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_5);
                } else {
                    temp_f4_10 = M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_5;
                    temp_f3_10 = (M2C_FIELD(&lbl_80227990, f32 *, 0x44) / lbl_80387880) * lbl_80385B00;
                    var_f5 = temp_f4_10 * (((temp_f4_10 / (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - M2C_FIELD(&lbl_80227990, f32 *, 0x38))) * (temp_f5_7 - temp_f3_10)) + temp_f3_10);
                }
            }
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((sp34 * var_f5) + M2C_FIELD(arg0, f32 *, 0x88));
            if ((M2C_FIELD(arg0, f32 *, 0x110) > lbl_8038780C) && (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_5) && (M2C_FIELD(arg0, f32 *, 0x2FC) < lbl_8038780C)) {
                temp_r6_3 = M2C_FIELD(arg0, u8 *, 0xE6);
                if (temp_r6_3 < 4U) {
                    fn_8004600C(arg0, 0U, 0x46U, (u32) temp_r6_3, -1U);
                } else {
                    fn_8004600C(arg0, 0U, 0x2BCU, (u32) temp_r6_3, -1U);
                }
                M2C_FIELD(arg0, f32 *, 0x2FC) = (f32) lbl_80387808;
            }
        }
        var_f3_4 = lbl_8038780C;
        if (temp_f31 > var_f3_4) {
            temp_f0_6 = temp_f26 - temp_f31;
            if (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_6) {
                temp_f5_8 = (M2C_FIELD(&lbl_80227990, f32 *, 0x3C) / lbl_80387880) * lbl_80385B00;
                if (M2C_FIELD(&lbl_80227990, f32 *, 0x38) > temp_f0_6) {
                    var_f3_4 = temp_f5_8 * (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_6);
                } else {
                    temp_f4_11 = M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_6;
                    temp_f3_11 = (M2C_FIELD(&lbl_80227990, f32 *, 0x44) / lbl_80387880) * lbl_80385B00;
                    var_f3_4 = temp_f4_11 * (((temp_f4_11 / (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - M2C_FIELD(&lbl_80227990, f32 *, 0x38))) * (temp_f5_8 - temp_f3_11)) + temp_f3_11);
                }
            }
            var_f4_5 = lbl_8038780C;
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((sp38 * var_f3_4) + M2C_FIELD(arg0, f32 *, 0x80));
            if (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_6) {
                temp_f5_9 = (M2C_FIELD(&lbl_80227990, f32 *, 0x3C) / lbl_80387880) * lbl_80385B00;
                if (M2C_FIELD(&lbl_80227990, f32 *, 0x38) > temp_f0_6) {
                    var_f4_5 = temp_f5_9 * (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_6);
                } else {
                    temp_f4_12 = M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_6;
                    temp_f3_12 = (M2C_FIELD(&lbl_80227990, f32 *, 0x44) / lbl_80387880) * lbl_80385B00;
                    var_f4_5 = temp_f4_12 * (((temp_f4_12 / (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - M2C_FIELD(&lbl_80227990, f32 *, 0x38))) * (temp_f5_9 - temp_f3_12)) + temp_f3_12);
                }
            }
            var_f5_2 = lbl_8038780C;
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (((u32) sp3C * var_f4_5) + M2C_FIELD(arg0, f32 *, 0x84));
            if (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_6) {
                temp_f5_10 = (M2C_FIELD(&lbl_80227990, f32 *, 0x3C) / lbl_80387880) * lbl_80385B00;
                if (M2C_FIELD(&lbl_80227990, f32 *, 0x38) > temp_f0_6) {
                    var_f5_2 = temp_f5_10 * (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_6);
                } else {
                    temp_f4_13 = M2C_FIELD(&lbl_80227990, f32 *, 0x40) - temp_f0_6;
                    temp_f3_13 = (M2C_FIELD(&lbl_80227990, f32 *, 0x44) / lbl_80387880) * lbl_80385B00;
                    var_f5_2 = temp_f4_13 * (((temp_f4_13 / (M2C_FIELD(&lbl_80227990, f32 *, 0x40) - M2C_FIELD(&lbl_80227990, f32 *, 0x38))) * (temp_f5_10 - temp_f3_13)) + temp_f3_13);
                }
            }
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) (((u32) sp40 * var_f5_2) + M2C_FIELD(arg0, f32 *, 0x88));
            if ((M2C_FIELD(arg0, f32 *, 0x110) > lbl_8038780C) && (M2C_FIELD(&lbl_80227990, f32 *, 0x40) > temp_f0_6) && (M2C_FIELD(arg0, f32 *, 0x2FC) < lbl_8038780C)) {
                temp_r6_4 = M2C_FIELD(arg0, u8 *, 0xE6);
                if (temp_r6_4 < 4U) {
                    fn_8004600C(arg0, 1U, 0x46U, (u32) temp_r6_4, -1U);
                } else {
                    fn_8004600C(arg0, 1U, 0x2BCU, (u32) temp_r6_4, -1U);
                }
                M2C_FIELD(arg0, f32 *, 0x2FC) = (f32) lbl_80387808;
            }
        }
    }
    var_f3_5 = lbl_8038780C;
    if (var_f3_5 < temp_f28) {
        temp_f0_7 = temp_f27 - temp_f28;
        if (M2C_FIELD(&lbl_80227990, f32 *, 0x10) > temp_f0_7) {
            temp_f5_11 = (M2C_FIELD(&lbl_80227990, f32 *, 0xC) / lbl_80387880) * lbl_80385B00;
            if (M2C_FIELD(&lbl_80227990, f32 *, 8) > temp_f0_7) {
                var_f3_5 = temp_f5_11 * (M2C_FIELD(&lbl_80227990, f32 *, 0x10) - temp_f0_7);
            } else {
                temp_f4_14 = M2C_FIELD(&lbl_80227990, f32 *, 0x10) - temp_f0_7;
                temp_f3_14 = (M2C_FIELD(&lbl_80227990, f32 *, 0x14) / lbl_80387880) * lbl_80385B00;
                var_f3_5 = temp_f4_14 * (((temp_f4_14 / (M2C_FIELD(&lbl_80227990, f32 *, 0x10) - M2C_FIELD(&lbl_80227990, f32 *, 8))) * (temp_f5_11 - temp_f3_14)) + temp_f3_14);
            }
        }
        var_f4_6 = lbl_8038780C;
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((sp44 * var_f3_5) + M2C_FIELD(arg0, f32 *, 0x80));
        if (M2C_FIELD(&lbl_80227990, f32 *, 0x10) > temp_f0_7) {
            temp_f5_12 = (M2C_FIELD(&lbl_80227990, f32 *, 0xC) / lbl_80387880) * lbl_80385B00;
            if (M2C_FIELD(&lbl_80227990, f32 *, 8) > temp_f0_7) {
                var_f4_6 = temp_f5_12 * (M2C_FIELD(&lbl_80227990, f32 *, 0x10) - temp_f0_7);
            } else {
                temp_f4_15 = M2C_FIELD(&lbl_80227990, f32 *, 0x10) - temp_f0_7;
                temp_f3_15 = (M2C_FIELD(&lbl_80227990, f32 *, 0x14) / lbl_80387880) * lbl_80385B00;
                var_f4_6 = temp_f4_15 * (((temp_f4_15 / (M2C_FIELD(&lbl_80227990, f32 *, 0x10) - M2C_FIELD(&lbl_80227990, f32 *, 8))) * (temp_f5_12 - temp_f3_15)) + temp_f3_15);
            }
        }
        var_f3_6 = lbl_8038780C;
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((sp48 * var_f4_6) + M2C_FIELD(arg0, f32 *, 0x84));
        if (M2C_FIELD(&lbl_80227990, f32 *, 0x10) > temp_f0_7) {
            temp_f4_16 = (M2C_FIELD(&lbl_80227990, f32 *, 0xC) / lbl_80387880) * lbl_80385B00;
            if (M2C_FIELD(&lbl_80227990, f32 *, 8) > temp_f0_7) {
                var_f3_6 = temp_f4_16 * (M2C_FIELD(&lbl_80227990, f32 *, 0x10) - temp_f0_7);
            } else {
                temp_f3_16 = M2C_FIELD(&lbl_80227990, f32 *, 0x10) - temp_f0_7;
                temp_f2_3 = (M2C_FIELD(&lbl_80227990, f32 *, 0x14) / lbl_80387880) * lbl_80385B00;
                var_f3_6 = temp_f3_16 * (((temp_f3_16 / (M2C_FIELD(&lbl_80227990, f32 *, 0x10) - M2C_FIELD(&lbl_80227990, f32 *, 8))) * (temp_f4_16 - temp_f2_3)) + temp_f2_3);
            }
        }
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((sp4C * var_f3_6) + M2C_FIELD(arg0, f32 *, 0x88));
    }
    var_f3_7 = lbl_8038780C;
    if (temp_f29 > var_f3_7) {
        temp_f0_8 = temp_f27 - temp_f29;
        if (M2C_FIELD(&lbl_80227990, f32 *, 0x28) > temp_f0_8) {
            temp_f5_13 = (M2C_FIELD(&lbl_80227990, f32 *, 0x24) / lbl_80387880) * lbl_80385B00;
            if (M2C_FIELD(&lbl_80227990, f32 *, 0x20) > temp_f0_8) {
                var_f3_7 = temp_f5_13 * (M2C_FIELD(&lbl_80227990, f32 *, 0x28) - temp_f0_8);
            } else {
                temp_f4_17 = M2C_FIELD(&lbl_80227990, f32 *, 0x28) - temp_f0_8;
                temp_f3_17 = (M2C_FIELD(&lbl_80227990, f32 *, 0x2C) / lbl_80387880) * lbl_80385B00;
                var_f3_7 = temp_f4_17 * (((temp_f4_17 / (M2C_FIELD(&lbl_80227990, f32 *, 0x28) - M2C_FIELD(&lbl_80227990, f32 *, 0x20))) * (temp_f5_13 - temp_f3_17)) + temp_f3_17);
            }
        }
        var_f4_7 = lbl_8038780C;
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((sp50 * var_f3_7) + M2C_FIELD(arg0, f32 *, 0x80));
        if (M2C_FIELD(&lbl_80227990, f32 *, 0x28) > temp_f0_8) {
            temp_f5_14 = (M2C_FIELD(&lbl_80227990, f32 *, 0x24) / lbl_80387880) * lbl_80385B00;
            if (M2C_FIELD(&lbl_80227990, f32 *, 0x20) > temp_f0_8) {
                var_f4_7 = temp_f5_14 * (M2C_FIELD(&lbl_80227990, f32 *, 0x28) - temp_f0_8);
            } else {
                temp_f4_18 = M2C_FIELD(&lbl_80227990, f32 *, 0x28) - temp_f0_8;
                temp_f3_18 = (M2C_FIELD(&lbl_80227990, f32 *, 0x2C) / lbl_80387880) * lbl_80385B00;
                var_f4_7 = temp_f4_18 * (((temp_f4_18 / (M2C_FIELD(&lbl_80227990, f32 *, 0x28) - M2C_FIELD(&lbl_80227990, f32 *, 0x20))) * (temp_f5_14 - temp_f3_18)) + temp_f3_18);
            }
        }
        var_f3_8 = lbl_8038780C;
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((sp54 * var_f4_7) + M2C_FIELD(arg0, f32 *, 0x84));
        if (M2C_FIELD(&lbl_80227990, f32 *, 0x28) > temp_f0_8) {
            temp_f4_19 = (M2C_FIELD(&lbl_80227990, f32 *, 0x24) / lbl_80387880) * lbl_80385B00;
            if (M2C_FIELD(&lbl_80227990, f32 *, 0x20) > temp_f0_8) {
                var_f3_8 = temp_f4_19 * (M2C_FIELD(&lbl_80227990, f32 *, 0x28) - temp_f0_8);
            } else {
                temp_f3_19 = M2C_FIELD(&lbl_80227990, f32 *, 0x28) - temp_f0_8;
                temp_f2_4 = (M2C_FIELD(&lbl_80227990, f32 *, 0x2C) / lbl_80387880) * lbl_80385B00;
                var_f3_8 = temp_f3_19 * (((temp_f3_19 / (M2C_FIELD(&lbl_80227990, f32 *, 0x28) - M2C_FIELD(&lbl_80227990, f32 *, 0x20))) * (temp_f4_19 - temp_f2_4)) + temp_f2_4);
            }
        }
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((sp58 * var_f3_8) + M2C_FIELD(arg0, f32 *, 0x88));
    }
    return 0U;
}
