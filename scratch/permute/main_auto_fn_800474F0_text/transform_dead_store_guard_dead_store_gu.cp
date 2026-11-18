#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_803876A8;
extern "C" const f32 lbl_803876AC;
extern "C" const f32 lbl_803876BC;
extern "C" f32 lbl_803876C4;
extern "C" f32 lbl_803876D0;
extern "C" const f32 lbl_803876D4;
extern "C" const f32 lbl_803876D8;
extern "C" const f32 lbl_803876E4;
extern "C" const f32 lbl_80387708;
extern "C" f32 lbl_8038770C;

extern "C" u32 fn_800474F0(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f1;
    s32 temp_r6_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f2;
    f32 var_f2_2;
    s16 var_r0;
    s32 temp_r6;
    f32 var_f1_2;
    s32 temp_r7;
    u8 temp_r8;
    void *temp_r4;

    temp_r8 = M2C_FIELD(arg0, u8 *, 0xE6);
    if (temp_r8 < 4U) {
        goto block_2;
    }
    M2C_FIELD(arg0, void **, 0x128) = NULL;
    M2C_FIELD(arg0, s16 *, 0x132) = 0;
    if (M2C_FIELD(arg0, s16 *, 0x132)) M2C_FIELD(arg0, f32 *, 0x140) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_803876A8;
    return arg0;
block_2:
    var_r0 = 0;
    temp_r4 = (u8 *)&lbl_8029A8B0 + (temp_r8 * 0x98);
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x20) {
        goto block_99;
    }
    var_f1 = lbl_803876D4;
    M2C_FIELD(arg0, u8 *, 0x12D) = (u8) (M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r8 * 7)), u8 *, 0x122) == 0);
    temp_f2 = (f32) M2C_FIELD(temp_r4, s16 *, 0x5A) / lbl_80387708;
    if (!(var_f1 > temp_f2)) {
        goto block_5;
    }
    goto block_6;
block_5:
    var_f1 = temp_f2;
block_6:
    var_f0 = lbl_803876AC;
    if (!(var_f1 > var_f0)) {
        goto block_8;
    }
    goto block_11;
block_8:
    var_f0 = lbl_803876D4;
    if (!(var_f0 > temp_f2)) {
        goto block_10;
    }
    goto block_11;
block_10:
    var_f0 = temp_f2;
block_11:
    M2C_FIELD(arg0, f32 *, 0x134) = var_f0;
    var_f2 = (f32) M2C_FIELD(temp_r4, s16 *, 0x5C) / lbl_80387708;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x12D) != 0) {
        goto block_13;
    }
    var_f2 = -var_f2;
block_13:
    var_f1_2 = lbl_803876D4;
    if (!(var_f1_2 > var_f2)) {
        goto block_15;
    }
    goto block_16;
block_15:
    var_f1_2 = var_f2;
block_16:
    var_f0_2 = lbl_803876AC;
    if (!(var_f1_2 > var_f0_2)) {
        goto block_18;
    }
    goto block_21;
block_18:
    var_f0_2 = lbl_803876D4;
    if (!(var_f0_2 > var_f2)) {
        goto block_20;
    }
    goto block_21;
block_20:
    var_f0_2 = var_f2;
block_21:
    M2C_FIELD(arg0, f32 *, 0x138) = var_f0_2;
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) - lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) - lbl_80385B08);
    if (!(M2C_FIELD(temp_r4, s32 *, 0x10) & 0x100)) {
        goto block_24;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x144) < lbl_803876A8)) {
        goto block_24;
    }
    var_r0 = 1;
block_24:
    if (!(M2C_FIELD(temp_r4, s32 *, 8) & 0x100)) {
        goto block_30;
    }
    var_f2_2 = lbl_803876C4;
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) (M2C_FIELD(arg0, f32 *, 0x14C) + lbl_80385B08);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x14C);
    if (!(temp_f0 > var_f2_2)) {
        goto block_27;
    }
    goto block_28;
block_27:
    var_f2_2 = temp_f0;
block_28:
    M2C_FIELD(arg0, f32 *, 0x14C) = var_f2_2;
    if (!(M2C_FIELD(arg0, f32 *, 0x14C) > lbl_803876E4)) {
        goto block_32;
    }
    var_r0 |= 2;
    goto block_32;
block_30:
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) (M2C_FIELD(arg0, f32 *, 0x14C) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x14C) < lbl_803876AC)) {
        goto block_32;
    }
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) lbl_803876A8;
block_32:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x14C) != lbl_803876AC) {
        goto block_34;
    }
    var_r0 |= 4;
block_34:
    temp_r7 = M2C_FIELD(temp_r4, s32 *, 0x10);
    if (!(temp_r7 & 0x100)) {
        goto block_37;
    }
    if (!(var_r0 & 4)) {
        goto block_37;
    }
    var_r0 |= 8;
block_37:
    if (!(temp_r7 & 0x200)) {
        goto block_40;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x148) < lbl_803876A8)) {
        goto block_40;
    }
    var_r0 |= 0x10;
block_40:
    if (!(temp_r7 & 0x800)) {
        goto block_42;
    }
    var_r0 |= 0x20;
block_42:
    temp_f1 = (f32) M2C_FIELD(temp_r4, s16 *, 0x58) / lbl_80387708;
    if (!(temp_f1 > lbl_803876D0)) {
        goto block_44;
    }
    var_r0 |= 0x40;
block_44:
    if (!(temp_f1 < lbl_8038770C)) {
        goto block_46;
    }
    var_r0 |= 0x80;
block_46:
    if (M2C_FIELD(temp_r4, s32 *, 8) & 3) {
        goto block_51;
    }
    if (!(temp_r7 & 4)) {
        goto block_49;
    }
    var_r0 |= 0x100;
block_49:
    if (!(temp_r7 & 8)) {
        goto block_51;
    }
    var_r0 |= 0x200;
block_51:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x12C) != 0) {
        goto block_66;
    }
    if (!(temp_r7 & 0x400)) {
        goto block_54;
    }
    var_r0 |= 0x400;
block_54:
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) ((f32) (M2C_FIELD(temp_r4, s16 *, 0x70) - M2C_FIELD(temp_r4, s16 *, 0x6E)) / lbl_80387708);
    temp_r6 = M2C_FIELD(temp_r4, s32 *, 0x10);
    if (!(temp_r6 & 0x40)) {
        goto block_56;
    }
    var_r0 |= 0x800;
block_56:
    if (!(temp_r6 & 0x20)) {
        goto block_58;
    }
    var_r0 |= 0x1000;
block_58:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
        goto block_99;
    }
    if (!(M2C_FIELD(temp_r4, s32 *, 8) & 0x10)) {
        goto block_61;
    }
    var_r0 |= 0x2000;
block_61:
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) (M2C_FIELD(arg0, f32 *, 0x150) - lbl_80385B08);
    if (!(M2C_FIELD(temp_r4, s32 *, 0x10) & 0x10)) {
        goto block_63;
    }
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) lbl_803876BC;
    goto block_99;
block_63:
    if (!(M2C_FIELD(temp_r4, s32 *, 0x14) & 0x10)) {
        goto block_99;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x150) > lbl_803876A8)) {
        goto block_99;
    }
    var_r0 |= 0x4000;
    goto block_99;
block_66:
    var_f1_3 = lbl_803876A8;
    temp_f2_2 = (f32) M2C_FIELD(temp_r4, s16 *, 0x70) / lbl_80387708;
    if (!(var_f1_3 > temp_f2_2)) {
        goto block_68;
    }
    goto block_69;
block_68:
    var_f1_3 = temp_f2_2;
block_69:
    var_f0_3 = lbl_803876AC;
    if (!(var_f1_3 > var_f0_3)) {
        goto block_71;
    }
    goto block_74;
block_71:
    var_f0_3 = lbl_803876A8;
    if (!(var_f0_3 > temp_f2_2)) {
        goto block_73;
    }
    goto block_74;
block_73:
    var_f0_3 = temp_f2_2;
block_74:
    M2C_FIELD(arg0, f32 *, 0x140) = var_f0_3;
    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x134);
    if (!(temp_f2_3 < lbl_803876A8)) {
        goto block_76;
    }
    var_f1_4 = -temp_f2_3;
    goto block_77;
block_76:
    var_f1_4 = temp_f2_3;
block_77:
    if (!(var_f1_4 > lbl_803876D8)) {
        goto block_81;
    }
    if (!(temp_f2_3 < lbl_803876A8)) {
        goto block_80;
    }
    M2C_FIELD(arg0, u8 *, 0x130) = 0U;
    goto block_81;
block_80:
    M2C_FIELD(arg0, u8 *, 0x130) = 1U;
block_81:
    var_f1_5 = (f32) M2C_FIELD(temp_r4, s16 *, 0x6E) / lbl_80387708;
    if (!(var_f1_5 < lbl_803876A8)) {
        goto block_83;
    }
    var_f1_5 = -var_f1_5;
block_83:
    if (!(var_f1_5 < lbl_803876BC)) {
        goto block_85;
    }
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, u8 *, 0x12F) = 0U;
    goto block_90;
block_85:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x12F) != 0) {
        goto block_87;
    }
    M2C_FIELD(arg0, u8 *, 0x12F) = (u8) (M2C_FIELD(arg0, u8 *, 0x130) + 1);
block_87:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x12F) != 1) {
        goto block_89;
    }
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) lbl_803876D4;
    goto block_90;
block_89:
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) lbl_803876AC;
block_90:
    temp_r6_2 = M2C_FIELD(temp_r4, s32 *, 0x10);
    if (!(temp_r6_2 & 0x40)) {
        goto block_94;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x13C) != lbl_803876A8) {
        goto block_93;
    }
    var_r0 |= 0x800;
    goto block_94;
block_93:
    var_r0 |= 0x1000;
block_94:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
        goto block_99;
    }
    if (!(M2C_FIELD(temp_r4, s32 *, 8) & 0x400)) {
        goto block_97;
    }
    var_r0 |= 0x2000;
block_97:
    if (!(temp_r6_2 & 0x10)) {
        goto block_99;
    }
    var_r0 |= 0x4000;
block_99:
    M2C_FIELD(arg0, void **, 0x128) = temp_r4;
    M2C_FIELD(arg0, s16 *, 0x132) = var_r0;
    return arg0;
}
