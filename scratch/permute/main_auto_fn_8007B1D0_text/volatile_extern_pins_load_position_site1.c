#include "types.h"

extern f32 lbl_80385B00;
extern const f32 lbl_803881EC;
extern const f32 lbl_80388214;
extern const f32 lbl_80388218;
extern volatile $f32 $lbl_8038821C;

void fn_8007B1D0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    s32 spBC;
    s32 spB8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r0_7;
    s32 temp_r0;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x260);
    temp_f6 = lbl_80385B00 * lbl_80385B00;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f1 == lbl_803881EC) {
        fn_8007C2C8(arg0, temp_f1, lbl_80385B00, farg2, farg3);
        return;
    }
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x160);
    temp_f5 = lbl_80388214 * temp_f6;
    M2C_FIELD(arg0, f32 *, 0x160) = (f32) -((temp_f1_2 * temp_f5) - temp_f1_2);
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x164);
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) -((temp_f1_3 * temp_f5) - temp_f1_3);
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x168);
    M2C_FIELD(arg0, f32 *, 0x168) = (f32) -((temp_f1_4 * temp_f5) - temp_f1_4);
    M2C_FIELD(arg0, s8 *, 0x218) = 0;
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_8038821C * temp_f6) + M2C_FIELD(arg0, f32 *, 0x14C));
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (M2C_FIELD(arg0, f32 *, 0x13C) + M2C_FIELD(arg0, f32 *, 0x148));
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) + M2C_FIELD(arg0, f32 *, 0x14C));
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) + M2C_FIELD(arg0, f32 *, 0x150));
    temp_r0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), s32 *, 0x94);
    temp_f5_2 = lbl_80385B00 * lbl_80385B00;
    M2C_FIELD(arg0, s16 *, 0x1E0) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E2) = (s16) temp_r0;
    temp_f1_5 = lbl_80388214 * temp_f5_2;
    M2C_FIELD(arg0, s16 *, 0x1E4) = 0;
    M2C_FIELD(arg0, s16 *, 0x15C) = (s16) (lbl_80388218 * (temp_f5_2 * (f32) (s16) ((s16) temp_r0 - M2C_FIELD(arg0, s16 *, 0x156))));
    M2C_FIELD(arg0, s16 *, 0x15A) = (s16) (lbl_80388218 * (temp_f5_2 * (f32) (s16) -M2C_FIELD(arg0, s16 *, 0x154)));
    M2C_FIELD(arg0, s16 *, 0x15E) = (s16) (lbl_80388218 * (temp_f5_2 * (f32) (s16) -M2C_FIELD(arg0, s16 *, 0x158)));
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x15A);
    M2C_FIELD(arg0, s16 *, 0x15A) = (s16) -(((f32) temp_r0_2 * temp_f1_5) - (f32) temp_r0_2);
    temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x15C);
    temp_f4 = lbl_80388218 * lbl_80385B00;
    M2C_FIELD(arg0, s16 *, 0x15C) = (s16) -(((f32) temp_r0_3 * temp_f1_5) - (f32) temp_r0_3);
    temp_r0_4 = M2C_FIELD(arg0, s16 *, 0x15E);
    spB8 = 0x43300000;
    M2C_FIELD(arg0, s16 *, 0x15E) = (s16) -(((f32) temp_r0_4 * temp_f1_5) - (f32) temp_r0_4);
    M2C_FIELD(arg0, s16 *, 0x154) = (s16) (M2C_FIELD(arg0, s16 *, 0x154) + M2C_FIELD(arg0, s16 *, 0x15A));
    M2C_FIELD(arg0, s16 *, 0x156) = (s16) (M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x15C));
    M2C_FIELD(arg0, s16 *, 0x158) = (s16) (M2C_FIELD(arg0, s16 *, 0x158) + M2C_FIELD(arg0, s16 *, 0x15E));
    temp_r0_5 = M2C_FIELD(arg0, s16 *, 0x1E6);
    M2C_FIELD(arg0, s16 *, 0x1E6) = (s16) -(((f32) temp_r0_5 * temp_f4) - (f32) temp_r0_5);
    temp_r0_6 = M2C_FIELD(arg0, s16 *, 0x1E8);
    M2C_FIELD(arg0, s16 *, 0x1E8) = (s16) -(((f32) temp_r0_6 * temp_f4) - (f32) temp_r0_6);
    temp_r0_7 = M2C_FIELD(arg0, s16 *, 0x1EA);
    spBC = temp_r0_7 ^ 0x80000000;
    M2C_FIELD(arg0, s16 *, 0x1EA) = (s16) -(((f32) temp_r0_7 * temp_f4) - (f32) temp_r0_7);
    fn_800139B8(arg0 + 0x274, arg0 + 0x154, 4, arg0 + 0x13C);
}
