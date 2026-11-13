#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80214B90;
extern const f32 lbl_80385B08;
extern const f32 lbl_803895A8;
extern volatile f32 lbl_803895B4;
extern volatile f32 lbl_803895F4;
extern f32 lbl_80389604;
extern f32 lbl_80389608;
extern volatile f32 lbl_8038960C;
extern f32 lbl_80389610;
extern const f32 lbl_80389614;
extern f32 lbl_80389618;
extern f32 lbl_8038961C;

void fn_800E3F90(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    s32 sp90;
    s32 sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    s32 sp2C;
    s32 sp28;
    f32 temp_f4_2;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 *var_r23;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    M2C_UNK sp20;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 var_f8;
    s32 var_ctr;
    u32 temp_r3;
    u32 var_r24;

    sp28 = 0;
    sp2C = -1;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x3C) < lbl_803895A8) {
        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (lbl_80389604 + ((lbl_80389608 * (f32) fn_801F9500()) / lbl_803895B4));
        /* add `extern f32 fn_8001DB04(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3 = fn_8001DB04(0U);
        if (temp_r3 != 0) {
            var_r23 = &sp54;
            var_r24 = 0U;
            sp54 = M2C_FIELD(&lbl_80214B90, f32 *, 0);
            sp58 = M2C_FIELD(&lbl_80214B90, s32 *, 4);
            sp5C = M2C_FIELD(&lbl_80214B90, s32 *, 8);
            sp60 = M2C_FIELD(&lbl_80214B90, s32 *, 0xC);
            sp64 = M2C_FIELD(&lbl_80214B90, s32 *, 0x10);
            sp68 = M2C_FIELD(&lbl_80214B90, s32 *, 0x14);
            sp6C = M2C_FIELD(&lbl_80214B90, s32 *, 0x18);
            sp70 = M2C_FIELD(&lbl_80214B90, s32 *, 0x1C);
            sp74 = M2C_FIELD(&lbl_80214B90, s32 *, 0x20);
            sp78 = M2C_FIELD(&lbl_80214B90, s32 *, 0x24);
            sp7C = M2C_FIELD(&lbl_80214B90, s32 *, 0x28);
            sp80 = M2C_FIELD(&lbl_80214B90, s32 *, 0x2C);
            sp84 = M2C_FIELD(&lbl_80214B90, s32 *, 0x30);
            sp88 = M2C_FIELD(&lbl_80214B90, s32 *, 0x34);
            sp8C = M2C_FIELD(&lbl_80214B90, s32 *, 0x38);
            sp90 = M2C_FIELD(&lbl_80214B90, s32 *, 0x3C);
            var_ctr = 2;
loop_6:
            if (((M2C_FIELD(temp_r3, f32 *, 0x84) > M2C_FIELD(var_r23, f32 *, 4)) || (temp_f5 = M2C_FIELD(var_r23, f32 *, 0xC), temp_f4 = M2C_FIELD(var_r23, f32 *, 0) - M2C_FIELD(temp_r3, f32 *, 0x80), temp_f3 = M2C_FIELD(var_r23, f32 *, 8) - M2C_FIELD(temp_r3, f32 *, 0x88), ((((temp_f3 * temp_f3) + ((temp_f4 * temp_f4) + lbl_803895A8)) > (temp_f5 * temp_f5)) != 0))) && ((var_r24 += 1, ((M2C_FIELD(temp_r3, f32 *, 0x84) > M2C_FIELD(var_r23, f32 *, 0x14)) != 0)) || (temp_f5_2 = M2C_FIELD(var_r23, f32 *, 0x1C), temp_f4_2 = M2C_FIELD(var_r23, f32 *, 0x10) - M2C_FIELD(temp_r3, f32 *, 0x80), temp_f3_2 = M2C_FIELD(var_r23, f32 *, 0x18) - M2C_FIELD(temp_r3, f32 *, 0x88), ((((temp_f3_2 * temp_f3_2) + ((temp_f4_2 * temp_f4_2) + lbl_803895A8)) > (temp_f5_2 * temp_f5_2)) != 0)))) {
                var_r24 += 1;
                var_r23 += 0x20;
                var_ctr -= 1;
                if (var_ctr != 0) {
                    goto loop_6;
                }
            }
            if (var_r24 < 4U) {
                temp_f31 = (lbl_80389610 * M2C_FIELD(temp_r3, f32 *, 0x68)) + (lbl_8038960C + ((lbl_803895F4 * (f32) fn_801F9500()) / lbl_803895B4));
                temp_f6 = M2C_FIELD(temp_r3, f32 *, 0x60);
                temp_f4_3 = (f32) temp_f6;
                var_f8 = lbl_803895A8;
                temp_f7 = lbl_803895F4 * (f32) fn_801F9500();
                *((s32 *) &sp4C) = var_f8;
                *((s32 *) &sp50) = temp_f31;
  temp_f1 = (lbl_80389610 * temp_f6) + (lbl_8038960C + (temp_f7 / lbl_803895B4));
   sp48 = temp_f1;
                sp4C = var_f8 + M2C_FIELD(temp_r3, f32 *, 0x84);
                sp48 = (f32) temp_f1 + M2C_FIELD(temp_r3, f32 *, 0x80);
                sp50 = (f32) temp_f31 + M2C_FIELD(temp_r3, f32 *, 0x88);
                temp_f2 = M2C_FIELD(temp_r3, f32 *, 0x68);
                temp_f1_2 = (f32) temp_f2;
                sp3C = temp_f6;
                sp40 = var_f8;
                sp44 = temp_f2;
                temp_f0 = (temp_f1_2 * temp_f1_2) + ((temp_f4_3 * temp_f4_3) + (var_f8 * var_f8));
                if (temp_f0 != var_f8) {
                    var_f8 = (f32) __frsqrte(temp_f0);
                }
                temp_f6_2 = sp3C * var_f8;
                temp_f5_3 = sp40 * var_f8;
                temp_f4_4 = sp44 * var_f8;
                sp30 = temp_f6_2;
                sp34 = temp_f5_3;
                sp38 = temp_f4_4;
                sp3C = (f32) temp_f6_2 * lbl_80389614;
                sp40 = (f32) temp_f5_3 * lbl_80389614;
                sp44 = (f32) temp_f4_4 * lbl_80389614;
                fn_800D335C((u32) &sp20, (u32) &sp28, temp_r3, 0x171U, (u32) &sp48, 0U, 0U, 1U, lbl_80389618 + ((lbl_8038961C * (f32) fn_801F9500()) / lbl_803895B4));
                sp18 = sp28;
                sp1C = sp2C;
                fn_800D1780((u32) &sp18, 0xFFU, 0xFFU, 0xFFU, 0x80U, -1U);
                sp10 = sp28;
                sp14 = sp2C;
                fn_800D23DC(&sp10);
                sp8 = sp28;
                spC = sp2C;
                fn_800D2698(&sp8, (s32) &sp3C, 1, 0, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
            }
        }
    }
}
