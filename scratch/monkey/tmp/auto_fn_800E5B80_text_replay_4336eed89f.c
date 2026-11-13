#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80214380;
__declspec(section ".data") extern M2C_UNK lbl_802143B0;
extern f32 lbl_80385B08;
extern const f32 lbl_803895AC;
extern const f32 lbl_803895B4;
extern const f32 lbl_803895F4;
extern f32 lbl_80389650;
extern f32 lbl_8038968C;
extern const f32 lbl_80389690;

u32 fn_800E5B80(u32 arg0) {
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    u32 sp1C;
    u32 *sp18;
    M2C_UNK sp10;
    u32 spC;
    u32 *sp8;
    u32 temp_r3;
    void **temp_r31;
    u8 phi_r4;
    u8 phi_r4_2;
    u32 *phi_r5;
    u32 phi_r3;

    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) + lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    phi_r3 = arg0;
    if (M2C_FIELD(arg0, f32 *, 0x3C) == lbl_803895AC) {
        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) ((lbl_8038968C * (f32) fn_801F9500()) / lbl_803895B4);
        sp8 = NULL;
        spC = -1U;
        fn_800D335C((u32) &sp10, (u32) &sp8, 0U, 0x2A0U, 0U, 0U, 0U, 1U, lbl_80389650);
        phi_r4 = 0U;
        phi_r3 = (u32) sp8;
        if (sp8 != NULL) {
            temp_r3 = *sp8;
            phi_r3 = temp_r3;
            if (temp_r3 == spC) {
                phi_r4 = 1U;
            }
        }
        if (phi_r4 != 0) {
            sp18 = sp8;
            sp1C = spC;
            fn_800D1B50(&sp18, 4, (s32) &lbl_80214380, 0, 0);
            phi_r4_2 = 0U;
            phi_r5 = sp8;
            if ((sp8 != NULL) && ((u32) *sp8 == spC)) {
                phi_r4_2 = 1U;
            }
            if (phi_r4_2 != 0) {

            } else {
                phi_r5 = NULL;
            }
            temp_r31 = M2C_FIELD(phi_r5, void ***, 0x1D8);
            sp20 = M2C_FIELD(&lbl_802143B0, s32 *, 0);
            sp24 = M2C_FIELD(&lbl_802143B0, s32 *, 4);
            sp28 = M2C_FIELD(&lbl_802143B0, s32 *, 8);
            sp2C = M2C_FIELD(&lbl_802143B0, s32 *, 0xC);
            sp30 = M2C_FIELD(&lbl_802143B0, s32 *, 0x10);
            sp34 = M2C_FIELD(&lbl_802143B0, s32 *, 0x14);
            fn_800EFBD0(temp_r31, 3, M2C_FIELD(&lbl_802143B0, s32 *, 0x10), M2C_FIELD(&lbl_802143B0, s32 *, 0xC));
            fn_800EF1A0((u32) temp_r31, 2U, (u32) &sp20, 3U, 0U, lbl_803895F4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            fn_800EF830((u32) temp_r31, lbl_80389690, lbl_80389690);
            phi_r3 = M2C_FIELD(*temp_r31, u32 (**)(void **, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), 0x1C)(temp_r31, 0x80, 0xA0, 0xFF, 0xFF);
        }
    }
    return phi_r3;
}
