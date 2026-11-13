#include "types.h"
extern u32 spAA;
extern u32 spBC;
extern u32 spC0;
extern u32 spD4;
extern u32 spB0;

__declspec(section ".data") extern M2C_UNK lbl_80227990;
extern M2C_UNK lbl_803851F8;
extern const f32 lbl_8038780C;
extern const f32 lbl_80387810;
extern f32 lbl_80387814;
extern f32 lbl_8038781C;
extern const f32 lbl_80387830;
extern const f32 lbl_80387834;
extern const f32 lbl_8038789C;
extern const f32 lbl_803878F8;
extern f32 lbl_803878FC;
extern f32 lbl_80387900;

u32 fn_8004E73C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 spB8;
    M2C_UNK spA4;
    M2C_UNK sp70;
    f32 sp6C;
    s32 sp68;
    s32 sp64;
    f32 temp_f4_2;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    s16 spC;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 sp38;
    s16 spA;
    s16 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 sp60;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r0;
    u32 var_r4;

    if (M2C_FIELD(arg0, f32 *, 0x2E4) > lbl_8038780C) {
        return 0U;
    }
    sp68 = 0;
    sp64 = (s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2C4));
    sp6C = lbl_803878F8 * (lbl_803878FC * (lbl_80387834 * M2C_FIELD(arg0, f32 *, 0x110)));
    fn_8003C754(&sp58, &sp64);
    sp58 += M2C_FIELD(arg0, f32 *, 0x80);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x84);
    sp5C += temp_f3;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x88);
    sp60 += temp_f2;
    if (fn_800610CC(arg0 + 0x80, (u32) &sp58, (u32) &spA4, arg0, 2U, lbl_80387814, temp_f2, temp_f3, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)) != 0) {
        return 0U;
    }
    *((s32 *) &sp4C) = lbl_8038780C;
    sp50 = lbl_80387810;
    sp54 = lbl_8038780C;
    temp_ret = fn_80061F84((u32) &sp58, (u32) &sp4C, (u32) &spA4, arg0, 2U, lbl_8038789C, lbl_80387900, lbl_8038780C, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    temp_f1 = M2C_BITWISE(f32, temp_ret);
    if (temp_f1 < lbl_8038780C) {
        return 0U;
    }
    if (spB0 < M2C_BITWISE(f32, fn_8015EFD0(0x3000U, (u32) (u64) temp_ret, temp_f1))) {
        return 0U;
    }
    if (spD4 != 0U) {
        return 0U;
    }
    temp_f31 = M2C_FIELD(fn_8005751C(), f32 *, 8);
    temp_f1_2 = spB8 * spB8;
    temp_f2_2 = M2C_FIELD(fn_8005751C(), f32 *, 8) * temp_f31;
    if (((temp_f1_2 + (spC0 * spC0)) > temp_f2_2) || (fn_8006F280((u32) &spB8, 0U, temp_f1_2, temp_f2_2) < 0)) {
        var_r0 = 1U;
    } else {
        var_r0 = 0U;
    }
    if (var_r0 != 0U) {
        return 0U;
    }
    sp58 = spB8;
    *((s32 *) &sp5C) = spBC;
    *((s32 *) &sp60) = spC0;
    /* add `extern f32 fn_80061EE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_80061EE4(lbl_80387814, spBC, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    temp_f1_3 = M2C_BITWISE(f32, temp_ret_2);
    if (temp_f1_3 > lbl_8038780C) {
        if (spB0 < M2C_BITWISE(f32, fn_8015EFD0(0x3000U, (u32) (u64) temp_ret_2, temp_f1_3))) {
            return 0U;
        }
        sp58 = spB8;
        sp5C = spBC;
        sp60 = spC0;
        goto block_20;
    }
block_20:
    temp_f30 = M2C_FIELD(&lbl_80227990, f32 *, 0x30);
    temp_f31_2 = (M2C_FIELD(&lbl_80227990, f32 *, 0) + M2C_FIELD(&lbl_80227990, f32 *, 0x18)) * lbl_80387830;
    sp10 = sp58;
    sp18 = sp60;
    spC = 0;
    spA = 0;
    sp14 = lbl_8038789C + (sp5C + temp_f31_2);
    sp8 = 0;
    sp1C = temp_f30;
    sp20 = temp_f31_2;
    sp24 = temp_f30;
    fn_80063C28((s32) &sp10, (s32) &sp8, 0, (s32) &sp1C, (s32) &sp70, (s32) arg0, 2);
    if (M2C_ERROR(/* Read from unset register $f1 */) > lbl_8038780C) {
        var_r4 = 0U;
    } else {
        temp_f31_3 = temp_f31_2 * lbl_80387814;
        temp_f4 = sp5C + temp_f31_3;
        sp28 = lbl_8038780C;
        temp_f3_2 = temp_f4 + *((u8 *)&lbl_803851F8 + (M2C_FIELD(arg0, u8 *, 0x155) * 4));
        sp2C = lbl_80387810;
        sp14 = temp_f3_2;
        sp30 = lbl_8038780C;
        if (M2C_BITWISE(f32, fn_80061F84((u32) &sp10, (u32) &sp28, (u32) &sp70, arg0, 2U, temp_f30, temp_f31_3, temp_f3_2, temp_f4, lbl_8038780C)) > lbl_8038780C) {
            var_r4 = 0U;
        } else {
            var_r4 = 1U;
            M2C_FIELD(arg0, f32 *, 0x33C) = sp58;
            M2C_FIELD(arg0, f32 *, 0x340) = (f32) (sp5C + *((u8 *)&lbl_803851F8 + (M2C_FIELD(arg0, u8 *, 0x155) * 4)));
            M2C_FIELD(arg0, f32 *, 0x344) = sp60;
        }
    }
    if (var_r4 == 0U) {
        return 0U;
    }
    temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x33C);
    sp40 = temp_f4_2;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x340) - *((u8 *)&lbl_803851F8 + (M2C_FIELD(arg0, u8 *, 0x155) * 4));
    sp44 = lbl_80387830 + temp_f0;
    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x344);
    sp48 = temp_f2_3;
    sp34 = temp_f4_2;
    sp38 = temp_f0 - lbl_80387830;
    sp3C = temp_f2_3;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_BITWISE(f32, fn_80061EE4(lbl_8038789C, temp_f2_3, lbl_80387830, temp_f4_2, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))) == lbl_8038780C) {
        return 0U;
    }
    if (spAA == 0x1F) {
        return 0U;
    }
    return spD4 == 0U;
}
