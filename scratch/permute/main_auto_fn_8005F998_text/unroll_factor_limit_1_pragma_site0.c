#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern s16 lbl_8020ADC4;
__declspec(section ".data") extern M2C_UNK lbl_802B8690;
__declspec(section ".data") extern M2C_UNK lbl_802B869C;
extern void *lbl_80385D9C;
extern f32 lbl_80385DA0;
extern const f32 lbl_80387DA4;
extern const f32 lbl_80387DB0;
extern const f32 lbl_80387DB4;
extern const f32 lbl_80387DB8;

u32 fn_8005F998(f32 farg0, s32 *arg0, s32 *arg1, s32 *arg2) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 *var_r6;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 temp_f13_4;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f28;
    s16 *var_r8;
    s16 temp_r4;
    s16 temp_r4_2;
    s16 temp_r5;
    s16 temp_r5_2;
    s16 temp_r6;
    s16 temp_r6_2;
    s16 temp_r9;
    s32 var_ctr;
    s32 var_r10;
    s32 var_r11;

    temp_f2 = M2C_FIELD(lbl_80385D9C, f32 *, 0x24);
    temp_f3 = M2C_FIELD(lbl_80385D9C, f32 *, 0x28);
    temp_f4 = M2C_FIELD(lbl_80385D9C, f32 *, 0x2C);
    temp_f5 = M2C_FIELD(lbl_80385D9C, f32 *, 0x30);
    temp_f6 = M2C_FIELD(lbl_80385D9C, f32 *, 0x34);
    temp_f7 = M2C_FIELD(lbl_80385D9C, f32 *, 0x38);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(&lbl_802B8690, f32 *, 0) != temp_f2) {
        goto block_19;
    }
    if (!(M2C_FIELD(&lbl_802B8690, f32 *, 0) < temp_f5)) {
        goto block_19;
    }
    if (!(M2C_FIELD(&lbl_802B8690, f32 *, 4) >= temp_f3)) {
        goto block_19;
    }
    if (!(M2C_FIELD(&lbl_802B8690, f32 *, 4) < temp_f6)) {
        goto block_19;
    }
    if (!(M2C_FIELD(&lbl_802B8690, f32 *, 8) >= temp_f4)) {
        goto block_19;
    }
    if (!(M2C_FIELD(&lbl_802B8690, f32 *, 8) < temp_f7)) {
        goto block_19;
    }
    *arg2 = (s32) (M2C_FIELD(lbl_80385D9C, f32 *, 0xC) * (M2C_FIELD(&lbl_802B8690, f32 *, 0) - temp_f2));
    *arg1 = (s32) (M2C_FIELD(lbl_80385D9C, f32 *, 0x10) * (M2C_FIELD(&lbl_802B8690, f32 *, 4) - temp_f3));
    *arg0 = (s32) (M2C_FIELD(lbl_80385D9C, f32 *, 0x14) * (M2C_FIELD(&lbl_802B8690, f32 *, 8) - temp_f4));
    if ((s32) *arg2 >= 0) {
        goto block_8;
    }
    *arg2 = 0;
block_8:
    temp_r6 = M2C_FIELD(lbl_80385D9C, s16 *, 0x18);
    if ((s32) *arg2 < temp_r6) {
        goto block_10;
    }
    *arg2 = temp_r6 - 1;
block_10:
    if ((s32) *arg1 >= 0) {
        goto block_12;
    }
    *arg1 = 0;
block_12:
    temp_r5 = M2C_FIELD(lbl_80385D9C, s16 *, 0x1A);
    if ((s32) *arg1 < temp_r5) {
        goto block_14;
    }
    *arg1 = temp_r5 - 1;
block_14:
    if ((s32) *arg0 >= 0) {
        goto block_16;
    }
    *arg0 = 0;
block_16:
    temp_r4 = M2C_FIELD(lbl_80385D9C, s16 *, 0x1C);
    if ((s32) *arg0 < temp_r4) {
        goto block_18;
    }
    *arg0 = temp_r4 - 1;
block_18:
    return 0U;
block_19:
    if (!(M2C_FIELD(&lbl_802B869C, f32 *, 0) > lbl_80387DB0)) {
        goto block_21;
    }
    temp_f13 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 0));
    spC = lbl_80387DB4;
    sp8 = (temp_f2 - M2C_FIELD(&lbl_802B8690, f32 *, 0)) * temp_f13;
    goto block_24;
block_21:
    if (!(M2C_FIELD(&lbl_802B869C, f32 *, 0) < lbl_80387DB8)) {
        goto block_23;
    }
    temp_f12 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 0));
    sp8 = lbl_80387DB4;
    spC = (temp_f5 - M2C_FIELD(&lbl_802B8690, f32 *, 0)) * temp_f12;
    goto block_24;
block_23:
    spC = lbl_80387DB4;
    sp8 = lbl_80387DB4;
block_24:
    if (!(M2C_FIELD(&lbl_802B869C, f32 *, 4) > lbl_80387DB0)) {
        goto block_26;
    }
    temp_f13_2 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 4));
    sp14 = lbl_80387DB4;
    sp10 = (temp_f3 - M2C_FIELD(&lbl_802B8690, f32 *, 4)) * temp_f13_2;
    goto block_29;
block_26:
    if (!(M2C_FIELD(&lbl_802B869C, f32 *, 4) < lbl_80387DB8)) {
        goto block_28;
    }
    temp_f12_2 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 4));
    sp10 = lbl_80387DB4;
    sp14 = (temp_f6 - M2C_FIELD(&lbl_802B8690, f32 *, 4)) * temp_f12_2;
    goto block_29;
block_28:
    sp14 = lbl_80387DB4;
    sp10 = lbl_80387DB4;
block_29:
    if (!(M2C_FIELD(&lbl_802B869C, f32 *, 8) > lbl_80387DB0)) {
        goto block_31;
    }
    temp_f13_3 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 8));
    sp1C = lbl_80387DB4;
    sp18 = (temp_f4 - M2C_FIELD(&lbl_802B8690, f32 *, 8)) * temp_f13_3;
    goto block_34;
block_31:
    if (!(M2C_FIELD(&lbl_802B869C, f32 *, 8) < lbl_80387DB8)) {
        goto block_33;
    }
    temp_f12_3 = __fres(M2C_FIELD(&lbl_802B869C, f32 *, 8));
    sp18 = lbl_80387DB4;
    sp1C = (temp_f7 - M2C_FIELD(&lbl_802B8690, f32 *, 8)) * temp_f12_3;
    goto block_34;
block_33:
    sp1C = lbl_80387DB4;
    sp18 = lbl_80387DB4;
block_34:
    var_r8 = &lbl_8020ADC4;
    var_f28 = lbl_80385DA0;
    var_r6 = &sp8;
    var_r11 = -1;
    var_r10 = 0;
    var_ctr = 6;
loop_35:
    temp_f13_4 = *var_r6;
    if (!(temp_f13_4 >= lbl_80387DA4)) {
        goto block_47;
    }
    if (!(temp_f13_4 < var_f28)) {
        goto block_47;
    }
    temp_r9 = *var_r8;
    temp_f31 = (M2C_FIELD(&lbl_802B869C, f32 *, 0) * temp_f13_4) + M2C_FIELD(&lbl_802B8690, f32 *, 0);
    temp_f30 = (M2C_FIELD(&lbl_802B869C, f32 *, 4) * temp_f13_4) + M2C_FIELD(&lbl_802B8690, f32 *, 4);
    temp_f29 = (M2C_FIELD(&lbl_802B869C, f32 *, 8) * temp_f13_4) + M2C_FIELD(&lbl_802B8690, f32 *, 8);
    if (temp_r9 == 0) {
        goto block_40;
    }
    if (!(temp_f31 >= temp_f2)) {
        goto block_47;
    }
    if (!(temp_f31 < temp_f5)) {
        goto block_47;
    }
block_40:
    if (temp_r9 == 1) {
        goto block_43;
    }
    if (!(temp_f30 >= temp_f3)) {
        goto block_47;
    }
    if (!(temp_f30 < temp_f6)) {
        goto block_47;
    }
block_43:
    if (temp_r9 == 2) {
        goto block_46;
    }
    if (!(temp_f29 >= temp_f4)) {
        goto block_47;
    }
    if (!(temp_f29 < temp_f7)) {
        goto block_47;
    }
block_46:
    var_f28 = temp_f13_4;
    var_r11 = var_r10;
block_47:
    var_r6 += 4;
    var_r8 += 2;
    var_r10 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_35;
    }
    if (var_r11 < 0) {
        goto block_62;
    }
    temp_f8 = (M2C_FIELD(&lbl_802B869C, f32 *, 4) * var_f28) + M2C_FIELD(&lbl_802B8690, f32 *, 4);
    temp_f0 = (M2C_FIELD(&lbl_802B869C, f32 *, 0) * var_f28) + M2C_FIELD(&lbl_802B8690, f32 *, 0);
    temp_f9 = (M2C_FIELD(&lbl_802B869C, f32 *, 8) * var_f28) + M2C_FIELD(&lbl_802B8690, f32 *, 8);
    M2C_FIELD(&lbl_802B8690, f32 *, 4) = temp_f8;
    M2C_FIELD(&lbl_802B8690, f32 *, 0) = temp_f0;
    M2C_FIELD(&lbl_802B8690, f32 *, 8) = temp_f9;
    lbl_80385DA0 -= var_f28;
    *arg2 = (s32) ((temp_f0 - temp_f2) / M2C_FIELD(lbl_80385D9C, f32 *, 0));
    *arg1 = (s32) ((temp_f8 - temp_f3) / M2C_FIELD(lbl_80385D9C, f32 *, 4));
    *arg0 = (s32) ((temp_f9 - temp_f4) / M2C_FIELD(lbl_80385D9C, f32 *, 8));
    if ((s32) *arg2 >= 0) {
        goto block_51;
    }
    *arg2 = 0;
block_51:
    temp_r6_2 = M2C_FIELD(lbl_80385D9C, s16 *, 0x18);
    if ((s32) *arg2 < temp_r6_2) {
        goto block_53;
    }
    *arg2 = temp_r6_2 - 1;
block_53:
    if ((s32) *arg1 >= 0) {
        goto block_55;
    }
    *arg1 = 0;
block_55:
    temp_r5_2 = M2C_FIELD(lbl_80385D9C, s16 *, 0x1A);
    if ((s32) *arg1 < temp_r5_2) {
        goto block_57;
    }
    *arg1 = temp_r5_2 - 1;
block_57:
    if ((s32) *arg0 >= 0) {
        goto block_59;
    }
    *arg0 = 0;
block_59:
    temp_r4_2 = M2C_FIELD(lbl_80385D9C, s16 *, 0x1C);
    if ((s32) *arg0 < temp_r4_2) {
        goto block_61;
    }
    *arg0 = temp_r4_2 - 1;
block_61:
    return 0U;
block_62:
    return -1U;
}