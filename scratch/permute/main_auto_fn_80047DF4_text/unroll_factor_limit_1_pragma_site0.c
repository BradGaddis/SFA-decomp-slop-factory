#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_800D1834(u32 **, s32 *, M2C_UNK, u32 *, f32); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022791C;
extern const f32 lbl_80385B08;
extern const s32 lbl_80387754;
extern const s32 lbl_80387758;
extern volatile f32 lbl_8038775C;
extern f32 lbl_80387760;
extern f32 lbl_80387764;
extern const f32 lbl_80387768;
extern f32 lbl_8038776C;
extern const f32 lbl_80387770;
extern f32 lbl_80387774;
extern f32 lbl_80387778;
extern f32 lbl_8038777C;

void fn_80047DF4(u32 arg0) {
    u32 unksp13;
    u32 unksp17;
    u32 sp44;
    u32 b0;
    u32 *sp40;
    u32 sp3C;
    u32 *sp38;
    M2C_UNK sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 *temp_r3_4;
    u32 *sp18;
    f32 var_f1;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 var_f0;
    s32 sp14;
    f32 var_f2;
    u32 *temp_r3;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 sp1C;
    u32 *temp_r6;
    u32 *temp_r6_2;
    u32 var_r0;
    u8 var_r4;
    u8 var_r4_2;
    u8 var_r4_3;

    if (((u8) M2C_FIELD(arg0, u8 *, 0x156) != 0) && (M2C_FIELD(arg0, u8 *, 0x10D) & 1)) {
        temp_r3 = M2C_FIELD(arg0, u32 **, 0x1A8);
        var_r4 = 0;
        if ((temp_r3 != NULL) && ((u32) *temp_r3 == (u32) M2C_FIELD(arg0, u32 *, 0x1AC))) {
            var_r4 = 1;
        }
        if (var_r4 != 0) {
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x1B4);
            if (temp_f2 > lbl_8038775C) {
                var_f1 = lbl_80387760;
                M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) (M2C_FIELD(arg0, f32 *, 0x1B0) + temp_f2);
                temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x1B0);
                if (temp_f2_2 < var_f1) {

                } else {
                    var_f1 = temp_f2_2;
                }
                var_f0 = lbl_80387764;
                if (var_f1 > var_f0) {

                } else {
                    var_f0 = lbl_80387760;
                    if (var_f0 > temp_f2_2) {

                    } else {
                        var_f0 = temp_f2_2;
                    }
                }
                M2C_FIELD(arg0, f32 *, 0x1B0) = var_f0;
            } else {
                temp_f1 = M2C_FIELD(arg0, f32 *, 0x1B0);
                var_f2 = lbl_80387768;
                if ((temp_f1 < var_f2) != 0) {
                    M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) (temp_f1 + lbl_80385B08);
                    temp_f0 = M2C_FIELD(arg0, f32 *, 0x1B0);
                    if (temp_f0 > var_f2) {

                    } else {
                        var_f2 = temp_f0;
                    }
                    M2C_FIELD(arg0, f32 *, 0x1B0) = var_f2;
                } else {
                    M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) (temp_f1 - lbl_80385B08);
                    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x1B0);
                    if (var_f2 > temp_f0_2) {

                    } else {
                        var_f2 = temp_f0_2;
                    }
                    M2C_FIELD(arg0, f32 *, 0x1B0) = var_f2;
                }
            }
            sp40 = M2C_FIELD(arg0, u32 **, 0x1A8);
            sp44 = M2C_FIELD(arg0, u32 *, 0x1AC);
            fn_800D27A8(&sp40);
            sp14 = lbl_80387754;
            unksp17 = (s8) (lbl_8038776C * M2C_FIELD(arg0, f32 *, 0x198));
            spC = lbl_80387754;
            temp_r6 = M2C_FIELD(arg0, u32 **, 0x1A8);
            sp38 = temp_r6;
            sp3C = M2C_FIELD(arg0, u32 *, 0x1AC);
            fn_800D1834(&sp38, &spC, -1, temp_r6, lbl_8038776C);
        }
        if (((u8) M2C_FIELD(arg0, u8 *, 0x1F6) == 0) && (M2C_FIELD(arg0, f32 *, 0x15C) > lbl_8038775C)) {
            temp_r3_2 = M2C_FIELD(arg0, u32 **, 0x1DC);
            var_r4_2 = 0;
            if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(arg0, u32 *, 0x1E0))) {
                var_r4_2 = 1;
            }
            if (var_r4_2 == 0) {
                fn_800D335C((u32) &sp30, arg0 + 0x1DC, arg0, 0x189U, (u32) &lbl_8022791C, 0U, 0U, 1U, lbl_80387770);
                sp28 = M2C_FIELD(arg0, u32 **, 0x1DC);
                sp2C = M2C_FIELD(arg0, u32 *, 0x1E0);
                fn_800D2EF8(&sp28, arg0 + 0x40);
                sp20 = M2C_FIELD(arg0, u32 **, 0x1DC);
                sp24 = M2C_FIELD(arg0, u32 *, 0x1E0);
                fn_800D1F5C(&sp20, 1);
                M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) lbl_80387770;
                return;
            }
            M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) (M2C_FIELD(arg0, f32 *, 0x1B8) + (lbl_80385B08 / lbl_80387774));
            if (M2C_FIELD(arg0, f32 *, 0x1B8) > lbl_80387770) {
                M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) lbl_80387770;
            }
        } else {
            temp_r3_3 = M2C_FIELD(arg0, u32 **, 0x1DC);
            var_r4_3 = 0;
            if ((temp_r3_3 != NULL) && ((u32) *temp_r3_3 == (u32) M2C_FIELD(arg0, u32 *, 0x1E0))) {
                var_r4_3 = 1;
            }
            if (var_r4_3 != 0) {
                M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) (M2C_FIELD(arg0, f32 *, 0x1B8) - (lbl_80385B08 / lbl_80387778));
                if (M2C_FIELD(arg0, f32 *, 0x1B8) < lbl_8038775C) {
                    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) lbl_8038775C;
                }
                sp10 = lbl_80387758;
                unksp13 = (s8) (lbl_8038776C * M2C_FIELD(arg0, f32 *, 0x1B8));
                sp8 = lbl_80387758;
                temp_r6_2 = M2C_FIELD(arg0, u32 **, 0x1DC);
                sp18 = temp_r6_2;
                sp1C = M2C_FIELD(arg0, u32 *, 0x1E0);
                fn_800D1834(&sp18, &sp8, -1, temp_r6_2, lbl_8038776C);
                0;
                if (M2C_FIELD(arg0, f32 *, 0x1B8) == lbl_8038775C) {
                    fn_800D31D8(arg0 + 0x1DC, 1U, lbl_8038777C, 0);
                    M2C_FIELD(arg0, u32 **, 0x1DC) = NULL;
                    temp_r3_4 = M2C_FIELD(arg0, u32 **, 0x1DC);
                    if (temp_r3_4 != NULL) {
                        var_r0 = *temp_r3_4;
                    } else {
                        var_r0 = -1U;
                    }
                    M2C_FIELD(arg0, u32 *, 0x1E0) = var_r0;
                }
            }
        }
    } else {
        fn_800D31D8(arg0 + 0x1A8, 1U, lbl_8038777C, 0);
        fn_800D31D8(arg0 + 0x1DC, 1U, lbl_8038777C, 0);
    }
}
