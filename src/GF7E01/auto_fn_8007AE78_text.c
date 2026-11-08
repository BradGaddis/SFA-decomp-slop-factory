#include "types.h"

void fn_8007C2C8(u32, f32, f32);

void fn_8007CDC4(u32, f32 *);                         /* extern */
extern f32 lbl_80385B00;
extern const f32 lbl_803881EC;
extern const f32 lbl_80388214;
extern const f32 lbl_80388218;
extern const f32 lbl_8038821C;

u32 fn_8007AE78(u32 arg0) {
    s32 spCC;
    s32 spC8;
    f32 sp[3];
    f32 temp_f1;
    f32 g;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r3;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x260);
    temp_f31 = lbl_80385B00 * lbl_80385B00;
    if (temp_f1 <= lbl_803881EC) {
        fn_8007C2C8(arg0, temp_f1, lbl_80385B00);
        return;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x100) == 0U) {
        fn_8007C2C8(arg0, temp_f1, lbl_80385B00);
        return;
    }
    sp[0] = lbl_803881EC;
    sp[1] = lbl_803881EC;
    sp[2] = lbl_803881EC;
    fn_8007CDC4(arg0, sp);
    M2C_FIELD(arg0, s8 *, 0x218) = 0;
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_8038821C * temp_f31) + M2C_FIELD(arg0, f32 *, 0x14C));
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (M2C_FIELD(arg0, f32 *, 0x13C) + M2C_FIELD(arg0, f32 *, 0x148));
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) + M2C_FIELD(arg0, f32 *, 0x14C));
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) + M2C_FIELD(arg0, f32 *, 0x150));
    temp_r3 = M2C_FIELD(arg0, s16 *, 0x156);
    g = lbl_80385B00;
    temp_f3 = g * g;
    M2C_FIELD(arg0, s16 *, 0x1E0) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E2) = temp_r3;
    temp_f1_2 = lbl_80388214 * temp_f3;
    M2C_FIELD(arg0, s16 *, 0x1E4) = 0;
    M2C_FIELD(arg0, s16 *, 0x15C) = (s16) (lbl_80388218 * (temp_f3 * (f32) (s16) (temp_r3 - M2C_FIELD(arg0, s16 *, 0x156))));
    M2C_FIELD(arg0, s16 *, 0x15A) = (s16) (lbl_80388218 * (temp_f3 * (f32) (s16) -M2C_FIELD(arg0, s16 *, 0x154)));
    M2C_FIELD(arg0, s16 *, 0x15E) = (s16) (lbl_80388218 * (temp_f3 * (f32) (s16) -M2C_FIELD(arg0, s16 *, 0x158)));
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x15A);
    M2C_FIELD(arg0, s16 *, 0x15A) = (s16) -(((f32) temp_r0 * temp_f1_2) - (f32) temp_r0);
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x15C);
    temp_f4 = lbl_80388218 * g;
    M2C_FIELD(arg0, s16 *, 0x15C) = (s16) -(((f32) temp_r0_2 * temp_f1_2) - (f32) temp_r0_2);
    temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x15E);
    spC8 = 0x43300000;
    M2C_FIELD(arg0, s16 *, 0x15E) = (s16) -(((f32) temp_r0_3 * temp_f1_2) - (f32) temp_r0_3);
    M2C_FIELD(arg0, s16 *, 0x154) = (s16) (M2C_FIELD(arg0, s16 *, 0x154) + M2C_FIELD(arg0, s16 *, 0x15A));
    M2C_FIELD(arg0, s16 *, 0x156) = (s16) (M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x15C));
    M2C_FIELD(arg0, s16 *, 0x158) = (s16) (M2C_FIELD(arg0, s16 *, 0x158) + M2C_FIELD(arg0, s16 *, 0x15E));
    temp_r0_4 = M2C_FIELD(arg0, s16 *, 0x1E6);
    M2C_FIELD(arg0, s16 *, 0x1E6) = (s16) -(((f32) temp_r0_4 * temp_f4) - (f32) temp_r0_4);
    temp_r0_5 = M2C_FIELD(arg0, s16 *, 0x1E8);
    M2C_FIELD(arg0, s16 *, 0x1E8) = (s16) -(((f32) temp_r0_5 * temp_f4) - (f32) temp_r0_5);
    temp_r0_6 = M2C_FIELD(arg0, s16 *, 0x1EA);
    spCC = temp_r0_6 ^ 0x80000000;
    M2C_FIELD(arg0, s16 *, 0x1EA) = (s16) -(((f32) temp_r0_6 * temp_f4) - (f32) temp_r0_6);
    fn_8007DCC8(arg0);
    return fn_800139B8(arg0 + 0x274, arg0 + 0x154, 4U, arg0 + 0x13C);
}
