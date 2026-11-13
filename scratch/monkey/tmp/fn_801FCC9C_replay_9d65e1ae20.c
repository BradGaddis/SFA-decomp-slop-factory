#include "types.h"
extern u32 unkspC;

__declspec(section ".data") extern M2C_UNK lbl_8021CBA0;
extern const f64 lbl_8038B290;
extern const f64 lbl_8038B298;
extern f64 lbl_8038B2A0;
extern f64 lbl_8038B2A8;
extern const f64 lbl_8038B2B0;
extern const f64 lbl_8038B2B8;
extern const f64 lbl_8038B2C0;
extern const f64 lbl_8038B2C8;
extern f64 lbl_8038B2D0;
extern f64 lbl_8038B2D8;
extern f64 lbl_8038B2E0;
extern const f64 lbl_8038B2E8;
extern const f64 lbl_8038B2F0;
extern const f64 lbl_8038B2F8;

u32 fn_801FCC9C(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f64 sp10;                                       /* compiler-managed */
    f64 sp8;
    f32 var_f7;
    f32 var_f8;
    f64 temp_f2;
    f64 temp_f3;
    f64 temp_f6;
    s32 temp_r6;
    u32 temp_r4;
    u32 temp_r7;
    u32 temp_r8;

    var_f7 = farg6;
    var_f8 = farg7;
    sp8 = (f64) farg0;
    temp_r8 = M2C_BITWISE(u32, sp8);
    temp_r4 = temp_r8 & 0x7FFFFFFF;
    temp_r7 = temp_r8 >> 0x1FU;
    if (temp_r4 >= 0x40862E42U) {
        if (temp_r4 >= 0x7FF00000U) {
            if (((temp_r8 & 0xFFFFF) | unkspC) != 0) {
                return M2C_BITWISE(u32, (2.0 * (f64) farg0));
            }
            if ((s32) temp_r7 == 0) {
                return M2C_BITWISE(u32, farg0);
            }
            return M2C_BITWISE(u32, lbl_8038B290);
        }
        if (farg0 > (f32) lbl_8038B298) {
            return M2C_BITWISE(u32, lbl_8038B2A0);
        }
        if (farg0 < (f32) lbl_8038B2A8) {
            return M2C_BITWISE(u32, lbl_8038B290);
        }
        goto block_11;
    }
block_11:
    if (temp_r4 > 0x3FD62E42U) {
        if (temp_r4 < 0x3FF0A2B2U) {
            temp_r6 = temp_r7 * 8;
            var_f8 = (f32) *((u8 *)&lbl_8021CBA0 + 0x20 + temp_r6);
            var_f7 = (f32) (sp8 - *((u8 *)&lbl_8021CBA0 + 0x10 + temp_r6));
        } else {
            temp_f2 = (f64) (s32) ((lbl_8038B2B0 * sp8) + *((u8 *)&lbl_8021CBA0 + (temp_r7 * 8)));
            var_f7 = (f32) -((temp_f2 * M2C_FIELD(&lbl_8021CBA0, f64 *, 0x10)) - sp8);
            var_f8 = (f32) (temp_f2 * M2C_FIELD(&lbl_8021CBA0, f64 *, 0x20));
        }
        sp8 = (f64) var_f7 - (f64) var_f8;
        goto block_20;
    }
    if (temp_r4 < 0x3E300000U) {
        if ((f32) (lbl_8038B2B8 + sp8) > (f32) lbl_8038B2C0) {
            return M2C_BITWISE(u32, (lbl_8038B2C0 + sp8));
        }
        goto block_20;
    }
block_20:
    temp_f6 = sp8 * sp8;
    temp_f3 = -((temp_f6 * ((temp_f6 * ((temp_f6 * ((temp_f6 * ((lbl_8038B2E8 * temp_f6) + lbl_8038B2E0)) + lbl_8038B2D8)) + lbl_8038B2D0)) + lbl_8038B2C8)) - sp8);
    if ((s32) M2C_ERROR(/* Read from unset register $r6 */) == 0) {
        return M2C_BITWISE(u32, (lbl_8038B2C0 - (((sp8 * temp_f3) / (temp_f3 - lbl_8038B2F0)) - sp8)));
    }
    sp10 = lbl_8038B2C0 - (((f64) var_f8 - ((sp8 * temp_f3) / (lbl_8038B2F0 - temp_f3))) - (f64) var_f7);
    if ((s32) M2C_ERROR(/* Read from unset register $r6 */) >= -0x3FD) {
        sp10 = M2C_BITWISE(s32, sp10) + (M2C_ERROR(/* Read from unset register $r6 */) << 0x14);
        return M2C_BITWISE(u32, M2C_BITWISE(f64, sp10));
    }
    sp10 += (M2C_ERROR(/* Read from unset register $r6 */) + 0x3E8) << 0x14;
    return M2C_BITWISE(u32, (lbl_8038B2F8 * M2C_BITWISE(f64, sp10)));
}
