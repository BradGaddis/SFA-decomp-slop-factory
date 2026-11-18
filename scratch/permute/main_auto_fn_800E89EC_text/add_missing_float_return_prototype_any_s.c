#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802150E8;
__declspec(section ".data") extern M2C_UNK lbl_8025AF70;
__declspec(section ".data") extern M2C_UNK lbl_8025AFB8;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern volatile s32 lbl_80385DE4;
extern u8 lbl_80386218;
extern const f32 lbl_80389708;
extern const f32 lbl_80389720;
extern const f32 lbl_80389724;
extern const f32 lbl_80389728;
extern f32 lbl_8038972C;
extern volatile f32 lbl_80389730;
extern const f32 lbl_80389738;
extern f32 lbl_8038973C;

void fn_800E89EC(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    s16 sp34;
    s16 sp32;
    s16 sp30;
    u32 sp2C;
    u32 b0;
    u32 *sp28;
    M2C_UNK sp20;
    u32 sp1C;
    u32 *sp18;
    u32 sp14;
    u32 *sp10;
    u32 spC;
    u32 *sp8;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f8;
    u32 temp_r3;
    u32 temp_r3_2;
    void **temp_r31;
    f32 phi_f3;
    f32 phi_f1;
    u8 phi_r4;
    u8 phi_r4_2;
    u32 *phi_r10;

    sp30 = 0;
    sp32 = 0;
    sp34 = ((s32) lbl_80385DE4 >> 4) * M2C_FIELD(arg0, s32 *, 0x3C);
    fn_800139B8(arg0 + 0x74, (s32) &sp30, 0, 0);
    fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    if ((u32) M2C_FIELD(arg0, u32 *, 0xA4) != 0U) {
        if (fn_800D37E8() == 0) {
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
            return;
        }
        goto block_15;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0xA8) == 0U) {
        temp_r3 = fn_8001DB04(0U);
        if (temp_r3) {
            sp38 = M2C_FIELD(arg0, f32 *, 0x98) - M2C_FIELD(temp_r3, f32 *, 0x70);
            sp3C = M2C_FIELD(arg0, f32 *, 0x9C) - M2C_FIELD(temp_r3, f32 *, 0x74);
            sp40 = M2C_FIELD(arg0, f32 *, 0xA0) - M2C_FIELD(temp_r3, f32 *, 0x78);
            sp44 = sp38;
            *((s32 *) &sp48) = sp3C;
            sp4C = sp40;
            temp_f8 = (sp4C * sp4C) + ((sp44 * sp44) + (sp48 * sp48));
            if (temp_f8 > lbl_80389720) {
                fn_8003CFD0((u32) &lbl_802B2900, arg0);
                return;
            }
            temp_f4 = M2C_FIELD(temp_r3, f32 *, 0x64);
            temp_f2 = M2C_FIELD(temp_r3, f32 *, 0x60);
            temp_f5 = M2C_FIELD(temp_r3, f32 *, 0x68);
            temp_f0 = (temp_f5 * temp_f5) + ((temp_f2 * temp_f2) + (temp_f4 * temp_f4));
            phi_f1 = lbl_80389708;
            if (temp_f0 != lbl_80389708) {
                phi_f1 = (f32) __frsqrte(temp_f0);
            }
            phi_f3 = lbl_80389708;
            if (temp_f8 != lbl_80389708) {
                phi_f3 = (f32) __frsqrte(temp_f8);
            }
            sp48 *= phi_f3;
            sp44 *= phi_f3;
            sp4C *= phi_f3;
            if ((fn_800D37E8() == 0) && (((temp_f5 * phi_f1 * sp4C) + ((temp_f2 * phi_f1 * sp44) + (temp_f4 * phi_f1 * sp48))) < lbl_80389708)) {
                return;
            }
            goto block_15;
        }
        goto block_15;
    }
    M2C_FIELD(arg0, u32 *, 0xA8) = 0U;
block_15:
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x40) < lbl_80389708) {
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) + (lbl_80389724 + ((lbl_80389724 * (f32) fn_801F9500()) / lbl_80389728)));
        sp28 = NULL;
        sp2C = -1U;
        fn_800D335C((u32) &sp20, (u32) &sp28, arg0, 0x2A0U, 0U, 0U, 0U, 1U, lbl_8038972C);
        phi_r4 = 0U;
        if ((sp28 != NULL) && ((u32) *sp28 == sp2C)) {
            phi_r4 = 1U;
        }
        if (phi_r4 != 0) {
            sp18 = sp28;
            sp1C = sp2C;
            fn_800D214C(&sp18, 0);
            sp10 = sp28;
            sp14 = sp2C;
            fn_800D2E78(&sp10, arg0 + 0x74);
            sp50 = M2C_FIELD(&lbl_802150E8, s32 *, 0);
            sp54 = M2C_FIELD(&lbl_802150E8, s32 *, 4);
            sp58 = M2C_FIELD(&lbl_802150E8, s32 *, 8);
            sp5C = M2C_FIELD(&lbl_802150E8, s32 *, 0xC);
            sp60 = M2C_FIELD(&lbl_802150E8, s32 *, 0x10);
            sp64 = M2C_FIELD(&lbl_802150E8, s32 *, 0x14);
            phi_r4_2 = 0U;
            phi_r10 = sp28;
            if ((sp28 != NULL) && ((u32) *sp28 == sp2C)) {
                phi_r4_2 = 1U;
            }
            if (phi_r4_2 != 0) {

            } else {
                phi_r10 = NULL;
            }
            temp_r31 = M2C_FIELD(phi_r10, void ***, 0x1D8);
            fn_800EFBD0(temp_r31, 2, M2C_FIELD(&lbl_802150E8, s32 *, 0xC), M2C_FIELD(&lbl_802150E8, s32 *, 8));
            fn_800EF1A0((u32) temp_r31, 2U, (u32) &sp50, 6U, 1U, lbl_80389738, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            fn_800EF830((u32) temp_r31, lbl_8038973C, lbl_80389730);
            M2C_FIELD(temp_r31[0], M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), 0x1C)(temp_r31, 0x80, 0xA0, 0xFF, 0xFF);
            if ((s8) lbl_80386218 == 0) {
                M2C_FIELD(&lbl_8025AFB8, s16 *, 0) = fn_8015F1BC(M2C_FIELD(&lbl_8025AF70, f32 *, 4), -M2C_FIELD(&lbl_8025AF70, f32 *, 0), M2C_ERROR(/* Read from unset register $f3 */));
                M2C_FIELD(&lbl_8025AFB8, s16 *, 6) = fn_8015F1BC(M2C_FIELD(&lbl_8025AF70, f32 *, 0x10), -M2C_FIELD(&lbl_8025AF70, f32 *, 0xC), M2C_ERROR(/* Read from unset register $f3 */));
                M2C_FIELD(&lbl_8025AFB8, s16 *, 0xC) = fn_8015F1BC(M2C_FIELD(&lbl_8025AF70, f32 *, 0x1C), -M2C_FIELD(&lbl_8025AF70, f32 *, 0x18), M2C_ERROR(/* Read from unset register $f3 */));
                if (M2C_FIELD(&lbl_8025AFB8, s16 *, 0xC)) M2C_FIELD(&lbl_8025AFB8, s16 *, 0x12) = fn_8015F1BC(M2C_FIELD(&lbl_8025AF70, f32 *, 0x28), -M2C_FIELD(&lbl_8025AF70, f32 *, 0x24), M2C_ERROR(/* Read from unset register $f3 */));
                if (M2C_FIELD(&lbl_8025AFB8, s16 *, 0x12)) M2C_FIELD(&lbl_8025AFB8, s16 *, 0x18) = fn_8015F1BC(M2C_FIELD(&lbl_8025AF70, f32 *, 0x34), -M2C_FIELD(&lbl_8025AF70, f32 *, 0x30), M2C_ERROR(/* Read from unset register $f3 */));
                /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3_2 = fn_8015F1BC(M2C_FIELD(&lbl_8025AF70, f32 *, 0x40), -M2C_FIELD(&lbl_8025AF70, f32 *, 0x3C), M2C_ERROR(/* Read from unset register $f3 */));
                lbl_80386218 = 1;
                M2C_FIELD(&lbl_8025AFB8, s16 *, 0x1E) = (s16) temp_r3_2;
            }
            sp8 = sp28;
            spC = sp2C;
            fn_800D1B50(&sp8, 6, (s32) &lbl_8025AF70, (s32) &lbl_8025AFB8, 0);
        }
    }
}
