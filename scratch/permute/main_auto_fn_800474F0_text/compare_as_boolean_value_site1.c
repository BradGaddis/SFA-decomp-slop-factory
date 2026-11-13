#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B08;
extern const f32 lbl_803876A8;
extern f32 lbl_803876AC;
extern const f32 lbl_803876BC;
extern f32 lbl_803876C4;
extern f32 lbl_803876D0;
extern const f32 lbl_803876D4;
extern const f32 lbl_803876D8;
extern const f32 lbl_803876E4;
extern const f32 lbl_80387708;
extern f32 lbl_8038770C;

u32 fn_800474F0(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f2;
    f32 var_f2_2;
    s16 var_r0;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7;
    u8 temp_r8;
    void *__restrict temp_r4;

    temp_r8 = M2C_FIELD(arg0, u8 *, 0xE6);
    if (temp_r8 >= 4U) {
        M2C_FIELD(arg0, void **, 0x128) = NULL;
        M2C_FIELD(arg0, s16 *, 0x132) = 0;
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) lbl_803876A8;
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) lbl_803876A8;
        M2C_FIELD(arg0, f32 *, 0x138) = (f32) lbl_803876A8;
        M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_803876A8;
        return arg0;
    }
    var_r0 = 0;
    temp_r4 = (u8 *)&lbl_8029A8B0 + (temp_r8 * 0x98);
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x20)) {
        var_f1 = lbl_803876D4;
        M2C_FIELD(arg0, u8 *, 0x12D) = (u8) (M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r8 * 7)), u8 *, 0x122) == 0);
        temp_f2 = (f32) M2C_FIELD(temp_r4, s16 *, 0x5A) / lbl_80387708;
        if ((var_f1 > temp_f2) != 0) {

        } else {
            var_f1 = temp_f2;
        }
        var_f0 = lbl_803876AC;
        if (var_f0 < var_f1) {

        } else {
            var_f0 = lbl_803876D4;
            if (var_f0 > temp_f2) {

            } else {
                var_f0 = temp_f2;
            }
        }
        M2C_FIELD(arg0, f32 *, 0x134) = var_f0;
        var_f2 = (f32) M2C_FIELD(temp_r4, s16 *, 0x5C) / lbl_80387708;
        if ((u8) M2C_FIELD(arg0, u8 *, 0x12D) == 0) {
            var_f2 = -var_f2;
        }
        var_f1_2 = lbl_803876D4;
        if (var_f1_2 > var_f2) {

        } else {
            var_f1_2 = var_f2;
        }
        var_f0_2 = lbl_803876AC;
        if (var_f1_2 > var_f0_2) {

        } else {
            var_f0_2 = lbl_803876D4;
            if (var_f0_2 > var_f2) {

            } else {
                var_f0_2 = var_f2;
            }
        }
        M2C_FIELD(arg0, f32 *, 0x138) = var_f0_2;
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) - lbl_80385B08);
        M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) - lbl_80385B08);
        if ((M2C_FIELD(temp_r4, s32 *, 0x10) & 0x100) && (M2C_FIELD(arg0, f32 *, 0x144) < lbl_803876A8)) {
            var_r0 = 1;
        }
        if (M2C_FIELD(temp_r4, s32 *, 8) & 0x100) {
            var_f2_2 = lbl_803876C4;
            M2C_FIELD(arg0, f32 *, 0x14C) = (f32) (M2C_FIELD(arg0, f32 *, 0x14C) + lbl_80385B08);
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x14C);
            if (temp_f0 > var_f2_2) {

            } else {
                var_f2_2 = temp_f0;
            }
            M2C_FIELD(arg0, f32 *, 0x14C) = var_f2_2;
            if (M2C_FIELD(arg0, f32 *, 0x14C) > lbl_803876E4) {
                var_r0 |= 2;
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x14C) = (f32) (M2C_FIELD(arg0, f32 *, 0x14C) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x14C) < lbl_803876AC) {
                M2C_FIELD(arg0, f32 *, 0x14C) = (f32) lbl_803876A8;
            }
        }
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x14C) == lbl_803876AC) {
            var_r0 |= 4;
        }
        temp_r7 = M2C_FIELD(temp_r4, s32 *, 0x10);
        if ((temp_r7 & 0x100) && (var_r0 & 4)) {
            var_r0 |= 8;
        }
        if ((temp_r7 & 0x200) && (M2C_FIELD(arg0, f32 *, 0x148) < lbl_803876A8)) {
            var_r0 |= 0x10;
        }
        if (temp_r7 & 0x800) {
            var_r0 |= 0x20;
        }
        temp_f1 = (f32) M2C_FIELD(temp_r4, s16 *, 0x58) / lbl_80387708;
        if (temp_f1 > lbl_803876D0) {
            var_r0 |= 0x40;
        }
        if (temp_f1 < lbl_8038770C) {
            var_r0 |= 0x80;
        }
        if (!(M2C_FIELD(temp_r4, s32 *, 8) & 3)) {
            if (temp_r7 & 4) {
                var_r0 |= 0x100;
            }
            if (temp_r7 & 8) {
                var_r0 |= 0x200;
            }
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0x12C) == 0) {
            if (temp_r7 & 0x400) {
                var_r0 |= 0x400;
            }
            M2C_FIELD(arg0, f32 *, 0x13C) = (f32) ((f32) (M2C_FIELD(temp_r4, s16 *, 0x70) - M2C_FIELD(temp_r4, s16 *, 0x6E)) / lbl_80387708);
            temp_r6 = M2C_FIELD(temp_r4, s32 *, 0x10);
            if (temp_r6 & 0x40) {
                var_r0 |= 0x800;
            }
            if (temp_r6 & 0x20) {
                var_r0 |= 0x1000;
            }
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) != 0) {
                if (M2C_FIELD(temp_r4, s32 *, 8) & 0x10) {
                    var_r0 |= 0x2000;
                }
                M2C_FIELD(arg0, f32 *, 0x150) = (f32) (M2C_FIELD(arg0, f32 *, 0x150) - lbl_80385B08);
                if (M2C_FIELD(temp_r4, s32 *, 0x10) & 0x10) {
                    M2C_FIELD(arg0, f32 *, 0x150) = (f32) lbl_803876BC;
                } else if ((M2C_FIELD(temp_r4, s32 *, 0x14) & 0x10) && (M2C_FIELD(arg0, f32 *, 0x150) > lbl_803876A8)) {
                    var_r0 |= 0x4000;
                }
            }
        } else {
            var_f1_3 = lbl_803876A8;
            temp_f2_2 = (f32) M2C_FIELD(temp_r4, s16 *, 0x70) / lbl_80387708;
            if (var_f1_3 > temp_f2_2) {

            } else {
                var_f1_3 = temp_f2_2;
            }
            var_f0_3 = lbl_803876AC;
            if (var_f1_3 > var_f0_3) {

            } else {
                var_f0_3 = lbl_803876A8;
                if (var_f0_3 > temp_f2_2) {

                } else {
                    var_f0_3 = temp_f2_2;
                }
            }
            M2C_FIELD(arg0, f32 *, 0x140) = var_f0_3;
            temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x134);
            if (temp_f2_3 < lbl_803876A8) {
                var_f1_4 = -temp_f2_3;
            } else {
                var_f1_4 = temp_f2_3;
            }
            if (var_f1_4 > lbl_803876D8) {
                if (temp_f2_3 < lbl_803876A8) {
                    M2C_FIELD(arg0, u8 *, 0x130) = 0U;
                } else {
                    M2C_FIELD(arg0, u8 *, 0x130) = 1U;
                }
            }
            var_f1_5 = (f32) M2C_FIELD(temp_r4, s16 *, 0x6E) / lbl_80387708;
            if (var_f1_5 < lbl_803876A8) {
                var_f1_5 = -var_f1_5;
            }
            if (var_f1_5 < lbl_803876BC) {
                M2C_FIELD(arg0, f32 *, 0x13C) = (f32) lbl_803876A8;
                M2C_FIELD(arg0, u8 *, 0x12F) = 0U;
            } else {
                if ((u8) M2C_FIELD(arg0, u8 *, 0x12F) == 0) {
                    M2C_FIELD(arg0, u8 *, 0x12F) = (u8) (M2C_FIELD(arg0, u8 *, 0x130) + 1);
                }
                if ((u8) M2C_FIELD(arg0, u8 *, 0x12F) == 1) {
                    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) lbl_803876D4;
                } else {
                    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) lbl_803876AC;
                }
            }
            temp_r6_2 = M2C_FIELD(temp_r4, s32 *, 0x10);
            if (temp_r6_2 & 0x40) {
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x13C) == lbl_803876A8) {
                    var_r0 |= 0x800;
                } else {
                    var_r0 |= 0x1000;
                }
            }
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) != 0) {
                if (M2C_FIELD(temp_r4, s32 *, 8) & 0x400) {
                    var_r0 |= 0x2000;
                }
                if (temp_r6_2 & 0x10) {
                    var_r0 |= 0x4000;
                }
            }
        }
    }
    M2C_FIELD(arg0, void **, 0x128) = temp_r4;
    M2C_FIELD(arg0, s16 *, 0x132) = var_r0;
    return arg0;
}
