#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022CC50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
extern s16 lbl_80385F14;
extern const f32 lbl_803885BC;

u32 fn_8008EDEC(u32 arg0) {
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s32 temp_r29;
    s8 var_r5;
    s8 var_r5_2;
    s8 var_r5_3;
    u32 temp_r31;
    u32 var_r3;
    void *temp_r29_2;
    void *temp_r30;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    u8 *temp_r4;
    u8 *temp_r4_10;
    u8 *temp_r4_11;
    u8 *temp_r4_12;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r4_7;
    u8 *temp_r4_8;
    u8 *temp_r4_9;

    var_r3 = arg0;
    temp_r31 = var_r3;
    temp_r0 = M2C_FIELD(var_r3, s16 *, 0x46);
    if (temp_r0 == 4) {
        goto block_87;
    }
    if (temp_r0 >= 4) {
        goto block_6;
    }
    if (temp_r0 == 2) {
        goto block_127;
    }
    if (temp_r0 >= 2) {
        goto block_49;
    }
    if (temp_r0 >= 1) {
        goto block_9;
    }
    goto block_127;
block_6:
    if (temp_r0 == 6) {
        goto block_127;
    }
    if (temp_r0 >= 6) {
        goto block_127;
    }
    goto block_122;
block_9:
    if ((s16) M2C_FIELD(temp_r31, s16 *, 0x48) != 1) {
        goto block_127;
    }
  temp_r29 = M2C_FIELD(temp_r31, s32 *, 0x4C) * 0x3C;
     temp_r30 = M2C_FIELD((temp_r31 + (lbl_80385F14 * 4)), void **, 0x38);
    if (temp_r30 == NULL) {
        goto block_20;
    }
    temp_r0_2 = M2C_FIELD(temp_r30, s16 *, 0x3E);
    if (temp_r0_2 != 5) {
        goto block_15;
    }
    if (temp_r29 > 0) {
        goto block_14;
    }
    fn_8018E7A8((s32) M2C_FIELD(temp_r30, s16 *, 0x38));
    fn_8018DB88((u32) M2C_FIELD(temp_r30, s16 *, 0x38));
    M2C_FIELD(temp_r30, s16 *, 0x3E) = 0;
    goto block_20;
block_14:
    fn_8018E1B8((u32) M2C_FIELD(temp_r30, s16 *, 0x38), (temp_r29 * 0x3E8) / 60);
    M2C_FIELD(temp_r30, s16 *, 0x3E) = 7;
    M2C_FIELD(temp_r30, s32 *, 0x44) = (s32) (temp_r29 * 0x444);
    goto block_20;
block_15:
    if (temp_r0_2 != 7) {
        goto block_18;
    }
    if (temp_r29 > 0) {
        goto block_20;
    }
    fn_8018E7A8((s32) M2C_FIELD(temp_r30, s16 *, 0x38));
    fn_8018DB88((u32) M2C_FIELD(temp_r30, s16 *, 0x38));
    M2C_FIELD(temp_r30, s16 *, 0x3E) = 0;
    goto block_20;
block_18:
    if (temp_r30 == NULL) {
        goto block_20;
    }
    M2C_FIELD(temp_r30, s16 *, 0x3E) = 0;
block_20:
    M2C_FIELD(temp_r31, s16 *, 0x46) = 3;
    var_r5 = 0;
    lbl_80385F14 = 1 - lbl_80385F14;
    if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 7) {
        goto block_46;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) == 3) {
        goto block_46;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) >= 3) {
        goto block_26;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) == 1) {
        goto block_28;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) >= 1) {
        goto block_83;
    }
    goto block_46;
block_26:
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) >= 5) {
        goto block_46;
    }
    goto block_38;
block_28:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0))) {
        goto block_30;
    }
    var_r5 = (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x17);
block_30:
    temp_r4 = (u8 *)&lbl_802A2B60 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2))) {
        goto block_32;
    }
    var_r5 |= (s8) M2C_FIELD(temp_r4, u8 *, 0x17);
block_32:
    temp_r4_2 = temp_r4 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4))) {
        goto block_34;
    }
    var_r5 |= (s8) M2C_FIELD(temp_r4_2, u8 *, 0x17);
block_34:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8))) {
        goto block_46;
    }
    var_r5 |= (s8) M2C_FIELD((temp_r4_2 + 0x48), u8 *, 0x17);
    goto block_46;
block_36:
    if (!(M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) < lbl_803885BC)) {
        goto block_46;
    }
    var_r5 = 1;
    goto block_46;
block_38:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0))) {
        goto block_40;
    }
    var_r5 = (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) == 0;
block_40:
    temp_r4_3 = (u8 *)&lbl_802A2B60 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2))) {
        goto block_42;
    }
    var_r5 |= (s8) M2C_FIELD(temp_r4_3, u8 *, 0x15) == 0;
block_42:
    temp_r4_4 = temp_r4_3 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4))) {
        goto block_44;
    }
    var_r5 |= (s8) M2C_FIELD(temp_r4_4, u8 *, 0x15) == 0;
block_44:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8))) {
        goto block_46;
    }
    var_r5 |= (s8) M2C_FIELD((temp_r4_4 + 0x48), u8 *, 0x15) == 0;
block_46:
    if (var_r5 == 0) {
        goto block_48;
    }
    var_r3 = fn_800902B0(temp_r31, 0xBU, (u32) lbl_80385F14);
    goto block_127;
block_48:
    var_r3 = fn_800902B0(temp_r31, (u32) *((u8 *)&lbl_8022CC50 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) * 2)), (u32) lbl_80385F14);
    goto block_127;
block_49:
    if ((s16) M2C_FIELD(temp_r31, s16 *, 0x48) != 2) {
        goto block_127;
    }
    temp_r3 = M2C_FIELD((temp_r31 + ((1 - lbl_80385F14) * 4)), void **, 0x38);
    if (temp_r3 == NULL) {
        goto block_52;
    }
    M2C_FIELD(temp_r3, s16 *, 0x3E) = 0;
block_52:
    temp_r29_2 = M2C_FIELD((temp_r31 + (lbl_80385F14 * 4)), void **, 0x38);
    if (temp_r29_2 == NULL) {
        goto block_57;
    }
    temp_r0_3 = M2C_FIELD(temp_r29_2, s16 *, 0x3E);
    if (temp_r0_3 == 2) {
        goto block_55;
    }
    if (temp_r0_3 != 1) {
        goto block_56;
    }
block_55:
    fn_8018E0AC((u32) M2C_FIELD(temp_r29_2, s16 *, 0x38));
    M2C_FIELD(temp_r29_2, s16 *, 0x3E) = 3;
    goto block_57;
block_56:
    fn_8001747C(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
block_57:
    var_r5_2 = 0;
    if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 7) {
        goto block_83;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) == 3) {
        goto block_83;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) >= 3) {
        goto block_63;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) == 1) {
        goto block_65;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) >= 1) {
        goto block_73;
    }
    goto block_83;
block_63:
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) >= 5) {
        goto block_83;
    }
    goto block_75;
block_65:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0))) {
        goto block_67;
    }
    var_r5_2 = (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x17);
block_67:
    temp_r4_5 = (u8 *)&lbl_802A2B60 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2))) {
        goto block_69;
    }
    var_r5_2 |= (s8) M2C_FIELD(temp_r4_5, u8 *, 0x17);
block_69:
    temp_r4_6 = temp_r4_5 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4))) {
        goto block_71;
    }
    var_r5_2 |= (s8) M2C_FIELD(temp_r4_6, u8 *, 0x17);
block_71:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8))) {
        goto block_36;
    }
    var_r5_2 |= (s8) M2C_FIELD((temp_r4_6 + 0x48), u8 *, 0x17);
    goto block_83;
block_73:
    if (!(M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) < lbl_803885BC)) {
        goto block_83;
    }
    var_r5_2 = 1;
    goto block_83;
block_75:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0))) {
        goto block_109;
    }
    var_r5_2 = (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) == 0;
block_77:
    temp_r4_7 = (u8 *)&lbl_802A2B60 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2))) {
        goto block_79;
    }
    var_r5_2 |= (s8) M2C_FIELD(temp_r4_7, u8 *, 0x15) == 0;
block_79:
    temp_r4_8 = temp_r4_7 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4))) {
        goto block_81;
    }
    var_r5_2 |= (s8) M2C_FIELD(temp_r4_8, u8 *, 0x15) == 0;
block_81:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8))) {
        goto block_83;
    }
    var_r5_2 |= (s8) M2C_FIELD((temp_r4_8 + 0x48), u8 *, 0x15) == 0;
block_83:
    if (var_r5_2 == 0) {
        goto block_85;
    }
    M2C_FIELD(temp_r31, s16 *, 0x46) = 5;
    goto block_86;
block_85:
    M2C_FIELD(temp_r31, s16 *, 0x46) = 4;
block_86:
    var_r3 = fn_8001747C(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_127;
block_87:
    var_r5_3 = 0;
    if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 7) {
        goto block_113;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) == 3) {
        goto block_113;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) >= 3) {
        goto block_93;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) == 1) {
        goto block_95;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) >= 1) {
        goto block_103;
    }
    goto block_113;
block_93:
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 1) >= 5) {
        goto block_113;
    }
    goto block_105;
block_95:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0))) {
        goto block_97;
    }
    var_r5_3 = (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x17);
block_97:
    temp_r4_9 = (u8 *)&lbl_802A2B60 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2))) {
        goto block_99;
    }
    var_r5_3 |= (s8) M2C_FIELD(temp_r4_9, u8 *, 0x17);
block_99:
    temp_r4_10 = temp_r4_9 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4))) {
        goto block_101;
    }
    var_r5_3 |= (s8) M2C_FIELD(temp_r4_10, u8 *, 0x17);
block_101:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8))) {
        goto block_113;
    }
    var_r5_3 |= (s8) M2C_FIELD((temp_r4_10 + 0x48), u8 *, 0x17);
    goto block_113;
block_103:
    if (!(M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) < lbl_803885BC)) {
        goto block_113;
    }
    var_r5_3 = 1;
    goto block_113;
block_105:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0))) {
        goto block_107;
    }
    var_r5_3 = (s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) == 0;
block_107:
    temp_r4_11 = (u8 *)&lbl_802A2B60 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2))) {
        goto block_77;
    }
    var_r5_3 |= (s8) M2C_FIELD(temp_r4_11, u8 *, 0x15) == 0;
block_109:
    temp_r4_12 = temp_r4_11 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4))) {
        goto block_111;
    }
    var_r5_3 |= (s8) M2C_FIELD(temp_r4_12, u8 *, 0x15) == 0;
block_111:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8))) {
        goto block_113;
    }
    var_r5_3 |= (s8) M2C_FIELD((temp_r4_12 + 0x48), u8 *, 0x15) == 0;
block_113:
    if (var_r5_3 == 0) {
        goto block_117;
    }
    temp_r3_2 = M2C_FIELD((temp_r31 + (lbl_80385F14 * 4)), void **, 0x38);
    if (temp_r3_2 == NULL) {
        goto block_116;
    }
    M2C_FIELD(temp_r3_2, s16 *, 0x3E) = 0;
block_116:
    temp_r0_4 = 1 - lbl_80385F14;
    lbl_80385F14 = temp_r0_4;
    fn_80090154(temp_r31, 0xBU, (u32) temp_r0_4);
    M2C_FIELD(temp_r31, s16 *, 0x46) = 5;
block_117:
    var_r3 = (u32) &lbl_802A2B60;
    if ((u16) M2C_FIELD((u32) &lbl_802A2B60, u16 *, 0x148) != 0) {
        goto block_127;
    }
    if ((u8) M2C_FIELD((u32) &lbl_802A2B60, u8 *, 0x142) < 6U) {
        goto block_127;
    }
    temp_r3_3 = M2C_FIELD((temp_r31 + (lbl_80385F14 * 4)), void **, 0x38);
    if (temp_r3_3 == NULL) {
        goto block_121;
    }
    M2C_FIELD(temp_r3_3, s16 *, 0x3E) = 0;
block_121:
    temp_r0_5 = 1 - lbl_80385F14;
    lbl_80385F14 = temp_r0_5;
    var_r3 = fn_80090154(temp_r31, 2U, (u32) temp_r0_5);
    M2C_FIELD(temp_r31, s16 *, 0x46) = 6;
    goto block_127;
block_122:
    var_r3 = (u32) &lbl_802A2B60;
    if ((u16) M2C_FIELD((u32) &lbl_802A2B60, u16 *, 0x148) != 0) {
        goto block_127;
    }
    if ((u8) M2C_FIELD((u32) &lbl_802A2B60, u8 *, 0x142) < 6U) {
        goto block_127;
    }
    temp_r3_4 = M2C_FIELD((temp_r31 + (lbl_80385F14 * 4)), void **, 0x38);
    if (temp_r3_4 == NULL) {
        goto block_126;
    }
    M2C_FIELD(temp_r3_4, s16 *, 0x3E) = 0;
block_126:
    temp_r0_6 = 1 - lbl_80385F14;
    lbl_80385F14 = temp_r0_6;
    /* add `extern f32 fn_80090154(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80090154(temp_r31, 2U, (u32) temp_r0_6);
    M2C_FIELD(temp_r31, s16 *, 0x46) = 6;
block_127:
    M2C_FIELD(temp_r31, s16 *, 0x48) = 0;
    return var_r3;
}
