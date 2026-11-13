#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80388398;
extern const f32 lbl_8038839C;
extern f32 lbl_803883A0;
extern f32 lbl_803883A4;

u32 fn_80086940(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f5;
    s32 temp_r27;
    s32 var_r0;
    s32 var_r28;
    s32 var_r29;
    u32 *var_r31;
    u8 *var_r30;

    u8 *sp14;
    var_r31 = (unsigned int *) (&*sp14);
    var_r28 = 0;
    var_r30 = M2C_FIELD(&lbl_802B2900, void **, 0);
    temp_r27 = M2C_FIELD(&lbl_802B2900, s32 *, 0x20) + M2C_FIELD(&lbl_802B2900, s32 *, 0x3C) + M2C_FIELD(&lbl_802B2900, s32 *, 0x58) + M2C_FIELD(&lbl_802B2900, s32 *, 0x74);
    var_r29 = 0;
    goto loop_16;
block_1:
    if ((u8) M2C_FIELD(var_r30, u8 *, 4) != 4) {
        goto block_15;
    }
    if ((u16) M2C_FIELD(var_r30, u16 *, 0xE4) == 0) {
        goto block_15;
    }
    if ((s16) M2C_FIELD(var_r30, s16 *, 0xDE) <= 0) {
        goto block_15;
    }
    temp_f3 = M2C_FIELD(var_r30, f32 *, 0x84);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x40);
    temp_f5 = (temp_f3 - temp_f2) * lbl_80388398;
    temp_f6 = M2C_FIELD(var_r30, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x3C);
    temp_f7 = M2C_FIELD(var_r30, f32 *, 0x88) - M2C_FIELD(arg0, f32 *, 0x44);
    if (!(((temp_f7 * temp_f7) + ((temp_f6 * temp_f6) + (temp_f5 * temp_f5))) < (farg0 * farg0))) {
        goto block_15;
    }
    if ((var_r30 + 0x80) != NULL) {
        goto block_7;
    }
    var_r0 = 0;
    goto block_13;
block_7:
    temp_f4 = temp_f3 - temp_f2;
    sp8 = temp_f6;
    *((s32 *) &spC) = temp_f4;
    *((s32 *) &sp10) = temp_f7;
    temp_f5_2 = (temp_f7 * temp_f7) + ((temp_f6 * temp_f6) + (temp_f4 * temp_f4));
    if (!(temp_f5_2 > lbl_8038839C)) {
        goto block_9;
    }
    temp_f3_2 = (f32) __frsqrte(temp_f5_2);
    var_f5 = temp_f5_2 * temp_f3_2;
    sp8 = temp_f6 * temp_f3_2;
    spC = temp_f4 * temp_f3_2;
    sp10 = temp_f7 * temp_f3_2;
    goto block_10;
block_9:
    var_f5 = lbl_8038839C;
    sp8 = lbl_8038839C;
    spC = lbl_8038839C;
    sp10 = lbl_803883A0;
block_10:
    if (fn_800612E4(arg0 + 0x3C, (u32) &sp8, 0U, 0U, 1U, lbl_803883A4, var_f5 - lbl_803883A0) == 0) {
        goto block_12;
    }
    var_r0 = 1;
    goto block_13;
block_12:
    var_r0 = 0;
block_13:
    if (!(var_r0 != 0)) {
        return 0U;
    }
        goto block_15;
        }
        var_r28 += 1;
        *var_r31 = (u32) var_r30;
        var_r31 += 4;
        if (var_r28 >= 0x20) {
        goto block_17;
        }
        block_15:
        var_r30 = M2C_FIELD(var_r30, void **, 0x18);
        var_r29 += 1;
        loop_16:
        if (var_r29 < temp_r27) {
        goto block_1;
        }
        block_17:
        if (var_r28 != 0) {
        goto block_19;
block_19:
    return (&sp14[4])[(s32) (var_r28 * fn_80015AFC(0)) >> 8];
}
