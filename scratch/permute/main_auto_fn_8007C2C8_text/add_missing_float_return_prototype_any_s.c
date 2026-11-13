#include "types.h"

extern const f32 lbl_80385B00;
extern const f32 lbl_803881EC;
extern volatile f32 lbl_80388214;
extern f32 lbl_80388218;
extern const f32 lbl_8038821C;

void fn_8007C2C8(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    s32 sp10C;
    s32 sp108;
    M2C_UNK sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    M2C_UNK sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r0_7;
    s16 temp_r29;
    s16 var_r30;
    s16 var_r4;
    u8 temp_r0;
    u8 temp_r0_8;

    u8 *sp2C;
    u8 *sp28;
    u8 *sp30;
    u8 *sp3C;
    u8 *sp34;
    u8 *sp38;
    temp_f30 = lbl_80385B00 * lbl_80385B00;
    fn_8007CDC4((s32) arg0, arg0 + 0x160);
    M2C_FIELD(arg0, s8 *, 0x218) = 0;
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_8038821C * temp_f30) + M2C_FIELD(arg0, f32 *, 0x14C));
    if ((s32) M2C_FIELD(arg0, u8 *, 0x1FE) == 0x14) {
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x14C);
        M2C_FIELD(arg0, f32 *, 0x14C) = (f32) -((lbl_80388214 * temp_f1 * temp_f30) - temp_f1);
    }
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (M2C_FIELD(arg0, f32 *, 0x13C) + M2C_FIELD(arg0, f32 *, 0x148));
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) + M2C_FIELD(arg0, f32 *, 0x14C));
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) + M2C_FIELD(arg0, f32 *, 0x150));
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x1FE);
    if (((s8) temp_r0 >= 0x13) && ((s8) temp_r0 <= 0x14) && ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0)) {
        temp_r29 = M2C_FIELD(arg0, s16 *, 0x156);
        temp_f31 = fn_8015F068((s32) temp_r29);
        temp_f1_2 = fn_8015EFD0((s32) temp_r29);
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x174);
        temp_f5 = M2C_FIELD(arg0, f32 *, 0x17C);
        temp_f3 = temp_f0 * temp_f1_2;
  var_r30 = fn_8015F1BC((temp_f5 * temp_f1_2) + (temp_f0 * temp_f31), temp_f30_2, temp_f3);
         temp_f30_2 = M2C_FIELD(arg0, f32 *, 0x178);
        /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r4 = fn_8015F1BC(-((-temp_f5 * temp_f31) + temp_f3), temp_f30_2, ((s32)0));
    } else {
        var_r30 = 0;
        var_r4 = 0;
    }
    temp_f4 = lbl_80385B00 * lbl_80385B00;
    M2C_FIELD(arg0, s16 *, 0x1E0) = var_r30;
    M2C_FIELD(arg0, s16 *, 0x1E2) = M2C_FIELD(arg0, s16 *, 0x156);
    temp_f1_3 = lbl_80388214 * temp_f4;
    M2C_FIELD(arg0, s16 *, 0x1E4) = var_r4;
    M2C_FIELD(arg0, s16 *, 0x15C) = (s16) (lbl_80388218 * (temp_f4 * (f32) (s16) (M2C_FIELD(arg0, s16 *, 0x156) - M2C_FIELD(arg0, s16 *, 0x156))));
    M2C_FIELD(arg0, s16 *, 0x15A) = (s16) (lbl_80388218 * (temp_f4 * (f32) (s16) (var_r30 - M2C_FIELD(arg0, s16 *, 0x154))));
    M2C_FIELD(arg0, s16 *, 0x15E) = (s16) (lbl_80388218 * (temp_f4 * (f32) (s16) (var_r4 - M2C_FIELD(arg0, s16 *, 0x158))));
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x15A);
    M2C_FIELD(arg0, s16 *, 0x15A) = (s16) -(((f32) temp_r0_2 * temp_f1_3) - (f32) temp_r0_2);
    temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x15C);
    M2C_FIELD(arg0, s16 *, 0x15C) = (s16) -(((f32) temp_r0_3 * temp_f1_3) - (f32) temp_r0_3);
    temp_r0_4 = M2C_FIELD(arg0, s16 *, 0x15E);
    temp_f4_2 = lbl_80388218 * lbl_80385B00;
    temp_f3_2 = (f32) temp_r0_4;
    sp108 = 0x43300000;
    M2C_FIELD(arg0, s16 *, 0x15E) = (s16) -((temp_f3_2 * temp_f1_3) - (f32) temp_r0_4);
    M2C_FIELD(arg0, s16 *, 0x154) = (s16) (M2C_FIELD(arg0, s16 *, 0x154) + M2C_FIELD(arg0, s16 *, 0x15A));
    M2C_FIELD(arg0, s16 *, 0x156) = (s16) (M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x15C));
    M2C_FIELD(arg0, s16 *, 0x158) = (s16) (M2C_FIELD(arg0, s16 *, 0x158) + M2C_FIELD(arg0, s16 *, 0x15E));
    temp_r0_5 = M2C_FIELD(arg0, s16 *, 0x1E6);
    M2C_FIELD(arg0, s16 *, 0x1E6) = (s16) -(((f32) temp_r0_5 * temp_f4_2) - (f32) temp_r0_5);
    temp_r0_6 = M2C_FIELD(arg0, s16 *, 0x1E8);
    M2C_FIELD(arg0, s16 *, 0x1E8) = (s16) -(((f32) temp_r0_6 * temp_f4_2) - (f32) temp_r0_6);
    temp_r0_7 = M2C_FIELD(arg0, s16 *, 0x1EA);
    sp10C = temp_r0_7 ^ 0x80000000;
    temp_f2 = (f32) temp_r0_7;
    M2C_FIELD(arg0, s16 *, 0x1EA) = (s16) -((temp_f2 * temp_f4_2) - (f32) temp_r0_7);
    temp_r0_8 = M2C_FIELD(arg0, u8 *, 0x1FE);
    if (((s8) temp_r0_8 >= 0x13) && ((s8) temp_r0_8 <= 0x14)) {
        fn_80013454(M2C_BITWISE(f32, fn_80013454(M2C_BITWISE(f32, fn_80013454((f32) M2C_BITWISE(f64, sp108), temp_f2, temp_f3_2, temp_f4_2, lbl_80388218, ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        if (M2C_BITWISE(f32, fn_80061EE4(lbl_80388218, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) > lbl_803881EC) {
            temp_f3_3 = (u32) sp38 - sp18;
            temp_f4_3 = (u32) sp34 - sp14;
            temp_f2_2 = (u32) sp3C - sp1C;
            sp14 = temp_f4_3;
            sp18 = temp_f3_3;
            temp_f3_4 = (temp_f2_2 * (u32) sp30) + ((temp_f4_3 * (u32) sp28) + (temp_f3_3 * (u32) sp2C));
            sp1C = temp_f2_2;
            M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (((u32) sp28 * temp_f3_4) + M2C_FIELD(arg0, f32 *, 0x13C));
            M2C_FIELD(arg0, f32 *, 0x140) = (f32) (((u32) sp2C * temp_f3_4) + M2C_FIELD(arg0, f32 *, 0x140));
            M2C_FIELD(arg0, f32 *, 0x144) = (f32) (((u32) sp30 * temp_f3_4) + M2C_FIELD(arg0, f32 *, 0x144));
        }
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0x1FE) != 0x14) {
        fn_8007DCC8(arg0);
    }
    fn_800139B8(arg0 + 0x274, arg0 + 0x154, 4, arg0 + 0x13C);
}
