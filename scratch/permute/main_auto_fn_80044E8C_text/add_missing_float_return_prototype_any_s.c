#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern const f32 lbl_803876A8;
extern const f32 lbl_803876AC;
extern const f32 lbl_803876C8;
extern f32 lbl_803876CC;

void fn_80044E8C(u32 arg0) {
    s16 temp_r3_10;
    s16 temp_r3_11;
    s16 temp_r3_12;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 temp_r3_5;
    s16 temp_r3_6;
    s16 temp_r3_7;
    s16 temp_r3_8;
    s16 temp_r3_9;
    s16 var_r0_2;
    s16 var_r0_4;
    s16 var_r0_5;
    s16 var_r0_6;
    s16 var_r0_7;
    s16 var_r3;
    s16 var_r3_2;
    s32 var_r0_3;
    s16 var_r3_4;
    s16 var_r3_5;
    s16 var_r4;
    s16 var_r4_2;
    s16 var_r4_3;
    s16 var_r4_4;
    s16 var_r4_5;
    s16 var_r5;
    s16 var_r5_10;
    s16 var_r5_11;
    s16 var_r5_12;
    s16 var_r5_13;
    s16 var_r5_14;
    s16 var_r5_15;
    s16 var_r5_2;
    s16 var_r5_3;
    s16 var_r5_4;
    s16 var_r5_5;
    s16 var_r5_6;
    s16 var_r5_7;
    s16 var_r5_8;
    s16 var_r5_9;
    s32 temp_r3;
    s32 temp_r3_4;
    s32 var_r0;
    s16 var_r3_3;
    u32 var_r30;
    u8 temp_r3_13;
    u8 temp_r3_14;
    u8 var_r0_8;
    u8 var_r0_9;

    if ((u8) M2C_FIELD(arg0, u8 *, 0xE6) < 4U) {
        if ((u8) M2C_FIELD(arg0, u8 *, 0x100) == 1) {
            var_r30 = fn_80022BF0(arg0 + 0x80, arg0, lbl_803876C8);
        } else {
            /* add `extern f32 fn_80022BF0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r30 = fn_80022BF0(arg0 + 0x80, arg0, lbl_803876CC);
        }
        if ((s32) var_r30 >= 0) {
            fn_8001E2E8((s32) var_r30, (s32) M2C_FIELD(arg0, u8 *, 0xE6));
            switch (var_r30) {
            case 27:
                var_r0 = 2;
                M2C_FIELD(arg0, s32 *, 0x208) = (s32) (M2C_FIELD(arg0, s32 *, 0x208) + 1);
                temp_r3 = M2C_FIELD(arg0, s32 *, 0x208);
                if (temp_r3 <= 2) {
                    var_r0 = temp_r3;
                }
                M2C_FIELD(arg0, s32 *, 0x208) = var_r0;
                var_r4 = 0;
                M2C_FIELD(arg0, s16 *, 0x264) = (s16) M2C_FIELD(arg0, s16 *, 0x26A);
                M2C_FIELD(arg0, s16 *, 0x266) = (s16) M2C_FIELD(arg0, s16 *, 0x26C);
                if ((u8) M2C_FIELD(arg0, u8 *, 0x261) != 0) {
                    var_r4 = 1;
                } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 6U) {
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                        var_r4 = 1;
                    } else if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) == 0) {
                        var_r4 = 1;
                    }
                }
                temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x264);
                var_r5 = M2C_FIELD(arg0, s16 *, 0x26A);
                if ((s32) (temp_r3_2 & ~(temp_r3_2 >> 0x1F)) > var_r5) {

                } else {
                    var_r5 = temp_r3_2 & ~(temp_r3_2 >> 0x1F);
                }
                M2C_FIELD(arg0, s16 *, 0x264) = var_r5;
                temp_r3_3 = M2C_FIELD(arg0, s16 *, 0x266);
                var_r5_2 = M2C_FIELD(arg0, s16 *, 0x26C);
                if ((s32) (temp_r3_3 & ~(temp_r3_3 >> 0x1F)) > var_r5_2) {

                } else {
                    var_r5_2 = temp_r3_3 & ~(temp_r3_3 >> 0x1F);
                }
                M2C_FIELD(arg0, s16 *, 0x266) = var_r5_2;
                var_r3 = M2C_FIELD(arg0, s16 *, 0x268);
                var_r0_2 = var_r3;
                if (var_r4 > var_r3) {
                    var_r0_2 = var_r4;
                }
                var_r5_3 = M2C_FIELD(arg0, s16 *, 0x26E);
                if (var_r0_2 > var_r5_3) {

                } else {
                    if (var_r4 > var_r3) {
                        var_r3 = var_r4;
                    }
                    var_r5_3 = var_r3;
                }
                M2C_FIELD(arg0, s16 *, 0x268) = var_r5_3;
                M2C_FIELD(arg0, s16 *, 0xEA) = (s16) M2C_FIELD(arg0, s16 *, 0x268);
                M2C_FIELD(arg0, s16 *, 0xEC) = (s16) M2C_FIELD(arg0, s16 *, 0x26E);
                M2C_FIELD(arg0, s8 *, 0x159) = (s8) (M2C_FIELD(arg0, s16 *, 0x264) <= 0);
                M2C_FIELD(arg0, s8 *, 0x15A) = (s8) (M2C_FIELD(arg0, s16 *, 0x266) <= 0);
                fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x95U, 0U, 0U, 0U, lbl_803876AC, lbl_803876A8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                return;
            case 17:
                var_r0_3 = 2;
                M2C_FIELD(arg0, s32 *, 0x208) = (s32) (M2C_FIELD(arg0, s32 *, 0x208) + 2);
                temp_r3_4 = M2C_FIELD(arg0, s32 *, 0x208);
                if (temp_r3_4 <= 2) {
                    var_r0_3 = temp_r3_4;
                }
                M2C_FIELD(arg0, s32 *, 0x208) = var_r0_3;
                var_r4_2 = 0;
                M2C_FIELD(arg0, s16 *, 0x264) = (s16) M2C_FIELD(arg0, s16 *, 0x26A);
                M2C_FIELD(arg0, s16 *, 0x266) = (s16) M2C_FIELD(arg0, s16 *, 0x26C);
                if ((u8) M2C_FIELD(arg0, u8 *, 0x261) != 0) {
                    var_r4_2 = 1;
                } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 6U) {
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                        var_r4_2 = 1;
                    } else if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) == 0) {
                        var_r4_2 = 1;
                    }
                }
                temp_r3_5 = M2C_FIELD(arg0, s16 *, 0x264);
                var_r5_4 = M2C_FIELD(arg0, s16 *, 0x26A);
                if ((s32) (temp_r3_5 & ~(temp_r3_5 >> 0x1F)) > var_r5_4) {

                } else {
                    var_r5_4 = temp_r3_5 & ~(temp_r3_5 >> 0x1F);
                }
                M2C_FIELD(arg0, s16 *, 0x264) = var_r5_4;
                temp_r3_6 = M2C_FIELD(arg0, s16 *, 0x266);
                var_r5_5 = M2C_FIELD(arg0, s16 *, 0x26C);
                if ((s32) (temp_r3_6 & ~(temp_r3_6 >> 0x1F)) > var_r5_5) {

                } else {
                    var_r5_5 = temp_r3_6 & ~(temp_r3_6 >> 0x1F);
                }
                M2C_FIELD(arg0, s16 *, 0x266) = var_r5_5;
                var_r3_2 = M2C_FIELD(arg0, s16 *, 0x268);
                var_r0_4 = var_r3_2;
                if (var_r4_2 > var_r3_2) {
                    var_r0_4 = var_r4_2;
                }
                var_r5_6 = M2C_FIELD(arg0, s16 *, 0x26E);
                if (var_r0_4 > var_r5_6) {

                } else {
                    if (var_r4_2 > var_r3_2) {
                        var_r3_2 = var_r4_2;
                    }
                    var_r5_6 = var_r3_2;
                }
                M2C_FIELD(arg0, s16 *, 0x268) = var_r5_6;
                M2C_FIELD(arg0, s16 *, 0xEA) = (s16) M2C_FIELD(arg0, s16 *, 0x268);
                M2C_FIELD(arg0, s16 *, 0xEC) = (s16) M2C_FIELD(arg0, s16 *, 0x26E);
                M2C_FIELD(arg0, s8 *, 0x159) = (s8) (M2C_FIELD(arg0, s16 *, 0x264) <= 0);
                M2C_FIELD(arg0, s8 *, 0x15A) = (s8) (M2C_FIELD(arg0, s16 *, 0x266) <= 0);
                fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x96U, 0U, 0U, 0U, lbl_803876AC, lbl_803876A8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                return;
            case 20:
                var_r4_3 = 0;
                M2C_FIELD(arg0, s16 *, 0x268) = (s16) (M2C_FIELD(arg0, s16 *, 0x268) + fn_800322BC(var_r30));
                if ((u8) M2C_FIELD(arg0, u8 *, 0x261) != 0) {
                    var_r4_3 = 1;
                } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 6U) {
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                        var_r4_3 = 1;
                    } else if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) == 0) {
                        var_r4_3 = 1;
                    }
                }
                temp_r3_7 = M2C_FIELD(arg0, s16 *, 0x264);
                var_r5_7 = M2C_FIELD(arg0, s16 *, 0x26A);
                if ((s32) (temp_r3_7 & ~(temp_r3_7 >> 0x1F)) > var_r5_7) {

                } else {
                    var_r5_7 = temp_r3_7 & ~(temp_r3_7 >> 0x1F);
                }
                M2C_FIELD(arg0, s16 *, 0x264) = var_r5_7;
                temp_r3_8 = M2C_FIELD(arg0, s16 *, 0x266);
                var_r5_8 = M2C_FIELD(arg0, s16 *, 0x26C);
                if ((s32) (temp_r3_8 & ~(temp_r3_8 >> 0x1F)) > var_r5_8) {

                } else {
                    var_r5_8 = temp_r3_8 & ~(temp_r3_8 >> 0x1F);
                }
                M2C_FIELD(arg0, s16 *, 0x266) = var_r5_8;
                var_r3_3 = M2C_FIELD(arg0, s16 *, 0x268);
                var_r0_5 = var_r3_3;
                if (var_r4_3 > var_r3_3) {
                    var_r0_5 = var_r4_3;
                }
                var_r5_9 = M2C_FIELD(arg0, s16 *, 0x26E);
                if (var_r0_5 > var_r5_9) {

                } else {
                    if (var_r4_3 > var_r3_3) {
                        var_r3_3 = var_r4_3;
                    }
                    var_r5_9 = var_r3_3;
                }
                M2C_FIELD(arg0, s16 *, 0x268) = var_r5_9;
                M2C_FIELD(arg0, s16 *, 0xEA) = (s16) M2C_FIELD(arg0, s16 *, 0x268);
                M2C_FIELD(arg0, s16 *, 0xEC) = (s16) M2C_FIELD(arg0, s16 *, 0x26E);
                M2C_FIELD(arg0, s8 *, 0x159) = (s8) (M2C_FIELD(arg0, s16 *, 0x264) <= 0);
                M2C_FIELD(arg0, s8 *, 0x15A) = (s8) (M2C_FIELD(arg0, s16 *, 0x266) <= 0);
                fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x94U, 0U, 0U, 0U, lbl_803876AC, lbl_803876A8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                return;
            case 21:
                var_r4_4 = 0;
                M2C_FIELD(arg0, s16 *, 0x268) = (s16) (M2C_FIELD(arg0, s16 *, 0x268) + fn_800322BC(var_r30));
                if ((u8) M2C_FIELD(arg0, u8 *, 0x261) != 0) {
                    var_r4_4 = 1;
                } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 6U) {
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                        var_r4_4 = 1;
                    } else if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) == 0) {
                        var_r4_4 = 1;
                    }
                }
                temp_r3_9 = M2C_FIELD(arg0, s16 *, 0x264);
                var_r5_10 = M2C_FIELD(arg0, s16 *, 0x26A);
                if ((s32) (temp_r3_9 & ~(temp_r3_9 >> 0x1F)) > var_r5_10) {

                } else {
                    var_r5_10 = temp_r3_9 & ~(temp_r3_9 >> 0x1F);
                }
                M2C_FIELD(arg0, s16 *, 0x264) = var_r5_10;
                temp_r3_10 = M2C_FIELD(arg0, s16 *, 0x266);
                var_r5_11 = M2C_FIELD(arg0, s16 *, 0x26C);
                if ((s32) (temp_r3_10 & ~(temp_r3_10 >> 0x1F)) > var_r5_11) {

                } else {
                    var_r5_11 = temp_r3_10 & ~(temp_r3_10 >> 0x1F);
                }
                M2C_FIELD(arg0, s16 *, 0x266) = var_r5_11;
                var_r3_4 = M2C_FIELD(arg0, s16 *, 0x268);
                var_r0_6 = var_r3_4;
                if (var_r4_4 > var_r3_4) {
                    var_r0_6 = var_r4_4;
                }
                var_r5_12 = M2C_FIELD(arg0, s16 *, 0x26E);
                if (var_r0_6 > var_r5_12) {

                } else {
                    if (var_r4_4 > var_r3_4) {
                        var_r3_4 = var_r4_4;
                    }
                    var_r5_12 = var_r3_4;
                }
                M2C_FIELD(arg0, s16 *, 0x268) = var_r5_12;
                M2C_FIELD(arg0, s16 *, 0xEA) = (s16) M2C_FIELD(arg0, s16 *, 0x268);
                M2C_FIELD(arg0, s16 *, 0xEC) = (s16) M2C_FIELD(arg0, s16 *, 0x26E);
                M2C_FIELD(arg0, s8 *, 0x159) = (s8) (M2C_FIELD(arg0, s16 *, 0x264) <= 0);
                M2C_FIELD(arg0, s8 *, 0x15A) = (s8) (M2C_FIELD(arg0, s16 *, 0x266) <= 0);
                fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x93U, 0U, 0U, 0U, lbl_803876AC, lbl_803876A8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                return;
            case 22:
                var_r4_5 = 0;
                M2C_FIELD(arg0, s16 *, 0x268) = (s16) (M2C_FIELD(arg0, s16 *, 0x268) + fn_800322BC(var_r30));
                if ((u8) M2C_FIELD(arg0, u8 *, 0x261) != 0) {
                    var_r4_5 = 1;
                } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 6U) {
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                        var_r4_5 = 1;
                    } else if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) == 0) {
                        var_r4_5 = 1;
                    }
                }
                temp_r3_11 = M2C_FIELD(arg0, s16 *, 0x264);
                var_r5_13 = M2C_FIELD(arg0, s16 *, 0x26A);
                if ((s32) (temp_r3_11 & ~(temp_r3_11 >> 0x1F)) > var_r5_13) {

                } else {
                    var_r5_13 = temp_r3_11 & ~(temp_r3_11 >> 0x1F);
                }
                M2C_FIELD(arg0, s16 *, 0x264) = var_r5_13;
                temp_r3_12 = M2C_FIELD(arg0, s16 *, 0x266);
                var_r5_14 = M2C_FIELD(arg0, s16 *, 0x26C);
                if ((s32) (temp_r3_12 & ~(temp_r3_12 >> 0x1F)) > var_r5_14) {

                } else {
                    var_r5_14 = temp_r3_12 & ~(temp_r3_12 >> 0x1F);
                }
                M2C_FIELD(arg0, s16 *, 0x266) = var_r5_14;
                var_r3_5 = M2C_FIELD(arg0, s16 *, 0x268);
                var_r0_7 = var_r3_5;
                if (var_r4_5 > var_r3_5) {
                    var_r0_7 = var_r4_5;
                }
                var_r5_15 = M2C_FIELD(arg0, s16 *, 0x26E);
                if (var_r0_7 > var_r5_15) {

                } else {
                    if (var_r4_5 > var_r3_5) {
                        var_r3_5 = var_r4_5;
                    }
                    var_r5_15 = var_r3_5;
                }
                M2C_FIELD(arg0, s16 *, 0x268) = var_r5_15;
                M2C_FIELD(arg0, s16 *, 0xEA) = (s16) M2C_FIELD(arg0, s16 *, 0x268);
                M2C_FIELD(arg0, s16 *, 0xEC) = (s16) M2C_FIELD(arg0, s16 *, 0x26E);
                M2C_FIELD(arg0, s8 *, 0x159) = (s8) (M2C_FIELD(arg0, s16 *, 0x264) <= 0);
                M2C_FIELD(arg0, s8 *, 0x15A) = (s8) (M2C_FIELD(arg0, s16 *, 0x266) <= 0);
                fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x97U, 0U, 0U, 0U, lbl_803876AC, lbl_803876A8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                return;
            case 18:
                var_r0_8 = 9;
                M2C_FIELD(arg0, s8 *, 0xE8) = 0;
                M2C_FIELD(arg0, u8 *, 0xE7) = (u8) (M2C_FIELD(arg0, u8 *, 0xE7) + 1);
                temp_r3_13 = M2C_FIELD(arg0, u8 *, 0xE7);
                if ((s32) temp_r3_13 <= 9) {
                    var_r0_8 = temp_r3_13;
                }
                M2C_FIELD(arg0, u8 *, 0xE7) = var_r0_8;
                M2C_FIELD(((u8 *)&lbl_802A2B60 + (M2C_FIELD(arg0, u8 *, 0xE6) * 0x48)), u8 *, 0xB) = (u8) M2C_FIELD(arg0, u8 *, 0xE7);
                fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x91U, 0U, 0U, 0U, lbl_803876AC, lbl_803876A8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                return;
            case 19:
                var_r0_9 = 9;
                M2C_FIELD(arg0, s8 *, 0xE8) = 1;
                M2C_FIELD(arg0, u8 *, 0xE7) = (u8) (M2C_FIELD(arg0, u8 *, 0xE7) + 1);
                temp_r3_14 = M2C_FIELD(arg0, u8 *, 0xE7);
                if ((s32) temp_r3_14 <= 9) {
                    var_r0_9 = temp_r3_14;
                }
                M2C_FIELD(arg0, u8 *, 0xE7) = var_r0_9;
                M2C_FIELD(((u8 *)&lbl_802A2B60 + (M2C_FIELD(arg0, u8 *, 0xE6) * 0x48)), u8 *, 0xB) = (u8) M2C_FIELD(arg0, u8 *, 0xE7);
                fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x91U, 0U, 0U, 0U, lbl_803876AC, lbl_803876A8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                return;
            default:
                fn_800324F8(arg0, var_r30);
                break;
            }
        }
    }
}
