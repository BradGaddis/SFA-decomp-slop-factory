#include "types.h"

s32 fn_80015AFC(M2C_UNK);                           /* extern */
M2C_UNK fn_80086B24(void *);                        /* extern */
s16 fn_8015F1BC(f32, f32);                          /* extern */
extern const f32 lbl_8038839C;
extern f64 lbl_803883B0;
extern const f32 lbl_803883B8;

void fn_80086E38(void *arg0) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f4;
    f64 var_f0;
    f64 var_f1;
    s16 temp_r0;
    s32 temp_r3_2;
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x88);
    if (temp_r3 == NULL) {
        M2C_FIELD(arg0, s16 *, 0x54) = 0;
        return;
    }
    temp_f31 = M2C_FIELD(temp_r3, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0x3C);
    temp_f3 = M2C_FIELD(temp_r3, f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x40);
    temp_f31 += M2C_FIELD(arg0, f32 *, 0x8C);
    temp_f30 = M2C_FIELD(temp_r3, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x44);
    temp_f3 += M2C_FIELD(arg0, f32 *, 0x90);
    temp_f4 = temp_f31 * temp_f31;
    temp_f30 += M2C_FIELD(arg0, f32 *, 0x94);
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
    M2C_FIELD(arg0, s16 *, 0xA0) = fn_8015F1BC(-temp_f3, (f32) var_f0);
    M2C_FIELD(arg0, s16 *, 0xA2) = fn_8015F1BC(temp_f31, temp_f30);
    M2C_FIELD(arg0, s16 *, 0xA4) = 0;
    M2C_FIELD(arg0, s16 *, 0xA6) = (s16) ((s8) M2C_FIELD(arg0, u8 *, 0x106) == 0);
    fn_80086B24(arg0);
    if (((s8) M2C_FIELD(arg0, u8 *, 0x109) != 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x106) == 0)) {
        temp_r0 = M2C_FIELD(arg0, s16 *, 0xA2) - M2C_FIELD(arg0, s16 *, 0x4A);
        temp_r3_2 = temp_r0 >> 0x1F;
        if (((s32) ((temp_r3_2 ^ temp_r0) - temp_r3_2) <= 0x3000) && (fn_80015AFC(0) < 0x40)) {
            M2C_FIELD(arg0, s8 *, 0x5F) = 1;
            M2C_FIELD(arg0, s8 *, 0x5E) = 1;
        }
    }
    M2C_FIELD(arg0, s16 *, 0x5A) = (s16) (lbl_803883B8 * (f32) (s16) (M2C_FIELD(arg0, s16 *, 0xA2) - M2C_FIELD(arg0, s16 *, 0x4A)));
    M2C_FIELD(arg0, s8 *, 0x10A) = 0;
    if (M2C_FIELD(arg0, f32 *, 0x9C) <= M2C_FIELD(arg0, f32 *, 0x98)) {
        M2C_FIELD(arg0, s8 *, 0x10A) = 1;
    }
    M2C_FIELD(arg0, s16 *, 0x5C) = (s16) (lbl_803883B8 * (f32) (s16) (M2C_FIELD(arg0, s16 *, 0xA0) - M2C_FIELD(arg0, s16 *, 0x48)));
}
