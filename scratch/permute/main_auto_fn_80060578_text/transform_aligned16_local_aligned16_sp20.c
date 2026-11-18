#include "types.h"
extern u32 unksp18;

__declspec(section ".data") extern M2C_UNK lbl_802B86A8;
extern s16 lbl_80385DA4;
extern const f32 lbl_80387DA4;
extern const f32 lbl_80387DB0;
extern f64 lbl_80387DC8;
extern f32 lbl_80387DD8;

u32 fn_80060578(u32 arg0, u32 arg1, u32 *arg2, f32 farg0, f32 farg1) {
    f32 sp28;
    f32 __attribute__((aligned(16))) sp24;
    f32 __attribute__((aligned(16))) sp20;
    f32 sp1C;
    f64 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f30;
    f32 var_f3;
    f64 temp_f4;
    f64 var_f1;
    s16 *var_r19;
    s16 temp_r17;
    s16 temp_r20;
    s16 temp_r28;
    s16 temp_r3;
    s16 temp_r3_4;
    s16 temp_r4;
    s32 temp_r21;
    s32 temp_r23;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r27;
    s32 temp_r29;
    s32 var_r22;
    u32 temp_r18;
    void *temp_r16;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r4_2;
    void *temp_r4_3;

    *arg2 = -1;
    var_f30 = farg0;
    if (!((M2C_FIELD(arg0, f32 *, 0x34) + M2C_FIELD(&lbl_802B86A8, f32 *, 0x28)) <= var_f30)) {
        goto block_2;
    }
    return (*( u32 *)(void *)&(farg0));
block_2:
    temp_f1 = M2C_FIELD(arg1, f32 *, 8);
    sp20 = M2C_FIELD(arg1, f32 *, 0);
    sp24 = M2C_FIELD(arg1, f32 *, 4);
    sp28 = temp_f1;
    if ((s16) lbl_80385DA4 == 0) {
        goto block_4;
    }
    fn_80013454(temp_f1, farg1);
block_4:
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x2C);
    if (sp28 < temp_f5) {
        goto block_8;
    }
    if (sp28 > M2C_FIELD(arg0, f32 *, 0x38)) {
        goto block_8;
    }
    temp_f7 = M2C_FIELD(arg0, f32 *, 0x24);
    if (sp20 < temp_f7) {
        goto block_8;
    }
    if (!(sp20 > M2C_FIELD(arg0, f32 *, 0x30))) {
        goto block_9;
    }
block_8:
    return (*( u32 *)(void *)&(var_f30));
block_9:
    temp_r23 = (s32) (M2C_FIELD(arg0, f32 *, 0x14) * (sp28 - temp_f5));
    var_r22 = (s32) (M2C_FIELD(arg0, f32 *, 0x10) * (sp24 - M2C_FIELD(arg0, f32 *, 0x28)));
    temp_r21 = (s32) (M2C_FIELD(arg0, f32 *, 0xC) * (sp20 - temp_f7));
    if (temp_r23 < 0) {
        goto block_13;
    }
    if (temp_r23 >= (s16) M2C_FIELD(arg0, s16 *, 0x1C)) {
        goto block_13;
    }
    if (temp_r21 < 0) {
        goto block_13;
    }
    if (temp_r21 < (s16) M2C_FIELD(arg0, s16 *, 0x18)) {
        goto block_14;
    }
block_13:
    return (*( u32 *)(void *)&(var_f30));
block_14:
    if (var_r22 >= 0) {
        goto block_16;
    }
    return (*( u32 *)(void *)&(var_f30));
block_16:
    temp_r3 = M2C_FIELD(arg0, s16 *, 0x1A);
    if (var_r22 < temp_r3) {
        goto block_18;
    }
    var_r22 = temp_r3 - 1;
block_18:
    temp_r25 = M2C_FIELD(arg0, s32 *, 0x4C);
    temp_r24 = M2C_FIELD(arg0, s32 *, 0x58);
    temp_r29 = M2C_FIELD(arg0, s32 *, 0x50);
    temp_f31 = lbl_80387DB0;
    temp_r27 = M2C_FIELD(arg0, s32 *, 0x54);
    temp_r28 = M2C_FIELD(arg0, s16 *, 0x18);
    temp_r17 = M2C_FIELD(arg0, s16 *, 0x1C);
    goto loop_49;
block_19:
    temp_r3_2 = (void *)(temp_r27 + ((temp_r21 + (temp_r28 * (temp_r23 + (var_r22 * temp_r17)))) * 4));
    var_r19 = M2C_FIELD(temp_r3_2, s16 **, 0);
    temp_r18 = M2C_FIELD(temp_r3_2, u32 *, 4);
    goto loop_47;
block_20:
    temp_r20 = *var_r19;
    temp_r3_3 = (void *)(temp_r29 + (temp_r20 * 0x10));
    temp_r4 = M2C_FIELD(temp_r3_3, s16 *, 0);
    if (temp_r4 <= 0) {
        goto block_22;
    }
    var_f1 = M2C_FIELD((temp_r24 + ((temp_r4 - 1) * 6)), f64 *, 2);
    goto block_23;
block_22:
    var_f1 = -M2C_FIELD((temp_r24 - ((temp_r4 + 1) * 6)), f64 *, 2);
block_23:
    if (!((f32) var_f1 > temp_f31)) {
        goto block_46;
    }
    temp_r16 = (void *)(temp_r25 + (M2C_FIELD(temp_r3_3, s16 *, 0xA) * 0xC));
    temp_f6 = M2C_FIELD(temp_r16, f32 *, 0) - sp20;
    temp_f3 = M2C_FIELD(temp_r16, f32 *, 8) - sp28;
    temp_f4 = M2C_FIELD(temp_r3_3, f64 *, 9);
    if ((f32) temp_f4 <= lbl_80387DA4) {
        goto block_26;
    }
    if (!(((temp_f6 * temp_f6) + (temp_f3 * temp_f3)) <= ((f32) temp_f4 * (f32) temp_f4))) {
        goto block_46;
    }
block_26:
    if ((f32) temp_f4 <= lbl_80387DA4) {
        goto block_28;
    }
    if (!((M2C_FIELD(&lbl_802B86A8, f32 *, 0x28) + (M2C_FIELD(temp_r16, f32 *, 4) + (f32) temp_f4)) >= var_f30)) {
        goto block_46;
    }
block_28:
    temp_f11 = M2C_FIELD(temp_r16, f32 *, 0);
    temp_f12 = M2C_FIELD(temp_r16, f32 *, 8);
    temp_r4_2 = (void *)(temp_r25 + (M2C_FIELD(temp_r3_3, s16 *, 0xC) * 0xC));
    temp_f4_2 = M2C_FIELD(temp_r4_2, f32 *, 0);
    temp_f8 = M2C_FIELD(temp_r4_2, f32 *, 8);
    if (!((((temp_f8 - temp_f12) * (sp20 - temp_f11)) - ((temp_f4_2 - temp_f11) * (sp28 - temp_f12))) >= lbl_80387DD8)) {
        goto block_46;
    }
    temp_r4_3 = (void *)(temp_r25 + (M2C_FIELD(temp_r3_3, s16 *, 0xE) * 0xC));
    temp_f9 = M2C_FIELD(temp_r4_3, f32 *, 0);
    temp_f10 = M2C_FIELD(temp_r4_3, f32 *, 8);
    if (!((((temp_f10 - temp_f8) * (sp20 - temp_f4_2)) - ((temp_f9 - temp_f4_2) * (sp28 - temp_f8))) >= lbl_80387DD8)) {
        goto block_46;
    }
    if (!((((temp_f12 - temp_f10) * (sp20 - temp_f9)) - ((temp_f11 - temp_f9) * (sp28 - temp_f10))) >= lbl_80387DD8)) {
        goto block_46;
    }
    temp_r3_4 = M2C_FIELD(temp_r3_3, s16 *, 0);
    if (temp_r3_4 <= 0) {
        goto block_33;
    }
    temp_r3_5 = (void *)(temp_r24 + ((temp_r3_4 - 1) * 6));
    sp14 = M2C_FIELD(temp_r3_5, f64 *, 0);
    sp1C = (f32) M2C_FIELD(temp_r3_5, f64 *, 4);
    goto block_34;
block_33:
    temp_r3_6 = (void *)(temp_r24 - ((temp_r3_4 + 1) * 6));
    sp14 = (f64) -M2C_FIELD(temp_r3_6, f64 *, 0);
    sp1C = -M2C_FIELD(temp_r3_6, f64 *, 4);
block_34:
    if ((s16) lbl_80385DA4 == 0) {
        goto block_36;
    }
    fn_800131C4(&sp14, &sp14, &lbl_802B86A8);
block_36:
    if (!(fabs(unksp18) < (f32) lbl_80387DC8)) {
        goto block_40;
    }
    sp8 = M2C_FIELD(temp_r16, f32 *, 0);
    spC = M2C_FIELD(temp_r16, f32 *, 4);
    temp_f1_2 = M2C_FIELD(temp_r16, f32 *, 8);
    sp10 = temp_f1_2;
    if ((s16) lbl_80385DA4 == 0) {
        goto block_39;
    }
    fn_80013454(temp_f1_2);
block_39:
    var_f3 = spC;
    goto block_43;
block_40:
    sp8 = M2C_FIELD(temp_r16, f32 *, 0);
    spC = M2C_FIELD(temp_r16, f32 *, 4);
    temp_f1_3 = M2C_FIELD(temp_r16, f32 *, 8);
    sp10 = temp_f1_3;
    if ((s16) lbl_80385DA4 == 0) {
        goto block_42;
    }
    fn_80013454(temp_f1_3);
block_42:
    temp_f9_2 = __fres(unksp18);
    var_f3 = (sp1C * temp_f9_2 * (sp10 - M2C_FIELD(arg1, f32 *, 8))) + (((f32) sp14 * temp_f9_2 * (sp8 - M2C_FIELD(arg1, f32 *, 0))) + spC);
block_43:
    if (!(var_f3 <= M2C_FIELD(arg1, f32 *, 4))) {
        goto block_46;
    }
    if (!(var_f3 > var_f30)) {
        goto block_46;
    }
    *arg2 = (s32) temp_r20;
    var_f30 = var_f3;
block_46:
    var_r19 += 2;
loop_47:
    if ((u32) var_r19 != temp_r18) {
        goto block_20;
    }
    var_r22 -= 1;
loop_49:
    if (var_r22 < 0) {
        goto block_51;
    }
    if ((s32) *arg2 < 0) {
        goto block_19;
    }
block_51:
    return (*( u32 *)(void *)&(var_f30));
}
