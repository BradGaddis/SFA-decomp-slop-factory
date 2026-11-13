#include "types.h"

extern const f32 lbl_803895A8;
extern const f32 lbl_80389628;
extern const f32 lbl_80389638;
extern f64 lbl_80389698;

void fn_800E74B0(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u16 s0;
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
    f32 sp14;
    f32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f3;
    f32 temp_f3_2;
    s32 temp_r7;
    f32 temp_f4;

    sp10 = lbl_803895A8;
    sp14 = lbl_80389638;
    sp18 = lbl_803895A8;
    fn_80089D18((u32) &sp1C, (u32) &sp10, lbl_803895A8, farg1, farg2, M2C_ERROR(/* Read from unset register $f4 */));
    temp_f3 = (f32) ((f64) sp1C * lbl_80389698);
    temp_f4 = (f32) ((f64) sp20 * lbl_80389698);
    sp1C = temp_f3;
    temp_f3_2 = (f32) ((f64) sp24 * lbl_80389698);
    sp20 = temp_f4;
    sp34 = temp_f3 * lbl_80389628;
    sp38 = temp_f4 * lbl_80389628;
    sp3C = temp_f3_2 * lbl_80389628;
    sp24 = temp_f3_2;
    sp28 = sp34;
    sp2C = sp38;
    sp30 = sp3C;
    temp_r7 = M2C_FIELD(arg0, s32 *, 0x3C);
    sp8 = temp_r7;
    spC = M2C_FIELD(arg0, s32 *, 0x40);
    fn_800D2618(&sp8, (s32) &sp28, 1, 0, temp_r7, M2C_BITWISE(s32, sp34), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
}
