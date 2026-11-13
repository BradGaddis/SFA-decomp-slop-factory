#include "types.h"

typedef struct S_auto_fn_800F27C4_text_0 {
    u8 pad_000[0x4];
    s32 f_004;
} S_auto_fn_800F27C4_text_0;
extern void fn_800D22B4(void *, f32, f32);
extern const f32 lbl_803899B0;
extern const f32 lbl_803899B4;
extern const f32 lbl_803899DC;
extern const f32 lbl_803899F8;
extern u8 lbl_802D3D40[];

void fn_800F27C4(S_auto_fn_800F27C4_text_0 * __restrict arg0, s32 arg1, f32 farg0, f32 farg1) {
    S_auto_fn_800F27C4_text_0 *self = arg0;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 var_f2;
    s32 temp_r0;

    if (lbl_803899B0 == farg0) {
        var_f2 = lbl_803899F8;
    } else {
        var_f2 = lbl_803899DC / farg0;
    }
    if ((u32) arg1 == 0U) {
        var_f2 *= lbl_803899B4;
    }
    if (((int) (u32) self < 0) || ((int) (u32) self >= 5)) {
        sp8 = 0;
        spC = -1;
    } else {
        temp_r0 = (s32) self * 8;
        sp8 = *(lbl_802D3D40 + temp_r0);
        spC = M2C_FIELD((lbl_802D3D40 + temp_r0), s32 *, 4);
    }
    sp10 = sp8;
    sp14 = M2C_FIELD(&sp8, s32 *, 4);
    fn_800D22B4(&sp10, lbl_803899B4, var_f2);
}
