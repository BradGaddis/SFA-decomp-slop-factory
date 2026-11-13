#include "types.h"

M2C_UNK fn_80036568(s16, s32, f64, f64);            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B27B0;
extern f32 lbl_80385AA8;
extern volatile $f32 $lbl_80385AF8;
extern f32 lbl_80385CE8;
extern s32 lbl_80385D00;
extern const f32 lbl_8038736C;
extern const f32 lbl_80387370;
extern const f64 lbl_80387378;
extern f32 lbl_80387380;
extern f64 lbl_803873F0;
extern const f64 lbl_803873F8;
extern const f32 lbl_80387400;

void fn_80036148(f32 farg0, f64 farg1) {
    f32 sp8;
    M2C_UNK *var_r3;
    M2C_UNK *var_r5;
    M2C_UNK *var_r7;
    f32 *var_r4;
    f32 temp_f0;
    f32 temp_f1_4;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f4;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 var_f2;
    s16 var_r0;
    s16 var_r7_2;
    s16 var_r8_2;
    s32 temp_r4;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r0_2;
    s32 var_r0_3;
    u16 var_r8;

    var_f1 = farg0;
    var_f2 = farg1;
    var_r7 = &lbl_802B27B0;
    var_r5 = &lbl_802A2B60;
    var_r8 = 0;
    var_ctr = 4;
    do {
        if (var_r8 < 4U) {
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) != 0) {
                var_r0 = M2C_FIELD(((u8 *)&lbl_802A2B60 + (var_r8 * 0x48)), s16 *, 0x18);
            } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x14) {
                var_r0 = M2C_FIELD(((u8 *)&lbl_802A2B60 + (var_r8 * 0x48)), s16 *, 0x18);
            } else {
                var_r0 = M2C_FIELD(((u8 *)&lbl_802A2B60 + (var_r8 * 0x48)), s16 *, 0x1C);
            }
        } else {
            var_r0 = 0;
        }
        if ((var_r0 <= 0) && ((s32) var_r8 >= 0) && ((s32) var_r8 < 4)) {
            M2C_FIELD(var_r7, s32 *, 0) = 0;
            var_f1 = lbl_8038736C;
            M2C_FIELD(var_r7, s32 *, 4) = 0;
            temp_f0 = var_f1 * -lbl_80385AF8;
            M2C_FIELD(var_r7, s16 *, 8) = (s16) temp_f0;
            M2C_FIELD(var_r7, s16 *, 0xC) = 0;
            M2C_FIELD(var_r7, s16 *, 0xA) = 0;
            M2C_FIELD(var_r7, s8 *, 0x12) = 0xFF;
            M2C_FIELD(var_r7, s8 *, 0x13) = 0;
            M2C_FIELD(var_r7, s32 *, 0x14) = 0;
            M2C_FIELD(var_r7, s32 *, 0x18) = 0;
            M2C_FIELD(var_r7, s16 *, 0x1C) = (s16) temp_f0;
            M2C_FIELD(var_r7, s16 *, 0x20) = 0;
            M2C_FIELD(var_r7, s16 *, 0x1E) = 0;
            M2C_FIELD(var_r7, s8 *, 0x26) = 0xFF;
            M2C_FIELD(var_r7, s8 *, 0x27) = 0;
            M2C_FIELD(var_r7, s32 *, 0x28) = 0;
            M2C_FIELD(var_r7, s32 *, 0x2C) = 0;
            M2C_FIELD(var_r7, s16 *, 0x30) = (s16) temp_f0;
            M2C_FIELD(var_r7, s16 *, 0x34) = 0;
            M2C_FIELD(var_r7, s16 *, 0x32) = 0;
            M2C_FIELD(var_r7, s8 *, 0x3A) = 0xFF;
            M2C_FIELD(var_r7, s8 *, 0x3B) = 0;
            M2C_FIELD(var_r7, s32 *, 0x3C) = 0;
            M2C_FIELD(var_r7, s32 *, 0x40) = 0;
            M2C_FIELD(var_r7, s16 *, 0x44) = (s16) temp_f0;
            M2C_FIELD(var_r7, s16 *, 0x48) = 0;
            M2C_FIELD(var_r7, s16 *, 0x46) = 0;
            M2C_FIELD(var_r7, s8 *, 0x4E) = 0xFF;
            M2C_FIELD(var_r7, s8 *, 0x4F) = 0;
        }
        var_r7 += 0x50;
        var_r8 += 1;
        var_ctr -= 1;
    } while (var_ctr != 0);
    var_r3 = &lbl_802B27B0;
    var_ctr_2 = 0x10;
    do {
        var_r4 = M2C_FIELD(var_r3, f32 **, 0);
        if (var_r4 != NULL) {
            if ((u32) *var_r4 != (u32) M2C_FIELD(var_r3, u32 *, 4)) {
                var_r5 = (int *) (NULL);
                M2C_FIELD(var_r3, f32 **, 0) = (float *) (NULL);
                var_f1 = lbl_8038736C;
                M2C_FIELD(var_r3, u32 *, 4) = 0U;
                var_r4 = (f32 *) (s32) (var_f1 * -lbl_80385AF8);
                M2C_FIELD(var_r3, s16 *, 8) = (s16) var_r4;
                M2C_FIELD(var_r3, s16 *, 0xC) = 0;
                M2C_FIELD(var_r3, s16 *, 0xA) = 0;
                M2C_FIELD(var_r3, s8 *, 0x12) = 0xFF;
                M2C_FIELD(var_r3, s8 *, 0x13) = 0;
            } else {
                var_r4 = (f32 *)0x43300000U;
                var_r7_2 = M2C_FIELD(var_r3, s16 *, 0xA) - M2C_FIELD(var_r3, s16 *, 0xE);
                var_r8_2 = M2C_FIELD(var_r3, s16 *, 0xC) - M2C_FIELD(var_r3, s16 *, 0x10);
                var_f1 = lbl_80387370;
                var_r5 = (int *)((var_r7_2 * var_r7_2) + (var_r8_2 * var_r8_2));
                if ((f32)(u32) var_r5 > var_f1) {
                    var_f2 = lbl_803873F8;
                    temp_f4 = (f32)(u32) var_r5;
                    temp_f1 = __frsqrte(temp_f4);
                    temp_f1_2 = lbl_803873F0 * temp_f1 * -(((f64) temp_f4 * (temp_f1 * temp_f1)) - var_f2);
                    temp_f1_3 = lbl_803873F0 * temp_f1_2 * -(((f64) temp_f4 * (temp_f1_2 * temp_f1_2)) - var_f2);
                    var_f1 = (f32) (lbl_803873F0 * temp_f1_3);
                    var_f4 = (f32) ((f64) temp_f4 * ((f64) var_f1 * -(((f64) temp_f4 * (temp_f1_3 * temp_f1_3)) - var_f2)));
                } else if ((f32)(u32) var_r5 < var_f1) {
                    var_r4 = &lbl_80385AA8;
                    var_f4 = lbl_80385AA8;
                } else {
                    sp8 = (f32)(u32) var_r5;
                    temp_r4 = M2C_BITWISE(s32, sp8) & 0x7F800000;
                    switch (temp_r4) {              /* irregular */
                    case 0x7F800000:
                        if (M2C_BITWISE(s32, sp8) & 0x7FFFFF) {
                            var_r0_2 = 1;
                        } else {
                            var_r0_2 = 2;
                        }
                        break;
                    case 0x0:
                        if (M2C_BITWISE(s32, sp8) & 0x7FFFFF) {
                            var_r0_2 = 5;
                        } else {
                            var_r0_2 = 3;
                        }
                        break;
                    default:
                        var_r0_2 = 4;
                        break;
                    }
                    if (var_r0_2 == 1) {
                        var_r4 = &lbl_80385AA8;
                        var_f4 = lbl_80385AA8;
                    } else {
                        var_r4 = (f32 *) ((s32) var_r5 ^ 0x80000000);
                        var_f1 = (f32) lbl_80387378;
                        var_f4 = (f32)(u32) var_r5;
                    }
                }
                if (var_f4 > lbl_80387400) {
                    var_r4 = (f32 *)0x43300000U;
                    var_r5 = (M2C_UNK *) (var_r7_2 ^ 0x80000000);
                    var_f2 = lbl_80387378;
                    temp_f1_4 = (lbl_80387400 * (f32) var_r7_2) / var_f4;
                    var_f1 = M2C_BITWISE(f32, (s32) temp_f1_4);
                    var_r7_2 = (s16) temp_f1_4;
                    var_r8_2 = (s16) ((lbl_80387400 * (f32) var_r8_2) / var_f4);
                } else {
                    M2C_FIELD(var_r3, s8 *, 0x13) = 1;
                }
                M2C_FIELD(var_r3, s16 *, 0xE) = (s16) (M2C_FIELD(var_r3, s16 *, 0xE) + var_r7_2);
                M2C_FIELD(var_r3, s16 *, 0x10) = (s16) (M2C_FIELD(var_r3, s16 *, 0x10) + var_r8_2);
            }
        }
        var_r3 += 0x14;
        var_ctr_2 -= 1;
    } while (var_ctr_2 != 0);
    fn_80036568((s16) var_r4, (s32) var_r5, (f64) var_f1, var_f2);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        ((s32)0);
        if (lbl_80385CE8 == lbl_80387380) {
            var_r0_3 = 0;
        } else {
            var_r0_3 = 1;
        }
        lbl_80385D00 = var_r0_3;
    }
}
