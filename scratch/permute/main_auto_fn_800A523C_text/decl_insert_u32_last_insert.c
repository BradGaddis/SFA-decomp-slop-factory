#include "types.h"

f32 fn_8015D214(s32);                               /* extern */
extern f32 lbl_80385AA8;
extern s32 lbl_80386028;
extern u8 lbl_8038602C;
extern const f32 lbl_80388C20;
extern f32 lbl_80388C38;
extern const f32 lbl_80388C40;
extern f32 lbl_80388C44;
extern const f32 lbl_80388C48;
extern f32 lbl_80388DD0;
extern const f32 lbl_80388DD4;
extern const f32 lbl_80388DE0;
extern const f32 lbl_80388DE4;
extern f32 lbl_80388DE8;
extern f32 lbl_80388DEC;
extern const f64 lbl_80388DF0;
extern const f64 lbl_80388DF8;
extern f32 lbl_80388E00;
extern const f32 lbl_80388E04;
extern const f32 lbl_80388E08;
extern const f32 lbl_80388E0C;
extern f32 lbl_80388E10;
extern f32 lbl_80388E14;
extern f32 lbl_80388E18;

void fn_800A523C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 sp140;
    s32 sp134;
    s32 sp130;
    f32 sp12C;
    f32 sp128;
    f32 sp124;
    f32 sp120;
    s32 sp11C;
    s32 sp118;
    f32 sp114;
    f32 sp110;
    f32 sp10C;
    f32 sp108;
    f32 sp104;
    f32 sp100;
    f32 spF8;
    f32 spF4;
    f32 spF0;
    M2C_UNK spB0;
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    M2C_UNK sp80;
    M2C_UNK sp70;
    M2C_UNK sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 *temp_r5;
    f32 *var_r7;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f18;
    f32 temp_f19;
    f32 temp_f19_2;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_18;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f20;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f5;
    f32 temp_f7;
    f32 temp_f9;
    f32 var_f13;
    f32 var_f19;
    f32 var_f1;
    f32 var_f21;
    f32 var_f2;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f7;
    f64 temp_f1_12;
    f64 temp_f1_13;
    f64 temp_f1_14;
    f64 temp_f1_15;
    f64 temp_f1_16;
    f64 temp_f1_17;
    f64 temp_f1_19;
    f64 temp_f1_20;
    f64 temp_f1_21;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r8;
    s32 var_ctr;
    s32 var_f3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r8;
    u32 temp_r30;
    u32 temp_r3;
    u32 temp_r4;
    u32 temp_ret;
    u32 temp_ret_10;
    u32 temp_ret_11;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u32 temp_ret_9;
    void *temp_r6;
    u32 b0;

    u32 saved_reg_f28;
    u32 saved_reg_f27;
    u32 saved_reg_f26;
    u32 saved_reg_f25;
    u32 saved_reg_f24;
    u32 saved_reg_f23;
    u32 saved_reg_f22;
    u32 saved_reg_f21;
    u32 saved_reg_f20;
    u32 saved_reg_f19;
    u32 saved_reg_f18;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 saved_reg_f29;
    u32 saved_reg_r30;
    u32 sp88;
    u32 sp78;
    u32 saved_reg_lr;
    u32 spAC;
    u32 sp9C;
    u32 sp68;
    u32 sp170;
    u32 sp174;
    u32 sp350;
    u32 sp354;
    u32 sp144;
    u32 sp320;
    u32 sp324;
    u32 spE0;
    u32 spE4;
    u32 spE8;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x50) = (f64) saved_reg_f27;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x60) = (f64) saved_reg_f26;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x70) = (f64) saved_reg_f25;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x80) = (f64) saved_reg_f24;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x90) = (f64) saved_reg_f23;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0xA0) = (f64) saved_reg_f22;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0xB0) = (f64) saved_reg_f21;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0xC0) = (f64) saved_reg_f20;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0xD0) = (f64) saved_reg_f19;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0xE0) = (f64) saved_reg_f18;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0xE4) = (s32) saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0xE8) = (s32) saved_reg_r30;
    if ((s8) lbl_8038602C == 0) {
        lbl_80386028 = 0;
        lbl_8038602C = 1;
    }
    spA0 = lbl_80388C38;
    spA4 = lbl_80388C38;
    spA8 = lbl_80388C38;
    sp90 = M2C_FIELD(arg0, f32 *, 0x174);
    sp94 = lbl_80388C38;
    sp98 = lbl_80388C38;
    fn_8015CD34(lbl_80388C38);
    fn_8015CD34(fn_8015D214(arg0 + 0x130));
    fn_8015CDF8();
    fn_8015E974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    if (sp88 > lbl_80388DD0) {
        fn_8015CD98();
        fn_8015CD98();
        return;
    }
    fn_8015E974(sp88, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    if (sp78 > lbl_80388DD0) {
        fn_8015CD98();
        fn_8015CD98();
        return;
    }
    if (sp88 > lbl_80388DD0) {
        temp_f3 = sp88 - lbl_80388DD0;
        temp_f2 = sp88 - sp78;
        temp_f1 = spA0;
        var_f19 = temp_f3 / temp_f2;
        spA0 = (var_f19 * (sp90 - temp_f1)) + temp_f1;
        fn_8015E974(temp_f1, temp_f2, temp_f3, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    } else {
        var_f19 = lbl_80388C38;
    }
    if (sp78 > lbl_80388DD0) {
        temp_f2_2 = sp88 - lbl_80388DD0;
        temp_f1_2 = sp88 - sp78;
        var_f21 = temp_f2_2 / temp_f1_2;
        sp90 = (var_f21 * (sp90 - spA0)) + spA0;
        fn_8015E974(temp_f1_2, temp_f2_2, sp88, spA0, M2C_ERROR(/* Read from unset register $f5 */));
    } else {
        var_f21 = sp90 / M2C_FIELD(arg0, f32 *, 0xD0);
    }
    fn_8015D1C4();
    fn_8015CE2C();
    sp34 = lbl_80388C38;
    temp_f1_3 = ((M2C_FIELD(arg0, f32 *, 0x178) - lbl_80388C44) * var_f19) + lbl_80388C44;
    sp38 = lbl_80388C38;
    sp30 = farg0 * temp_f1_3;
    fn_8015E974(temp_f1_3, lbl_80388C44, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    sp24 = lbl_80388C38;
    temp_f1_4 = ((M2C_FIELD(arg0, f32 *, 0x178) - lbl_80388C44) * var_f21) + lbl_80388C44;
    sp28 = lbl_80388C38;
    sp20 = farg0 * temp_f1_4;
    fn_8015E974(temp_f1_4, lbl_80388C44, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    temp_f20 = sp30 / sp88;
    temp_f19 = sp20 / sp78;
    temp_f31 = (lbl_80388DD4 * var_f21) + lbl_80388C48;
    fn_8015CD98();
    fn_8015E8A8(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    temp_ret = fn_8015E904(&sp60, &sp60);
    fn_801FFD40(temp_ret, (s32) (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */), M2C_ERROR(/* Unable to find stack arg 0xc in block */), M2C_ERROR(/* Unable to find stack arg 0x10 in block */), M2C_ERROR(/* Unable to find stack arg 0x14 in block */));
    temp_f29 = (f32) M2C_ERROR(/* Read from unset register $f1 */);
    fn_8015EB54((u32) &sp90, (u32) &sp90, M2C_BITWISE(f32, fn_8015EB54((u32) &spA0, (u32) &spA0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    temp_ret_2 = fn_8015F1BC(sp94 - spA4, sp90 - spA0, sp94);
    temp_r4 = (u32) (u64) temp_ret_2;
    temp_r30 = temp_ret_2;
    temp_r3 = temp_r30 + 0x4000;
    sp58 = spA8;
    sp48 = sp98;
    sp50 = spA0;
    sp54 = spA4;
    sp5C = spAC;
    sp58 = -sp88;
    sp40 = sp90;
    sp44 = sp94;
    sp4C = sp9C;
    sp48 = -sp78;
    temp_ret_3 = fn_8015EFD0(temp_r3, temp_r4, sp9C);
    temp_f1_5 = M2C_BITWISE(f32, temp_ret_3);
    temp_f28 = (temp_f20 * temp_f1_5) + sp50;
    temp_ret_4 = fn_8015F068(temp_r30 + 0x4000, (u32) (u64) temp_ret_3, temp_f1_5);
    temp_f1_6 = M2C_BITWISE(f32, temp_ret_4);
    temp_f27 = (temp_f20 * temp_f1_6) + sp54;
    temp_ret_5 = fn_8015EFD0(temp_r30 + 0xC000, (u32) (u64) temp_ret_4, temp_f1_6);
    temp_f1_7 = M2C_BITWISE(f32, temp_ret_5);
    temp_f25 = (temp_f20 * temp_f1_7) + sp50;
    temp_ret_6 = fn_8015F068(temp_r30 + 0xC000, (u32) (u64) temp_ret_5, temp_f1_7);
    temp_f1_8 = M2C_BITWISE(f32, temp_ret_6);
    temp_f24 = (temp_f20 * temp_f1_8) + sp54;
    temp_ret_7 = fn_8015EFD0(temp_r30 + 0x4000, (u32) (u64) temp_ret_6, temp_f1_8);
    temp_f1_9 = M2C_BITWISE(f32, temp_ret_7);
    temp_ret_8 = fn_8015F068(temp_r30 + 0x4000, (u32) (u64) temp_ret_7, temp_f1_9);
    temp_f1_10 = M2C_BITWISE(f32, temp_ret_8);
    temp_ret_9 = fn_8015EFD0(temp_r30 + 0xC000, (u32) (u64) temp_ret_8, temp_f1_10);
    temp_f1_11 = M2C_BITWISE(f32, temp_ret_9);
    temp_f7 = sp48 - sp58;
    var_r7 = &sp140;
    temp_f9 = ((temp_f19 * M2C_BITWISE(f32, fn_8015F068(temp_r30 + 0xC000, (u32) (u64) temp_ret_9, temp_f1_11))) + sp44) - temp_f24;
    temp_r5 = var_r7;
    var_r8 = 0;
    var_r3 = 0x30;
    var_ctr = 6;
    do {
        temp_r6 = temp_r5 + (var_r3 + 0x10);
        M2C_FIELD(var_r7, f32 *, 0x40) = (f32) M2C_FIELD(arg0, f32 *, 0x190);
        M2C_FIELD(var_r7, f32 *, 0x44) = (f32) M2C_FIELD(arg0, f32 *, 0x194);
        M2C_FIELD(var_r7, f32 *, 0x48) = (f32) M2C_FIELD(arg0, f32 *, 0x198);
        M2C_FIELD(var_r7, f32 *, 0x4C) = (f32) M2C_FIELD(arg0, f32 *, 0x19C);
        M2C_FIELD(var_r7, f32 *, 0x10) = (f32) M2C_FIELD(temp_r6, f32 *, 0);
        M2C_FIELD(var_r7, f32 *, 0x14) = (f32) M2C_FIELD(temp_r6, f32 *, 4);
        var_f13 = (lbl_80388C44 - temp_f29) * (lbl_80388C48 + (((temp_f31 - lbl_80388C48) * (f32) (var_r8 + 1)) / lbl_80388DE0));
        M2C_FIELD(var_r7, f32 *, 0x18) = (f32) M2C_FIELD(temp_r6, f32 *, 8);
        M2C_FIELD(var_r7, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r6, f32 *, 0xC);
        if (var_f13 < lbl_80388C38) {
            var_f13 = lbl_80388C38;
        } else if (var_f13 > lbl_80388C44) {
            var_f13 = lbl_80388C44;
        }
        temp_r8 = var_r8;
        M2C_FIELD(var_r7, f32 *, 0x4C) = var_f13;
        var_r3 += 0x60;
        var_r8 += 1;
        M2C_FIELD(var_r7, f32 *, 0x1C) = var_f13;
        temp_f18 = (f32) temp_r8 / lbl_80388DE0;
        M2C_FIELD(var_r7, f32 *, 0) = (temp_f18 * (((temp_f19 * temp_f1_9) + sp40) - temp_f28)) + temp_f28;
        M2C_FIELD(var_r7, f32 *, 4) = (f32) ((temp_f18 * (((temp_f19 * temp_f1_10) + sp44) - temp_f27)) + temp_f27);
        M2C_FIELD(var_r7, f32 *, 8) = (f32) ((temp_f18 * temp_f7) + sp58);
        M2C_FIELD(var_r7, f32 *, 0x20) = (f32) lbl_80388DE4;
        M2C_FIELD(var_r7, f32 *, 0x24) = (f32) lbl_80388C38;
        M2C_FIELD(var_r7, f32 *, 0x30) = (f32) ((temp_f18 * (((temp_f19 * temp_f1_11) + sp40) - temp_f25)) + temp_f25);
        M2C_FIELD(var_r7, f32 *, 0x34) = (f32) ((temp_f18 * temp_f9) + temp_f24);
        M2C_FIELD(var_r7, f32 *, 0x38) = (f32) ((temp_f18 * temp_f7) + sp58);
        M2C_FIELD(var_r7, f32 *, 0x50) = (f32) lbl_80388DE4;
        M2C_FIELD(var_r7, f32 *, 0x54) = (f32) lbl_80388DE8;
        var_r7 += 0x60;
        var_ctr -= 1;
    } while (var_ctr != 0);
    fn_80171A34((u32) &sp140, var_r8 * 2, 0x1000126EU, 0x02000114U);
    sp120 = M2C_FIELD(arg0, f32 *, 0x190);
    sp124 = M2C_FIELD(arg0, f32 *, 0x194);
    temp_f0 = lbl_80388C40 * farg0 * lbl_80388DEC;
    sp128 = M2C_FIELD(arg0, f32 *, 0x198);
    sp12C = M2C_FIELD(arg0, f32 *, 0x19C);
    sp104 = lbl_80388C38;
    sp100 = lbl_80388C38;
    sp108 = lbl_80388DE8;
    sp10C = lbl_80388DE8;
    sp118 = 0;
    sp11C = 4;
    sp130 = 0x02000114;
    sp134 = 0x1000126E;
    spF0 = lbl_80388C38;
    spF4 = lbl_80388C38;
    spF8 = lbl_80388C38;
    sp114 = temp_f0;
    sp110 = temp_f0;
    fn_8015CD34(lbl_80388DE8);
    fn_8015D214(arg0 + 0xF0);
    fn_80170E18((u32) &spF0);
    fn_8015CD98();
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (sp68 == lbl_80388C38) {
        temp_f2_3 = sp170 - sp140;
        temp_f0_2 = sp174 - sp144;
        spF0 = sp50;
        spF4 = sp54;
        var_f4 = (temp_f2_3 * temp_f2_3) + (temp_f0_2 * temp_f0_2);
        spF8 = sp58;
        if (var_f4 > lbl_80388C38) {
            temp_f1_12 = __frsqrte(var_f4);
            temp_f1_13 = lbl_80388DF0 * temp_f1_12 * -(((f64) var_f4 * (temp_f1_12 * temp_f1_12)) - lbl_80388DF8);
            temp_f1_14 = lbl_80388DF0 * temp_f1_13 * -(((f64) var_f4 * (temp_f1_13 * temp_f1_13)) - lbl_80388DF8);
            var_f4 = (f32) ((f64) var_f4 * (lbl_80388DF0 * temp_f1_14 * -(((f64) var_f4 * (temp_f1_14 * temp_f1_14)) - lbl_80388DF8)));
        } else if (var_f4 < lbl_80388C38) {
            var_f4 = lbl_80385AA8;
        } else {
            sp18 = var_f4;
            temp_r3_2 = M2C_BITWISE(s32, sp18) & 0x7F800000;
            switch (temp_r3_2) {                    /* switch 1; irregular */
            case 0x7F800000:                        /* switch 1 */
                if (M2C_BITWISE(s32, sp18) & 0x7FFFFF) {
                    var_r0 = 1;
                } else {
                    var_r0 = 2;
                }
                break;
            case 0x0:                               /* switch 1 */
                if (M2C_BITWISE(s32, sp18) & 0x7FFFFF) {
                    var_r0 = 5;
                } else {
                    var_r0 = 3;
                }
                break;
            default:                                /* switch 1 */
                var_r0 = 4;
                break;
            }
            if (var_r0 == 1) {
                var_f4 = lbl_80385AA8;
            }
        }
        sp12C = temp_f29;
        temp_f0_3 = lbl_80388C20 * temp_f29 * var_f4 * lbl_80388DEC;
        sp114 = temp_f0_3;
        sp110 = temp_f0_3;
        fn_8016F89C((u32) &spF0);
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (sp68 == lbl_80388C38) {
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (sp88 == lbl_80388E00) {
            temp_f2_4 = sp350 - sp320;
            temp_f3_2 = sp354 - sp324;
            var_f7 = (temp_f2_4 * temp_f2_4) + (temp_f3_2 * temp_f3_2);
            spF0 = (lbl_80388E04 * (sp40 - sp50)) + sp50;
            spF4 = (lbl_80388E04 * (sp44 - sp54)) + sp54;
            spF8 = (lbl_80388E04 * (sp48 - sp58)) + sp58;
            if (var_f7 > lbl_80388C38) {
                temp_f1_15 = __frsqrte(var_f7);
                temp_f1_16 = lbl_80388DF0 * temp_f1_15 * -(((f64) var_f7 * (temp_f1_15 * temp_f1_15)) - lbl_80388DF8);
                temp_f1_17 = lbl_80388DF0 * temp_f1_16 * -(((f64) var_f7 * (temp_f1_16 * temp_f1_16)) - lbl_80388DF8);
                var_f7 = (f32) ((f64) var_f7 * (lbl_80388DF0 * temp_f1_17 * -(((f64) var_f7 * (temp_f1_17 * temp_f1_17)) - lbl_80388DF8)));
            } else if (var_f7 < lbl_80388C38) {
                var_f7 = lbl_80385AA8;
            } else {
                sp14 = var_f7;
                temp_r3_3 = M2C_BITWISE(s32, sp14) & 0x7F800000;
                switch (temp_r3_3) {                /* switch 2; irregular */
                case 0x7F800000:                    /* switch 2 */
                    if (M2C_BITWISE(s32, sp14) & 0x7FFFFF) {
                        var_r0_2 = 1;
                    } else {
                        var_r0_2 = 2;
                    }
                    break;
                case 0x0:                           /* switch 2 */
                    if (M2C_BITWISE(s32, sp14) & 0x7FFFFF) {
                        var_r0_2 = 5;
                    } else {
                        var_r0_2 = 3;
                    }
                    break;
                default:                            /* switch 2 */
                    var_r0_2 = 4;
                    break;
                }
                if (var_r0_2 == 1) {
                    var_f7 = lbl_80385AA8;
                }
            }
            temp_f1_18 = lbl_80388E04 * (var_f7 * lbl_80388DEC);
            sp114 = temp_f1_18;
            sp110 = temp_f1_18;
            sp12C = ((lbl_80388E08 + sp88) / lbl_80388E08) * temp_f29;
            fn_8016F89C((u32) &spF0);
        }
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0xC4) != 0U) {
        fn_8015D214(arg0 + 0x40);
        fn_8015D25C(M2C_BITWISE(f32, fn_8015D840(M2C_FIELD(arg0, f32 *, 0x174) - lbl_80388E0C, lbl_80388C38, lbl_80388C38, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))));
        fn_8015D1C4();
        temp_ret_10 = fn_8015D840(spE0, spE4, spE8, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_801FFCA0(temp_ret_10, (s32) (u32) (u64) temp_ret_10, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
        temp_f2_5 = M2C_FIELD(arg0, f32 *, 0x1A8);
        temp_f5 = M2C_FIELD(arg0, f32 *, 0x1B0);
        var_f2 = temp_f2_5 * temp_f2_5;
        var_f1 = temp_f5 * temp_f5;
        temp_f3_3 = (lbl_80388E10 * (f32) M2C_ERROR(/* Read from unset register $f1 */)) / lbl_80388E14;
        var_f3 = (s32) temp_f3_3;
        var_f4_2 = var_f2 + var_f1;
        if (var_f4_2 > lbl_80388C38) {
            temp_f1_19 = __frsqrte(var_f4_2);
            var_f3 = M2C_BITWISE(s32, lbl_80388DF0);
            var_f2 = (f32) lbl_80388DF8;
            temp_f1_20 = M2C_BITWISE(f64, var_f3) * temp_f1_19 * -(((f64) var_f4_2 * (temp_f1_19 * temp_f1_19)) - (f64) var_f2);
            temp_f1_21 = M2C_BITWISE(f64, var_f3) * temp_f1_20 * -(((f64) var_f4_2 * (temp_f1_20 * temp_f1_20)) - (f64) var_f2);
            var_f1 = (f32) (M2C_BITWISE(f64, var_f3) * temp_f1_21);
            var_f4_2 = (f32) ((f64) var_f4_2 * ((f64) var_f1 * -(((f64) var_f4_2 * (temp_f1_21 * temp_f1_21)) - (f64) var_f2)));
        } else if (var_f4_2 < lbl_80388C38) {
            var_f4_2 = lbl_80385AA8;
        } else {
            sp10 = var_f4_2;
            temp_r3_4 = M2C_BITWISE(s32, sp10) & 0x7F800000;
            switch (temp_r3_4) {                    /* switch 3; irregular */
            case 0x7F800000:                        /* switch 3 */
                if (M2C_BITWISE(s32, sp10) & 0x7FFFFF) {
                    var_r0_3 = 1;
                } else {
                    var_r0_3 = 2;
                }
                break;
            case 0x0:                               /* switch 3 */
                if (M2C_BITWISE(s32, sp10) & 0x7FFFFF) {
                    var_r0_3 = 5;
                } else {
                    var_r0_3 = 3;
                }
                break;
            default:                                /* switch 3 */
                var_r0_3 = 4;
                break;
            }
            if (var_r0_3 == 1) {
                var_f4_2 = lbl_80385AA8;
            }
        }
        if (lbl_80388C38 == var_f4_2) {
            var_r3_2 = 0;
        } else {
            temp_f19_2 = M2C_FIELD(arg0, f32 *, 0x1A8) / var_f4_2;
            fn_801FFC80(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
            var_f3 = M2C_BITWISE(s32, (f32) M2C_ERROR(/* Read from unset register $f1 */));
            var_f1 = lbl_80388E14;
            var_f2 = lbl_80388E10 * M2C_BITWISE(f32, var_f3);
            var_r3_2 = (s32) (var_f2 / var_f1);
            if (temp_f19_2 < lbl_80388C38) {
                var_r3_2 = 0x10000 - var_r3_2;
            }
        }
        temp_ret_11 = fn_8015D484((u32) var_r3_2, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), var_f1, var_f2, M2C_BITWISE(f32, var_f3), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_8015D2A4((u32) (s32) temp_f3_3, (u32) (u64) temp_ret_11, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_11), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        spF0 = lbl_80388C38;
        spF4 = lbl_80388C38;
        spF8 = lbl_80388C38;
        sp12C = lbl_80388E18;
        sp130 = 0x02000114;
        temp_f0_4 = lbl_80388C40 * (farg0 * M2C_FIELD(arg0, f32 *, 0x178)) * lbl_80388DEC;
        sp114 = temp_f0_4;
        sp110 = temp_f0_4;
        fn_80170E18((u32) &spF0);
    }
    fn_8015CD98();
}
