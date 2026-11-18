#include "types.h"
extern u32 unkspC;

__declspec(section ".data") extern M2C_UNK lbl_8021CDE8;
extern const f64 lbl_8038B5B0;
extern const f64 lbl_8038B5B8;
extern f64 lbl_8038B5C0;
extern f64 lbl_8038B5C8;
extern const f64 lbl_8038B5D0;
extern const f64 lbl_8038B5D8;

extern M2C_UNK unksp1C;
extern M2C_UNK unksp14;
u32 fn_801FF030(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f64 sp18;
    f64 sp10;
    f64 sp8;
    f32 var_f2;
    f64 temp_f0;
    f64 temp_f13;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f31;
    f64 temp_f4;
    f64 temp_f6;
    f64 temp_f7;
    s32 temp_r6;
    s32 temp_r7;

  sp8 = (f64) farg0;
     var_f2 = farg1;
    temp_r7 = M2C_BITWISE(s32, sp8);
    temp_r6 = temp_r7 & ~0x80000000;
    if ((temp_r6 < 0x3E300000) && ((s32) !farg0)) {
        if (((arg0 + 1) | (temp_r6 | unkspC)) == 0) {
            return M2C_BITWISE(u32, (lbl_8038B5B0 / fabs(farg0)));
        }
        if ((s32) arg0 == 1) {
            return M2C_BITWISE(u32, farg0);
        }
        return M2C_BITWISE(u32, (lbl_8038B5B8 / (f64) farg0));
    }
    if (0x3FE59428 <= temp_r6) {
        if (!(temp_r7 >= 0)) {
            var_f2 = -var_f2;
            sp8 = -sp8;
        }
        temp_f0 = lbl_8038B5C8 - (f64) var_f2;
        var_f2 = (f32) lbl_8038B5D0;
        temp_f1_2 = lbl_8038B5C0 - sp8;
        sp18 = temp_f1_2;
        sp8 = temp_f0 + temp_f1_2;
    }
    temp_f13 = sp8 * sp8;
    temp_f31 = temp_f13 * temp_f13;
    temp_f1_3 = temp_f13 * sp8;
    sp18 = temp_f13;
    temp_f6 = (M2C_FIELD(&lbl_8021CDE8, f64 *, 0) * temp_f1_3) + ((temp_f13 * ((temp_f1_3 * ((temp_f31 * ((temp_f31 * ((temp_f31 * ((temp_f31 * ((temp_f31 * M2C_FIELD(&lbl_8021CDE8, f64 *, 0x58)) + M2C_FIELD(&lbl_8021CDE8, f64 *, 0x48))) + M2C_FIELD(&lbl_8021CDE8, f64 *, 0x38))) + M2C_FIELD(&lbl_8021CDE8, f64 *, 0x28))) + M2C_FIELD(&lbl_8021CDE8, f64 *, 0x18))) + M2C_FIELD(&lbl_8021CDE8, f64 *, 8) + (temp_f13 * ((temp_f31 * ((temp_f31 * ((temp_f31 * ((temp_f31 * ((temp_f31 * M2C_FIELD(&lbl_8021CDE8, f64 *, 0x60)) + M2C_FIELD(&lbl_8021CDE8, f64 *, 0x50))) + M2C_FIELD(&lbl_8021CDE8, f64 *, 0x40))) + M2C_FIELD(&lbl_8021CDE8, f64 *, 0x30))) + M2C_FIELD(&lbl_8021CDE8, f64 *, 0x20))) + M2C_FIELD(&lbl_8021CDE8, f64 *, 0x10))))) + (f64) var_f2)) + (f64) var_f2);
    temp_f1 = sp8 + temp_f6;
    keep the source, add -opt nocse so 0x3FE59428 is reloaded per chain {
        temp_f7 = (f64) arg0;
        return M2C_BITWISE(u32, ((f64) (1 - (((u32) temp_r7 >> 0x1EU) & 2)) * -((lbl_8038B5D8 * (sp8 - (((temp_f1 * temp_f1) / (temp_f1 + temp_f7)) - temp_f6))) - temp_f7)));
    }
    if ((s32) arg0 == 1) {
        return M2C_BITWISE(u32, temp_f1);
    }
    sp18 = temp_f1;
    temp_f4 = lbl_8038B5B8 / temp_f1;
    unksp1C = 0;
    sp10 = temp_f4;
    unksp14 = 0;
    return M2C_BITWISE(u32, ((temp_f4 * ((sp10 * (temp_f6 - (sp18 - sp8))) + ((sp10 * sp18) + lbl_8038B5B0))) + sp10));
}
