#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AF8;
extern f32 lbl_80385B00;
extern f32 lbl_80385FB4;
extern f32 lbl_80388970;
extern f32 lbl_80388988;
extern f32 lbl_8038898C;
extern f32 lbl_80388990;
extern f32 lbl_80388994;
extern const f32 lbl_80388998;
extern const f32 lbl_8038899C;
extern const f32 lbl_803889A0;
extern f32 lbl_803889A4;
extern f32 lbl_803889A8;
extern f32 lbl_803889AC;
extern const f32 lbl_803889B0;
extern const f32 lbl_803889B4;
extern const f32 lbl_803889B8;
extern const f32 lbl_803889BC;

extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
u32 fn_8009D228(u32 arg0, u32 arg1, f32 farg0) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f64 temp_f3;
    s32 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r30;
    s16 temp_r4;
    s32 temp_r4_2;
    s32 var_r3;

    temp_f30 = lbl_80385B00 * lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0x12C) = (f32) ((M2C_FIELD(arg0, f32 *, 0x120) * fn_8015F068((s32) M2C_FIELD(arg0, s32 *, 0x140) >> 1)) + M2C_FIELD(arg0, f32 *, 0x114));
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) ((M2C_FIELD(arg0, f32 *, 0x124) * fn_8015F068((s32) (lbl_80388988 * (f32) M2C_FIELD(arg0, s32 *, 0x148)))) + M2C_FIELD(arg0, f32 *, 0x118));
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) ((M2C_FIELD(arg0, f32 *, 0x128) * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x140) >> 2)) + M2C_FIELD(arg0, f32 *, 0x11C));
    temp_f2 = lbl_8038898C * lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) ((M2C_FIELD(arg0, f32 *, 0xFC) * temp_f2) + M2C_FIELD(arg0, f32 *, 0xCC));
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) ((M2C_FIELD(arg0, f32 *, 0x100) * temp_f2) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) ((M2C_FIELD(arg0, f32 *, 0x104) * temp_f2) + M2C_FIELD(arg0, f32 *, 0xD4));
    temp_f31 = M2C_FIELD(arg0, f32 *, 0x130) - M2C_FIELD(arg0, f32 *, 0xC4);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x13C);
    temp_f31_2 = (lbl_80388970 * (M2C_FIELD(arg0, f32 *, 0x124) * (f32) (fn_80015AFC(0) - 0x80)) * lbl_80388990) + temp_f31;
    if (temp_r0 == 2) {
        goto block_15;
    }
    if (temp_r0 >= 2) {
        goto block_5;
    }
    if (temp_r0 == 0) {
        goto block_7;
    }
    if (temp_r0 >= 0) {
        goto block_9;
    }
    goto block_19;
block_5:
    if (temp_r0 >= 4) {
        goto block_19;
    }
    goto block_17;
block_7:
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) -((lbl_80388994 * temp_f30) - M2C_FIELD(arg0, f32 *, 0xD0));
    if (!(temp_f31_2 > (lbl_80388998 * M2C_FIELD(arg0, f32 *, 0x124)))) {
        goto block_19;
    }
    M2C_FIELD(arg0, s16 *, 0x13C) = 1;
    goto block_19;
block_9:
    if ((u32) (M2C_FIELD(arg0, s16 *, 0x13E) & 0xC000) != -0x4000U) {
        goto block_11;
    }
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) ((lbl_8038899C * temp_f30) + M2C_FIELD(arg0, f32 *, 0xD0));
block_11:
    if (!(temp_f31_2 < (lbl_80388998 * -M2C_FIELD(arg0, f32 *, 0x124)))) {
        goto block_19;
    }
    if (M2C_FIELD(arg0, s16 *, 0x13E) & 0x8000) {
        goto block_14;
    }
    M2C_FIELD(arg0, s16 *, 0x13C) = 3;
    goto block_19;
block_14:
    M2C_FIELD(arg0, s16 *, 0x13C) = 2;
    goto block_19;
block_15:
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) -((lbl_80388994 * temp_f30) - M2C_FIELD(arg0, f32 *, 0xD0));
    if (M2C_FIELD(arg0, s16 *, 0x13E) & 0x8000) {
        goto block_19;
    }
    M2C_FIELD(arg0, s16 *, 0x13C) = 3;
    goto block_19;
block_17:
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) -((lbl_80388994 * temp_f30) - M2C_FIELD(arg0, f32 *, 0xD0));
    if (!(M2C_FIELD(arg0, s16 *, 0x13E) & 0x8000)) {
        goto block_19;
    }
    M2C_FIELD(arg0, s16 *, 0x13C) = 0;
block_19:
  temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x134) - M2C_FIELD(arg0, f32 *, 0xC8);
   temp_f1 = M2C_FIELD(arg0, f32 *, 0x12C) - M2C_FIELD(arg0, f32 *, 0xC0);
    temp_f3 = fabs(temp_f1);
    temp_f30_2 = M2C_FIELD(arg0, f32 *, 0x130) - M2C_FIELD(arg0, f32 *, 0xC4);
    temp_f31_3 = (f32) (temp_f3 + fabs(temp_f2_2));
    temp_r30 = fn_8015F1BC(temp_f1, temp_f2_2, (f32) temp_f3);
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) ((lbl_803889A4 * (f32) (s16) (fn_8015F1BC(-temp_f30_2, temp_f31_3, M2C_ERROR(/* Read from unset register $f3 */)) - M2C_FIELD(arg0, s16 *, 0xD8))) + (f32) M2C_FIELD(arg0, s16 *, 0xDE));
    temp_f2_3 = (f32) (s16) ((s32) (lbl_80385AF8 * ((f32) -(M2C_FIELD(arg0, s16 *, 0xE0) * 0x10) / lbl_803889A0)) - M2C_FIELD(arg0, s16 *, 0xDC));
    M2C_FIELD(arg0, s16 *, 0xE0) = (s16) ((lbl_803889A8 * (f32) (s16) (temp_r30 - M2C_FIELD(arg0, s16 *, 0xDA))) + (f32) M2C_FIELD(arg0, s16 *, 0xE0));
    M2C_FIELD(arg0, s16 *, 0xE2) = (s16) ((temp_f2_3 * lbl_803889AC) + (f32) M2C_FIELD(arg0, s16 *, 0xE2));
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0xCC);
    M2C_FIELD(arg0, f32 *, 0xCC) = (f32) -((lbl_80388970 * temp_f3_2 * lbl_80385B00) - temp_f3_2);
    temp_f4 = M2C_FIELD(arg0, f32 *, 0xD0);
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) -((lbl_80388998 * temp_f4 * lbl_80385B00) - temp_f4);
    temp_f4_2 = M2C_FIELD(arg0, f32 *, 0xD4);
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) -((lbl_80388970 * temp_f4_2 * lbl_80385B00) - temp_f4_2);
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0xDE);
    temp_f3_3 = lbl_803889B0 * lbl_80385B00;
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (((f32) temp_r0_2 * temp_f3_3) + (f32) temp_r0_2);
    temp_r0_3 = M2C_FIELD(arg0, s16 *, 0xE0);
    M2C_FIELD(arg0, s16 *, 0xE0) = (s16) (((f32) temp_r0_3 * temp_f3_3) + (f32) temp_r0_3);
    temp_r0_4 = M2C_FIELD(arg0, s16 *, 0xE2);
    M2C_FIELD(arg0, s16 *, 0xE2) = (s16) (((f32) temp_r0_4 * temp_f3_3) + (f32) temp_r0_4);
    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) (M2C_FIELD(arg0, f32 *, 0xC0) + M2C_FIELD(arg0, f32 *, 0xCC));
    M2C_FIELD(arg0, f32 *, 0xC4) = (f32) (M2C_FIELD(arg0, f32 *, 0xC4) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0xC8) = (f32) (M2C_FIELD(arg0, f32 *, 0xC8) + M2C_FIELD(arg0, f32 *, 0xD4));
    M2C_FIELD(arg0, s16 *, 0xD8) = (s16) (M2C_FIELD(arg0, s16 *, 0xD8) + M2C_FIELD(arg0, s16 *, 0xDE));
    M2C_FIELD(arg0, s16 *, 0xDA) = (s16) (M2C_FIELD(arg0, s16 *, 0xDA) + M2C_FIELD(arg0, s16 *, 0xE0));
    M2C_FIELD(arg0, s16 *, 0xDC) = (s16) (M2C_FIELD(arg0, s16 *, 0xDC) + M2C_FIELD(arg0, s16 *, 0xE2));
    fn_800139B8(arg0 + 0xE4, arg0 + 0xD8, 4, arg0 + 0xC0);
    if (M2C_FIELD(arg0, s16 *, 0x13C) == 0) {
        goto block_23;
    }
    temp_r4 = M2C_FIELD(arg0, s16 *, 0x13E);
    if ((u32) (temp_r4 & 0xC000) != -0x4000U) {
        goto block_22;
    }
    M2C_FIELD(arg0, s16 *, 0x13E) = (s16) ((lbl_803889B4 * lbl_80385B00) + (f32) temp_r4);
    goto block_23;
block_22:
    M2C_FIELD(arg0, s16 *, 0x13E) = (s16) ((lbl_803889B8 * lbl_80385B00) + (f32) temp_r4);
block_23:
    temp_r4_2 = (s32) ((f32) M2C_FIELD(arg0, s16 *, 0x13A) * lbl_80385B00);
    M2C_FIELD(arg0, s32 *, 0x144) = (s32) (M2C_FIELD(arg0, s32 *, 0x144) - temp_r4_2);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x144) > 0) {
        goto block_25;
    }
    M2C_FIELD(arg0, s32 *, 0x144) = 0;
block_25:
    var_r3 = M2C_FIELD(arg0, s32 *, 0x148);
    M2C_FIELD(arg0, s32 *, 0x148) = (s32) (var_r3 + temp_r4_2);
    M2C_FIELD(arg0, s32 *, 0x140) = (s32) ((lbl_803889BC * lbl_80385B00) + (f32) M2C_FIELD(arg0, s32 *, 0x140));
    if (!(lbl_80385FB4 > M2C_FIELD(arg0, f32 *, 0x14C))) {
        goto block_27;
    }
    /* add `extern f32 fn_8003CFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_27:
    return (u32) var_r3;
}
