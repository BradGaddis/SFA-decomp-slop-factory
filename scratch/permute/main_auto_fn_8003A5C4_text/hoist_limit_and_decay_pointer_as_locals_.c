#include "types.h"

M2C_UNK fn_800D1834(s32 *, s32 *, M2C_UNK, s32);    /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020A3D8;
__declspec(section ".data") extern M2C_UNK lbl_8020A418;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_80387438;
extern const f32 lbl_8038743C;
extern const f32 lbl_80387448;
extern const f32 lbl_8038744C;
extern f32 lbl_80387450;
extern const f32 lbl_80387454;
extern const f32 lbl_80387458;
extern f32 lbl_8038745C;
extern volatile f32 lbl_80387460;
extern const f32 lbl_80387464;
extern volatile f32 lbl_80387468;
extern const f32 lbl_8038746C;
extern const f32 lbl_80387470;

u32 fn_8003A5C4(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp30;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp54;
    s32 sp28;
    f32 temp_f4;
    f32 sp20;
    s32 sp1C;
    s32 sp18;
    s8 sp17;
    s8 sp16;
    s8 sp15;
    s8 sp14;
    s32 sp10;
    f32 *var_r21;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    s32 sp24;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 var_f31;
    s32 temp_r3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r6;
    s32 var_r20;
    u32 *var_r4;
    s8 var_r4_2;

    u32 saved_reg_lr;
    u32 saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    var_r4 = M2C_FIELD(arg0, u32 **, 0xF8);
    if ((var_r4 != NULL) && ((u32) *var_r4 == (u32) M2C_FIELD(arg0, u32 *, 0xFC))) {

    } else {
        var_r4 = NULL;
    }
    if (var_r4 == NULL) {
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xF0);
    { f32 var_lim = lbl_80387438; f32 *var_dec = &lbl_80385B08;
    if (temp_f1 > var_lim) { M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (temp_f1 - *var_dec);
    }
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) -((lbl_8038744C * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xEC));
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0xEC) == lbl_80387438) {
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    var_r21 = &sp20;
    var_r20 = 0;
    sp30 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0);
    sp34 = M2C_FIELD(&lbl_8020A3D8, s32 *, 4);
    sp38 = M2C_FIELD(&lbl_8020A3D8, s32 *, 8);
    sp3C = M2C_FIELD(&lbl_8020A3D8, s32 *, 0xC);
    sp40 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x10);
    sp44 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x14);
    sp48 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x18);
    sp4C = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x1C);
    sp50 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x20);
    sp54 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x24);
    sp58 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x28);
    sp5C = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x2C);
    sp60 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x30);
    sp64 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x34);
    sp68 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x38);
    sp6C = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x3C);
    sp20 = M2C_FIELD(&lbl_8020A418, f32 *, 0);
    sp24 = M2C_FIELD(&lbl_8020A418, s32 *, 4);
    sp28 = M2C_FIELD(&lbl_8020A418, s32 *, 8);
loop_12:
    if ((var_r20 < 2) && (M2C_FIELD(arg0, f32 *, 0xEC) < *var_r21)) {
        var_r21 += 4;
        var_r20 += 1;
        goto loop_12;
    }
    temp_f0 = M2C_FIELD(arg0, f32 *, 0xEC);
    temp_f7 = temp_f0 - (&sp20)[var_r20];
    if (temp_f7 > lbl_80387450) {
        temp_r0 = var_r20 * 0x10;
        var_r4_2 = (s8) (lbl_80387454 * *(&temp_r0 + sp30));
        *((s32 *) &sp14) = var_r4_2;
        sp15 = (s8) (lbl_80387454 * *(&sp34 + temp_r0));
        sp16 = (s8) (lbl_80387454 * *(&sp38 + temp_r0));
    } else {
        temp_f7_2 = temp_f7 / lbl_80387450;
        temp_r0_2 = var_r20 * 0x10;
        temp_f4 = *(&sp40 + temp_r0_2);
        temp_f5 = *(&sp44 + temp_r0_2);
        temp_f6 = *(&sp48 + temp_r0_2);
        var_r4_2 = (s8) (lbl_80387454 * ((temp_f7_2 * (*(&sp30 + temp_r0_2) - temp_f4)) + temp_f4));
        sp14 = var_r4_2;
        sp15 = (s8) (lbl_80387454 * ((temp_f7_2 * (*(&sp34 + temp_r0_2) - temp_f5)) + temp_f5));
        sp16 = (s8) (lbl_80387454 * ((temp_f7_2 * (*(&sp38 + temp_r0_2) - temp_f6)) + temp_f6));
    }
    var_f31 = lbl_80387448;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f0 == lbl_80387460) {
        var_f31 = -((lbl_80387458 * ((lbl_80387448 - M2C_BITWISE(f32, fn_8015EFD0((u32) (s32) (lbl_8038745C * (lbl_80387460 - temp_f0)), (u32) var_r4_2, lbl_8038745C))) * lbl_80387464)) - var_f31);
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0xEC);
    if (temp_f2 > lbl_8038746C) {
        var_f31 *= (lbl_80387468 - temp_f2) / lbl_8038743C;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f2 == lbl_8038743C) {
        var_f31 *= temp_f2 / lbl_8038743C;
    }
    sp17 = (s8) (lbl_80387470 * var_f31);
    sp10 = (s32) sp14;
    temp_r6 = M2C_FIELD(arg0, s32 *, 0xE4);
    sp18 = temp_r6;
    sp1C = M2C_FIELD(arg0, s32 *, 0xE8);
    fn_800D1834(&sp18, &sp10, -1, temp_r6);
    temp_r3 = M2C_FIELD(arg0, s16 *, 0x106);
    if (temp_r3 > 0) {
        M2C_FIELD(arg0, s16 *, 0x106) = (s16) (temp_r3 - 1);
    }
    return (u32) temp_r3;
}
