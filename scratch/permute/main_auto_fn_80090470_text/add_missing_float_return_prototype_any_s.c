#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223560;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802C07B0;
extern volatile f32 lbl_80385F24;
extern const f32 lbl_803885C8;
extern const f32 lbl_803885E8;
extern const f32 lbl_803885EC;
extern const f32 lbl_803885F0;
extern f32 lbl_803885F4;
extern const f32 lbl_803885F8;
extern const f32 lbl_803885FC;
extern f32 lbl_80388600;
extern f32 lbl_80388604;

u32 fn_80090470(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    M2C_UNK *var_r29;
    M2C_UNK *var_r31_2;
    M2C_UNK *var_r3_2;
    f32 temp_f31;
    f32 temp_f8;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f2;
    f32 var_f31;
    f32 var_f31_2;
    f32 var_f3;
    f32 var_f4;
    s16 temp_r0_2;
    s16 temp_r3;
    s16 temp_r3_2;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 var_ctr;
    s32 var_r29_2;
    s32 var_r30;
    s32 var_r30_2;
    s32 var_r31;
    s32 var_r3;
    u32 temp_ret_3;
    u32 var_r4;
    u8 temp_r0;

    var_f1 = farg0;
    var_f2 = farg1;
    var_f3 = farg2;
    var_f4 = farg3;
    if (M2C_FIELD(arg0, s16 *, 0x38) == 0) {
        var_r3_2 = &lbl_802C07B0;
        var_ctr = 0x10;
        do {
            M2C_FIELD(var_r3_2, f32 *, 0x58) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x5C) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x60) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x64) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0xCC) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0xD0) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0xD4) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0xD8) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x140) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x144) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x148) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x14C) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x1B4) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x1B8) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x1BC) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x1C0) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x228) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x22C) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x230) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x234) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x29C) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x2A0) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x2A4) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x2A8) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x310) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x314) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x318) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x31C) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x384) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x388) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x38C) = (f32) lbl_803885E8;
            M2C_FIELD(var_r3_2, f32 *, 0x390) = (f32) lbl_803885E8;
            var_r3_2 += 0x3A0;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    if ((u8) M2C_FIELD(((u8 *)&lbl_80223560 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) * 0x14)), u8 *, 5) == 1) {
        var_f31 = lbl_803885EC;
    } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 5) {
        var_f31 = lbl_803885F0;
    } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 7) {
        var_f31 = lbl_803885F4;
    } else {
        var_f31 = lbl_803885F8;
    }
    var_r31 = 0;
    var_r29 = &lbl_802C07B0;
    do {
        if (((s16) M2C_FIELD(var_r29, s16 *, 0x24) == 1) || ((s8) M2C_FIELD(var_r29, u8 *, 0x27) != 0)) {
            temp_r0 = M2C_FIELD(var_r29, u8 *, 0x26);
            if ((s8) temp_r0 >= 1) {
                if ((s8) temp_r0 == 2) {
                    sp8 = M2C_FIELD(var_r29, f32 *, 0x38);
                    spC = M2C_FIELD(var_r29, f32 *, 0x3C);
                    sp10 = M2C_FIELD(var_r29, f32 *, 0x40);
                } else if ((u32) M2C_FIELD(var_r29, u32 *, 0x44) != 0U) {
                    fn_80013454(var_f1, var_f2, var_f3, var_f4, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                } else {
                    fn_80013454(var_f1, var_f2, var_f3, var_f4, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                }
                temp_f8 = M2C_FIELD(var_r29, f32 *, 0x54);
                var_f4 = sp10 * sp10;
                var_f2 = lbl_803885C8;
                var_f3 = M2C_FIELD(var_r29, f32 *, 0x4C);
                var_f1 = var_f3 / (var_f2 + (temp_f8 * ((var_f4 + ((sp8 * sp8) + (spC * spC))) * var_f31 * temp_f8)));
                M2C_FIELD(var_r29, f32 *, 0x58) = (f32) (M2C_FIELD(var_r29, f32 *, 0x58) + var_f1);
                M2C_FIELD(var_r29, f32 *, 0x5C) = (f32) ((sp8 * var_f1) + M2C_FIELD(var_r29, f32 *, 0x5C));
                M2C_FIELD(var_r29, f32 *, 0x60) = (f32) ((spC * var_f1) + M2C_FIELD(var_r29, f32 *, 0x60));
                M2C_FIELD(var_r29, f32 *, 0x64) = (f32) ((sp10 * var_f1) + M2C_FIELD(var_r29, f32 *, 0x64));
            }
        }
        var_r31 += 1;
        var_r29 += 0x74;
    } while (var_r31 < 0x80);
    M2C_FIELD(arg0, s16 *, 0x38) = (s16) (M2C_FIELD(arg0, s16 *, 0x38) + 1);
    temp_ret = fn_8003FC38();
    var_r3 = temp_ret;
    var_r4 = (u32) (u64) temp_ret;
    if (var_r3 < 1) {
        var_r3 = 1;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x38) >= var_r3) {
        var_r30 = 0;
        var_r31_2 = &lbl_802C07B0;
        do {
            temp_r0_2 = M2C_FIELD(var_r31_2, s16 *, 0x24);
            if (temp_r0_2 == 1) {
                var_f1_2 = M2C_FIELD(var_r31_2, f32 *, 0x58);
                if (var_f1_2 < lbl_803885E8) {
                    var_f1_2 = lbl_803885E8;
                } else if (var_f1_2 > lbl_803885C8) {
                    var_f1_2 = lbl_803885C8;
                }
                M2C_FIELD(var_r31_2, f32 *, 0x50) = var_f1_2;
                if ((s8) M2C_FIELD(var_r31_2, u8 *, 0x29) != 0) {
                    var_f0 = lbl_803885C8;
                } else {
                    var_f0 = lbl_80385F24;
                }
                temp_f31 = var_f1_2 * var_f0;
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (temp_f31 == lbl_803885FC) {
                    /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_r3 = fn_8015F1BC(M2C_FIELD(var_r31_2, f32 *, 0x5C), -M2C_FIELD(var_r31_2, f32 *, 0x64), M2C_ERROR(/* Read from unset register $f3 */));
                    temp_r29 = temp_r3 >> 8;
                    M2C_FIELD(var_r31_2, s16 *, 0x34) = (s16) temp_r29;
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (M2C_FIELD(var_r31_2, f32 *, 0x48) == lbl_803885E8) {
                        fn_8018A7C0((u32) (u16) M2C_FIELD(var_r31_2, s16 *, 0x2C), (u32) (u16) M2C_FIELD(var_r31_2, s16 *, 0x2E), (u32) (s16) ((s16) temp_r29 & ~-((fn_8018A740((s32) temp_r3) == 0) & 1)), (u32) M2C_FIELD(var_r31_2, s16 *, 0x32), (u32) var_r31_2, temp_f31);
                        if (fn_8018AF44(var_r31_2) == 0) {
                            fn_8018B01C((s32) var_r31_2);
                        }
                    } else {
                        fn_8018AFDC((s32) (u16) M2C_FIELD(var_r31_2, s16 *, 0x2C), (s32) (u16) M2C_FIELD(var_r31_2, s16 *, 0x2E), (s32) (s16) ((s16) temp_r29 & ~-((fn_8018A740((s32) temp_r3) == 0) & 1)), (s32) M2C_FIELD(var_r31_2, s16 *, 0x32), (s32) ((lbl_80388600 * M2C_FIELD(var_r31_2, f32 *, 0x48)) / lbl_80388604), (s32) var_r31_2, M2C_ERROR(/* Read from unset register $r9 */));
                    }
                    temp_ret_2 = fn_8018AF44(var_r31_2);
                    var_r4 = (u32) (u64) temp_ret_2;
                    if (!temp_ret_2) {
                        M2C_FIELD(var_r31_2, s16 *, 0x24) = 2;
                    } else if ((s8) M2C_FIELD(var_r31_2, u8 *, 0x28) == 0) {
                        M2C_FIELD(var_r31_2, s16 *, 0x24) = 0;
                    }
                } else if ((s8) M2C_FIELD(var_r31_2, u8 *, 0x28) == 0) {
                    M2C_FIELD(var_r31_2, s16 *, 0x24) = 0;
                }
            } else if ((temp_r0_2 == 2) && ((s8) M2C_FIELD(var_r31_2, u8 *, 0x27) != 0)) {
                var_f31_2 = M2C_FIELD(var_r31_2, f32 *, 0x58);
                if (var_f31_2 < lbl_803885E8) {
                    var_f31_2 = lbl_803885E8;
                } else if (var_f31_2 > lbl_803885C8) {
                    var_f31_2 = lbl_803885C8;
                }
                if (((s8) M2C_FIELD(var_r31_2, u8 *, 0x28) == 0) || (var_f31_2 > lbl_803885F0)) {
                    temp_r3_2 = fn_8015F1BC(M2C_FIELD(var_r31_2, f32 *, 0x5C), -M2C_FIELD(var_r31_2, f32 *, 0x64), M2C_ERROR(/* Read from unset register $f3 */));
                    temp_r29_2 = temp_r3_2 >> 8;
                    M2C_FIELD(var_r31_2, s16 *, 0x34) = (s16) temp_r29_2;
                    M2C_FIELD(var_r31_2, f32 *, 0x50) = var_f31_2;
                    var_r4 = (u32) (u64) fn_8018AB98((u32) (s16) ((s16) temp_r29_2 & ~-((fn_8018A740((s32) temp_r3_2) == 0) & 1)), (u32) var_r31_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
                } else {
                    var_r4 = (u32) (u64) fn_8018A940((u32) var_r31_2, var_r4, M2C_ERROR(/* Read from unset register $r5 */));
                    M2C_FIELD(var_r31_2, s16 *, 0x24) = 1;
                }
            }
            if ((s16) M2C_FIELD(var_r31_2, s16 *, 0x24) == 2) {
                var_r4 = (u32) (u64) fn_8018AD34((u32) M2C_FIELD(var_r31_2, s16 *, 0x32), (u32) var_r31_2);
            }
            var_r30 += 1;
            var_r31_2 += 0x74;
        } while (var_r30 < 0x80);
        var_r3 = (s32) &lbl_802C07B0;
        var_r30_2 = 0;
        var_r29_2 = (s32) &lbl_802C07B0;
        do {
            if ((s16) M2C_FIELD(var_r29_2, s16 *, 0x24) == 2) {
                if ((s8) M2C_FIELD(var_r29_2, u8 *, 0x29) != 0) {

                }
                temp_ret_3 = fn_8018AAB4(var_r29_2, (s32) var_r4);
                var_r3 = temp_ret_3;
                var_r4 = (u32) (u64) temp_ret_3;
            }
            var_r30_2 += 1;
            var_r29_2 += 0x74;
        } while (var_r30_2 < 0x80);
    }
    return (u32) var_r3;
}
