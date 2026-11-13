#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_800D1834(u32 **, s32 *, M2C_UNK, u32 *, void *, s8, f32); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
extern s32 lbl_80385AFC;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern f32 lbl_80388308;
extern f32 lbl_8038830C;
extern const f32 lbl_80388310;
extern const f32 lbl_80388314;

void fn_80080A34(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    f32 sp70;
    M2C_UNK sp58;
    M2C_UNK sp50;
    u32 sp4C;
    u32 *sp48;
    u32 sp44;
    u32 *sp40;
    u32 sp3C;
    u32 *sp38;
    u32 sp34;
    u32 *sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    s8 sp17;
    s8 sp16;
    s8 sp15;
    s8 sp14;
    s32 sp10;
    f32 temp_f2;
    f32 var_f1;
    s32 var_r5;
    s8 temp_r8;
    u16 temp_r3_4;
    u32 *temp_r3_2;
    u32 *temp_r3_5;
    u32 *temp_r4_2;
    u32 *temp_r5_3;
    u32 *temp_r6_5;
    u32 var_r0;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r3_3;
    u8 var_r4;
    u8 var_r5_2;
    u8 *temp_r3;
    void *temp_r3_6;
    void *temp_r4;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r6;
    void *temp_r6_2;
    u8 *temp_r6_3;
    void *temp_r6_4;
    void *temp_r7;

    u32 saved_reg_lr;
    u32 saved_reg_r31;
    u32 sp74;
    u32 sp78;
    u32 sp7C;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -4) = (s32) saved_reg_r31;
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x1FF);
    if ((s8) temp_r0 == 2) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x110) != 0) {
            temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x1FB);
            var_r5 = M2C_FIELD(arg0, u16 *, 0x24E) + lbl_80385AFC;
            if ((s8) temp_r0_2 == 2) {
                var_r5 += lbl_80385AFC;
            } else if ((s8) temp_r0_2 == 4) {
                var_r5 = var_r5 + lbl_80385AFC + lbl_80385AFC;
            }
            if (var_r5 > 0xFFFF) {
                var_r5 = 0xFFFF;
            }
            M2C_FIELD(arg0, u16 *, 0x24E) = (u16) var_r5;
        } else {
            M2C_FIELD(arg0, u16 *, 0x24E) = 0U;
        }
    } else {
        temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x1FE);
        if (((s8) temp_r0_3 != 0xA) && ((s8) temp_r0 != 9) && ((s8) temp_r0_3 != 0x11) && ((s8) temp_r0 != 4)) {
            M2C_FIELD(arg0, u16 *, 0x24E) = 0U;
        }
    }
    temp_r6 = M2C_FIELD(arg0, void **, 0x104);
    if (temp_r6 != NULL) {
        if ((M2C_FIELD(((u8 *)&lbl_8022BB20 + ((s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24)), s32 *, 0x20) & 1) && ((u16) M2C_FIELD(arg0, u16 *, 0x24E) >= 0x1900U)) {
            fn_80013454(M2C_BITWISE(f32, fn_80013454(farg0, farg1, farg2, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
            temp_r3 = M2C_FIELD(arg0, void **, 0x104);
            var_r5_2 = 0;
            temp_r4 = temp_r3 + 0x12C;
            temp_r3_2 = M2C_FIELD(temp_r3, u32 **, 0x12C);
            if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(temp_r4, u32 *, 4))) {
                var_r5_2 = 1;
            }
            if (var_r5_2 == 0) {
                fn_800D335C((u32) &sp50, (u32) temp_r4, arg0, 0x49U, 0U, 0U, 0U, 1U, lbl_803882D0);
                temp_r6_2 = M2C_FIELD(arg0, void **, 0x104);
                sp48 = M2C_FIELD(temp_r6_2, u32 **, 0x12C);
                sp4C = M2C_FIELD(temp_r6_2, u32 *, 0x130);
                fn_800D2DF8(&sp48, arg0 + 0x40);
                temp_r6_3 = M2C_FIELD(arg0, void **, 0x104);
                sp40 = M2C_FIELD(temp_r6_3, u32 **, 0x12C);
                sp44 = M2C_FIELD(temp_r6_3, u32 *, 0x130);
                fn_800D2D78(&sp40, (s32) (temp_r6_3 + 0x140));
                temp_r5 = M2C_FIELD(arg0, void **, 0x104);
                sp38 = M2C_FIELD(temp_r5, u32 **, 0x12C);
                sp3C = M2C_FIELD(temp_r5, u32 *, 0x130);
                fn_800D2250(lbl_80388308);
                temp_r6_4 = M2C_FIELD(arg0, void **, 0x104);
                sp30 = M2C_FIELD(temp_r6_4, u32 **, 0x12C);
                sp34 = M2C_FIELD(temp_r6_4, u32 *, 0x130);
                fn_800D1D54((u32) &sp30, 4U);
            }
            temp_r3_3 = M2C_FIELD(arg0, u8 *, 0xE6);
            if ((temp_r3_3 < 4U) && ((s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), s16 *, 0x134) < 0)) {
                M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), s16 *, 0x134) = fn_80091A44((u32) temp_r3_3, 5U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            }
            temp_r3_4 = M2C_FIELD(arg0, u16 *, 0x24E);
            if (temp_r3_4 < 0x5E00U) {
                var_f1 = lbl_803882D4;
            } else if (temp_r3_4 < 0x7000U) {
                var_f1 = (f32) (temp_r3_4 - 0x5E00) / lbl_8038830C;
            } else if (temp_r3_4 < -0x7000U) {
                var_f1 = lbl_803882D4;
            } else if (temp_r3_4 < -0x5E00U) {
                var_f1 = (f32) (temp_r3_4 + 0xFFFF7000) / lbl_8038830C;
            } else {
                var_f1 = lbl_803882D4;
            }
            fn_8015EF74(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
            temp_r8 = (s8) (lbl_80388310 * sp70);
            sp14 = temp_r8;
            sp15 = (s8) (lbl_80388310 * sp74);
            sp16 = (s8) (lbl_80388310 * sp78);
            sp17 = (s8) (lbl_80388310 * sp7C);
            sp10 = (s32) sp14;
            temp_r7 = M2C_FIELD(arg0, void **, 0x104);
            temp_r6_5 = M2C_FIELD(temp_r7, u32 **, 0x12C);
            sp28 = temp_r6_5;
            sp2C = M2C_FIELD(temp_r7, u32 *, 0x130);
            fn_800D1834(&sp28, &sp10, 0xFF, temp_r6_5, temp_r7, temp_r8, lbl_80388310);
            temp_f2 = lbl_80388314 * (f32) (M2C_FIELD(arg0, u16 *, 0x24E) - 0x3200);
            if (temp_f2 < lbl_803882D4) {

            } else if (temp_f2 > lbl_803882D0) {

            }
            temp_r5_2 = M2C_FIELD(arg0, void **, 0x104);
            sp20 = M2C_FIELD(temp_r5_2, u32 **, 0x12C);
            sp24 = M2C_FIELD(temp_r5_2, u32 *, 0x130);
            fn_800D27A8(&sp20);
            return;
        }
        if (temp_r6 != NULL) {
            temp_r3_5 = M2C_FIELD(temp_r6, u32 **, 0x12C);
            var_r4 = 0;
            if ((temp_r3_5 != NULL) && ((u32) *temp_r3_5 == (u32) M2C_FIELD(temp_r6, u32 *, 0x130))) {
                var_r4 = 1;
            }
            if (var_r4 != 0) {
                temp_r5_3 = M2C_FIELD(temp_r6, u32 **, 0x12C);
                sp18 = temp_r5_3;
                sp1C = M2C_FIELD(temp_r6, u32 *, 0x130);
                fn_800D32DC(&sp18, 0, (s32) temp_r5_3, (s32) temp_r6);
                temp_r3_6 = M2C_FIELD(arg0, void **, 0x104);
                M2C_FIELD(temp_r3_6, u32 **, 0x12C) = NULL;
                temp_r4_2 = M2C_FIELD(temp_r3_6, u32 **, 0x12C);
                if (temp_r4_2 != NULL) {
                    var_r0 = *temp_r4_2;
                } else {
                    var_r0 = -1U;
                }
                M2C_FIELD(temp_r3_6, u32 *, 0x130) = var_r0;
            }
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), s16 *, 0x134) = fn_80091020((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), s16 *, 0x134), lbl_803882D4);
        }
    }
}
