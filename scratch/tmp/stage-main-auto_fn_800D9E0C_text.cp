#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D9878(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, f32, f32, M2C_UNK);

extern "C" u32 sp28;
extern "C" u32 sp24;
extern "C" u32 sp34;
extern "C" u32 sp30;

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA270;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern "C" void *__restrict lbl_803861D8;
extern "C" void *__restrict lbl_803861E0;
extern "C" const f32 lbl_803894F0;
extern "C" f32 lbl_803894F4;
extern "C" const f32 lbl_803894FC;

extern "C" u32 fn_800D9E0C(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp2C;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 *var_r4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_r3;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f2;
    f32 var_f8;
    f32 var_f9;
    u8 var_r3;
    f64 temp_f3;

    var_f1 = farg0;
    *((s32 *) &temp_f31) = var_f1;
    var_r3 = 0;
    if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x70) != 0) {
        var_f1 = M2C_FIELD(lbl_803861E0, f32 *, 0x6C);
        if (var_f1 != lbl_803894F0) {
            var_r3 = 1;
        }
    }
    if (var_r3 != 0) {
        fn_800D9878((u32) &sp2C, arg0, arg1, var_f1, farg1, farg2, farg3, farg4, M2C_ERROR(/* Read from unset register $f6 */));
        *((s32 *) &sp44) = sp2C;
        *((s32 *) &sp48) = sp30;
        *((s32 *) &sp4C) = sp34;
        fn_800D9878((u32) &sp20, arg0, arg1 + 1, sp30, (f32)(sp2C) , (f32)(M2C_ERROR(/* Read from unset register $f3 */)) , (f32)(M2C_ERROR(/* Read from unset register $f4 */)) , (f32)(M2C_ERROR(/* Read from unset register $f5 */)) , M2C_ERROR(/* Read from unset register $f6 */));
        temp_f6 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x38) + ((sp4C * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28)) + ((sp44 * M2C_FIELD(&lbl_802FA2B0, f32 *, 8)) + (sp48 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18))));
        sp50 = sp20;
        temp_f5 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x34) + ((sp4C * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24)) + ((sp44 * M2C_FIELD(&lbl_802FA2B0, f32 *, 4)) + (sp48 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14))));
        sp54 = sp24;
        sp58 = sp28;
        var_f0 = lbl_803894F4 + temp_f31;
        sp44 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x30) + ((sp4C * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20)) + ((sp44 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0)) + (sp48 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10))));
        sp48 = temp_f5;
        sp4C = temp_f6;
        sp50 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x30) + ((sp28 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20)) + ((sp20 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0)) + (sp24 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10))));
        sp54 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x34) + ((M2C_FIELD * sp28(&lbl_802FA2B0, f32 *, 0x24)) + ((sp20 * M2C_FIELD(&lbl_802FA2B0, f32 *, 4)) + (sp24 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14))));
        sp58 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x38) + ((sp28 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28)) + ((sp20 * M2C_FIELD(&lbl_802FA2B0, f32 *, 8)) + (sp24 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18))));
    } else {
        var_f0 = farg1 * ((f32) M2C_FIELD(lbl_803861D8, u16 *, 0x4E) / lbl_803894FC);
        temp_f5_2 = var_f0 - temp_f31;
        temp_f2 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * temp_f5_2;
        temp_f6_2 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * temp_f5_2;
        temp_f7 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * temp_f5_2;
        sp44 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) + temp_f2;
        sp48 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) + temp_f6_2;
        sp4C = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) + temp_f7;
        sp50 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) - temp_f2;
        sp54 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) - temp_f6_2;
        sp58 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) - temp_f7;
    }
    var_f8 = lbl_803894F0;
    temp_f7_2 = M2C_FIELD(&lbl_802FA270, f32 *, 0x2C) * sp4C;
    if (temp_f7_2 != var_f8) {
        var_f8 = ((M2C_FIELD(&lbl_802FA270, f32 *, 0) * sp44) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x20) * sp4C)) / temp_f7_2;
        var_f9 = ((M2C_FIELD(&lbl_802FA270, f32 *, 0x14) * sp48) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x24) * sp4C)) / temp_f7_2;
    } else {
        var_f9 = var_f8;
    }
    var_f2 = lbl_803894F0;
    temp_f7_3 = M2C_FIELD(&lbl_802FA270, f32 *, 0x2C) * sp58;
    if (temp_f7_3 != var_f2) {
        var_f2 = ((M2C_FIELD(&lbl_802FA270, f32 *, 0) * sp50) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x20) * sp58)) / temp_f7_3;
        var_f1_2 = ((M2C_FIELD(&lbl_802FA270, f32 *, 0x14) * sp54) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x24) * sp58)) / temp_f7_3;
    } else {
        var_f1_2 = var_f2;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f31 == var_f0) {
        var_r4 = &sp14;
        sp1C = lbl_803894F0;
        sp14 = var_f8 - var_f2;
        sp18 = var_f1_2 - var_f9;
    } else {
        var_r4 = &sp8;
        sp10 = lbl_803894F0;
        sp8 = var_f2 - var_f8;
        spC = var_f9 - var_f1_2;
    }
    temp_r3 = M2C_FIELD(var_r4, f32 *, 4);
    sp38 = M2C_FIELD(var_r4, f32 *, 0);
    sp3C = temp_r3;
    sp40 = M2C_FIELD(var_r4, f32 *, 8);
    temp_f0 = (sp38 * sp38) + (sp3C * sp3C);
    if (temp_f0 != lbl_803894F0) {
        temp_f3 = (f64) temp_f31 * __frsqrte(temp_f0);
        sp38 = (f32) ((f64) sp38 * temp_f3);
        sp3C = (f32) ((f64) sp3C * temp_f3);
        sp40 = (f32) ((f64) sp40 * temp_f3);
    } else {
        sp3C = lbl_803894F0;
        sp40 = lbl_803894F0;
        sp38 = (f32) temp_f31;
    }
    temp_f8 = sp38;
    temp_f6_3 = sp3C;
    temp_f1 = -temp_f8;
    temp_f2_2 = temp_f8 + sp44;
    temp_f0_2 = -temp_f6_3;
    temp_f4 = temp_f6_3 + sp48;
    M2C_FIELD(arg2, f32 *, 0xC) = temp_f2_2;
    M2C_FIELD(arg2, f32 *, 0) = temp_f2_2;
    M2C_FIELD(arg2, f32 *, 0x10) = temp_f4;
    M2C_FIELD(arg2, f32 *, 4) = temp_f4;
    M2C_FIELD(arg2, f32 *, 0x14) = sp4C;
    M2C_FIELD(arg2, f32 *, 8) = sp4C;
    sp38 = temp_f1;
    temp_f2_3 = M2C_FIELD(arg2, f32 *, 0) + temp_f6_3;
    sp3C = temp_f0_2;
    M2C_FIELD(arg2, f32 *, 0) = temp_f2_3;
    M2C_FIELD(arg2, f32 *, 4) = (f32) (M2C_FIELD(arg2, f32 *, 4) - temp_f8);
    temp_f6_4 = (f32) temp_f0_2;
    M2C_FIELD(arg2, f32 *, 0xC) = (f32) (M2C_FIELD(arg2, f32 *, 0xC) - temp_f6_3);
    temp_f4_2 = temp_f6_4 + sp54;
    sp3C = -temp_f6_4;
    temp_f8_2 = (f32) temp_f1;
    M2C_FIELD(arg2, f32 *, 0x10) = (f32) (M2C_FIELD(arg2, f32 *, 0x10) + temp_f8);
    temp_f2_4 = temp_f8_2 + sp50;
    M2C_FIELD(arg2, f32 *, 0x24) = temp_f2_4;
    M2C_FIELD(arg2, f32 *, 0x18) = temp_f2_4;
    M2C_FIELD(arg2, f32 *, 0x28) = temp_f4_2;
    M2C_FIELD(arg2, f32 *, 0x1C) = temp_f4_2;
    M2C_FIELD(arg2, f32 *, 0x2C) = sp58;
    M2C_FIELD(arg2, f32 *, 0x20) = sp58;
    sp38 = -temp_f8_2;
    M2C_FIELD(arg2, f32 *, 0x18) = (f32) (M2C_FIELD(arg2, f32 *, 0x18) + temp_f6_4);
    M2C_FIELD(arg2, f32 *, 0x1C) = (f32) (M2C_FIELD(arg2, f32 *, 0x1C) - temp_f8_2);
    M2C_FIELD(arg2, f32 *, 0x24) = (f32) (M2C_FIELD(arg2, f32 *, 0x24) - temp_f6_4);
    M2C_FIELD(arg2, f32 *, 0x28) = (f32) (M2C_FIELD(arg2, f32 *, 0x28) + temp_f8_2);
    return M2C_BITWISE(u32, temp_r3);
}
