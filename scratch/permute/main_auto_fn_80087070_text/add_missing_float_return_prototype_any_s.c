#include "types.h"

extern const f32 lbl_8038839C;
extern f32 lbl_803883A0;
extern const f64 lbl_803883B0;
extern const f32 lbl_803883C8;
extern const f32 lbl_803883CC;
extern const f32 lbl_803883D0;
extern const f32 lbl_803883D4;
extern const f32 lbl_803883D8;
extern const f32 lbl_803883DC;
extern const f32 lbl_803883E0;

void fn_80087070(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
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
    s16 temp_r0_2;
    s16 temp_r3_2;
    u32 temp_ret;
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x88);
    if (temp_r3 == NULL) {
        M2C_FIELD(arg0, s16 *, 0x54) = 0;
        return;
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
    /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8015F1BC(temp_f31, temp_f30, M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(arg0, s16 *, 0xA2) = temp_ret;
    M2C_FIELD(arg0, s16 *, 0xA4) = 0;
    M2C_FIELD(arg0, s16 *, 0xA6) = (s16) ((s8) M2C_FIELD(arg0, u8 *, 0x106) == 0);
    fn_80086B24(arg0, (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    M2C_FIELD(arg0, s16 *, 0x5C) = (s16) (lbl_803883C8 * (f32) (s16) -M2C_FIELD(arg0, s16 *, 0x48));
    M2C_FIELD(arg0, s16 *, 0x58) = 0;
    M2C_FIELD(arg0, s16 *, 0x56) = 0xC0;
    temp_r0 = M2C_FIELD(arg0, s16 *, 0xA2) - M2C_FIELD(arg0, s16 *, 0x4A);
    if (-0x4000 > temp_r0) {
        M2C_FIELD(arg0, s16 *, 0x5A) = 0xC0;
    } else {
        M2C_FIELD(arg0, s16 *, 0x5A) = (s16) (lbl_803883CC * (f32) temp_r0);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xD6) != 0) {
        M2C_FIELD(arg0, s16 *, 0x5A) = (s16) (lbl_803883C8 * (f32) (s16) ((fn_8015F1BC(M2C_FIELD(arg0, f32 *, 0xC0), M2C_FIELD(arg0, f32 *, 0xC8), M2C_ERROR(/* Read from unset register $f3 */)) + 0x4000) - M2C_FIELD(arg0, s16 *, 0x4A)));
        M2C_FIELD(arg0, s16 *, 0x56) = (s16) (lbl_803883D0 * M2C_FIELD(arg0, f32 *, 0xCC) * lbl_803883D4);
        M2C_FIELD(arg0, s16 *, 0x58) = (s16) (lbl_803883D0 * (M2C_FIELD(arg0, f32 *, 0xCC) - lbl_803883D8) * lbl_803883D4);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xEE) != 0) {
        temp_r0_2 = (fn_8015F1BC(M2C_FIELD(arg0, f32 *, 0xD8), M2C_FIELD(arg0, f32 *, 0xE0), M2C_ERROR(/* Read from unset register $f3 */)) - 0x8000) - M2C_FIELD(arg0, s16 *, 0x4A);
        M2C_FIELD(arg0, s16 *, 0x5A) = (s16) (lbl_803883D4 * (lbl_803883DC * (lbl_803883A0 - fn_8015F068((s32) temp_r0_2))));
        M2C_FIELD(arg0, s16 *, 0x58) = (s16) (lbl_803883E0 * fn_8015F068((s32) temp_r0_2));
        M2C_FIELD(arg0, s16 *, 0x56) = (s16) (lbl_803883D0 * M2C_FIELD(arg0, f32 *, 0xE4) * lbl_803883D4);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xBE) != 0) {
        temp_r3_2 = (fn_8015F1BC(M2C_FIELD(arg0, f32 *, 0xA8), M2C_FIELD(arg0, f32 *, 0xB0), M2C_ERROR(/* Read from unset register $f3 */)) + 0x8000) - M2C_FIELD(arg0, s16 *, 0x4A);
        M2C_FIELD(arg0, s16 *, 0x5A) = -0xC0;
        M2C_FIELD(arg0, s16 *, 0x58) = (s16) (lbl_803883E0 * fn_8015F068((s32) temp_r3_2));
        M2C_FIELD(arg0, s16 *, 0x56) = 0;
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0xBE) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0xBF) != 0)) {
        M2C_FIELD(arg0, s16 *, 0x56) = 0;
        if ((s8) M2C_FIELD(arg0, u8 *, 0xEF) != 0) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0xD7) == 0) {
                M2C_FIELD(arg0, s16 *, 0x5A) = 0xC0;
            }
        } else {
            M2C_FIELD(arg0, s16 *, 0x5A) = -0xC0;
        }
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0xD6) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0xD7) != 0)) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0xEF) != 0) {
            M2C_FIELD(arg0, s16 *, 0x58) = 0;
        } else {
            M2C_FIELD(arg0, s16 *, 0x58) = -0x80;
        }
    } else if (((s8) M2C_FIELD(arg0, u8 *, 0xEE) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0xEF) != 0)) {
        M2C_FIELD(arg0, s16 *, 0x58) = 0x80;
    }
    if (((s8) M2C_FIELD(arg0, u8 *, 0xBE) != 0) && (fn_80015AFC(0) < 6)) {
        M2C_FIELD(arg0, s8 *, 0x61) = 1;
        M2C_FIELD(arg0, s8 *, 0x60) = (s8) (fn_80015AFC(0) >> 4);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x106) == 0) {
        M2C_FIELD(arg0, s16 *, 0x54) = 2;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 0x64) < 0) {
        if (fn_80015AFC(0) < 0x80) {
            M2C_FIELD(arg0, s16 *, 0x54) = 2;
        } else {
            M2C_FIELD(arg0, u8 *, 0x108) = (u8) (1 - M2C_FIELD(arg0, u8 *, 0x108));
        }
    }
    M2C_FIELD(arg0, s8 *, 0x10A) = 0;
}
