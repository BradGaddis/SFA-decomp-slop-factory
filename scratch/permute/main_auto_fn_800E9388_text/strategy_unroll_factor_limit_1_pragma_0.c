#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80214F58;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const s32 lbl_803896F8;
extern const f32 lbl_80389708;
extern const f32 lbl_80389710;
extern volatile f32 lbl_80389718;
extern f32 lbl_8038971C;
extern const f32 lbl_80389728;
extern const f32 lbl_8038972C;
extern const f32 lbl_80389730;
extern const f32 lbl_8038973C;
extern f32 lbl_80389748;
extern f32 lbl_8038975C;
extern f32 lbl_80389760;
extern const f32 lbl_80389764;
extern const f32 lbl_80389768;
extern const f32 lbl_8038976C;
extern const f32 lbl_80389770;
extern const f64 lbl_80389778;
extern f64 lbl_80389780;
extern f32 lbl_8038978C;

u32 fn_800E9388(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    u32 sp34;
    u32 *sp30;
    M2C_UNK sp28;
    u32 sp24;
    u32 *sp20;
    M2C_UNK sp18;
    u32 sp14;
    u32 *sp10;
    s32 spC;
    s32 sp8;
    M2C_UNK *var_r3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f64 var_f2;
    s32 temp_r31;
    s32 temp_r31_2;
    s32 temp_r3;
    s32 temp_r3_4;
    u32 *var_r10;
    u32 temp_r29;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 var_r29;
    u8 var_r4_2;
    u8 var_r4;

    var_r3 = &lbl_80214F58;
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (M2C_FIELD(arg0, f32 *, 0x48) + lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x48) == M2C_FIELD(arg0, f32 *, 0x4C)) {
        temp_f31 = lbl_80389710 + M2C_FIELD(arg0, f32 *, 0x40);
        temp_f30 = (M2C_FIELD(arg0, f32 *, 0x44) + ((lbl_8038971C * (f32) fn_801F9500()) / lbl_80389728)) - lbl_8038975C;
        temp_f4 = (f32) fn_801F9500();
        *((s32 *) &sp54) = temp_f31;
        sp58 = temp_f30;
        sp30 = NULL;
        sp50 = (M2C_FIELD(arg0, f32 *, 0x3C) + ((lbl_8038971C * temp_f4) / lbl_80389728)) - lbl_8038975C;
        sp34 = -1U;
        fn_800D335C((u32) &sp28, (u32) &sp30, 0U, 0x17EU, (u32) &sp50, 0U, 0U, 1U, lbl_8038972C);
        sp20 = sp30;
        sp24 = sp34;
        fn_800D214C(&sp20, 0);
        if ((u8) M2C_FIELD(arg0, u8 *, 0x38) == 0) {
            fn_800D335C((u32) &sp18, (u32) &sp30, 0U, 0x2A0U, (u32) &sp50, 0U, 0U, 1U, lbl_8038972C);
            var_r10 = sp30;
            var_r4 = 0;
            if ((var_r10 != NULL) && ((u32) *var_r10 == sp34)) {
                var_r4 = 1;
            }
            if (var_r4 != 0) {
                var_r4_2 = 0;
                spC = lbl_803896F8;
                sp5C = M2C_FIELD(&lbl_80214F58, s32 *, 0xC);
                sp60 = M2C_FIELD(&lbl_80214F58, s32 *, 0x10);
                sp64 = M2C_FIELD(&lbl_80214F58, s32 *, 0x14);
                sp68 = M2C_FIELD(&lbl_80214F58, s32 *, 0x18);
                sp6C = M2C_FIELD(&lbl_80214F58, s32 *, 0x1C);
                sp70 = M2C_FIELD(&lbl_80214F58, s32 *, 0x20);
                if ((var_r10 != NULL) && ((u32) *var_r10 == sp34)) {
                    var_r4_2 = 1;
                }
                if (var_r4_2 != 0) {

                } else {
                    var_r10 = NULL;
                }
                temp_r29 = M2C_FIELD(var_r10, u32 *, 0x1D8);
                fn_800EFBD0(lbl_80389760, lbl_80389748);
                fn_800EF1A0(temp_r29, 2U, (u32) &sp5C, 6U, 1U, lbl_80389764, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                fn_800EF830(temp_r29, lbl_80389768, lbl_80389708);
                sp8 = spC;
                M2C_FIELD(M2C_FIELD(temp_r29, M2C_UNK *, 0), M2C_UNK (**)(u32, s32 *), 0x18)(temp_r29, &sp8);
                sp10 = sp30;
                sp14 = sp34;
                fn_800D214C(&sp10, 0);
            }
            var_r29 = 0;
            do {
                temp_r3_2 = fn_8001DB04(var_r29);
                if (temp_r3_2 != 0) {
                    sp44 = M2C_FIELD(&lbl_80214F58, f32 *, 0x24);
                    sp48 = M2C_FIELD(&lbl_80214F58, f32 *, 0x28);
                    sp4C = M2C_FIELD(&lbl_80214F58, f32 *, 0x2C);
                    temp_f1 = M2C_FIELD(temp_r3_2, f32 *, 0x70);
                    sp44 = temp_f1;
                    temp_f1_2 = sp50 - temp_f1;
                    temp_f4_2 = M2C_FIELD(temp_r3_2, f32 *, 0x74);
                    temp_f3 = temp_f1_2 * temp_f1_2;
                    sp48 = temp_f4_2;
                    temp_f1_3 = M2C_FIELD(temp_r3_2, f32 *, 0x78);
                    temp_f5 = sp58 - temp_f1_3;
                    sp4C = temp_f1_3;
                    temp_f30_2 = temp_f3 + (temp_f5 * temp_f5);
                    if (temp_f30_2 < lbl_8038976C) {
                        sp38 = M2C_FIELD(&lbl_80214F58, f32 *, 0x30);
                        sp3C = M2C_FIELD(&lbl_80214F58, f32 *, 0x34);
                        sp40 = M2C_FIELD(&lbl_80214F58, f32 *, 0x38);
                        sp38 = sp50;
                        sp3C = lbl_8038973C + temp_f4_2;
                        sp40 = sp58;
                        if (M2C_BITWISE(f32, fn_80061EE4(lbl_80389770, sp58, temp_f3, temp_f4_2, temp_f5, sp50)) < lbl_80389708) {
                            if (lbl_80389708 == temp_f30_2) {
                                var_f2 = lbl_80389778;
                            } else {
                                var_f2 = (f64) temp_f30_2 * __frsqrte(temp_f30_2);
                            }
                            fn_80115A94((s32) var_r29, fn_801EFB1C(lbl_80389718 * (lbl_8038972C - (f32) (var_f2 / lbl_80389780)), lbl_80389718) | ~0xFF, M2C_ERROR(/* Read from unset register $r5 */));
                        }
                    }
                }
                var_r29 += 1;
            } while ((s32) var_r29 < 4);
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0x38) == 0) {
            temp_r3_3 = fn_801F9500();
            temp_r4 = temp_r3_3 >> 0x1FU;
            if ((((temp_r3_3 & 1) ^ temp_r4) - temp_r4) != 0) {
                return fn_8003CFD0((u32) &lbl_802B2900, arg0);
            }
            temp_r31 = fn_801F9500();
            temp_r3 = fn_801F9500() + temp_r31;
            M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (M2C_FIELD(arg0, f32 *, 0x4C) + ((f32) temp_r3 / lbl_8038978C));
            return temp_r3 ^ 0x80000000;
        }
        if ((fn_801F9500() % 3) != 0) {
            return fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
        temp_r31_2 = fn_801F9500();
        temp_r3_4 = fn_801F9500() + temp_r31_2;
        var_r3 = (M2C_UNK *) (temp_r3_4 ^ 0x80000000);
        M2C_FIELD(arg0, f32 *, 0x4C) = (f32) ((lbl_80389730 * ((f32) temp_r3_4 / lbl_8038978C)) + M2C_FIELD(arg0, f32 *, 0x4C));
        /* Duplicate return node #32. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
