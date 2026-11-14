#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80215650;
extern u32 lbl_80385694;
extern const f32 lbl_80389A14;
extern const f32 lbl_80389A18;
extern f32 lbl_80389A1C;
extern f32 lbl_80389A20;
extern const f32 lbl_80389A24;
extern const f32 lbl_80389A28;
extern const f32 lbl_80389A2C;
extern const f32 lbl_80389A30;
extern f32 lbl_80389A34;
extern f32 lbl_80389A38;
extern f32 lbl_80389A3C;
extern const f32 lbl_80389A40;

u32 fn_800F29EC(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    s32 sp44;
    u32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f0;
    f64 temp_f10;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r4;
    s32 temp_r6;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r25;
    s32 var_r26;
    s32 var_r30;
    s32 var_r8;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r9;
    void *temp_r3_2;
    void *temp_r9;

    f32 __m2c_bw1;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x1C) - lbl_80389A14;
    var_f0 = lbl_80389A18;
    var_r3_2 = M2C_FIELD(&lbl_80215650, u32 *, 0x38);
    sp8 = M2C_FIELD(&lbl_80215650, s32 *, 0);
    spC = M2C_FIELD(&lbl_80215650, s32 *, 4);
    sp10 = M2C_FIELD(&lbl_80215650, s32 *, 8);
    sp14 = M2C_FIELD(&lbl_80215650, s32 *, 0xC);
    sp18 = M2C_FIELD(&lbl_80215650, s32 *, 0x10);
    sp1C = M2C_FIELD(&lbl_80215650, s32 *, 0x14);
    sp20 = M2C_FIELD(&lbl_80215650, s32 *, 0x18);
    sp24 = M2C_FIELD(&lbl_80215650, s32 *, 0x1C);
    sp28 = M2C_FIELD(&lbl_80215650, s32 *, 0x20);
    sp2C = M2C_FIELD(&lbl_80215650, s32 *, 0x24);
    sp30 = M2C_FIELD(&lbl_80215650, s32 *, 0x28);
    sp34 = M2C_FIELD(&lbl_80215650, s32 *, 0x2C);
    sp38 = M2C_FIELD(&lbl_80215650, s32 *, 0x30);
    sp3C = M2C_FIELD(&lbl_80215650, s32 *, 0x34);
    sp40 = var_r3_2;
    sp44 = M2C_FIELD(&lbl_80215650, s32 *, 0x3C);
    if (!(temp_f1 < var_f0)) {
        goto block_2;
    }
    goto block_3;
block_2:
    var_f0 = lbl_80389A1C;
block_3:
    var_r30 = 0;
    temp_f29 = lbl_80389A20;
    var_r25 = 0;
    temp_f30 = lbl_80389A24;
    var_r26 = 0;
loop_4:
    temp_f28 = *(&sp8 + var_r30);
    __m2c_bw1 = (fn_801FF69C(var_r3_2, M2C_FIELD(arg0, f32 *, 0x14) / temp_f28));
    temp_f0 = fn_8015F068((s32) ((temp_f29 * -((temp_f28 * (f32) (*( f64 *)(void *)&__m2c_bw1)) - M2C_FIELD(arg0, f32 *, 0x14))) / temp_f28)) * temp_f30;
    var_r3_2 = M2C_FIELD(arg0, u32 *, 0x1BC);
    var_r26 += 3;
    var_r30 += 4;
    M2C_FIELD(var_r3_2 + var_r25, M2C_UNK *, 0) = temp_f0;
    var_r25 += 0x24;
    if (var_r26 < 0x12) {
        goto loop_4;
    }
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x1BC);
    var_r10 = 0;
    var_r8 = 0;
    M2C_FIELD(temp_r3, f32 *, 0xD8) = (f32) M2C_FIELD(temp_r3, f32 *, 0);
    var_ctr = 6;
loop_6:
    temp_r0 = var_r10 + 1;
    temp_r0_2 = var_r10 + 2;
    temp_r9 = (void *) (M2C_FIELD(arg0, u32 *, 0x1BC) + var_r8);
    temp_r6 = var_r8 + 8;
    temp_r4 = var_r8 + 0x14;
    temp_r0_3 = var_r8 + 0x20;
    temp_f2 = (f32) var_r10;
    var_r10 += 3;
    temp_f6 = M2C_FIELD(temp_r9, f32 *, 0);
    temp_f7 = M2C_FIELD(temp_r9, f32 *, 0x24) - temp_f6;
    M2C_FIELD(temp_r9, f32 *, 0xC) = (f32) ((lbl_80389A28 * temp_f7) + temp_f6);
    temp_r3_2 = (void *) (M2C_FIELD(arg0, u32 *, 0x1BC) + var_r8);
    var_r8 += 0x24;
    temp_f10 = fabs(temp_f7);
    M2C_FIELD(temp_r3_2, f32 *, 0x18) = (f32) ((lbl_80389A2C * temp_f7) + M2C_FIELD(temp_r3_2, f32 *, 0));
    *(M2C_FIELD(arg0, u8 ***, 0x1BC) + temp_r6) = (unsigned char *)(u32) ((temp_f2 - lbl_80389A30) / lbl_80389A34);
    temp_f2_2 = temp_f1 * var_f0 * (f32) temp_f10;
    *(M2C_FIELD(arg0, u8 ***, 0x1BC) + temp_r4) = (unsigned char *)(u32) ((((f32) temp_r0 - lbl_80389A30) / lbl_80389A34) + temp_f2_2);
    *(M2C_FIELD(arg0, u8 ***, 0x1BC) + temp_r0_3) = (unsigned char *)(u32) ((((f32) temp_r0_2 - lbl_80389A30) / lbl_80389A34) - temp_f2_2);
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_6;
    }
    M2C_FIELD(M2C_FIELD(arg0, u32 *, 0x1BC), f32 *, 0xE0) = (f32) lbl_80389A24;
    temp_r3_3 = M2C_FIELD(arg0, u32 *, 0x1BC);
    M2C_FIELD(temp_r3_3, f32 *, -0xC) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0xCC);
    M2C_FIELD(temp_r3_3, f32 *, -8) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0xD0);
    M2C_FIELD(temp_r3_3, f32 *, -4) = (f32) M2C_FIELD(temp_r3_3, f32 *, 0xD4);
    temp_r3_4 = M2C_FIELD(arg0, u32 *, 0x1BC);
    M2C_FIELD(temp_r3_4, f32 *, -4) = (f32) (M2C_FIELD(temp_r3_4, f32 *, -4) - lbl_80389A38);
    temp_r3_5 = M2C_FIELD(arg0, u32 *, 0x1BC);
    M2C_FIELD(temp_r3_5, f32 *, 0xE4) = (f32) M2C_FIELD(temp_r3_5, f32 *, 0xC);
    M2C_FIELD(temp_r3_5, f32 *, 0xE8) = (f32) M2C_FIELD(temp_r3_5, f32 *, 0x10);
    M2C_FIELD(temp_r3_5, f32 *, 0xEC) = (f32) M2C_FIELD(temp_r3_5, f32 *, 0x14);
    var_r3 = M2C_FIELD(arg0, u32 *, 0x1BC);
    M2C_FIELD(var_r3, f32 *, 0xEC) = (f32) (M2C_FIELD(var_r3, f32 *, 0xEC) + lbl_80389A38);
    if ((u32) lbl_80385694 != 0U) {
        goto block_10;
    }
    var_r9 = arg0;
    var_r10_2 = 0;
    var_ctr_2 = 3;
loop_9:
    temp_r0_4 = var_r10_2 + 1;
    temp_r3_6 = var_r10_2 + 2;
    temp_r0_5 = var_r10_2 + 3;
    temp_r0_6 = var_r10_2 + 4;
    M2C_FIELD(var_r9, f32 *, 0xC0) = (f32) lbl_80389A18;
    temp_r3_7 = var_r10_2 + 5;
    temp_f0_2 = (f32) var_r10_2;
    temp_r0_7 = var_r10_2 + 6;
    var_r3 = temp_r3_7 ^ 0x80000000;
    var_r10_2 += 7;
    M2C_FIELD(var_r9, f32 *, 0xC4) = (f32) lbl_80389A18;
    M2C_FIELD(var_r9, f32 *, 0xC8) = (f32) ((temp_f0_2 - lbl_80389A3C) / lbl_80389A40);
    M2C_FIELD(var_r9, f32 *, 0xCC) = (f32) lbl_80389A18;
    M2C_FIELD(var_r9, f32 *, 0xD0) = (f32) lbl_80389A18;
    M2C_FIELD(var_r9, f32 *, 0xD4) = (f32) (((f32) temp_r0_4 - lbl_80389A3C) / lbl_80389A40);
    M2C_FIELD(var_r9, f32 *, 0xD8) = (f32) lbl_80389A18;
    M2C_FIELD(var_r9, f32 *, 0xDC) = (f32) lbl_80389A18;
    M2C_FIELD(var_r9, f32 *, 0xE0) = (f32) (((f32) temp_r3_6 - lbl_80389A3C) / lbl_80389A40);
    M2C_FIELD(var_r9, f32 *, 0xE4) = (f32) lbl_80389A18;
    M2C_FIELD(var_r9, f32 *, 0xE8) = (f32) lbl_80389A18;
    M2C_FIELD(var_r9, f32 *, 0xEC) = (f32) (((f32) temp_r0_5 - lbl_80389A3C) / lbl_80389A40);
    M2C_FIELD(var_r9, f32 *, 0xF0) = (f32) lbl_80389A18;
    M2C_FIELD(var_r9, f32 *, 0xF4) = (f32) lbl_80389A18;
    M2C_FIELD(var_r9, f32 *, 0xF8) = (f32) (((f32) temp_r0_6 - lbl_80389A3C) / lbl_80389A40);
    M2C_FIELD(var_r9, f32 *, 0xFC) = (f32) lbl_80389A18;
    M2C_FIELD(var_r9, f32 *, 0x100) = (f32) lbl_80389A18;
    M2C_FIELD(var_r9, f32 *, 0x104) = (f32) (((f32) temp_r3_7 - lbl_80389A3C) / lbl_80389A40);
    M2C_FIELD(var_r9, f32 *, 0x108) = (f32) lbl_80389A18;
    M2C_FIELD(var_r9, f32 *, 0x10C) = (f32) lbl_80389A18;
    M2C_FIELD(var_r9, f32 *, 0x110) = (f32) (((f32) temp_r0_7 - lbl_80389A3C) / lbl_80389A40);
    var_r9 += 0x54;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_9;
    }
block_10:
    return var_r3;
}
