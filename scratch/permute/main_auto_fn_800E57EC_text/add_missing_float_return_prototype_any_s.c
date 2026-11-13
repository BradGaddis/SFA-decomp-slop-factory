#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B08;
extern const f32 lbl_803895A8;
extern const f32 lbl_803895AC;
extern f32 lbl_803895B4;
extern f32 lbl_803895B8;
extern const f32 lbl_803895C4;
extern const f32 lbl_803895C8;
extern const f32 lbl_803895CC;
extern const f32 lbl_803895D0;
extern f32 lbl_8038964C;
extern volatile f32 lbl_80389650;
extern volatile f32 lbl_8038967C;
extern const f32 lbl_80389680;
extern const f32 lbl_80389684;
extern const f32 lbl_80389688;

void fn_800E57EC(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    s16 sp24;
    s16 sp22;
    s16 sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    s16 temp_r3;
    s32 var_r30;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 var_f0;
    f32 var_f4;
    f64 temp_f30;
    s16 temp_r30;
    f32 temp_f1_2;
    s32 temp_r29;
    s32 var_r29;
    f32 temp_f29;
    void *var_r28;

    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x3C) < lbl_803895A8) {
        var_r28 = NULL;
        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) + (lbl_803895AC + ((lbl_8038967C * (f32) fn_801F9500()) / lbl_803895B4)));
        var_r30 = 0;
        var_r29 = fn_801F9500() % M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
loop_5:
        if ((var_r30 < 4) && (var_r29 >= 0)) {
            var_r28 = (void *)(fn_8003E944(var_r30));
            if (var_r28 != NULL) {
                var_r29 -= 1;
            }
            var_r30 += 1;
            goto loop_5;
        }
        if (var_r28 != NULL) {
            temp_r29 = M2C_FIELD(var_r28, s32 *, 0x58);
            temp_r30 = M2C_FIELD(var_r28, s32 *, 0x54) + (s32) ((lbl_803895C4 * (lbl_80389680 + ((lbl_80389684 * (f32) fn_801F9500()) / lbl_803895B4))) / lbl_803895B8);
            temp_f4 = lbl_80389684 * (f32) fn_801F9500();
            sp22 = temp_r30;
            sp24 = (s16) temp_r29;
            temp_r3 = M2C_FIELD(var_r28, s32 *, 0x50) + (s32) ((lbl_803895C4 * (lbl_80389680 + (temp_f4 / lbl_803895B4))) / lbl_803895B8);
            sp20 = temp_r3;
            if (0 > temp_r3) {
                sp20 = 0;
            }
            /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_f31 = fn_8015EFD0((s32) sp20);
            temp_f29 = temp_f31 * fn_8015EFD0((s32) sp22);
            temp_f30 = -fn_8015F068((s32) sp20);
            temp_f1 = temp_f31 * fn_8015F068((s32) sp22);
            var_f4 = lbl_803895A8;
            temp_f3 = (f32) temp_f30;
            sp3C = temp_f29;
            temp_f2 = (f32) temp_f29;
            temp_f5 = (f32) temp_f1;
            sp34 = temp_f1;
            sp38 = temp_f3;
            temp_f0 = (temp_f2 * temp_f2) + ((temp_f5 * temp_f5) + (temp_f3 * temp_f3));
            if (temp_f0 != var_f4) {
                var_f4 = (f32) __frsqrte(temp_f0);
            }
            temp_f6 = sp34 * var_f4;
            temp_f5_2 = sp38 * var_f4;
            temp_f4_2 = sp3C * var_f4;
            sp18 = 0;
            sp28 = temp_f6;
            sp2C = temp_f5_2;
            sp30 = temp_f4_2;
            sp34 = (f32) temp_f6 * lbl_80389688;
            sp38 = (f32) temp_f5_2 * lbl_80389688;
            sp3C = (f32) temp_f4_2 * lbl_80389688;
            sp1C = -1;
            temp_f1_2 = lbl_803895C8 * (lbl_803895CC + ((lbl_803895D0 * (f32) fn_801F9500()) / lbl_803895B4));
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) <= 1U) {
                var_f0 = lbl_80389650;
            } else {
                var_f0 = lbl_8038964C;
            }
            fn_800D335C((u32) &sp10, (u32) &sp18, 0U, 0x180U, (u32) &sp34, (u32) &sp20, 4U, 1U, var_f0 * temp_f1_2);
            sp8 = sp18;
            spC = sp1C;
            fn_800D214C(&sp8, 0);
        }
    }
}
