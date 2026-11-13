#include "types.h"

extern f32 lbl_80385B00;
extern void __restrict[0] lbl_80385EC0;
extern const f32 lbl_80388448;
extern f32 lbl_8038844C;
extern const f32 lbl_80388460;
extern f32 lbl_80388464;

u32 fn_80089B70(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 var_f1;
    f32 var_f2;
    f32 var_f5;
    f32 var_f8;
    u32 var_r3;

    var_r3 = arg0;
    if ((void *) lbl_80385EC0 != NULL) {
        if (var_r3 != 0) {
            M2C_FIELD(lbl_80385EC0, f32 *, 0x184) = (f32) M2C_FIELD(var_r3, f32 *, 0);
            M2C_FIELD(lbl_80385EC0, f32 *, 0x188) = (f32) M2C_FIELD(var_r3, f32 *, 4);
            M2C_FIELD(lbl_80385EC0, f32 *, 0x18C) = (f32) M2C_FIELD(var_r3, f32 *, 8);
        } else {
            M2C_FIELD(lbl_80385EC0, f32 *, 0x184) = (f32) M2C_FIELD(lbl_80385EC0, f32 *, 0x38);
            M2C_FIELD(lbl_80385EC0, f32 *, 0x188) = (f32) M2C_FIELD(lbl_80385EC0, f32 *, 0x3C);
            M2C_FIELD(lbl_80385EC0, f32 *, 0x18C) = (f32) M2C_FIELD(lbl_80385EC0, f32 *, 0x40);
        }
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (farg0 == lbl_80388448) {
            M2C_FIELD(lbl_80385EC0, f32 *, 0x190) = (f32) (farg0 / lbl_80388460);
        } else {
            M2C_FIELD(lbl_80385EC0, f32 *, 0x190) = (f32) (M2C_FIELD(lbl_80385EC0, f32 *, 0x48) / lbl_80388460);
        }
        var_r3 = (u32) lbl_80385EC0;
        M2C_FIELD(var_r3, f32 *, 0x194) = farg1;
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (farg1 == lbl_80388448) {
            M2C_FIELD(lbl_80385EC0, f32 *, 0x194) = (f32) lbl_80388464;
            temp_f0 = M2C_FIELD(lbl_80385EC0, f32 *, 0x194);
            if (lbl_80385B00 < temp_f0) {
                temp_f9 = M2C_FIELD(lbl_80385EC0, f32 *, 0x190);
                temp_f10 = M2C_FIELD(lbl_80385EC0, f32 *, 0x48);
                temp_f4 = lbl_80385B00 * __fres(temp_f0);
                temp_f8 = M2C_FIELD(lbl_80385EC0, f32 *, 0x3C) * temp_f10;
                temp_f5 = M2C_FIELD(lbl_80385EC0, f32 *, 0x38) * temp_f10;
                temp_f2 = M2C_FIELD(lbl_80385EC0, f32 *, 0x40) * temp_f10;
                temp_f8_2 = (((M2C_FIELD(lbl_80385EC0, f32 *, 0x188) * temp_f9) - temp_f8) * temp_f4) + temp_f8;
                temp_f5_2 = (((M2C_FIELD(lbl_80385EC0, f32 *, 0x184) * temp_f9) - temp_f5) * temp_f4) + temp_f5;
                temp_f2_2 = (((M2C_FIELD(lbl_80385EC0, f32 *, 0x18C) * temp_f9) - temp_f2) * temp_f4) + temp_f2;
                var_f1 = (temp_f2_2 * temp_f2_2) + ((temp_f5_2 * temp_f5_2) + (temp_f8_2 * temp_f8_2));
                if (var_f1 > lbl_80388448) {
                    temp_f0_2 = (f32) __frsqrte(var_f1);
                    var_f1 *= temp_f0_2;
                    var_f5 = temp_f5_2 * temp_f0_2;
                    var_f8 = temp_f8_2 * temp_f0_2;
                    var_f2 = temp_f2_2 * temp_f0_2;
                } else {
                    var_f5 = lbl_80388448;
                    var_f2 = lbl_8038844C;
                    var_f8 = lbl_80388448;
                }
                M2C_FIELD(lbl_80385EC0, f32 *, 0x38) = var_f5;
                M2C_FIELD(lbl_80385EC0, f32 *, 0x3C) = var_f8;
                M2C_FIELD(lbl_80385EC0, f32 *, 0x40) = var_f2;
                M2C_FIELD(lbl_80385EC0, f32 *, 0x48) = var_f1;
                M2C_FIELD(lbl_80385EC0, f32 *, 0x194) = (f32) (M2C_FIELD(lbl_80385EC0, f32 *, 0x194) - lbl_80385B00);
                return (u32) lbl_80385EC0;
            }
            M2C_FIELD(lbl_80385EC0, f32 *, 0x38) = (f32) M2C_FIELD(lbl_80385EC0, f32 *, 0x184);
            M2C_FIELD(lbl_80385EC0, f32 *, 0x3C) = (f32) M2C_FIELD(lbl_80385EC0, f32 *, 0x188);
            M2C_FIELD(lbl_80385EC0, f32 *, 0x40) = (f32) M2C_FIELD(lbl_80385EC0, f32 *, 0x18C);
            M2C_FIELD(lbl_80385EC0, f32 *, 0x48) = (f32) M2C_FIELD(lbl_80385EC0, f32 *, 0x190);
            M2C_FIELD(lbl_80385EC0, f32 *, 0x194) = (f32) lbl_80388448;
            return (u32) lbl_80385EC0;
        }
        /* Duplicate return node #15. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
