#include "types.h"

extern s32 lbl_80386BE0;
extern f64 lbl_80386BF0;
extern const f64 lbl_8038B308;
extern f64 lbl_8038B310;
extern const f64 lbl_8038B318;
extern f64 lbl_8038B320;
extern const f64 lbl_8038B328;
extern f64 lbl_8038B330;
extern const f64 lbl_8038B338;
extern const f64 lbl_8038B340;
extern const f64 lbl_8038B348;
extern f64 lbl_8038B350;
extern f64 lbl_8038B358;
extern const f64 lbl_8038B360;
extern const f64 lbl_8038B368;
extern f64 lbl_8038B370;
extern const f64 lbl_8038B378;

u32 fn_801FD1FC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 *unkspC;
    u32 b0;
    f64 sp8;                                        /* compiler-managed */
    f64 temp_f0;
    f64 temp_f11;
    f64 temp_f12;
    f64 temp_f1;
    f64 temp_f2;
    f64 temp_f3;
    f64 temp_f3_2;
    f64 temp_f5;
    f64 temp_f5_2;
    f64 temp_f6;
    s32 temp_r3;
    s32 temp_r6;
    s32 temp_r8;
    s32 var_r8;
    u32 temp_r5;

    var_r8 = 0;
    sp8 = (f64) farg0;
    temp_r3 = M2C_BITWISE(s32, sp8);
    if (temp_r3 < 0x100000) {
        if (((temp_r3 & 0x7FFFFFFF) | (u32) unkspC) == 0) {
            return M2C_BITWISE(u32, (lbl_8038B308 / lbl_80386BF0));
        }
        if (temp_r3 < 0) {
            lbl_80386BE0 = 0x21;
            return M2C_BITWISE(u32, (((f64) farg0 - (f64) farg0) / lbl_80386BF0));
        }
        var_r8 = -0x36;
        sp8 = (f64) farg0 * lbl_8038B310;
        goto block_6;
    }
block_6:
    if (M2C_BITWISE(s32, sp8) >= 0x7FF00000) {
        return M2C_BITWISE(u32, (2.0 * sp8));
    }
    temp_r6 = M2C_BITWISE(s32, sp8) & 0xFFFFF;
    temp_r5 = temp_r6 + 0x95F64;
    sp8 = temp_r6 | ((temp_r5 & 0x100000) ^ 0x3FF00000);
    temp_r8 = ((M2C_BITWISE(s32, sp8) >> 0x14) + var_r8) - 0x3FF + ((temp_r5 >> 0x14U) & 1);
    temp_f0 = M2C_BITWISE(f64, sp8) - lbl_8038B318;
    if ((s32) ((temp_r6 + 2) & 0xFFFFF) < 3) {
        if ((f32) temp_f0 == (f32) lbl_80386BF0) {
            if (!temp_r8) {
                return M2C_BITWISE(u32, lbl_80386BF0);
            }
            temp_f2 = (f64) temp_r8;
            return M2C_BITWISE(u32, ((lbl_8038B320 * temp_f2) + (lbl_8038B328 * temp_f2)));
        }
        temp_f5_2 = -((lbl_8038B338 * temp_f0) - lbl_8038B330) * (temp_f0 * temp_f0);
        if (temp_r8 == 0) {
            return M2C_BITWISE(u32, (temp_f0 - temp_f5_2));
        }
        temp_f3_2 = (f64) temp_r8;
        return M2C_BITWISE(u32, ((lbl_8038B320 * temp_f3_2) - (-((lbl_8038B328 * temp_f3_2) - temp_f5_2) - temp_f0)));
    }
    temp_f1 = temp_f0 / (lbl_8038B340 + temp_f0);
    temp_f11 = temp_f1 * temp_f1;
    temp_f12 = temp_f11 * temp_f11;
    temp_f5 = (f64) temp_r8;
    temp_f3 = (temp_f11 * ((temp_f12 * ((temp_f12 * ((lbl_8038B360 * temp_f12) + lbl_8038B358)) + lbl_8038B350)) + lbl_8038B348)) + (temp_f12 * ((temp_f12 * ((lbl_8038B378 * temp_f12) + lbl_8038B370)) + lbl_8038B368));
    if (((temp_r6 + 0xFFF9EB86) | (0x6B851 - temp_r6)) > 0) {
        temp_f6 = lbl_8038B330 * temp_f0 * temp_f0;
        if (temp_r8 == 0) {
            return M2C_BITWISE(u32, (temp_f0 - -((temp_f1 * (temp_f6 + temp_f3)) - temp_f6)));
        }
        return M2C_BITWISE(u32, ((lbl_8038B320 * temp_f5) - ((temp_f6 - ((temp_f1 * (temp_f6 + temp_f3)) + (lbl_8038B328 * temp_f5))) - temp_f0)));
    }
    if (temp_r8 == 0) {
        return M2C_BITWISE(u32, -((temp_f1 * (temp_f0 - temp_f3)) - temp_f0));
    }
    return M2C_BITWISE(u32, ((lbl_8038B320 * temp_f5) - (((temp_f1 * (temp_f0 - temp_f3)) - (lbl_8038B328 * temp_f5)) - temp_f0)));
}
