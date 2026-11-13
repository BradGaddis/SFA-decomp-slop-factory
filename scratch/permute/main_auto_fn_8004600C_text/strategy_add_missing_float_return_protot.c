#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern const f32 lbl_803876A8;
extern const f32 lbl_803876AC;
extern const f32 lbl_803876E4;
extern f32 lbl_803876E8;
extern f32 lbl_803876EC;

u32 fn_8004600C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s16 sp8[2];
    f32 var_f1;
    s16 *var_r31;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s32 var_r0;
    s32 var_r4;
    s32 var_r3_2;
    s32 var_r5_2;
    s32 var_r5;
    s32 var_r5_3;
    s32 temp_r27;
    s32 temp_r31;
    s32 var_r0_2;
    s32 var_r27_2;
    u32 temp_r30;
    u32 var_r26;
    s32 var_r27;
    u32 var_r3;
    u8 temp_r0;
    void *temp_r3;
    void *temp_r5;

    var_r3 = arg0;
    temp_r30 = var_r3;
    var_r27 = arg2;
    if (M2C_FIELD(var_r3, s16 *, 0x268) <= 0) {
        goto block_66;
    }
    var_r3 = temp_r30 + arg1;
    if ((u8) M2C_FIELD(var_r3, u8 *, 0x248) == 0) {
        goto block_66;
    }
    if ((u8) M2C_FIELD(temp_r30, u8 *, 0x260) != 0) {
        goto block_66;
    }
    temp_r31 = arg1 * 4;
    var_r3 = temp_r30 + temp_r31;
    if (M2C_FIELD(var_r3, f32 *, 0x274) > lbl_803876A8) {
        goto block_66;
    }
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x40)) {
        goto block_6;
    }
    return (u32) &lbl_802A2B60;
block_6:
    if (fn_8001E258() == 0) {
        goto block_8;
    }
    var_r27 = 0x270F;
block_8:
    if ((u8) M2C_FIELD(temp_r30, u8 *, 0xE6) >= 4U) {
        goto block_11;
    }
    temp_r5 = (void *) (temp_r30 + temp_r31);
    temp_r3 = (void *) (temp_r30 + (arg1 * 2));
    if (M2C_FIELD(temp_r3, s16 *, 0x264) <= 0) {
        goto block_11;
    }
    M2C_FIELD(temp_r5, f32 *, 0x284) = (f32) lbl_803876E4;
block_11:
    var_r3 = (u32) M2C_FIELD(temp_r30, s16 *, 0x264);
    var_r31 = sp8;
    sp8[0] = (s16) var_r3;
    sp8[1] = M2C_FIELD(temp_r30, s16 *, 0x266);
    if ((s32) var_r27 <= 0) {
        goto block_46;
    }
    var_r4 = 0;
    temp_r3 = (void *) (temp_r30 + (arg1 * 2));
    M2C_FIELD(temp_r3, s16 *, 0x264) = (s16) (M2C_FIELD(temp_r3, s16 *, 0x264) - var_r27);
    if ((u8) M2C_FIELD(temp_r30, u8 *, 0x261) == 0) {
        goto block_14;
    }
    var_r4 = 1;
    goto block_19;
block_14:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 6U) {
        goto block_19;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        goto block_17;
    }
    var_r4 = 1;
    goto block_19;
block_17:
    if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) != 0) {
        goto block_19;
    }
    var_r4 = 1;
block_19:
    temp_r3_2 = M2C_FIELD(temp_r30, s16 *, 0x264);
    M2C_FIELD(temp_r30, s16 *, 0x264) = ((temp_r3_2 < 0) ? 0 : temp_r3_2) > M2C_FIELD(temp_r30, s16 *, 0x26A) ? M2C_FIELD(temp_r30, s16 *, 0x26A) : ((temp_r3_2 < 0) ? 0 : temp_r3_2);
    temp_r3_3 = M2C_FIELD(temp_r30, s16 *, 0x266);
    M2C_FIELD(temp_r30, s16 *, 0x266) = ((temp_r3_3 < 0) ? 0 : temp_r3_3) > M2C_FIELD(temp_r30, s16 *, 0x26C) ? M2C_FIELD(temp_r30, s16 *, 0x26C) : ((temp_r3_3 < 0) ? 0 : temp_r3_3);

    var_r3_2 = M2C_FIELD(temp_r30, s16 *, 0x268);
    M2C_FIELD(temp_r30, s16 *, 0x268) = (var_r4 > var_r3_2 ? var_r4 : var_r3_2) > M2C_FIELD(temp_r30, s16 *, 0x26E) ? M2C_FIELD(temp_r30, s16 *, 0x26E) : (var_r4 > var_r3_2 ? var_r4 : var_r3_2);
    M2C_FIELD(temp_r30, s16 *, 0xEA) = (s16) M2C_FIELD(temp_r30, s16 *, 0x268);
    M2C_FIELD(temp_r30, s16 *, 0xEC) = (s16) M2C_FIELD(temp_r30, s16 *, 0x26E);
    M2C_FIELD(temp_r30, s8 *, 0x159) = (s8) (M2C_FIELD(temp_r30, s16 *, 0x264) <= 0);
    M2C_FIELD(temp_r30, s8 *, 0x15A) = (s8) (M2C_FIELD(temp_r30, s16 *, 0x266) <= 0);
    if (M2C_FIELD(temp_r30, s16 *, 0x268) <= 0) {
        goto block_34;
    }
    fn_800213AC((s32) M2C_FIELD(temp_r30, u8 *, 0xE6), 0, (s32) arg3, (s32) arg4);
    goto block_35;
block_34:
    fn_800213AC((s32) M2C_FIELD(temp_r30, u8 *, 0xE6), 2, (s32) arg3, (s32) arg4);
block_35:
    var_r3 = fn_8001E258();
    if ((s32) var_r3 != 0) {
        goto block_46;
    }
    if ((u8) M2C_FIELD(temp_r30, u8 *, 0x100) != 0) {
        goto block_46;
    }
    var_r3 = (u32) &lbl_802A2B60;
    temp_r0 = M2C_FIELD((u32) &lbl_802A2B60, u8 *, 0x13D);
    var_f1 = (f32) var_r27;
    switch ((s32) temp_r0) {
    case 0:
        var_f1 /= lbl_803876E8;
        break;
    case 1:
        var_f1 *= lbl_803876EC;
        break;
    }
    temp_r0_2 = M2C_FIELD(temp_r30, s16 *, 0xDE);
    temp_r27 = (s32) var_f1;
    if (temp_r0_2 > temp_r27) {
        goto block_45;
    }
    M2C_FIELD(temp_r30, s16 *, 0xDE) = 1;
    goto block_46;
block_45:
    M2C_FIELD(temp_r30, s16 *, 0xDE) = (s16) (temp_r0_2 - temp_r27);
block_46:
    if ((u8) M2C_FIELD(temp_r30, u8 *, 0xE6) >= 4U) {
        goto block_66;
    }
    var_r26 = temp_r30;
    var_r27_2 = 0;
loop_48:
    var_r3 = (u32) *var_r31;
    if ((s16) var_r3 <= 0) {
        goto block_65;
    }
    if ((s32) var_r3 <= 0x12C) {
        goto block_51;
    }
    var_r3 = 0;
    goto block_56;
block_51:
    if ((s32) var_r3 <= 0x96) {
        goto block_53;
    }
    var_r3 = 1;
    goto block_56;
block_53:
    if ((s16) var_r3 <= 0) {
        goto block_55;
    }
    var_r3 = 2;
    goto block_56;
block_55:
    var_r3 = 3;
block_56:
    temp_r0_3 = M2C_FIELD(var_r26, s16 *, 0x264);
    if (temp_r0_3 <= 0x12C) {
        goto block_58;
    }
    var_r0_2 = 0;
    goto block_63;
block_58:
    if (temp_r0_3 <= 0x96) {
        goto block_60;
    }
    var_r0_2 = 1;
    goto block_63;
block_60:
    if (temp_r0_3 <= 0) {
        goto block_62;
    }
    var_r0_2 = 2;
    goto block_63;
block_62:
    var_r0_2 = 3;
block_63:
    if ((s32) var_r3 >= var_r0_2) {
        goto block_65;
    }
    /* add `extern f32 fn_80091A44(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80091A44((u32) M2C_FIELD(temp_r30, u8 *, 0xE6), 0x10EU, 0U, 0U, 0U, lbl_803876AC, lbl_803876A8);
block_65:
    var_r27_2 += 1;
    var_r26 += 2;
    var_r31 += 1;
    if (2 > var_r27_2) {
        goto loop_48;
    }
block_66:
    return var_r3;
}
