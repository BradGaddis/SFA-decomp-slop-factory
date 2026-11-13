#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void *__restrict lbl_80386408;
extern u8 *lbl_8038640C;
extern f32 lbl_8038A418;
extern f32 lbl_8038A41C;
extern const f32 lbl_8038A424;
extern f32 lbl_8038A428;
extern const f32 lbl_8038A42C;
extern f32 lbl_8038A460;
extern const f32 lbl_8038A464;
extern const f32 lbl_8038A468;

u32 fn_80112D24(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 var_f1;
    f32 var_f2;
    f32 var_f4;
    f32 var_f5;
    f32 var_f6;
    f32 var_f7;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r5;
    void *__restrict temp_r3_2;
    u8 *temp_r4;
    u8 *temp_r5_2;
    u32 b0;

    if (((void *) lbl_8038640C != NULL) && ((s32) arg0 >= 0)) {
        if ((s32) arg0 >= 4) {
            return arg0;
        }
        if ((s32) arg1 >= 0) {
            if ((s32) arg1 >= 4) {
                return arg0;
            }
            M2C_FIELD(lbl_8038640C, f32 *, 0x1DC) = (f32) lbl_8038A418;
            M2C_FIELD(lbl_8038640C, u32 *, 0x19C) = arg1;
            temp_r5 = M2C_FIELD(lbl_80386408, s32 *, 0x34);
            if (!temp_r5) {
                temp_r3 = arg0 * 0x10;
                M2C_FIELD(lbl_80386408, s32 *, 0x34) = (s32) (temp_r5 + 1);
                temp_r0 = arg1 * 0x10;
                temp_r5_2 = lbl_8038640C + 0x3C;
                temp_r4 = lbl_8038640C + 0x38;
                var_f4 = *(temp_r5_2 + temp_r3) + lbl_8038A464;
                var_f5 = *(temp_r5_2 + temp_r0) + lbl_8038A464;
                var_f1 = *(temp_r4 + temp_r3) + lbl_8038A460;
                var_f6 = lbl_8038A424;
                var_f7 = lbl_8038A42C;
                var_f2 = *(temp_r4 + temp_r0) + lbl_8038A460;
                if ((var_f4 == var_f5) && (var_f4 < var_f7)) {
                    var_f7 = lbl_8038A428;
                } else if ((var_f4 == var_f5) && (var_f4 > lbl_8038A42C)) {
                    var_f7 = lbl_8038A418;
                } else if ((var_f1 == var_f2) && (var_f1 < lbl_8038A424)) {
                    var_f6 = lbl_8038A468;
                } else if ((var_f1 == var_f2) && (var_f1 > lbl_8038A424)) {
                    var_f6 = lbl_8038A418;
                }
            } else {
                M2C_FIELD(lbl_80386408, s32 *, 0x34) = 1;
                temp_r3_2 = lbl_8038640C + (arg1 * 0x10);
                var_f4 = M2C_FIELD(lbl_8038640C, f32 *, 0x94);
                var_f5 = M2C_FIELD(temp_r3_2, f32 *, 0x3C) + lbl_8038A464;
                var_f1 = M2C_FIELD(lbl_8038640C, f32 *, 0x90);
                var_f2 = M2C_FIELD(temp_r3_2, f32 *, 0x38) + lbl_8038A460;
                var_f6 = lbl_8038A424;
                var_f7 = lbl_8038A42C;
                if ((var_f4 == var_f5) && (var_f4 < var_f7)) {
                    var_f7 = lbl_8038A428;
                } else if ((var_f4 == var_f5) && (var_f4 > lbl_8038A42C)) {
                    var_f7 = lbl_8038A418;
                } else if ((var_f1 == var_f2) && (var_f1 < lbl_8038A424)) {
                    var_f6 = lbl_8038A468;
                } else if ((var_f1 == var_f2) && (var_f1 > lbl_8038A424)) {
                    var_f6 = lbl_8038A418;
                }
            }
            M2C_FIELD(lbl_8038640C, f32 *, 0x1B0) = var_f1;
            M2C_FIELD(lbl_8038640C, f32 *, 0x1B4) = var_f4;
            M2C_FIELD(lbl_8038640C, f32 *, 0x1B8) = farg7;
            M2C_FIELD(lbl_8038640C, f32 *, 0x1C0) = var_f6;
            M2C_FIELD(lbl_8038640C, f32 *, 0x1C4) = var_f7;
            M2C_FIELD(lbl_8038640C, f32 *, 0x1C8) = farg7;
            M2C_FIELD(lbl_8038640C, f32 *, 0x1D0) = var_f2;
            M2C_FIELD(lbl_8038640C, f32 *, 0x1D4) = var_f5;
            M2C_FIELD(lbl_8038640C, f32 *, 0x1D8) = farg7;
            M2C_FIELD(lbl_8038640C, f32 *, 0x1D8) = (f32) lbl_8038A41C;
            M2C_FIELD(lbl_8038640C, f32 *, 0x1C8) = (f32) lbl_8038A41C;
            M2C_FIELD(lbl_8038640C, f32 *, 0x1B8) = (f32) lbl_8038A41C;
            return (u32) lbl_8038640C;
        }
        /* Duplicate return node #34. Try simplifying control flow for better match */
        return arg0;
    }
    return arg0;
}
