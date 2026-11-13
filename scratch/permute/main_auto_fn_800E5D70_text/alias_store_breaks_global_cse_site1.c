#include "types.h"

extern f32 lbl_803895A8;
extern const f32 lbl_80389638;
extern f32 lbl_80389670;
extern f64 lbl_80389698;

void fn_800E5D70(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    s32 temp_r7;
    s32 temp_r7_2;

    if ((u32) M2C_FIELD(arg0, u32 *, 0x3C) != 0U) {
        sp18 = lbl_803895A8;
        *((s32 *) &sp1C) = lbl_80389638;
        sp20 = lbl_803895A8;
        fn_80089D18((u32) &sp24, (u32) &sp18, lbl_803895A8, farg1, farg2, M2C_ERROR(/* Read from unset register $f4 */));
        temp_f3 = (f32) ((f64) sp24 * lbl_80389698);
        temp_f4 = (f32) ((f64) sp28 * lbl_80389698);
        sp24 = temp_f3;
        temp_f3_2 = (f32) ((f64) sp2C * lbl_80389698);
        sp28 = temp_f4;
        sp3C = temp_f3 * lbl_80389670;
        sp40 = temp_f4 * lbl_80389670;
        sp44 = temp_f3_2 * lbl_80389670;
        sp2C = temp_f3_2;
        sp30 = sp3C;
        sp34 = sp40;
        sp38 = sp44;
        temp_r7 = M2C_FIELD(arg0, s32 *, 0x40);
        sp8 = temp_r7;
        spC = M2C_FIELD(arg0, s32 *, 0x44);
        fn_800D2618(&sp8, (s32) &sp30, 1, 0, temp_r7, M2C_BITWISE(s32, sp3C), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
        temp_r7_2 = M2C_FIELD(arg0, s32 *, 0x48);
        sp10 = temp_r7_2;
        sp14 = M2C_FIELD(arg0, s32 *, 0x4C);
        fn_800D2618(&sp10, (s32) &sp30, 1, 0, temp_r7_2, M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
    }
}
