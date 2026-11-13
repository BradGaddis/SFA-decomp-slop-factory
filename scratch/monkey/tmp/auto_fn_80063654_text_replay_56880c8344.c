#include "types.h"

extern const f32 lbl_80387DA4;
extern f32 lbl_80387DB8;

u32 fn_80063654(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp10;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f12_4;
    f32 temp_f13;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f9;
    f64 temp_f13_2;
    f64 temp_f13_3;
    f64 temp_f7_3;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    u32 phi_r3;

    phi_r3 = arg0;
    if ((s16) *M2C_ERROR(/* Read from unset register $r7 */) > 0) {
        sp1C = M2C_ERROR(/* psq_l unimplemented */);
    } else {
        M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
        sp1C = -M2C_ERROR(/* psq_l unimplemented */);
    }
    temp_f26 = M2C_FIELD(arg1, f32 *, 4);
    temp_f25 = M2C_FIELD(arg1, f32 *, 0);
    temp_f24 = M2C_FIELD(arg1, f32 *, 8);
    temp_f7 = (sp1C * temp_f24) + ((sp14 * temp_f25) + (sp18 * temp_f26));
    if (temp_f7 < lbl_80387DB8) {
        temp_f12 = M2C_FIELD(arg0, f32 *, 4);
        temp_f31 = M2C_FIELD(arg0, f32 *, 0);
        temp_f28 = M2C_FIELD(arg0, f32 *, 8);
        temp_r4 = arg2 + (M2C_FIELD(M2C_ERROR(/* Read from unset register $r7 */), s16 *, 0xA) * 0xC);
        temp_f13 = M2C_FIELD(temp_r4, f32 *, 4);
        temp_f30 = M2C_FIELD(temp_r4, f32 *, 0);
        temp_f27 = M2C_FIELD(temp_r4, f32 *, 8);
        temp_f9 = (((temp_f27 - temp_f28) * sp1C) + (((temp_f30 - temp_f31) * sp14) + ((temp_f13 - temp_f12) * sp18))) * __fres(temp_f7);
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if ((temp_f9 == lbl_80387DA4) && (temp_f9 < farg1)) {
            temp_f6 = (temp_f25 * temp_f9) + temp_f31;
            temp_r3 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r7 */), s16 *, 2);
            temp_f7_2 = (temp_f26 * temp_f9) + temp_f12;
            temp_f8 = (temp_f24 * temp_f9) + temp_f28;
            sp20 = temp_f6 - temp_f30;
            sp24 = temp_f7_2 - temp_f13;
            sp28 = temp_f8 - temp_f27;
            if (temp_r3 > 0) {
                sp10 = M2C_ERROR(/* psq_l unimplemented */);
                phi_r3 = arg3 + ((temp_r3 - 1) * 6);
            } else {
                M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
                sp10 = -M2C_ERROR(/* psq_l unimplemented */);
                phi_r3 = arg3 - ((temp_r3 + 1) * 6);
            }
            M2C_ERROR(/* unknown instruction: ps_mul $f4, $f2, $f3 */);
            temp_f13_2 = ((f64) sp14 * M2C_ERROR(/* unknown instruction: ps_merge10 $f4, $f4, $f4 */)) + (((f64) sp1C * M2C_ERROR(/* unknown instruction: ps_msub $f4, $f0, $f1, $f4 */)) + ((f64) sp18 * (f64) ((M2C_ERROR(/* unknown instruction: ps_merge10 $f2, $f2, $f2 */) * M2C_ERROR(/* psq_l unimplemented */)) - (M2C_ERROR(/* psq_l unimplemented */) * M2C_ERROR(/* unknown instruction: ps_merge10 $f1, $f1, $f1 */)))));
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if ((f32) temp_f13_2 == lbl_80387DA4) {
                temp_r3_2 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r7 */), s16 *, 4);
                temp_r4_2 = arg2 + (M2C_FIELD(M2C_ERROR(/* Read from unset register $r7 */), s16 *, 0xC) * 0xC);
                sp20 = temp_f6 - M2C_FIELD(temp_r4_2, f32 *, 0);
                sp24 = temp_f7_2 - M2C_FIELD(temp_r4_2, f32 *, 4);
                sp28 = temp_f8 - M2C_FIELD(temp_r4_2, f32 *, 8);
                if (temp_r3_2 > 0) {
                    sp10 = M2C_ERROR(/* psq_l unimplemented */);
                    phi_r3 = arg3 + ((temp_r3_2 - 1) * 6);
                } else {
                    M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
                    sp10 = -M2C_ERROR(/* psq_l unimplemented */);
                    phi_r3 = arg3 - ((temp_r3_2 + 1) * 6);
                }
                M2C_ERROR(/* unknown instruction: ps_mul $f4, $f2, $f3 */);
                temp_f13_3 = ((f64) sp14 * M2C_ERROR(/* unknown instruction: ps_merge10 $f4, $f4, $f4 */)) + (((f64) sp1C * M2C_ERROR(/* unknown instruction: ps_msub $f4, $f0, $f1, $f4 */)) + ((f64) sp18 * (f64) ((M2C_ERROR(/* unknown instruction: ps_merge10 $f2, $f2, $f2 */) * M2C_ERROR(/* psq_l unimplemented */)) - (M2C_ERROR(/* psq_l unimplemented */) * M2C_ERROR(/* unknown instruction: ps_merge10 $f1, $f1, $f1 */)))));
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if ((f32) temp_f13_3 == lbl_80387DA4) {
                    temp_r3_3 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r7 */), s16 *, 6);
                    temp_r4_3 = arg2 + (M2C_FIELD(M2C_ERROR(/* Read from unset register $r7 */), s16 *, 0xE) * 0xC);
                    sp20 = temp_f6 - M2C_FIELD(temp_r4_3, f32 *, 0);
                    sp24 = temp_f7_2 - M2C_FIELD(temp_r4_3, f32 *, 4);
                    sp28 = temp_f8 - M2C_FIELD(temp_r4_3, f32 *, 8);
                    if (temp_r3_3 > 0) {
                        sp10 = M2C_ERROR(/* psq_l unimplemented */);
                        phi_r3 = arg3 + ((temp_r3_3 - 1) * 6);
                    } else {
                        M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
                        sp10 = -M2C_ERROR(/* psq_l unimplemented */);
                        phi_r3 = arg3 - ((temp_r3_3 + 1) * 6);
                    }
                    M2C_ERROR(/* unknown instruction: ps_mul $f4, $f2, $f3 */);
                    temp_f7_3 = ((f64) sp14 * M2C_ERROR(/* unknown instruction: ps_merge10 $f4, $f4, $f4 */)) + (((f64) sp1C * M2C_ERROR(/* unknown instruction: ps_msub $f4, $f0, $f1, $f4 */)) + ((f64) sp18 * (f64) ((M2C_ERROR(/* unknown instruction: ps_merge10 $f2, $f2, $f2 */) * M2C_ERROR(/* psq_l unimplemented */)) - (M2C_ERROR(/* psq_l unimplemented */) * M2C_ERROR(/* unknown instruction: ps_merge10 $f1, $f1, $f1 */)))));
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if ((f32) temp_f7_3 == lbl_80387DA4) {

                    } else {
                        temp_f25_2 = -farg0;
                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                        if ((f32) temp_f7_3 == temp_f25_2) {
                            temp_r0 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r7 */), s16 *, 0xA) * 0xC;
                            temp_r3_4 = arg2 + temp_r0;
                            temp_f12_2 = (sp10 * sp28) + ((sp8 * sp20) + (spC * sp24));
                            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                            phi_r3 = (u32) temp_r3_4;
                            if (temp_f12_2 == temp_f25_2) {
                                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                                if (temp_f12_2 == ((sp10 * (M2C_FIELD(temp_r3_4, f32 *, 8) - M2C_FIELD(temp_r4_3, f32 *, 8))) + ((sp8 * (*(arg2 + temp_r0) - M2C_FIELD(temp_r4_3, f32 *, 0))) + (spC * (M2C_FIELD(temp_r3_4, f32 *, 4) - M2C_FIELD(temp_r4_3, f32 *, 4)))) + farg0)) {

                                }
                            }
                        }
                    }
                } else {
                    temp_f24_2 = -farg0;
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if ((f32) temp_f13_3 == temp_f24_2) {
                        temp_r0_2 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r7 */), s16 *, 0xE) * 0xC;
                        temp_r3_5 = arg2 + temp_r0_2;
                        temp_f12_3 = (sp10 * sp28) + ((sp8 * sp20) + (spC * sp24));
                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                        phi_r3 = (u32) temp_r3_5;
                        if (temp_f12_3 == temp_f24_2) {
                            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                            if (temp_f12_3 == ((sp10 * (M2C_FIELD(temp_r3_5, f32 *, 8) - M2C_FIELD(temp_r4_2, f32 *, 8))) + ((sp8 * (*(arg2 + temp_r0_2) - M2C_FIELD(temp_r4_2, f32 *, 0))) + (spC * (M2C_FIELD(temp_r3_5, f32 *, 4) - M2C_FIELD(temp_r4_2, f32 *, 4)))) + farg0)) {

                            }
                        }
                    }
                }
            } else {
                temp_f24_3 = -farg0;
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if ((f32) temp_f13_2 == temp_f24_3) {
                    temp_r0_3 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r7 */), s16 *, 0xC) * 0xC;
                    temp_r3_6 = arg2 + temp_r0_3;
                    temp_f12_4 = (sp10 * sp28) + ((sp8 * sp20) + (spC * sp24));
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    phi_r3 = (u32) temp_r3_6;
                    if (temp_f12_4 == temp_f24_3) {
                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                        if (temp_f12_4 == ((sp10 * (M2C_FIELD(temp_r3_6, f32 *, 8) - M2C_FIELD(temp_r4, f32 *, 8))) + ((sp8 * (*(arg2 + temp_r0_3) - M2C_FIELD(temp_r4, f32 *, 0))) + (spC * (M2C_FIELD(temp_r3_6, f32 *, 4) - M2C_FIELD(temp_r4, f32 *, 4)))) + farg0)) {

                        }
                    }
                }
            }
        }
    }
    return phi_r3;
}