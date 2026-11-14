#include "types.h"

extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern const f32 lbl_803889D8;
extern f32 lbl_803889E0;
extern const f32 lbl_80388A0C;
extern f32 lbl_80388A18;
extern const f32 lbl_80388A1C;
extern f32 lbl_80388A20;
extern const f32 lbl_80388A24;
extern const f32 lbl_80388A28;
extern const f32 lbl_80388A2C;
extern f32 lbl_80388A30;
extern f32 lbl_80388A34;
extern const f32 lbl_80388A38;

u32 fn_8009E378(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f5;
    f64 temp_f3;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r3;
    s32 var_r3;

    temp_f31 = lbl_80385B00 * lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0x12C) = (f32) ((M2C_FIELD(arg0, f32 *, 0x120) * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x140) >> 1)) + M2C_FIELD(arg0, f32 *, 0x114));
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) ((M2C_FIELD(arg0, f32 *, 0x124) * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x148) * 2)) + M2C_FIELD(arg0, f32 *, 0x118));
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) ((M2C_FIELD(arg0, f32 *, 0x128) * fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x140))) + M2C_FIELD(arg0, f32 *, 0x11C));
    if (M2C_FIELD(arg0, s16 *, 0x13C) & 0x8000) {
        goto block_4;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0xC4) < M2C_FIELD(arg0, f32 *, 0x130))) {
        goto block_3;
    }
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) ((lbl_80388A18 * temp_f31) + M2C_FIELD(arg0, f32 *, 0xD0));
block_3:
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) ((M2C_FIELD(arg0, f32 *, 0xFC) * lbl_803889D8) + M2C_FIELD(arg0, f32 *, 0xCC));
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) ((M2C_FIELD(arg0, f32 *, 0x100) * lbl_803889D8) + M2C_FIELD(arg0, f32 *, 0xD0));
    if (M2C_FIELD(arg0, f32 *, 0xD0)) M2C_FIELD(arg0, f32 *, 0xD4) = (f32) ((M2C_FIELD(arg0, f32 *, 0x104) * lbl_803889D8) + M2C_FIELD(arg0, f32 *, 0xD4));
    goto block_5;
block_4:
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) -((lbl_803889E0 * temp_f31) - M2C_FIELD(arg0, f32 *, 0xD0));
block_5:
  temp_f2 = M2C_FIELD(arg0, f32 *, 0x134) - M2C_FIELD(arg0, f32 *, 0xC8);
     temp_f1 = M2C_FIELD(arg0, f32 *, 0x12C) - M2C_FIELD(arg0, f32 *, 0xC0);
    temp_f3 = fabs(temp_f1);
    temp_f29 = M2C_FIELD(arg0, f32 *, 0x130) - M2C_FIELD(arg0, f32 *, 0xC4);
  temp_f30 = (f32) fn_8015F1BC(temp_f1, temp_f2, (f32) temp_f3);
     temp_f28 = (f32) (temp_f3 + fabs(temp_f2));
    temp_f3_2 = (lbl_80388A1C * fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x148) * 2)) + temp_f30;
    temp_f5 = lbl_80388A24 * temp_f31;
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (((f32) (s16) ((s16) (fn_8015F1BC(-temp_f29, lbl_80388A20 * temp_f28, temp_f3_2) - 0xA00) - M2C_FIELD(arg0, s16 *, 0xD8)) * temp_f5) + (f32) M2C_FIELD(arg0, s16 *, 0xDE));
    M2C_FIELD(arg0, s16 *, 0xE0) = (s16) (((f32) (s16) ((s32) temp_f3_2 - M2C_FIELD(arg0, s16 *, 0xDA)) * temp_f5) + (f32) M2C_FIELD(arg0, s16 *, 0xE0));
    M2C_FIELD(arg0, s16 *, 0xE2) = (s16) (((f32) (s16) -M2C_FIELD(arg0, s16 *, 0xDC) * temp_f5) + (f32) M2C_FIELD(arg0, s16 *, 0xE2));
    temp_f3_3 = M2C_FIELD(arg0, f32 *, 0xCC);
    temp_f4 = lbl_80388A28 * lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) ((temp_f3_3 * temp_f4) + temp_f3_3);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0xD0);
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) ((temp_f1_2 * temp_f4) + temp_f1_2);
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0xD4);
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) ((temp_f1_3 * temp_f4) + temp_f1_3);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0xDE);
    temp_f3_4 = lbl_80388A28 * lbl_80385B00;
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (((f32) temp_r0 * temp_f3_4) + (f32) temp_r0);
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0xE0);
    M2C_FIELD(arg0, s16 *, 0xE0) = (s16) (((f32) temp_r0_2 * temp_f3_4) + (f32) temp_r0_2);
    temp_r0_3 = M2C_FIELD(arg0, s16 *, 0xE2);
    M2C_FIELD(arg0, s16 *, 0xE2) = (s16) (((f32) temp_r0_3 * temp_f3_4) + (f32) temp_r0_3);
    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) (M2C_FIELD(arg0, f32 *, 0xC0) + M2C_FIELD(arg0, f32 *, 0xCC));
    M2C_FIELD(arg0, f32 *, 0xC4) = (f32) (M2C_FIELD(arg0, f32 *, 0xC4) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0xC8) = (f32) (M2C_FIELD(arg0, f32 *, 0xC8) + M2C_FIELD(arg0, f32 *, 0xD4));
    M2C_FIELD(arg0, s16 *, 0xD8) = (s16) (M2C_FIELD(arg0, s16 *, 0xD8) + M2C_FIELD(arg0, s16 *, 0xDE));
    M2C_FIELD(arg0, s16 *, 0xDA) = (s16) (M2C_FIELD(arg0, s16 *, 0xDA) + M2C_FIELD(arg0, s16 *, 0xE0));
    M2C_FIELD(arg0, s16 *, 0xDC) = (s16) (M2C_FIELD(arg0, s16 *, 0xDC) + M2C_FIELD(arg0, s16 *, 0xE2));
    fn_800139B8(arg0 + 0xE4, arg0 + 0xD8, 4, arg0 + 0xC0);
    M2C_FIELD(arg0, s16 *, 0x13E) = (s16) ((lbl_80388A30 * fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x13C))) + lbl_80388A2C);
    temp_r3 = M2C_FIELD(arg0, s16 *, 0x13C);
    if (!(temp_r3 & 0x8000)) {
        goto block_7;
    }
    M2C_FIELD(arg0, s16 *, 0x13C) = (s16) ((lbl_80388A34 * lbl_80385B00) + (f32) temp_r3);
    goto block_8;
block_7:
    M2C_FIELD(arg0, s16 *, 0x13C) = (s16) ((lbl_80388A38 * lbl_80385B00) + (f32) temp_r3);
block_8:
    M2C_FIELD(arg0, s32 *, 0x144) = (s32) (M2C_FIELD(arg0, s32 *, 0x144) - lbl_80385AFC);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x144) > 0) {
        goto block_10;
    }
    M2C_FIELD(arg0, s32 *, 0x144) = 0;
block_10:
    var_r3 = M2C_FIELD(arg0, s32 *, 0x148);
    M2C_FIELD(arg0, s32 *, 0x148) = (s32) (var_r3 + lbl_80385AFC);
    if (M2C_FIELD(arg0, s32 *, 0x148) & 0x8000) {
        goto block_12;
    }
    var_r3 = M2C_FIELD(arg0, s32 *, 0x140);
    M2C_FIELD(arg0, s32 *, 0x140) = (s32) ((lbl_80388A0C * lbl_80385B00) + (f32) var_r3);
block_12:
    return (u32) var_r3;
}
