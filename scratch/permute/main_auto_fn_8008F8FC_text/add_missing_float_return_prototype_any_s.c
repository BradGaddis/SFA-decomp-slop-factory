#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022CC50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern s16 lbl_80385F14;

u32 fn_8008F8FC(u32 arg0) {
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r0_7;
    s16 temp_r0_8;
    s16 temp_r3;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    s32 temp_r30_4;
    u32 temp_r31;
    u32 var_r3;
    void *temp_r29;
    void *temp_r30;
    void *temp_r30_2;
    void *temp_r30_3;
    void *var_r3_2;

    var_r3 = arg0;
    temp_r31 = var_r3;
    temp_r0 = M2C_FIELD(var_r3, s16 *, 0x48);
    if (temp_r0 == 5) {
        goto block_30;
    }
    if (temp_r0 >= 5) {
        goto block_5;
    }
    if (temp_r0 == 3) {
        goto block_8;
    }
    if (temp_r0 >= 3) {
        goto block_24;
    }
    return var_r3;
block_5:
    if (temp_r0 == 7) {
        goto block_55;
    }
    if (temp_r0 >= 7) {
        goto block_58;
    }
    goto block_43;
block_8:
    temp_r30 = M2C_FIELD((temp_r31 + (lbl_80385F14 * 4)), void **, 0x38);
    if (temp_r30 == NULL) {
        goto block_23;
    }
    if ((s16) M2C_FIELD((temp_r31 + (lbl_80385F14 * 2)), s16 *, 0x40) != 1) {
        goto block_17;
    }
    if (temp_r30 == NULL) {
        goto block_23;
    }
    temp_r0_2 = M2C_FIELD(temp_r30, s16 *, 0x3E);
    if (temp_r0_2 != 5) {
        goto block_13;
    }
    fn_8018E7A8((s32) M2C_FIELD(temp_r30, s16 *, 0x38));
    fn_8018DB88((u32) M2C_FIELD(temp_r30, s16 *, 0x38));
    M2C_FIELD(temp_r30, s16 *, 0x3E) = 0;
    goto block_23;
block_13:
    if (temp_r0_2 != 7) {
        goto block_15;
    }
    fn_8018E7A8((s32) M2C_FIELD(temp_r30, s16 *, 0x38));
    fn_8018DB88((u32) M2C_FIELD(temp_r30, s16 *, 0x38));
    M2C_FIELD(temp_r30, s16 *, 0x3E) = 0;
    goto block_23;
block_15:
    if (temp_r30 == NULL) {
        goto block_23;
    }
    M2C_FIELD(temp_r30, s16 *, 0x3E) = 0;
    goto block_23;
block_17:
    if (temp_r30 == NULL) {
        goto block_23;
    }
    temp_r0_3 = M2C_FIELD(temp_r30, s16 *, 0x3E);
    if (temp_r0_3 != 5) {
        goto block_20;
    }
    fn_8018E1B8((u32) M2C_FIELD(temp_r30, s16 *, 0x38), 0x7D0U);
    M2C_FIELD(temp_r30, s16 *, 0x3E) = 7;
    M2C_FIELD(temp_r30, s32 *, 0x44) = 0x1FFE0;
    goto block_23;
block_20:
    if (temp_r0_3 == 7) {
        goto block_23;
    }
    if (temp_r30 == NULL) {
        goto block_23;
    }
    M2C_FIELD(temp_r30, s16 *, 0x3E) = 0;
block_23:
    temp_r0_4 = 1 - lbl_80385F14;
    lbl_80385F14 = temp_r0_4;
    fn_800902B0(temp_r31, M2C_FIELD(temp_r31, u32 *, 0x4C), (u32) temp_r0_4);
    M2C_FIELD((temp_r31 + (lbl_80385F14 * 2)), s16 *, 0x40) = 1;
    M2C_FIELD(temp_r31, s16 *, 0x46) = 8;
    M2C_FIELD(temp_r31, s32 *, 0x54) = 0x50000;
    return 8U;
block_24:
    var_r3_2 = (void *) (temp_r31 + (lbl_80385F14 * 4));
    temp_r30_2 = M2C_FIELD(var_r3_2, void **, 0x38);
    if (temp_r30_2 == NULL) {
        goto block_29;
    }
    temp_r0_5 = M2C_FIELD(temp_r30_2, s16 *, 0x3E);
    if (temp_r0_5 == 2) {
        goto block_27;
    }
    if (temp_r0_5 != 1) {
        goto block_28;
    }
block_27:
    var_r3_2 = (void *) (fn_8018E0AC((u32) M2C_FIELD(temp_r30_2, s16 *, 0x38)));
    M2C_FIELD(temp_r30_2, s16 *, 0x3E) = 3;
    goto block_29;
block_28:
    var_r3_2 = (void *) (fn_8001747C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
block_29:
    M2C_FIELD(temp_r31, s16 *, 0x46) = 0xA;
    return (u32) var_r3_2;
block_30:
    if ((s16) M2C_FIELD(temp_r31, s16 *, 0x46) == 7) {
        goto block_58;
    }
    temp_r30_3 = M2C_FIELD((temp_r31 + (lbl_80385F14 * 4)), void **, 0x38);
    temp_cr0_eq = !temp_r30_3;
    if (temp_cr0_eq != 0) {
        goto block_39;
    }
    if (temp_cr0_eq != 0) {
        goto block_39;
    }
    temp_r0_6 = M2C_FIELD(temp_r30_3, s16 *, 0x3E);
    if (temp_r0_6 != 5) {
        goto block_35;
    }
    fn_8018E7A8((s32) M2C_FIELD(temp_r30_3, s16 *, 0x38));
    fn_8018DB88((u32) M2C_FIELD(temp_r30_3, s16 *, 0x38));
    M2C_FIELD(temp_r30_3, s16 *, 0x3E) = 0;
    goto block_39;
block_35:
    if (temp_r0_6 != 7) {
        goto block_37;
    }
    fn_8018E7A8((s32) M2C_FIELD(temp_r30_3, s16 *, 0x38));
    fn_8018DB88((u32) M2C_FIELD(temp_r30_3, s16 *, 0x38));
    M2C_FIELD(temp_r30_3, s16 *, 0x3E) = 0;
    goto block_39;
block_37:
    if (!temp_r30_3) {
        goto block_39;
    }
    M2C_FIELD(temp_r30_3, s16 *, 0x3E) = 0;
block_39:
    var_r3 = (u32) &lbl_802A2D20;
    lbl_80385F14 = 1 - lbl_80385F14;
    if ((u8) M2C_FIELD((u32) &lbl_802A2D20, u8 *, 0xA8) == 0) {
        goto block_42;
    }
    if ((s8) M2C_FIELD((u32) &lbl_802A2D20, u8 *, 0) > 0) {
        goto block_42;
    }
    if ((s8) M2C_FIELD((u32) &lbl_802A2D20, u8 *, 1) != 0) {
        goto block_58;
    }
block_42:
    fn_800902B0(temp_r31, (u32) *((u8 *)&lbl_8022CC50 + ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) + M2C_FIELD(temp_r31, s32 *, 0x4C)) * 2)), (u32) lbl_80385F14);
    M2C_FIELD((temp_r31 + (lbl_80385F14 * 2)), s16 *, 0x40) = 0;
    M2C_FIELD(temp_r31, s16 *, 0x46) = 0xB;
    M2C_FIELD(temp_r31, s32 *, 0x54) = 0x50000;
    return 0xBU;
block_43:
    temp_r29 = M2C_FIELD((temp_r31 + (lbl_80385F14 * 4)), void **, 0x38);
    temp_cr0_eq_2 = !temp_r29;
    if (temp_cr0_eq_2 != 0) {
        goto block_54;
    }
    temp_r30_4 = M2C_FIELD(temp_r31, u32 *, 0x4C) * 0x3C;
    if (temp_cr0_eq_2 != 0) {
        goto block_54;
    }
    temp_r0_7 = M2C_FIELD(temp_r29, s16 *, 0x3E);
    if (temp_r0_7 != 5) {
        goto block_49;
    }
    if (temp_r30_4 > 0) {
        goto block_48;
    }
    fn_8018E7A8((s32) M2C_FIELD(temp_r29, s16 *, 0x38));
    fn_8018DB88((u32) M2C_FIELD(temp_r29, s16 *, 0x38));
    M2C_FIELD(temp_r29, s16 *, 0x3E) = 0;
    goto block_54;
block_48:
    fn_8018E1B8((u32) M2C_FIELD(temp_r29, s16 *, 0x38), (temp_r30_4 * 0x3E8) / 60);
    M2C_FIELD(temp_r29, s16 *, 0x3E) = 7;
    M2C_FIELD(temp_r29, s32 *, 0x44) = (s32) (temp_r30_4 * 0x444);
    goto block_54;
block_49:
    if (temp_r0_7 != 7) {
        goto block_52;
    }
    if (temp_r30_4 > 0) {
        goto block_54;
    }
    fn_8018E7A8((s32) M2C_FIELD(temp_r29, s16 *, 0x38));
    fn_8018DB88((u32) M2C_FIELD(temp_r29, s16 *, 0x38));
    M2C_FIELD(temp_r29, s16 *, 0x3E) = 0;
    goto block_54;
block_52:
    if (!temp_r29) {
        goto block_54;
    }
    M2C_FIELD(temp_r29, s16 *, 0x3E) = 0;
block_54:
    temp_r3 = 1 - lbl_80385F14;
    lbl_80385F14 = temp_r3;
    M2C_FIELD(temp_r31, s16 *, 0x46) = 0xC;
    return (u32) temp_r3;
block_55:
    if ((s16) M2C_FIELD(temp_r31, s16 *, 0x46) != 0xC) {
        goto block_58;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0xE) {
        goto block_58;
    }
    temp_r0_8 = 1 - lbl_80385F14;
    lbl_80385F14 = temp_r0_8;
    /* add `extern f32 fn_80090154(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80090154(var_r3, (u32) *((u8 *)&lbl_8022CC50 + ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) + M2C_FIELD(temp_r31, u32 *, 0x4C)) * 2)), (u32) temp_r0_8);
    M2C_FIELD(temp_r31, s16 *, 0x46) = 7;
block_58:
    return var_r3;
}
