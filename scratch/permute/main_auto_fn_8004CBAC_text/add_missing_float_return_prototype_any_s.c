#include "types.h"

M2C_UNK fn_80047C18(u32, M2C_UNK);                  /* extern */
extern volatile f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern f32 lbl_8038781C;
extern f32 lbl_8038782C;
extern const f32 lbl_80387838;
extern volatile f32 lbl_80387848;
extern const f32 lbl_80387850;
extern const f32 lbl_80387854;
extern const f32 lbl_8038786C;
extern volatile f32 lbl_8038788C;
extern const f32 lbl_8038789C;
extern const f32 lbl_803878A0;
extern const f32 lbl_803878A4;
extern const f32 lbl_803878A8;
extern const f32 lbl_803878AC;
extern const f32 lbl_803878B0;

u32 fn_8004CBAC(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 var_f1;
    f32 var_f2;
    f32 var_f31;
    f32 var_f3;
    f32 var_f4;
    s32 temp_r0;
    u32 temp_r3_2;
    u32 temp_r3;

    var_f3 = lbl_8038780C;
    M2C_FIELD(arg0, f32 *, 0x330) = (f32) -((lbl_8038786C * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x330));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x330);
    if (temp_f0 < var_f3) {

    } else {
        var_f3 = temp_f0;
    }
    M2C_FIELD(arg0, f32 *, 0x330) = var_f3;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2AC);
    switch (temp_r0) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) | 0x10);
        M2C_FIELD(arg0, s8 *, 0x334) = 2;
        M2C_FIELD(arg0, u32 *, 0x304) = 0U;
        M2C_FIELD(arg0, f32 *, 0x308) = (f32) lbl_8038780C;
        M2C_FIELD(arg0, s32 *, 0x31C) = 1;
        M2C_FIELD(arg0, s32 *, 0x318) = 1;
        M2C_FIELD(arg0, f32 *, 0x320) = (f32) M2C_FIELD(arg0, f32 *, 0x110);
        M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) lbl_80387808;
        fn_8003E69C((u32) M2C_FIELD(arg0, u8 *, 0xE6), 2U, lbl_80387838);
        M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
        /* fallthrough */
    case 1:
        var_f31 = lbl_80387808;
        M2C_FIELD(arg0, f32 *, 0x308) = (f32) (M2C_FIELD(arg0, f32 *, 0x308) + lbl_80385B08);
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x308) / lbl_8038789C;
        if (temp_f0_2 > var_f31) {

        } else {
            var_f31 = temp_f0_2;
        }
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x2C8);
        var_f2 = lbl_8038788C;
        M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) -((lbl_80387848 * (lbl_80385B00 * temp_f1)) - temp_f1);
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x2CC);
        M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) -((var_f2 * (lbl_80385B00 * temp_f1_2)) - temp_f1_2);
        if ((u32) M2C_FIELD(arg0, u32 *, 0x304) != 0U) {
            var_f2 = lbl_803878A4;
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) + lbl_803878A0);
            temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x110);
            if (temp_f0_3 > var_f2) {

            } else {
                var_f2 = temp_f0_3;
            }
            M2C_FIELD(arg0, f32 *, 0x110) = var_f2;
        } else {
            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x320);
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((var_f31 * (lbl_803878A4 - temp_f1_3)) + temp_f1_3);
        }
        fn_8004EC34(arg0, 0U, lbl_8038780C, var_f2, lbl_80387848, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (var_f31 == lbl_80387808) {
            spC = 0;
            sp8 = (s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2C4));
            sp10 = lbl_8038782C * (-lbl_80385B00 * M2C_FIELD(arg0, f32 *, 0x110));
            fn_8003C754(arg0 + 0x324, &sp8);
            M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
        }
        break;
    case 2:
        var_f4 = lbl_803878A4;
        M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) -((lbl_803878A8 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x2C8));
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x2CC);
        M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) -((lbl_8038788C * (lbl_80385B00 * temp_f2)) - temp_f2);
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) + lbl_803878A0);
        temp_f0_4 = M2C_FIELD(arg0, f32 *, 0x110);
        if (temp_f0_4 > var_f4) {

        } else {
            var_f4 = temp_f0_4;
        }
        M2C_FIELD(arg0, f32 *, 0x110) = var_f4;
        temp_r3_2 = fn_8004EC34(arg0, 1U, lbl_8038780C, temp_f2, lbl_8038788C, var_f4, farg4);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x2C8) == lbl_803878AC) {
            M2C_FIELD(arg0, f32 *, 0x2C8) = fn_8003C7E8((s32) temp_r3_2);
            fn_8003E580((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0U, lbl_803878B0);
            M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) & ~0x10);
            fn_80047C18(arg0, 3);
        }
        break;
    }
    if (M2C_FIELD(arg0, f32 *, 0x84) > M2C_FIELD(fn_8005751C(), f32 *, 0xC)) {
        temp_f31 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(fn_8005751C(), f32 *, 0xC);
        temp_f30 = M2C_FIELD(fn_8005751C(), f32 *, 0xC);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - M2C_BITWISE(f32, fn_8003C370(lbl_8038780C, M2C_FIELD(fn_8005751C(), f32 *, 0x14) - temp_f30, lbl_80387850, lbl_80387850, temp_f31)));
    }
    var_f1 = M2C_FIELD(fn_8005751C(), f32 *, 0x10);
    if (M2C_FIELD(arg0, f32 *, 0x84) < var_f1) {
        temp_f30_2 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(fn_8005751C(), f32 *, 0x10);
        temp_f31_2 = M2C_FIELD(fn_8005751C(), f32 *, 0x10);
        var_f1 = M2C_BITWISE(f32, fn_8003C370(lbl_8038780C, -M2C_FIELD(fn_8005751C(), f32 *, 0x18) + temp_f31_2, lbl_80387850, lbl_80387850, temp_f30_2));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - var_f1);
    }
    /* add `extern f32 fn_80046ABC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_80046ABC(arg0, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    if (M2C_FIELD(arg0, f32 *, 0x110) < (lbl_80387854 * M2C_FIELD(arg0, f32 *, 0x118))) {
        M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) lbl_8038780C;
    }
    return temp_r3;
}
