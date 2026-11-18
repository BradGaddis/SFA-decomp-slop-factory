#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_800D6E3C(u32);                           /* extern */
extern void *lbl_803861D8;
extern u32 lbl_803861DC;
extern void *lbl_803861E0;
extern M2C_UNK *lbl_803861E4;
extern const f32 lbl_803894B8;
extern const f32 lbl_803894D0;
extern const f32 lbl_803894D4;
extern volatile f32 lbl_803894D8;
extern const f32 lbl_803894DC;
extern f64 lbl_803894E0;

u32 fn_800D85B8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    M2C_UNK *temp_r5_2;
    M2C_UNK *var_r4_2;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    u8 var_r26;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 var_f1;
    u32 var_r4;
    f32 var_f26;
    f32 var_f27;
    f32 var_f2;
    f64 var_f0;
    f64 var_f0_2;
    u32 temp_r0;
    u32 temp_r3_2;
    f32 var_f25;
    u8 temp_r4_2;
    u8 temp_r6;
    f32 temp_f30;
    void *temp_r3;
    void *temp_r4;
    void *temp_r5;
    void *var_r3;
    void *temp_r6_2;

    if (lbl_803894B8 == M2C_FIELD(arg1, f32 *, 4)) {
        return 0U;
    }
    M2C_FIELD(arg1, f32 *, 0) = (f32) (M2C_FIELD(arg1, f32 *, 0) + farg0);
    temp_f4 = M2C_FIELD(arg1, f32 *, 0);
    if (temp_f4 < lbl_803894D0) {
        return (u32) (u8) ((M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), f32 *, 0) < lbl_803894D0) == 0);
    }
    temp_r4 = M2C_FIELD(arg0, void **, 0x10);
    var_f26 = lbl_803894D0;
    var_f25 = farg0;
    temp_f3 = M2C_FIELD(temp_r4, f32 *, 0);
    if (lbl_803894D0 == temp_f3) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        temp_f0 = (f32) M2C_BITWISE(f64, fn_801FF45C((u32) temp_r3, (u32) temp_r4, arg2, arg3, M2C_ERROR(/* Read from unset register $r7 */), M2C_FIELD(temp_r4, f32 *, 0x24) * M2C_FIELD(temp_r3, f32 *, 0x64)));
        var_f27 = temp_f0;
        M2C_FIELD(arg1, f32 *, 4) = temp_f0;
    } else if (temp_f3 < lbl_803894D0) {
        var_f27 = M2C_FIELD(temp_r4, f32 *, 0x24) * M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0x64);
        M2C_FIELD(arg1, f32 *, 4) = (f32) ((var_f27 * farg0) + M2C_FIELD(arg1, f32 *, 4));
    } else {
        temp_f5 = M2C_FIELD(temp_r4, f32 *, 0x24);
        temp_f2 = M2C_FIELD(temp_r4, f32 *, 0x28);
        temp_f6 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0x64);
        temp_f1 = temp_f2 - temp_f5;
        temp_f7 = temp_f6 * ((((temp_f4 - farg0) / temp_f3) * temp_f1) + temp_f5);
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (temp_f4 == temp_f3) {
            var_f27 = temp_f2 * temp_f6;
            var_f25 -= temp_f4 - temp_f3;
        } else {
            var_f27 = temp_f6 * (((temp_f4 / temp_f3) * temp_f1) + temp_f5);
        }
        M2C_FIELD(arg1, f32 *, 4) = (f32) ((var_f25 * (temp_f7 + var_f27) * lbl_803894D4) + M2C_FIELD(arg1, f32 *, 4));
        if (var_f25 != lbl_803894D0) {
            var_f26 = (temp_f7 - var_f27) / var_f25;
        }
    }
    temp_f31 = lbl_803894DC;
    temp_f30 = lbl_803894D8 * var_f26;
loop_58:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg1, f32 *, 4) == temp_f31) {
        var_r26 = 0;
        M2C_FIELD(arg1, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 4) - temp_f31);
        temp_r5 = M2C_FIELD(arg0, void **, 0x2C);
        if (temp_r5 != NULL) {
            temp_r4_2 = M2C_FIELD(temp_r5, u8 *, 4);
            if (temp_r4_2 < (u8) M2C_FIELD(arg0, u8 *, 0x36)) {
                M2C_FIELD(temp_r5, u8 *, 4) = (u8) (temp_r4_2 + 1);
                var_r26 = temp_r4_2;
                M2C_FIELD(temp_r5, u8 *, 5) = (u8) (M2C_FIELD(temp_r5, u8 *, 5) | (1 << temp_r4_2));
                goto block_20;
            }
        }
        /* add `extern f32 fn_800D73A8(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_2 = fn_800D73A8(arg0 + 0x28, M2C_FIELD(M2C_FIELD(arg0, void **, 4), u32 *, 0x40), (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76), M2C_ERROR(/* Read from unset register $r6 */));
        if (temp_r3_2 == 0) {
            var_r3 = NULL;
        } else {
            M2C_FIELD(temp_r3_2, s8 *, 4) = 1;
            M2C_FIELD(temp_r3_2, s8 *, 5) = 1;
block_20:
            M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) (arg0 + 0x2C);
            M2C_FIELD(arg0, u8 *, 0x34) = var_r26;
            lbl_803861D8 = M2C_FIELD(arg0, void **, 4);
            lbl_803861DC = arg0;
            lbl_803861E0 = M2C_FIELD(arg0, void **, 0x10);
loop_33:
            temp_r5_2 = (int *)(*M2C_FIELD(arg0, M2C_UNK **, 0x30));
            if (temp_r5_2 == NULL) {
                var_r3 = NULL;
            } else {
loop_28:
                temp_r6 = M2C_FIELD(arg0, u8 *, 0x34);
                if (temp_r6 >= (u8) M2C_FIELD(temp_r5_2, u8 *, 4)) {
                    var_r4 = 0U;
loop_31:
                    if (var_r4 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
                        var_r4 += 1;
                        M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
                        goto loop_31;
                    }
                    M2C_FIELD(arg0, u8 *, 0x34) = 0U;
                    goto loop_33;
                }
                if (M2C_FIELD(temp_r5_2, u8 *, 5) & (1 << temp_r6)) {
                    var_r4_2 = M2C_FIELD(temp_r5_2, M2C_UNK **, 0);
                    var_r3 = temp_r5_2 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r6) + 8);
                    if (var_r4_2 != NULL) {

                    } else {
                        var_r4_2 = NULL;
                    }
                    lbl_803861E4 = var_r4_2;
                } else {
                    M2C_FIELD(arg0, u8 *, 0x34) = (u8) (M2C_FIELD(arg0, u8 *, 0x34) + 1);
                    goto loop_28;
                }
            }
        }
        if (var_r3 != NULL) {
            if (lbl_803894D0 == M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), f32 *, 0)) {
                var_f2 = M2C_FIELD(arg1, f32 *, 0);
            } else if (var_f26 >= lbl_803894D0) {
                temp_f2_2 = -((temp_f30 * M2C_FIELD(arg1, f32 *, 4)) - (var_f27 * var_f27));
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (temp_f2_2 == lbl_803894D0) {
                    if (lbl_803894D0 == temp_f2_2) {
                        var_f0 = lbl_803894E0;
                    } else {
                        var_f0 = (f64) temp_f2_2 * __frsqrte(temp_f2_2);
                    }
                    var_f0_2 = (-var_f27 + var_f0) / (f64) var_f26;
                } else {
                    var_f0_2 = lbl_803894E0;
                }
                var_f2 = (f32) var_f0_2;
            } else if ((var_f27 >= lbl_803894D0) != 0) {
                var_f2 = M2C_FIELD(arg1, f32 *, 4) / var_f27;
            } else {
                var_f2 = lbl_803894D0;
            }
            temp_r6_2 = (void *) (arg2 + M2C_FIELD(M2C_FIELD(arg2, M2C_UNK *, 0), u8 *, 8));
            sp8 = M2C_FIELD(temp_r6_2, f32 *, 0);
            spC = M2C_FIELD(temp_r6_2, f32 *, 4);
            sp10 = M2C_FIELD(temp_r6_2, f32 *, 8);
            if ((var_f25 != lbl_803894D0) && ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x77) == 0)) {
                temp_f7_2 = var_f2 / var_f25;
                spC += M2C_FIELD(arg3, f32 *, 4) * temp_f7_2;
                sp8 += M2C_FIELD(arg3, f32 *, 0) * temp_f7_2;
                sp10 += M2C_FIELD(arg3, f32 *, 8) * temp_f7_2;
            }
            var_f1 = lbl_803894D0;
            temp_f3_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), f32 *, 0);
            if (!(((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1EU) & 1)) {

            } else {
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if ((M2C_FIELD(arg1, f32 *, 0) - var_f2) == temp_f3_2) {
                    var_f1 = lbl_803894DC;
                } else {
                    var_f1 = M2C_FIELD(arg1, f32 *, 0) / temp_f3_2;
                }
            }
            fn_800E19C0((u32) var_r3, arg2, (u32) &sp8, arg3, var_f1, var_f2, temp_f3_2, M2C_ERROR(/* Read from unset register $f4 */));
            M2C_FIELD(arg0, u8 *, 0x37) = (u8) (M2C_FIELD(arg0, u8 *, 0x37) + 1);
        }
        goto loop_58;
    }
    temp_r0 = (u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1FU;
    if (temp_r0 == 0) {
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (M2C_FIELD(arg1, f32 *, 0) == M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), f32 *, 0)) {
            fn_800D6E3C(arg1);
            return 0U;
        }
    }
    return (u32) (u8) (temp_r0 == 0);
}
