#include "types.h"

extern M2C_UNK fn_8015D214();
f32 fn_8015EAE8(f32 *, f32 *);                      /* extern */
extern const f32 lbl_80385B08;
extern const f32 lbl_803871EC;
extern const f32 lbl_803871F8;
extern const f32 lbl_80387200;
extern f32 lbl_8038726C;
extern const f32 lbl_80387270;
extern f32 lbl_80387274;
extern const f32 lbl_80387278;

u32 fn_8002D2D0(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    u32 saved_reg_f31;
    f32 var_f3;
    u32 temp_r31;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r3;

    u32 saved_reg_lr;
    f32 temp_f6;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x18) = (s32) saved_reg_r30;
    temp_f2 = M2C_FIELD(arg1, f32 *, 0);
    temp_f1 = M2C_FIELD(arg1, f32 *, 8);
    sp30 = temp_f2;
    sp34 = lbl_803871EC;
    temp_f4 = lbl_803871EC * lbl_80387200;
    sp38 = temp_f1;
    temp_f5 = temp_f2 * lbl_80387200;
    temp_f3 = temp_f1 * lbl_80387200;
    temp_f1_2 = lbl_803871EC - temp_f4;
    sp14 = lbl_803871EC;
    temp_f0 = lbl_8038726C * M2C_FIELD(arg0, f32 *, 0x2B4) * lbl_80385B08;
    sp10 = temp_f0;
    temp_f2_2 = temp_f0 - temp_f5;
    temp_f6 = M2C_FIELD(arg0, f32 *, 0x2B0);
    sp18 = temp_f6;
    sp30 = temp_f5;
    sp34 = temp_f4;
    sp38 = temp_f3;
    sp10 = temp_f2_2;
    *((s32 *) &sp14) = temp_f1_2;
    sp18 = temp_f6 - temp_f3;
    fn_8015D214(arg0 + 0x40, temp_f1_2, temp_f2_2, temp_f3, temp_f4, temp_f5, temp_f6, lbl_803871EC);
    temp_f1_3 = M2C_BITWISE(f32, fn_8015ECE4(fn_8015EAE8(&sp10, &sp10), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1_3 == lbl_80387200) {
        temp_f3_2 = lbl_80387200 / temp_f1_3;
        sp10 *= temp_f3_2;
        sp14 *= temp_f3_2;
        sp18 *= temp_f3_2;
    }
    temp_f2_3 = M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x20C) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) + sp10);
    M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) + sp14);
    temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x214);
    temp_f3_3 = temp_f4_2 + sp18;
    M2C_FIELD(arg0, f32 *, 0x214) = temp_f3_3;
    sp30 = temp_f2_3;
    sp34 = lbl_803871EC;
    sp38 = M2C_FIELD(arg1, f32 *, 8);
    temp_ret = fn_8015ECE4(lbl_803871EC, temp_f2_3, temp_f3_3, temp_f4_2);
    var_r3 = temp_ret;
    if (M2C_BITWISE(f32, temp_ret) > lbl_803871F8) {
        /* add `extern f32 fn_80031F94(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret_2 = fn_80031F94(sp30, sp38);
        temp_r31 = temp_ret_2 - M2C_FIELD(arg0, s32 *, 0x2E0);
        temp_f31 = M2C_BITWISE(f32, fn_8015F068(temp_r31, (u32) (u64) temp_ret_2, M2C_BITWISE(f32, temp_ret_2)));
        fn_8015D1C4();
        if (((s32) temp_r31 <= 0x4000) && ((s32) temp_r31 >= -0x4000)) {
            fn_8015D484(0x4000U, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        } else {
            fn_8015D484(-0x4000U, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        }
        fn_8015EAE8(&sp20, &sp30);
        var_f3 = lbl_80387270 * -temp_f31;
        if (var_f3 < lbl_80387274) {
            var_f3 = lbl_80387274;
        } else if (var_f3 > lbl_80387278) {
            var_f3 = lbl_80387278;
        }
        temp_f2_4 = sp20 * var_f3;
        temp_f1_4 = sp24 * var_f3;
        sp20 = temp_f2_4;
        sp24 = temp_f1_4;
        sp28 *= var_f3;
        temp_f1_5 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1_4, temp_f2_4, var_f3, M2C_ERROR(/* Read from unset register $f4 */)));
        if (temp_f1_5 > lbl_80387278) {
            temp_f3_4 = lbl_80387278 / temp_f1_5;
            sp20 *= temp_f3_4;
            sp24 *= temp_f3_4;
            sp28 *= temp_f3_4;
        }
        fn_8015D214(arg0 + 0x40);
        var_r3 = M2C_BITWISE(u32, fn_8015EAE8(&sp30, &sp20));
        temp_f2_5 = lbl_80385B08 * sp30;
        temp_f0_2 = sp38 * lbl_80385B08;
        sp30 = temp_f2_5;
        sp34 *= lbl_80385B08;
        sp38 = temp_f0_2;
        M2C_FIELD(arg0, f32 *, 0x20C) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) + temp_f2_5);
        M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) + sp34);
        M2C_FIELD(arg0, f32 *, 0x214) = (f32) (M2C_FIELD(arg0, f32 *, 0x214) + temp_f0_2);
    }
}
