#include "types.h"

M2C_UNK fn_800D1CF0(u32 **, u8, u32);               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385530;
extern s32 lbl_80385538;
extern f32 lbl_80385B08;
extern const f32 lbl_803895A8;
extern const f32 lbl_803895B4;
extern f64 lbl_803895E0;
extern const f32 lbl_80389610;
extern const f32 lbl_80389618;
extern const f32 lbl_8038961C;
extern const f32 lbl_80389620;
extern const f32 lbl_80389628;
extern const f32 lbl_80389650;
extern f32 lbl_80389654;
extern const f32 lbl_8038965C;
extern const f32 lbl_80389684;
extern const f32 lbl_803896A0;
extern const f64 lbl_803896A8;
extern const f64 lbl_803896B0;
extern const f64 lbl_803896B8;
extern f64 lbl_803896C0;
extern const f32 lbl_803896C8;
extern const f32 lbl_803896CC;

u32 fn_800E5E74(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    u32 sp54;
    u32 *sp50;
    s16 sp4C;
    s16 sp4A;
    s16 sp48;
    s32 sp44;
    s32 sp40;
    M2C_UNK sp38;
    u32 sp34;
    u32 *sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    u32 sp14;
    u32 *sp10;
    M2C_UNK sp8;
    f32 *var_r4_3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f31;
    f32 var_f7;
    f64 var_f2;
    s32 temp_r3_3;
    s32 temp_ret;
    s32 temp_ret_3;
    s32 var_r29;
    s32 var_r30;
    s32 var_r30_2;
    u32 *var_r3;
    u32 temp_r3_2;
    u32 temp_ret_2;
    u32 var_r28;
    u32 var_r31;
    u8 var_r5;
    u8 var_r5_2;
    u8 *temp_r3;
    void *var_r4;
    void *var_r4_2;

    u8 *sp78;
    sp50 = NULL;
    sp54 = -1U;
    sp40 = M2C_FIELD(arg0, s32 *, 0x3C);
    sp44 = M2C_FIELD(arg0, s32 *, 0x40);
    fn_800D27A8(&sp40);
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) (M2C_FIELD(arg0, f32 *, 0x60) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x60) < lbl_803895A8) {
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) (M2C_FIELD(arg0, f32 *, 0x60) + (lbl_80389610 + ((lbl_803896A0 * (f32) fn_801F9500()) / lbl_803895B4)));
        *((s32 *) &temp_f27) = lbl_80385530;
        temp_f29 = lbl_8038965C * temp_f27;
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (((temp_f27 + (((temp_f29 - temp_f27) * (f32) fn_801F9500()) / lbl_803895B4)) - M2C_FIELD(arg0, f32 *, 0x58)) / M2C_FIELD(arg0, f32 *, 0x60));
    }
    *((s32 *) &var_r31) = arg0;
    var_r30 = 0;
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) ((M2C_FIELD(arg0, f32 *, 0x5C) * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x58));
    do {
        temp_r3 = (unsigned char *) (fn_8003E944(var_r30));
        if (temp_r3 != NULL) {
            M2C_FIELD(var_r31, f32 *, 0x44) = (f32) (M2C_FIELD(var_r31, f32 *, 0x44) - lbl_80385B08);
            if (M2C_FIELD(var_r31, f32 *, 0x44) < lbl_803895A8) {
                temp_r3_2 = fn_8001DB04((u32) var_r30);
                if (temp_r3_2) {
                    var_r4 = (void *) (temp_r3_2 + 0x80);
                } else {
                    var_r4 = temp_r3 + 0x40;
                }
                if (temp_r3_2 != 0) {
                    var_r4_2 = (void *) (temp_r3_2 + 0x80);
                } else {
                    var_r4_2 = temp_r3 + 0x40;
                }
                temp_f3 = M2C_FIELD(var_r4_2, f32 *, 4);
                if (temp_r3_2 != 0) {
                    var_r4_3 = (float *) (temp_r3_2 + 0x80);
                } else {
                    var_r4_3 = (float *) (temp_r3 + 0x40);
                }
                temp_f2 = (f32) temp_f3;
                var_f1_2 = lbl_803895A8;
                sp88 = *var_r4_3;
                sp8C = temp_f3;
                sp90 = M2C_FIELD(var_r4, f32 *, 8);
                if (temp_f2 < var_f1_2) {

                } else {
                    *((s32 *) &var_f1_2) = lbl_80389684;
                    if (temp_f2 > var_f1_2) {

                    } else {
                        *((s32 *) &var_f1_2) = temp_f2;
                    }
                }
                temp_f1 = (sp88 * sp88) + (sp90 * sp90);
                if (lbl_803895A8 == temp_f1) {
                    var_f2 = lbl_803896A8;
                } else {
                    var_f2 = (f64) temp_f1 * __frsqrte(temp_f1);
                }
                temp_f30 = (f32) ((f64) -((lbl_80389628 * (var_f1_2 / lbl_80389684)) - lbl_80389650) * (lbl_803896B0 + ((lbl_803896B8 * var_f2) / lbl_803896C0)));
                if (!temp_r3_2) {
                    var_f31 = lbl_803896C8;
                } else if (M2C_FIELD(temp_r3_2, u8 *, 4) & 0x10) {
                    var_f31 = lbl_803896C8;
                } else {
                    var_f31 = lbl_80389650;
                }
                temp_f29_2 = (f32) lbl_80385538 * var_f31;
                temp_f26 = temp_f29_2 / lbl_803895B4;
                temp_f27_2 = temp_f26 * (f32) fn_801F9500();
                temp_f28 = (lbl_803896CC * (f32) fn_801F9500()) + sp8C;
                /* add `extern f32 fn_801F9500(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3_3 = fn_801F9500();
                *((s32 *) &sp80) = temp_f28;
                sp84 = temp_f27_2;
                sp7C = temp_f26 * (f32) temp_r3_3;
                fn_80089D18((u32) &sp70, (u32) &sp88, (f32) lbl_803895E0, ((s32)0), ((s32)0), ((s32)0));
                sp4A = fn_8015F1BC(sp70, sp78, ((s32)0));
                sp48 = 0;
                sp4C = 0;
                M2C_FIELD(var_r31, f32 *, 0x44) = (f32) (M2C_FIELD(var_r31, f32 *, 0x44) + (M2C_FIELD(arg0, f32 *, 0x58) / temp_f30));
                fn_800D335C((u32) &sp38, (u32) &sp50, arg0, 0x157U, (u32) &sp7C, (u32) &sp48, 4U, 1U, var_f31);
                sp30 = sp50;
                sp34 = sp54;
                fn_800D1CF0(&sp30, (u8) (1 << var_r30), sp54);
                sp28 = sp50;
                sp2C = sp54;
                fn_800D1BE0((u32) &sp28, (u32) (s32) temp_f29_2, (u32) (s32) (temp_f29_2 / lbl_80389620), ((s32)0), ((s32)0), ((s32)0));
                sp20 = sp50;
                sp24 = sp54;
                fn_800D20C8(&sp20, 1);
                sp18 = sp50;
                sp1C = sp54;
                fn_800D214C(&sp18, 0);
                sp10 = sp50;
                sp14 = sp54;
                fn_800D235C(&sp10);
            }
        }
        var_r30 += 1;
        var_r31 += 4;
    } while (var_r30 < 5);
    M2C_FIELD(arg0, f32 *, 0x64) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B08);
    var_f1 = M2C_FIELD(arg0, f32 *, 0x64);
    if (var_f1 < lbl_803895A8) {
        var_r28 = 0;
        M2C_FIELD(arg0, f32 *, 0x64) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) + (lbl_80389618 + ((lbl_8038961C * (f32) fn_801F9500()) / lbl_803895B4)));
        temp_ret = fn_801F9500();
        var_f1 = M2C_BITWISE(f32, temp_ret);
        var_r30_2 = 0;
        var_r29 = temp_ret % M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
loop_37:
        if ((var_r30_2 < 4) && (var_r29 >= 0)) {
            temp_ret_2 = fn_8001DB04((u32) var_r30_2);
            var_f1 = M2C_BITWISE(f32, temp_ret_2);
            var_r28 = temp_ret_2;
            if (var_r28 != 0) {
                var_r29 -= 1;
            }
            var_r30_2 += 1;
            goto loop_37;
        }
        if (var_r28) {
            temp_f0 = lbl_803895A8;
            sp64 = M2C_FIELD(var_r28, f32 *, 0x70);
            sp68 = temp_f0;
            sp6C = M2C_FIELD(var_r28, f32 *, 0x78);
            var_f7 = lbl_803895A8;
            temp_f0_2 = (sp6C * sp6C) + ((sp64 * sp64) + (temp_f0 * temp_f0));
            temp_f6 = lbl_80389654 + ((lbl_80389654 * (f32) fn_801F9500()) / lbl_803895B4);
            if (temp_f0_2 != var_f7) {
                var_f7 = (f32) __frsqrte(temp_f0_2);
            }
            temp_f5 = sp64 * var_f7;
            temp_f4 = sp68 * var_f7;
            temp_f3_2 = sp6C * var_f7;
            sp58 = temp_f5;
            sp5C = temp_f4;
            sp60 = temp_f3_2;
            sp64 = (f32) temp_f5 * temp_f6;
            sp68 = (f32) temp_f4 * temp_f6;
            sp6C = (f32) temp_f3_2 * temp_f6;
            do {
                fn_801F9500();
                fn_801F9500();
                temp_f1_2 = M2C_BITWISE(f32, fn_800D335C((u32) &sp8, (u32) &sp50, 0U, 0x156U, (u32) &sp64, 0U, 0U, 1U, lbl_80389650));
                var_r3 = sp50;
                var_r5 = 0;
                if ((var_r3 != NULL) && ((u32) *var_r3 == sp54)) {
                    var_r5 = 1;
                }
                if (var_r5 != 0) {
                    var_r5_2 = 0;
                    if ((var_r3 != NULL) && ((u32) *var_r3 == sp54)) {
                        var_r5_2 = 1;
                    }
                    if (var_r5_2 != 0) {

                    } else {
                        var_r3 = NULL;
                    }
                    fn_800E925C((u32) var_r3, temp_f1_2, ((s32)0), ((s32)0), ((s32)0));
                }
                temp_ret_3 = fn_801F9500();
                var_f1 = M2C_BITWISE(f32, temp_ret_3);
            } while (!(temp_ret_3 & 3));
        }
    }
    return M2C_BITWISE(u32, var_f1);
}
