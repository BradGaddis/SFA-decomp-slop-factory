#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_8038839C;
extern f64 lbl_803883B0;
extern const f32 lbl_803883C8;
extern f32 lbl_803883D0;
extern const f32 lbl_803883D4;
extern f32 lbl_803883D8;
extern const f32 lbl_803883DC;
extern const f32 lbl_803883E4;

u32 fn_80087510(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f64 var_f0;
    f64 var_f1;
    s16 temp_r0;
    s16 temp_r30;
    s16 temp_r30_2;
    s16 temp_r30_3;
    s32 temp_r3_2;
    u32 temp_ret;
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x88);
    if (temp_r3 == NULL) {
        M2C_FIELD(arg0, s16 *, 0x54) = 0;
        return (u32) temp_r3;
    }
    temp_f31 = (M2C_FIELD(temp_r3, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0x3C)) + M2C_FIELD(arg0, f32 *, 0x8C);
    temp_f3 = (M2C_FIELD(temp_r3, f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x40)) + M2C_FIELD(arg0, f32 *, 0x90);
    temp_f4 = temp_f31 * temp_f31;
    temp_f30 = (M2C_FIELD(temp_r3, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x44)) + M2C_FIELD(arg0, f32 *, 0x94);
    temp_f2 = temp_f30 * temp_f30;
    temp_f1 = temp_f2 + ((temp_f3 * temp_f3) + temp_f4);
    if (lbl_8038839C == temp_f1) {
        var_f1 = lbl_803883B0;
    } else {
        var_f1 = (f64) temp_f1 * __frsqrte(temp_f1);
    }
    temp_f2_2 = temp_f4 + temp_f2;
    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) var_f1;
    if (lbl_8038839C == temp_f2_2) {
        var_f0 = lbl_803883B0;
    } else {
        var_f0 = (f64) temp_f2_2 * __frsqrte(temp_f2_2);
    }
    M2C_FIELD(arg0, s16 *, 0xA0) = fn_8015F1BC(-temp_f3, (f32) var_f0, temp_f3);
    temp_ret = fn_8015F1BC(temp_f31, temp_f30, M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(arg0, s16 *, 0xA2) = temp_ret;
    M2C_FIELD(arg0, s16 *, 0xA4) = 0;
    M2C_FIELD(arg0, s16 *, 0xA6) = (s16) ((s8) M2C_FIELD(arg0, u8 *, 0x106) == 0);
    fn_80086B24(arg0, (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    if ((s8) M2C_FIELD(arg0, u8 *, 0xBE) == 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0xBF) != 0) {
            goto block_10;
        }
        goto block_17;
    }
block_10:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x106) != 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0xD6) != 0) {
            M2C_FIELD(arg0, s8 *, 0x108) = 0;
        } else if ((s8) M2C_FIELD(arg0, u8 *, 0xEE) != 0) {
            M2C_FIELD(arg0, s8 *, 0x108) = 1;
        } else {
            M2C_FIELD(arg0, s8 *, 0x108) = (s8) (fn_80015AFC(0) & 1);
        }
        M2C_FIELD(arg0, s32 *, 0x64) = (s32) ((fn_80015AFC(0) + 0x12C) << 8);
        M2C_FIELD(arg0, s16 *, 0x54) = 3;
    } else {
block_17:
        if ((s8) M2C_FIELD(arg0, u8 *, 0xD6) != 0) {
            M2C_FIELD(arg0, s16 *, 0x58) = (s16) (lbl_803883DC * (lbl_803883D8 - M2C_FIELD(arg0, f32 *, 0xCC)) * lbl_803883D4);
        } else if ((s8) M2C_FIELD(arg0, u8 *, 0xEE) != 0) {
            M2C_FIELD(arg0, s16 *, 0x58) = (s16) (lbl_803883D0 * (lbl_803883D8 - M2C_FIELD(arg0, f32 *, 0xE4)) * lbl_803883D4);
        }
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x109) != 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x106) == 0) {
            temp_r0 = M2C_FIELD(arg0, s16 *, 0xA2) - M2C_FIELD(arg0, s16 *, 0x4A);
            temp_r3_2 = temp_r0 >> 0x1F;
            if ((s32) ((temp_r3_2 ^ temp_r0) - temp_r3_2) <= 0x3000) {
                if (fn_80015AFC(0) < 0x40) {
                    M2C_FIELD(arg0, s8 *, 0x5F) = 1;
                    M2C_FIELD(arg0, s8 *, 0x5E) = 1;
                }
            }
        }
    }
    if (fn_80015AFC(0) < 4) {
        M2C_FIELD(arg0, s8 *, 0x61) = 1;
        M2C_FIELD(arg0, s8 *, 0x60) = (s8) (fn_80015AFC(0) >> 4);
    }
    temp_r30_2 = M2C_FIELD(arg0, s16 *, 0xA2) - M2C_FIELD(arg0, s16 *, 0x4A);
    temp_r30_3 = (s16) ((lbl_803883E4 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x68) << 0xC)) + (f32) temp_r30_2);
    M2C_FIELD(arg0, s16 *, 0x5A) = (s16) (lbl_803883C8 * (f32) temp_r30_3);
    M2C_FIELD(arg0, s8 *, 0x10A) = 0;
    if (M2C_FIELD(arg0, f32 *, 0x9C) > M2C_FIELD(arg0, f32 *, 0x98)) {
        if (temp_r30_3 > -0x3000) {
            if (temp_r30_3 < 0x3000) {
                M2C_FIELD(arg0, s16 *, 0x56) = (s16) (lbl_803883D0 * fn_8015EFD0((s32) temp_r30_3));
                M2C_FIELD(arg0, s16 *, 0x58) = (s16) ((lbl_803883D0 * fn_8015F068((s32) temp_r30_3)) + (f32) M2C_FIELD(arg0, s16 *, 0x58));
            }
        }
    } else {
        M2C_FIELD(arg0, s8 *, 0x10A) = 1;
    }
    temp_r30 = M2C_FIELD(arg0, s16 *, 0xA0) - M2C_FIELD(arg0, s16 *, 0x48);
    M2C_FIELD(arg0, s16 *, 0x5C) = (s16) (lbl_803883C8 * (f32) (s16) ((lbl_803883E4 * fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x68) << 0xA)) + (f32) temp_r30));
    return temp_r30 ^ 0x80000000;
}
