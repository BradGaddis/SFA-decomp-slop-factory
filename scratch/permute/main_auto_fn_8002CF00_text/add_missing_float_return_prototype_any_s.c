#include "types.h"

f32 fn_8015D214(s32, M2C_UNK *, f32, f32, f32, f32); /* extern */
f32 fn_8015EAE8(M2C_UNK *, M2C_UNK *);              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020A190;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
extern f32 lbl_80385AF8;
extern f32 lbl_80385B08;
extern const f32 lbl_803871EC;
extern volatile f32 lbl_803871F4;
extern const f32 lbl_803871F8;
extern f32 lbl_80387200;
extern f32 lbl_80387228;
extern const f32 lbl_80387240;
extern const f32 lbl_80387248;
extern const f32 lbl_80387264;
extern const f32 lbl_80387268;

u32 fn_8002CF00(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    M2C_UNK sp124;
    M2C_UNK sp118;
    M2C_UNK sp30;
    M2C_UNK spC4;
    M2C_UNK sp90;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    M2C_UNK sp50;
    f32 sp40;
    M2C_UNK sp100;
    f32 sp20;
    f32 sp10;
    M2C_UNK *var_r30;
    M2C_UNK *var_r31;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f1;
    s32 var_r28;
    s32 var_r29;

    u32 saved_reg_lr;
    u32 saved_reg_f31;
    u32 sp44;
    u32 sp48;
    u32 spCC;
    u32 spD0;
    u32 spD4;
    u32 sp14;
    u32 sp18;
    u32 sp24;
    u32 sp28;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    var_r28 = 0;
    *((s32 *) &sp88) = lbl_803871EC;
    sp84 = lbl_803871EC;
    sp80 = lbl_803871EC;
    sp70 = M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    sp74 = M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    sp78 = M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    sp60 = lbl_803871EC;
    sp64 = lbl_803871F4;
    sp68 = lbl_803871EC;
    fn_8015EA1C(fn_8015D214(arg0 + 0x40, &lbl_802A2B50, M2C_FIELD(&lbl_802A2B50, f32 *, 8), M2C_FIELD(&lbl_802A2B50, f32 *, 4), M2C_FIELD(&lbl_802A2B50, f32 *, 0), lbl_803871EC), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    temp_f31 = lbl_803871EC;
    var_r31 = &lbl_8020A190;
    var_r30 = &sp100;
    var_r29 = 0;
    do {
        var_f1 = M2C_BITWISE(f32, fn_80061F84((u32) &sp60, (u32) &sp50, (u32) &spC4, arg0, 0x40CU, lbl_80387248, M2C_BITWISE(f32, fn_80020510(fn_8015EAE8(var_r30, var_r31), M2C_ERROR(/* Read from unset register $f2 */))), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)));
        if (var_f1 > temp_f31) {
            var_r28 += 1;
            fn_8015E8DC(-var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
            var_f1 = sp78;
            sp80 += sp40;
            sp84 += sp44;
            sp88 += sp48;
            sp70 += spCC;
            sp74 += spD0;
            sp78 = spD4 + var_f1;
        }
        var_r29 += 1;
        var_r30 += 0xC;
        var_r31 += 0xC;
    } while (var_r29 < 4);
    if (var_r28 <= 0) {
        temp_f1 = M2C_BITWISE(f32, fn_80020510(M2C_BITWISE(f32, fn_8015E8A8(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */)));
        fn_8015E874(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        var_f1 = M2C_BITWISE(f32, fn_80061F84((u32) &sp30, (u32) &sp20, (u32) &sp90, arg0, 0x40CU, lbl_80387248, temp_f1, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)));
        if (lbl_803871EC < var_f1) {
            temp_f1_2 = fn_8015ECBC(arg0 + 0x20C, arg0 + 0x200);
            if (temp_f1_2 > lbl_803871EC) {
                fn_8015E8DC(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
                M2C_FIELD(arg0, f32 *, 0x20C) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) - sp10);
                M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) - sp14);
                M2C_FIELD(arg0, f32 *, 0x214) = (f32) (M2C_FIELD(arg0, f32 *, 0x214) - sp18);
            }
            fn_8015E8DC(lbl_80387228 * lbl_80385B08, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
            var_r28 += 1;
            var_f1 = sp88;
            sp80 += sp20;
            sp84 += sp24;
            sp88 = var_f1 + sp28;
        }
    }
    if (var_r28 != 0) {
        temp_f1_3 = lbl_80385AF8 * M2C_BITWISE(f32, fn_8015ECE4(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (temp_f1_3 == lbl_80387264) {
            temp_f3 = lbl_80387264 / temp_f1_3;
            sp80 *= temp_f3;
            sp84 *= temp_f3;
            sp88 *= temp_f3;
        }
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + sp80);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + sp84);
        var_f1 = M2C_FIELD(arg0, f32 *, 0x88);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (var_f1 + sp88);
    }
    if (var_r28 != 0) {
        temp_f1_4 = M2C_BITWISE(f32, fn_8015ECE4(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        if (temp_f1_4 > lbl_803871F8) {
            temp_f3_2 = lbl_80387200 / temp_f1_4;
            sp70 *= temp_f3_2;
            sp74 *= temp_f3_2;
            sp78 *= temp_f3_2;
            /* add `extern f32 fn_8015ECBC(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_f1_5 = fn_8015ECBC(&sp70, arg0 + 0x20C);
            if (temp_f1_5 < lbl_803871EC) {
                fn_8015E8DC(lbl_80387268 * temp_f1_5, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
                sp74 = lbl_803871EC;
                M2C_FIELD(arg0, f32 *, 0x20C) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) + sp70);
                M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) + sp74);
                M2C_FIELD(arg0, f32 *, 0x214) = (f32) (M2C_FIELD(arg0, f32 *, 0x214) + sp78);
                M2C_FIELD(arg0, f32 *, 0x20C) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) * lbl_80387240);
                M2C_FIELD(arg0, f32 *, 0x214) = (f32) (M2C_FIELD(arg0, f32 *, 0x214) * lbl_80387240);
            }
        }
    }
    return (u32) var_r28;
}
