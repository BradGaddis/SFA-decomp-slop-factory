#include "types.h"

__declspec(section ".data") extern f32 lbl_4_rodata_134;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2E54;

s32 fn_4_316C(u8 arg0) {
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 var_r7;
    s16 var_r8;
    s32 var_r9;
    u8 *temp_r6;
    u8 *temp_r6_2;
    void *temp_r6_3;
    u8 *temp_r6_4;
    u8 *temp_r6_5;

    if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 6) != 0) {
        goto block_2;
    }
    return 0;
block_2:
    if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) != 7) {
        goto block_4;
    }
    return 0;
block_4:
    if (!(M2C_FIELD(&lbl_802A2E54, u8 *, 1) & 1)) {
        goto block_32;
    }
    var_r7 = 0x1869F;
    var_r9 = 4;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0))) {
        goto block_10;
    }
    if ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x17) == 0) {
        goto block_8;
    }
    var_r9 = 0;
block_8:
    if ((s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x24) >= 0x1869F) {
        goto block_10;
    }
    var_r7 = M2C_FIELD(&lbl_802A2B60, s16 *, 0x24);
block_10:
    temp_r6 = (unsigned char *) (&lbl_802A2B60 + 0x48);
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2))) {
        goto block_15;
    }
    if ((s8) M2C_FIELD(temp_r6, u8 *, 0x17) == 0) {
        goto block_13;
    }
    var_r9 = 1;
block_13:
    temp_r0 = M2C_FIELD(temp_r6, s16 *, 0x24);
    if (!(var_r7 <= temp_r0)) {
        return 0;
    }
        goto block_15;
        }
        var_r7 = temp_r0;
        block_15:
        temp_r6_2 = temp_r6 + 0x48;
        if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4))) {
        goto block_20;
        }
        if ((s8) M2C_FIELD(temp_r6_2, u8 *, 0x17) == 0) {
        goto block_18;
        }
        var_r9 = 2;
        block_18:
        temp_r0_2 = M2C_FIELD(temp_r6_2, s16 *, 0x24);
        if ((var_r7 <= temp_r0_2) != 0) {
        goto block_20;
        }
        var_r7 = temp_r0_2;
        block_20:
        temp_r6_3 = temp_r6_2 + 0x48;
        if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8))) {
        goto block_25;
        }
        if ((s8) M2C_FIELD(temp_r6_3, u8 *, 0x17) == 0) {
        goto block_23;
        }
        var_r9 = 3;
        block_23:
        temp_r0_3 = M2C_FIELD(temp_r6_3, s16 *, 0x24);
        if (var_r7 <= temp_r0_3) {
        goto block_25;
        }
        var_r7 = temp_r0_3;
        block_25:
        if (var_r9 < 4) {
        goto block_27;
block_27:
    if (var_r7 == (s16) M2C_FIELD((&lbl_802A2B60 + (arg0 * 0x48)), s16 *, 0x24)) {
        goto block_29;
    }
    return 0;
block_29:
    if ((s32) (M2C_FIELD((&lbl_802A2B60 + (var_r9 * 0x48)), s16 *, 0x24) - var_r7) >= 2) {
        goto block_31;
    }
    return 0;
block_31:
    M2C_FIELD(&lbl_802A2E54, u8 *, 6) = (u8) (M2C_FIELD(&lbl_802A2E54, u8 *, 6) - 1);
    return 1;
block_32:
    if (!(M2C_FIELD(&lbl_802A2E54, u8 *, 1) & 4)) {
        goto block_35;
    }
    if ((s8) M2C_FIELD((&lbl_802A2B60 + (arg0 * 0x48)), u8 *, 0x15) > 0) {
        goto block_52;
    }
    M2C_FIELD(&lbl_802A2E54, u8 *, 6) = (u8) (M2C_FIELD(&lbl_802A2E54, u8 *, 6) - 1);
    return 1;
block_35:
    if (!(M2C_FIELD(&lbl_802A2E54, u8 *, 1) & 2)) {
        goto block_52;
    }
    var_r8 = 0x1869F;
    ((s32)0);
    if (M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) != lbl_4_rodata_134) {
        goto block_38;
    }
    return 0;
block_38:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0))) {
        goto block_41;
    }
    if ((s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x24) >= 0x1869F) {
        goto block_41;
    }
    var_r8 = M2C_FIELD(&lbl_802A2B60, s16 *, 0x24);
block_41:
    temp_r6_4 = (unsigned char *) (&lbl_802A2B60 + 0x48);
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2))) {
        goto block_44;
    }
    temp_r0_4 = M2C_FIELD(temp_r6_4, s16 *, 0x24);
    if (var_r8 <= temp_r0_4) {
        goto block_44;
    }
    var_r8 = temp_r0_4;
block_44:
    temp_r6_5 = temp_r6_4 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4))) {
        goto block_47;
    }
    temp_r0_5 = M2C_FIELD(temp_r6_5, s16 *, 0x24);
    if (var_r8 <= temp_r0_5) {
        goto block_47;
    }
    var_r8 = temp_r0_5;
block_47:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8))) {
        goto block_50;
    }
    temp_r0_6 = M2C_FIELD((temp_r6_5 + 0x48), s16 *, 0x24);
    if (var_r8 <= temp_r0_6) {
        goto block_50;
    }
    var_r8 = temp_r0_6;
block_50:
    if (var_r8 != (s16) M2C_FIELD((&lbl_802A2B60 + (arg0 * 0x48)), s16 *, 0x24)) {
        goto block_52;
    }
    M2C_FIELD(&lbl_802A2E54, u8 *, 6) = (u8) (M2C_FIELD(&lbl_802A2E54, u8 *, 6) - 1);
    return 1;
block_52:
    return 0;
}
