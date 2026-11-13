#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802CEC80;
extern s32 lbl_80385AE8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80385DE8;
extern f32 lbl_80385F84;
extern const f32 lbl_80388698;
extern const f32 lbl_8038869C;
extern const f32 lbl_803886A0;
extern f32 lbl_803886A4;
extern f32 lbl_803886A8;
extern const f32 lbl_803886AC;
extern const f32 lbl_803886B0;
extern const f32 lbl_803886C0;
extern const f32 lbl_803886C4;
extern f32 lbl_803886C8;
extern f32 lbl_803886CC;
extern f32 lbl_803886D0;
extern const f32 lbl_803886D4;
extern const f32 lbl_803886D8;

    extern M2C_UNK __m2c_bw1;
u32 fn_80096474(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 __m2c_bw1;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    s32 sp8;
    M2C_UNK *var_r30;
    M2C_UNK *var_r3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f8;
    f32 temp_f9;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s32 var_r31;

    u8 *sp2C;
    u8 *sp28;
    u8 *sp20;
    u8 *sp3C;
    u8 *sp30;
    u8 *sp24;
    u8 *sp34;
    u8 *sp38;
    lbl_80385F84 = lbl_80385B00 * lbl_80385B00;
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 2) {
        goto block_2;
    }
    goto block_6;
block_2:
    fn_80106DBC(&sp8, &spC);
    temp_f1 = spC + (f32) sp8;
    spC = temp_f1;
    if (!(temp_f1 > lbl_80388698)) {
        goto block_6;
    }
    if (!(temp_f1 < lbl_8038869C)) {
        goto block_6;
    }
    if (!(lbl_80385AE8 & 1)) {
        goto block_6;
    }
    sp10 = lbl_803886A0 * (f32) (fn_80015AFC(2) - 0x80) * lbl_803886A4;
    sp14 = lbl_803886A0 * (f32) fn_80015AFC(2) * lbl_803886A8;
    temp_f3 = (f32) fn_80015AFC(2);
    temp_f2 = lbl_803886B0 * temp_f3;
    sp18 = -((temp_f2 * lbl_803886A8) - lbl_803886AC);
    __m2c_bw1 = (fn_80013454(lbl_803886A8, temp_f2, temp_f3, ((s32)0), ((s32)0), ((s32)0)));
    fn_800969D0(0x13U, (u32) &sp10, ((s32)0), ((s32)0), (*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_6:
    var_r3 = &lbl_802CEC80;
    var_r31 = 0;
    var_r30 = &lbl_802CEC80;
loop_7:
    if ((s16) M2C_FIELD(var_r30, s16 *, 0x26) <= 0) {
        goto block_18;
    }
    temp_r0 = M2C_FIELD(var_r30, s16 *, 0x24);
    if (temp_r0 == 0x13) {
        goto block_14;
    }
    if (temp_r0 >= 0x13) {
        goto block_12;
    }
    if (temp_r0 == 0x10) {
        goto block_14;
    }
    goto block_15;
block_12:
    if (temp_r0 == 0x1A) {
        goto block_14;
    }
    goto block_15;
block_14:
    fn_8001295C((s32) &sp1C, (s32) (var_r30 + 0x18), 4);
    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) ((lbl_80385DE8 * lbl_80385F84) + M2C_FIELD(var_r30, f32 *, 0x10));
    temp_f2_2 = M2C_FIELD(var_r30, f32 *, 0x10);
    temp_f9 = M2C_FIELD(var_r30, f32 *, 0xC);
  temp_f29 = lbl_80385F84 * (lbl_803886C0 * ((temp_f27 * (u32) sp24) + ((temp_f9 * sp1C) + (temp_f2_2 * (u32) sp20))));
     temp_f27 = M2C_FIELD(var_r30, f32 *, 0x14);
    temp_f30 = lbl_80385F84 * (lbl_803886C4 * ((temp_f27 * (u32) sp30) + ((temp_f9 * (u32) sp28) + (temp_f2_2 * (u32) sp2C))));
    temp_f8 = lbl_80385F84 * (lbl_803886C8 * ((temp_f27 * (u32) sp3C) + ((temp_f9 * (u32) sp34) + (temp_f2_2 * (u32) sp38))));
    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) ((sp1C * temp_f29) + temp_f9);
    M2C_FIELD((u32) var_r30, f32 *, 0x10) = (f32) (((u32) sp20 * temp_f29) + M2C_FIELD(var_r30, f32 *, 0x10));
    M2C_FIELD((u32) var_r30, f32 *, 0x14) = (f32) (((u32) sp24 * temp_f29) + M2C_FIELD(var_r30, f32 *, 0x14));
    M2C_FIELD((u32) var_r30, f32 *, 0xC) = (f32) (((u32) sp28 * temp_f30) + M2C_FIELD(var_r30, f32 *, 0xC));
    M2C_FIELD((u32) var_r30, f32 *, 0x10) = (f32) (((u32) sp2C * temp_f30) + M2C_FIELD(var_r30, f32 *, 0x10));
    M2C_FIELD((u32) var_r30, f32 *, 0x14) = (f32) (((u32) sp30 * temp_f30) + M2C_FIELD(var_r30, f32 *, 0x14));
    M2C_FIELD((u32) var_r30, f32 *, 0xC) = (f32) (((u32) sp34 * temp_f8) + M2C_FIELD(var_r30, f32 *, 0xC));
    M2C_FIELD((u32) var_r30, f32 *, 0x10) = (f32) (((u32) sp38 * temp_f8) + M2C_FIELD(var_r30, f32 *, 0x10));
    M2C_FIELD((u32) var_r30, f32 *, 0x14) = (f32) (((u32) sp3C * temp_f8) + M2C_FIELD(var_r30, f32 *, 0x14));
    M2C_FIELD(var_r30, s16 *, 0x1E) = (s16) ((f32) M2C_FIELD(var_r30, s16 *, 0x1E) + ((lbl_803886CC * (lbl_803886D0 * temp_f29)) / lbl_803886D4));
    M2C_FIELD(var_r30, f32 *, 0) = (f32) (M2C_FIELD(var_r30, f32 *, 0) + M2C_FIELD(var_r30, f32 *, 0xC));
    M2C_FIELD(var_r30, f32 *, 4) = (f32) (M2C_FIELD(var_r30, f32 *, 4) + M2C_FIELD(var_r30, f32 *, 0x10));
    M2C_FIELD(var_r30, f32 *, 8) = (f32) (M2C_FIELD(var_r30, f32 *, 8) + M2C_FIELD(var_r30, f32 *, 0x14));
    M2C_FIELD(var_r30, s16 *, 0x18) = (s16) (M2C_FIELD(var_r30, s16 *, 0x18) + M2C_FIELD(var_r30, s16 *, 0x1E));
    M2C_FIELD(var_r30, s16 *, 0x1A) = (s16) (M2C_FIELD(var_r30, s16 *, 0x1A) + M2C_FIELD(var_r30, s16 *, 0x20));
    M2C_FIELD(var_r30, s16 *, 0x1C) = (s16) (M2C_FIELD(var_r30, s16 *, 0x1C) + M2C_FIELD(var_r30, s16 *, 0x22));
    goto block_16;
block_15:
    temp_f3_2 = lbl_803886D8 * lbl_80385F84;
    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) ((lbl_80385DE8 * lbl_80385F84) + M2C_FIELD(var_r30, f32 *, 0x10));
    temp_f0 = M2C_FIELD(var_r30, f32 *, 0xC);
    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) -((temp_f0 * temp_f3_2) - temp_f0);
    temp_f0_2 = M2C_FIELD(var_r30, f32 *, 0x10);
    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) -((temp_f0_2 * temp_f3_2) - temp_f0_2);
    temp_f0_3 = M2C_FIELD(var_r30, f32 *, 0x14);
    M2C_FIELD(var_r30, f32 *, 0x14) = (f32) -((temp_f0_3 * temp_f3_2) - temp_f0_3);
    temp_r0_2 = M2C_FIELD(var_r30, s16 *, 0x1E);
    M2C_FIELD(var_r30, s16 *, 0x1E) = (s16) -(((f32) temp_r0_2 * temp_f3_2) - (f32) temp_r0_2);
    temp_r0_3 = M2C_FIELD(var_r30, s16 *, 0x20);
    M2C_FIELD(var_r30, s16 *, 0x20) = (s16) -(((f32) temp_r0_3 * temp_f3_2) - (f32) temp_r0_3);
    temp_r0_4 = M2C_FIELD(var_r30, s16 *, 0x22);
    M2C_FIELD(var_r30, s16 *, 0x22) = (s16) -(((f32) temp_r0_4 * temp_f3_2) - (f32) temp_r0_4);
    M2C_FIELD(var_r30, f32 *, 0) = (f32) (M2C_FIELD(var_r30, f32 *, 0) + M2C_FIELD(var_r30, f32 *, 0xC));
    M2C_FIELD(var_r30, f32 *, 4) = (f32) (M2C_FIELD(var_r30, f32 *, 4) + M2C_FIELD(var_r30, f32 *, 0x10));
    M2C_FIELD(var_r30, f32 *, 8) = (f32) (M2C_FIELD(var_r30, f32 *, 8) + M2C_FIELD(var_r30, f32 *, 0x14));
    M2C_FIELD(var_r30, s16 *, 0x18) = (s16) (M2C_FIELD(var_r30, s16 *, 0x18) + M2C_FIELD(var_r30, s16 *, 0x1E));
    M2C_FIELD(var_r30, s16 *, 0x1A) = (s16) (M2C_FIELD(var_r30, s16 *, 0x1A) + M2C_FIELD(var_r30, s16 *, 0x20));
    M2C_FIELD(var_r30, s16 *, 0x1C) = (s16) (M2C_FIELD(var_r30, s16 *, 0x1C) + M2C_FIELD(var_r30, s16 *, 0x22));
block_16:
    var_r3 = (M2C_UNK *) (a = (s32) lbl_80385AFC;   /* once, before the first call that uses it */ >> 4);
    M2C_FIELD((u32) var_r30, s16 *, 0x26) = (s16) (M2C_FIELD((u32) var_r30, s16 *, 0x26) - (u32) var_r3);
    if (M2C_FIELD(var_r30, s16 *, 0x26) >= 0) {
        goto block_18;
    }
    M2C_FIELD(var_r30, s16 *, 0x26) = 0;
block_18:
    var_r31 += 1;
    var_r30 += 0x2C;
    if (var_r31 < 0x40) {
        goto loop_7;
    }
    return (u32) var_r3;
}
