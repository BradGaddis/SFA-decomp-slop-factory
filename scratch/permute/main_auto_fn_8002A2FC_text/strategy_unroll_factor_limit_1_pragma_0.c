#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 fn_800490A0();
extern u32 fn_800490CC();
extern u32 fn_800490CC();
extern u32 fn_800490CC();
extern u32 fn_800490CC();

M2C_UNK fn_800D1834(s32 *, s32 *, M2C_UNK, s32, f32, f32, f32); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020A140;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AE4;
extern f32 lbl_80385B08;
extern const s32 lbl_80387184;
extern const f32 lbl_80387188;
extern const f32 lbl_80387190;
extern const f32 lbl_803871A0;
extern const f32 lbl_803871A4;
extern const f32 lbl_803871A8;
extern const f32 lbl_803871AC;
extern const f32 lbl_803871B0;
extern const f32 lbl_803871B4;
extern f32 lbl_803871B8;
extern f32 lbl_803871BC;
extern const f32 lbl_803871C0;
extern const f32 lbl_803871C4;

extern M2C_UNK unksp17;
void fn_8002A2FC(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    s16 spD4;
    s32 spD0;
    s8 spCC;
    f32 spBC;
    f32 spB8;
    f32 spB4;
    f32 spB0;
    u32 spAC;
    s8 spAA;
    s16 spA8;
    s32 spA4;
    s8 spA0;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    u32 sp80;
    f32 sp70;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    M2C_UNK sp50;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    M2C_UNK sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 temp_f3;
    s32 temp_r6;
    s32 var_r30;
    u16 temp_r4;

    u32 saved_reg_f31;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    u32 sp74;
    u32 sp78;
    u32 saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x18) = (s32) saved_reg_r30;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 0) {
        M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
        M2C_FIELD(arg0, f32 *, 0xEC) = (f32) lbl_803871A0;
        M2C_FIELD(arg0, f32 *, 0xF8) = (f32) lbl_80387188;
        fn_80031484(arg0 + 0x110);
        M2C_FIELD(arg0, s32 *, 0x34) = 3;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0xEC) == lbl_80387190) {
        temp_f3 = lbl_803871A4 + M2C_BITWISE(f32, fn_8015F068((u32) (s32) (lbl_803871A8 * M2C_FIELD(arg0, f32 *, 0x13C)), M2C_ERROR(/* Read from unset register $r4 */), lbl_803871A8));
        temp_f31 = temp_f3 * lbl_803871AC;
        *((s32 *) &sp14) = lbl_80387184;
        unksp17 = (s8) (lbl_803871B0 * ((lbl_803871B8 * temp_f31) + lbl_803871B4));
        *((s32 *) &sp10) = lbl_80387184;
        temp_r6 = M2C_FIELD(arg0, s32 *, 0x134);
        sp38 = temp_r6;
        sp3C = M2C_FIELD(arg0, s32 *, 0x138);
        fn_800D1834(&sp38, &sp10, -1, temp_r6, lbl_803871B8, lbl_803871B0, temp_f3);
        sp30 = M2C_FIELD(arg0, s32 *, 0x134);
        sp34 = M2C_FIELD(arg0, s32 *, 0x138);
        fn_800D27A8(&sp30);
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (M2C_FIELD(arg0, f32 *, 0x13C) + lbl_80385B08);
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 3) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x130) != 0) {
            M2C_FIELD(arg0, f32 *, 0xE4) = (f32) -((lbl_803871BC * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xE4));
            fn_8015E8DC(lbl_80385B08, lbl_803871BC, M2C_ERROR(/* Read from unset register $f3 */));
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + sp70);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + sp74);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + sp78);
            if (fn_800312A0(arg0 + 0x110, arg0 + 0x80, arg0 + 0xE0, arg0, M2C_FIELD(arg0, f32 *, 0xF8), sp74) != 0) {
                M2C_FIELD(arg0, f32 *, 0xE4) = (f32) lbl_80387190;
                if ((u32) M2C_FIELD(arg0, u32 *, 0x110) == 0U) {
                    M2C_FIELD(arg0, u8 *, 0x130) = 0U;
                }
            }
        }
        temp_f2 = M2C_FIELD(arg0, f32 *, 0xEC);
        if ((temp_f2 > lbl_80387190) != 0) {
            M2C_FIELD(arg0, f32 *, 0xEC) = (f32) (temp_f2 - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0xEC) < lbl_803871B4) {
                M2C_FIELD(arg0, f32 *, 0xF8) = M2C_BITWISE(f32, fn_800317AC(0x2F8U, M2C_FIELD(arg0, f32 *, 0xF8), lbl_803871AC, lbl_80387190, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */)));
            }
        } else {
            if ((u32) (lbl_80385AE4 & 3) == (u32) (M2C_FIELD(arg0, u16 *, 0x102) & 3)) {
                spAC = arg0;
                var_r30 = 0;
                spD0 = 0x170;
                spD4 = 0xFFFF;
                spCC = 1;
                spB0 = M2C_FIELD(arg0, f32 *, 0x80);
                spB4 = M2C_FIELD(arg0, f32 *, 0x84);
                temp_f1 = M2C_FIELD(arg0, f32 *, 0x88);
                spB8 = temp_f1;
                spBC = lbl_803871C0;
                if (fn_8002516C((u32) &spAC, temp_f1) != 0) {
                    var_r30 = 1;
                } else if (((u32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) == 0U) || ((temp_r4 = M2C_FIELD(arg0, u16 *, 0xFE), (((u8) M2C_FIELD((M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) + temp_r4), u8 *, 0x38) > 8U) != 0)) && ((u16) M2C_FIELD((M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) + (temp_r4 * 0x14)), u16 *, 0x3E) == (u16) M2C_FIELD(arg0, u16 *, 0x102)))) {
                    var_r30 = 1;
                }
                if (var_r30 != 0) {
                    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_803871AC;
                    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) lbl_803871C4;
                    fn_800D31D8(arg0 + 0x134, 0U, lbl_80387190, M2C_ERROR(/* Read from unset register $f2 */));
                    sp60 = M2C_FIELD(&lbl_8020A140, f32 *, 0);
                    sp64 = M2C_FIELD(&lbl_8020A140, f32 *, 4);
                    sp68 = M2C_FIELD(&lbl_8020A140, f32 *, 8);
                    sp60 = M2C_FIELD(arg0, f32 *, 0x70);
                    sp64 = M2C_FIELD(arg0, f32 *, 0x74);
                    sp68 = M2C_FIELD(arg0, f32 *, 0x78);
                    sp40 = 0;
                    sp44 = -1;
                    fn_800D335C((u32) &sp28, (u32) &sp40, 0U, 0x188U, (u32) &sp60, 0U, 0U, 1U, lbl_803871A4);
                    sp20 = sp40;
                    sp24 = sp44;
                    fn_800D27A8(&sp20);
                    sp18 = sp40;
                    sp1C = sp44;
                    fn_800D1680(&sp18, -1, sp40);
                    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                }
            }
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 0x430);
        }
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 4) {
        M2C_FIELD(arg0, f32 *, 0xE4) = (f32) -((lbl_803871BC * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xE4));
        fn_8015E874(M2C_BITWISE(f32, fn_8015E8DC(lbl_80385B08, lbl_803871BC, M2C_ERROR(/* Read from unset register $f3 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (M2C_FIELD(arg0, f32 *, 0xF0) - lbl_80385B08);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0xF0) == lbl_80387190) {
            M2C_FIELD(arg0, u8 *, 0xFC) = 1U;
            M2C_FIELD(arg0, f32 *, 0xF4) = (f32) lbl_80387190;
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        }
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + 0x810);
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 0x430);
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + 0x240);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xFC) != 0) {
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0xF4);
        M2C_FIELD(arg0, f32 *, 0xF4) = (f32) (temp_f2_2 - lbl_80385B08);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0xF4) == lbl_80387190) {
            fn_800CDEF4(0U, 7U, 0x1EU, arg0 + 0x80, 0U, 1U, lbl_803871A4, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
            spA4 = 0xF70;
            sp80 = arg0;
            spA8 = 7;
            spAA = (s8) M2C_FIELD(arg0, u16 *, 0x100);
            spA0 = 1;
            sp84 = M2C_FIELD(arg0, f32 *, 0x80);
            sp88 = M2C_FIELD(arg0, f32 *, 0x84);
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x88);
            sp8C = temp_f1_2;
            sp90 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (7 * 0x28)), s16 *, 6);
            fn_80025264((u32) &sp80, temp_f1_2);
            fn_8009145C(0x82U, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803871A4, lbl_80387190);
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
    }
}
