#include "types.h"

extern s16 lbl_80385D98;
extern void *lbl_80385DD0;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387E48;
extern f32 lbl_80387FA4;

u32 fn_8006F280(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f64 temp_f0;
    s16 temp_r3;

    sp14 = lbl_80387DEC;
    sp18 = M2C_FIELD(arg0, f32 *, 4);
    *((s32 *) &sp1C) = lbl_80387DEC;
    if ((void *) lbl_80385DD0 == NULL) {
        return 0U;
    }
    temp_f5 = M2C_FIELD(arg0, f32 *, 0);
    temp_f4 = M2C_FIELD(arg0, f32 *, 8);
    temp_r3 = M2C_FIELD(lbl_80385DD0, s16 *, 0x3E);
    temp_f2 = (temp_f5 * temp_f5) + (temp_f4 * temp_f4);
    if ((temp_r3 < 0) || (M2C_ERROR(/* unknown instruction: cror eq, lt, eq */), ((temp_f2 == lbl_80387FA4) != 0))) {
        if (arg1 != 0) {
            M2C_FIELD(arg1, s16 *, 0) = -1;
            M2C_FIELD(arg1, s16 *, 4) = -1;
            M2C_FIELD(arg1, s16 *, 6) = (s16) lbl_80385D98;
            M2C_FIELD(arg1, f32 *, 8) = (f32) lbl_80387DEC;
            M2C_FIELD(arg1, f32 *, 0xC) = (f32) lbl_80387DE8;
            M2C_FIELD(arg1, f32 *, 0x10) = (f32) lbl_80387DEC;
            M2C_FIELD(arg1, f32 *, 0x2C) = (f32) lbl_80387E48;
            M2C_FIELD(arg1, f32 *, 0x20) = (f32) lbl_80387DEC;
            M2C_FIELD(arg1, f32 *, 0x24) = (f32) lbl_80387DEC;
            M2C_FIELD(arg1, f32 *, 0x28) = (f32) lbl_80387DEC;
            M2C_FIELD(arg1, s32 *, 0x30) = 0;
        }
        return 0U;
    }
    temp_f0 = __frsqrte(temp_f2);
    spC = lbl_80387DEC;
    temp_f0_2 = (f32) temp_f0;
    temp_f3 = temp_f5 * temp_f0_2;
    sp8 = temp_f3;
    sp10 = temp_f4 * temp_f0_2;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_BITWISE(f32, fn_800624DC((u32) temp_r3, 0U, 0U, (u32) &sp14, (u32) &sp8, arg1, lbl_80387DE8, temp_f2 * temp_f0_2, temp_f3, temp_f4, temp_f5)) == lbl_80387DEC) {
        return -1U;
    }
    return 0U;
}
