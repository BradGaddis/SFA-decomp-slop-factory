#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 *lbl_80385190;
extern f32 lbl_80385DD4;
extern const f32 lbl_80387DE8;
extern f32 lbl_80387DEC;
extern const f32 lbl_80387E48;
extern f64 lbl_80387E50;

u32 fn_80068C7C(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 var_f29;
    f32 var_f30;
    f32 var_f30_2;
    f32 var_f31;
    f64 temp_f1;
    f64 temp_f1_4;
    f64 var_f1;
    f64 var_f1_2;
    void *temp_r5;

    var_f29 = farg0;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (farg1 == lbl_80387DEC) {
        var_f30_2 = var_f29;
        var_f31 = lbl_80385DD4;
        if ((s32) arg1 == 0) {
            var_f31 += var_f29;
        }
        if (var_f29 < lbl_80387DEC) {
            var_f30_2 = -var_f29;
        }
        sp8 = M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(lbl_80385190, f32 *, 0x50);
        spC = M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(lbl_80385190, f32 *, 0x54);
        sp10 = M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(lbl_80385190, f32 *, 0x58);
        fn_80013160(&sp8, &sp8, lbl_80385190 + 0x2C);
        if (sp10 > var_f30_2) {
            return M2C_BITWISE(u32, lbl_80387E48);
        }
        temp_f1 = fabs(sp10);
        temp_f6 = M2C_FIELD(lbl_80385190, f32 *, 0x94);
        temp_f5 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
        if (((f32) ((f64) temp_f5 * fabs(sp8)) > (f32) (((f64) temp_f6 * temp_f1) + (f64) var_f30_2)) || ((f32) ((f64) temp_f5 * fabs(spC)) > (f32) (((f64) M2C_FIELD(lbl_80385190, f32 *, 0x20) * ((f64) temp_f6 * temp_f1)) + (f64) var_f30_2))) {
            return M2C_BITWISE(u32, lbl_80387E48);
        }
        temp_f2 = (sp10 * sp10) + ((sp8 * sp8) + (spC * spC));
        if (temp_f2 > (var_f31 * var_f31)) {
            return M2C_BITWISE(u32, lbl_80387DE8);
        }
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (sp10 == lbl_80387DEC) {
            return M2C_BITWISE(u32, lbl_80387DEC);
        }
        if (lbl_80387DEC == temp_f2) {
            var_f1_2 = lbl_80387E50;
        } else {
            var_f1_2 = (f64) temp_f2 * __frsqrte(temp_f2);
        }
        return M2C_BITWISE(u32, (f32) (__fres(var_f31) * var_f1_2));
    }
    var_f30 = farg1;
    temp_r5 = lbl_80385190 + 0x2C;
    if ((s32) arg1 == 0) {
        var_f30 += var_f29;
    }
    if (var_f29 < lbl_80387DEC) {
        var_f29 = -var_f29;
    }
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(temp_r5, f32 *, 0x24);
    sp14 = temp_f1_2;
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(temp_r5, f32 *, 0x28);
    sp18 = temp_f1_3;
    temp_f3 = M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(temp_r5, f32 *, 0x2C);
    sp1C = temp_f3;
    temp_f31 = (temp_f3 * temp_f3) + ((temp_f1_2 * temp_f1_2) + (temp_f1_3 * temp_f1_3));
    if (temp_f31 > (var_f30 * var_f30)) {
        return M2C_BITWISE(u32, lbl_80387E48);
    }
    fn_80013160(&sp14, &sp14, temp_r5);
    if (sp1C > var_f29) {
        return M2C_BITWISE(u32, lbl_80387E48);
    }
    temp_f1_4 = fabs(sp1C);
    temp_f4 = M2C_FIELD(lbl_80385190, f32 *, 0x94);
    temp_f5_2 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
    if (((f32) ((f64) temp_f5_2 * fabs(sp14)) > (f32) (((f64) temp_f4 * temp_f1_4) + (f64) var_f29)) || ((f32) ((f64) temp_f5_2 * fabs(sp18)) > (f32) (((f64) M2C_FIELD(lbl_80385190, f32 *, 0x20) * ((f64) temp_f4 * temp_f1_4)) + (f64) var_f29))) {
        return M2C_BITWISE(u32, lbl_80387E48);
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (sp1C == lbl_80387DEC) {
        return M2C_BITWISE(u32, lbl_80387DEC);
    }
    if (lbl_80387DEC == temp_f31) {
        var_f1 = lbl_80387E50;
    } else {
        var_f1 = (f64) temp_f31 * __frsqrte(temp_f31);
    }
    return M2C_BITWISE(u32, (f32) (__fres(var_f30) * var_f1));
}
