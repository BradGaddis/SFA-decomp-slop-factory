#include "types.h"

extern f32 fn_80011C68();                         /* extern */
extern void *lbl_80385EEC;
extern const f32 lbl_80388508;
extern f32 lbl_8038850C;
extern const f32 lbl_80388524;
extern f32 lbl_80388528;
extern const f32 lbl_8038852C;

u32 fn_8008B92C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, s32 arg_sp8) {
    M2C_UNK sp8;
    M2C_UNK *var_r3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f28;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f11;
    f32 var_f16;
    f32 var_f17;
    f32 var_f18;
    f32 var_f19;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    f32 var_f23;
    f32 var_f23_2;
    f32 var_f24;
    f32 var_f25;
    f32 var_f25_2;
    f32 var_f26;
    f32 var_f27;
    f32 var_f27_2;
    f32 temp_f3_3;
    f32 var_f29;
    f32 var_f2;
    f32 var_f30;
    f32 var_f31;
    f32 var_f3;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f5;
    f32 var_f5_2;
    f32 var_f6;
    f32 var_f6_2;
    f32 var_f7;
    f32 var_f8;
    f32 var_f9;
    s32 temp_r0;
    s32 temp_ret;
    u8 *var_r31;
    s32 var_r30;

    var_f31 = lbl_8038850C;
    var_f19 = var_f31;
    var_f17 = var_f31;
    var_r31 = M2C_FIELD(lbl_80385EEC, void **, 0x18);
    var_f16 = var_f31;
    var_f23 = var_f31;
    var_f25 = var_f31;
    var_f27 = var_f31;
    var_f18 = var_f31;
    var_f20 = var_f31;
    var_f22 = var_f31;
    var_r30 = 0;
    var_f24 = var_f31;
    var_f26 = var_f31;
    var_f28 = var_f31;
    var_f30 = var_f31;
    var_f29 = var_f31;
    var_f21 = var_f31;
    goto loop_41;
block_1:
    if (!(M2C_FIELD(var_r31, u8 *, 0x100) & 1)) {
        goto block_40;
    }
    if ((s16) M2C_FIELD(var_r31, s16 *, 0xEA) > 5) {
        goto block_40;
    }
    if (arg_sp8 != (s16) M2C_FIELD(var_r31, s16 *, 0xE8)) {
        goto block_40;
    }
    if (!(M2C_FIELD(var_r31, f32 *, 0xCC) > lbl_8038850C)) {
        goto block_40;
    }
    if (arg6 == 0) {
        goto block_7;
    }
    if (arg6 == (u32) M2C_FIELD(var_r31, u32 *, 0xC0)) {
        goto block_40;
    }
block_7:
    if (!(arg7 & M2C_FIELD(var_r31, s16 *, 0xFE))) {
        goto block_40;
    }
    /* add `extern f32 fn_8008AF3C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8008AF3C(var_r31, (void *) arg0);
    if (temp_ret == 0) {
        goto block_40;
    }
    if ((u32) M2C_FIELD(var_r31, u32 *, 0xC4) == 0U) {
        goto block_11;
    }
    fn_800134B4((*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r3 = &sp8;
    goto block_14;
block_11:
    if ((u32) M2C_FIELD(var_r31, u32 *, 0xC8) == 0U) {
        goto block_13;
    }
    fn_800134B4(fn_80011C68(&sp8), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r3 = &sp8;
    goto block_14;
block_13:
    var_r3 = (int *) (var_r31 + 0x60);
block_14:
    temp_f3 = M2C_FIELD(var_r31, f32 *, 0xCC);
    temp_f2 = M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(var_r3, f32 *, 0x28);
    temp_f7 = temp_f3 * temp_f3;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(var_r3, f32 *, 0x24);
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(var_r3, f32 *, 0x2C);
    temp_f8 = (temp_f3_2 * temp_f3_2) + ((temp_f0 * temp_f0) + (temp_f2 * temp_f2));
    if (!(temp_f8 < temp_f7)) {
        goto block_40;
    }
    var_f4 = lbl_8038850C;
    if (!(temp_f8 > var_f4)) {
        goto block_17;
    }
    temp_f6 = (f32) __frsqrte(temp_f8);
    var_f4 = temp_f0 * temp_f6;
    var_f5 = temp_f2 * temp_f6;
    var_f6 = temp_f3_2 * temp_f6;
    goto block_18;
block_17:
    var_f5 = lbl_80388524;
    var_f6 = var_f4;
block_18:
    var_f11 = lbl_80388508;
    temp_f12 = M2C_FIELD(var_r31, f32 *, 0xD0);
    temp_f10 = var_f11 - ((temp_f8 * temp_f8) / (temp_f7 * temp_f7));
    if (!(temp_f12 > lbl_8038850C)) {
        goto block_20;
    }
    temp_f8_2 = M2C_FIELD(var_r3, f32 *, 0x1C);
    temp_f7_2 = M2C_FIELD(var_r3, f32 *, 0x18);
    temp_f9 = M2C_FIELD(var_r3, f32 *, 0x20);
    temp_f12_2 = (temp_f3_2 * temp_f9) + ((temp_f0 * temp_f7_2) + (temp_f2 * temp_f8_2));
    temp_f8_3 = -((temp_f8_2 * temp_f12_2) - temp_f2);
    temp_f2_2 = -((temp_f7_2 * temp_f12_2) - temp_f0);
    temp_f3_3 = -((temp_f9 * temp_f12_2) - temp_f3_2);
    temp_f0_2 = ((temp_f3_3 * temp_f3_3) + ((temp_f2_2 * temp_f2_2) + (temp_f8_3 * temp_f8_3))) * __fres(temp_f12 * temp_f12);
    var_f11 = -((temp_f0_2 * temp_f0_2) - var_f11);
block_20:
    temp_f3_4 = ((var_f6 * M2C_FIELD(var_r3, f32 *, 0x20)) + ((var_f4 * M2C_FIELD(var_r3, f32 *, 0x18)) + (var_f5 * M2C_FIELD(var_r3, f32 *, 0x1C)))) - M2C_FIELD(var_r31, f32 *, 0xE4);
    if (!(temp_f3_4 > lbl_8038850C)) {
        goto block_22;
    }
    var_f0 = __fres((lbl_80388528 * temp_f3_4) + lbl_80388508);
    goto block_23;
block_22:
    var_f0 = lbl_80388508;
block_23:
    temp_f10_2 = temp_f10 * var_f11 * M2C_FIELD(var_r31, f32 *, 0x5C) * var_f0;
    if (!(temp_f10_2 > lbl_8038852C)) {
        goto block_40;
    }
    temp_r0 = M2C_FIELD(var_r31, s16 *, 0xEA);
    temp_f7_3 = temp_f10_2 * temp_f10_2;
    if (temp_r0 >= 3) {
        goto block_27;
    }
    if (temp_r0 == 0) {
        goto block_28;
    }
    goto block_29;
block_27:
    if (temp_r0 >= 5) {
        goto block_29;
    }
block_28:
    var_f19 += temp_f10_2;
    var_f16 += temp_f7_3;
    var_f30 += M2C_FIELD(var_r31, f32 *, 0x50) * temp_f7_3;
    var_f29 += M2C_FIELD(var_r31, f32 *, 0x54) * temp_f7_3;
    var_f21 += M2C_FIELD(var_r31, f32 *, 0x58) * temp_f7_3;
block_29:
    if (temp_r0 == 3) {
        goto block_37;
    }
    if (temp_r0 >= 3) {
        goto block_34;
    }
    if (temp_r0 == 1) {
        goto block_37;
    }
    if (temp_r0 >= 1) {
        goto block_38;
    }
    goto block_40;
block_34:
    if (temp_r0 == 5) {
        goto block_39;
    }
    if (temp_r0 >= 5) {
        goto block_40;
    }
    goto block_38;
block_37:
    var_f31 += temp_f10_2;
    var_f17 += temp_f7_3;
    temp_f4 = M2C_FIELD(var_r31, f32 *, 0x38) * temp_f7_3;
    temp_f5 = M2C_FIELD(var_r31, f32 *, 0x3C) * temp_f7_3;
    temp_f6_2 = M2C_FIELD(var_r31, f32 *, 0x40) * temp_f7_3;
    var_f23 = -((M2C_FIELD(var_r3, f32 *, 0x18) * temp_f10_2) - var_f23);
    var_f25 = -((M2C_FIELD(var_r3, f32 *, 0x1C) * temp_f10_2) - var_f25);
    var_f27 = -((M2C_FIELD(var_r3, f32 *, 0x20) * temp_f10_2) - var_f27);
    var_f18 += temp_f4;
    var_f20 += temp_f5;
    var_f22 += temp_f6_2;
    var_f24 += temp_f4;
    var_f26 += temp_f5;
    var_f28 += temp_f6_2;
    goto block_40;
block_38:
    var_f23 += var_f4 * temp_f10_2;
    var_f25 += var_f5 * temp_f10_2;
    temp_f3_5 = M2C_FIELD(var_r31, f32 *, 0x38) * temp_f7_3;
    temp_f2_3 = M2C_FIELD(var_r31, f32 *, 0x3C) * temp_f7_3;
    temp_f0_3 = M2C_FIELD(var_r31, f32 *, 0x40) * temp_f7_3;
    var_f27 += var_f6 * temp_f10_2;
    var_f18 += temp_f3_5;
    var_f20 += temp_f2_3;
    var_f22 += temp_f0_3;
    var_f24 += temp_f3_5;
    var_f26 += temp_f2_3;
    var_f28 += temp_f0_3;
    var_f31 += temp_f10_2;
    var_f17 += temp_f7_3;
    goto block_40;
block_39:
    var_f30 += (lbl_80388508 - M2C_FIELD(var_r31, f32 *, 0x50)) * temp_f7_3;
    var_f29 += (lbl_80388508 - M2C_FIELD(var_r31, f32 *, 0x54)) * temp_f7_3;
    var_f21 += (lbl_80388508 - M2C_FIELD(var_r31, f32 *, 0x58)) * temp_f7_3;
    var_f18 += (lbl_80388508 - M2C_FIELD(var_r31, f32 *, 0x38)) * temp_f7_3;
    var_f20 += (lbl_80388508 - M2C_FIELD(var_r31, f32 *, 0x3C)) * temp_f7_3;
    var_f22 += (lbl_80388508 - M2C_FIELD(var_r31, f32 *, 0x40)) * temp_f7_3;
    var_f24 += (lbl_80388508 - M2C_FIELD(var_r31, f32 *, 0x44)) * temp_f7_3;
    var_f26 += (lbl_80388508 - M2C_FIELD(var_r31, f32 *, 0x48)) * temp_f7_3;
    var_f28 += (lbl_80388508 - M2C_FIELD(var_r31, f32 *, 0x4C)) * temp_f7_3;
block_40:
    var_r31 = M2C_FIELD(var_r31, void **, 0x18);
    var_r30 += 1;
loop_41:
    if (var_r30 < (s32) M2C_FIELD(lbl_80385EEC, u16 *, 8)) {
        goto block_1;
    }
    if (!(var_f31 > lbl_8038850C)) {
        goto block_44;
    }
    temp_f0_4 = __fres(var_f31);
    var_f18 *= temp_f0_4;
    var_f20 *= temp_f0_4;
    var_f22 *= temp_f0_4;
    var_f24 *= temp_f0_4;
    var_f26 *= temp_f0_4;
    var_f28 *= temp_f0_4;
    var_f31 = var_f17 * temp_f0_4;
block_44:
    if (!(var_f19 > lbl_8038850C)) {
        goto block_46;
    }
    temp_f0_5 = __fres(var_f19);
    var_f30 *= temp_f0_5;
    var_f29 *= temp_f0_5;
    var_f21 *= temp_f0_5;
    var_f19 = var_f16 * temp_f0_5;
block_46:
    temp_f2_4 = (var_f27 * var_f27) + ((var_f23 * var_f23) + (var_f25 * var_f25));
    if (!(temp_f2_4 > lbl_8038850C)) {
        goto block_48;
    }
    temp_f0_6 = (f32) __frsqrte(temp_f2_4);
    var_f23_2 = var_f23 * temp_f0_6;
    var_f25_2 = var_f25 * temp_f0_6;
    var_f27_2 = temp_f0_6 * var_f27;
    goto block_49;
block_48:
    var_f23_2 = lbl_8038850C;
    var_f25_2 = lbl_80388524;
    var_f27_2 = lbl_8038850C;
block_49:
    var_f0_2 = lbl_8038850C;
    if (!(var_f18 < var_f0_2)) {
        goto block_51;
    }
    goto block_54;
block_51:
    var_f0_2 = lbl_80388508;
    if (!(var_f18 > var_f0_2)) {
        goto block_53;
    }
    goto block_54;
block_53:
    var_f0_2 = var_f18;
block_54:
    var_f2 = lbl_8038850C;
    if (!(var_f20 < var_f2)) {
        goto block_56;
    }
    goto block_59;
block_56:
    var_f2 = lbl_80388508;
    if (!(var_f20 > var_f2)) {
        goto block_58;
    }
    goto block_59;
block_58:
    var_f2 = var_f20;
block_59:
    var_f3 = lbl_8038850C;
    if (!(var_f22 < var_f3)) {
        goto block_61;
    }
    goto block_64;
block_61:
    var_f3 = lbl_80388508;
    if (!(var_f22 > var_f3)) {
        goto block_63;
    }
    goto block_64;
block_63:
    var_f3 = var_f22;
block_64:
    var_f4_2 = lbl_8038850C;
    if (!(var_f24 < var_f4_2)) {
        goto block_66;
    }
    goto block_69;
block_66:
    var_f4_2 = lbl_80388508;
    if (!(var_f24 > var_f4_2)) {
        goto block_68;
    }
    goto block_69;
block_68:
    var_f4_2 = var_f24;
block_69:
    var_f5_2 = lbl_8038850C;
    if (!(var_f26 < var_f5_2)) {
        goto block_71;
    }
    goto block_74;
block_71:
    var_f5_2 = lbl_80388508;
    if (!(var_f26 > var_f5_2)) {
        goto block_73;
    }
    goto block_74;
block_73:
    var_f5_2 = var_f26;
block_74:
    var_f6_2 = lbl_8038850C;
    if (!(var_f28 < var_f6_2)) {
        goto block_76;
    }
    goto block_79;
block_76:
    var_f6_2 = lbl_80388508;
    if (!(var_f28 > var_f6_2)) {
        goto block_78;
    }
    goto block_79;
block_78:
    var_f6_2 = var_f28;
block_79:
    var_f7 = lbl_8038850C;
    if (!(var_f30 < var_f7)) {
        goto block_81;
    }
    goto block_84;
block_81:
    var_f7 = lbl_80388508;
    if (!(var_f30 > var_f7)) {
        goto block_83;
    }
    goto block_84;
block_83:
    var_f7 = var_f30;
block_84:
    var_f8 = lbl_8038850C;
    if (!(var_f29 < var_f8)) {
        goto block_86;
    }
    goto block_89;
block_86:
    var_f8 = lbl_80388508;
    if (!(var_f29 > var_f8)) {
        goto block_88;
    }
    goto block_89;
block_88:
    var_f8 = var_f29;
block_89:
    var_f9 = lbl_8038850C;
    if (!(var_f21 < var_f9)) {
        goto block_91;
    }
    goto block_94;
block_91:
    var_f9 = lbl_80388508;
    if (!(var_f21 > var_f9)) {
        goto block_93;
    }
    goto block_94;
block_93:
    var_f9 = var_f21;
block_94:
    M2C_FIELD(arg2, f32 *, 0) = var_f23_2;
    M2C_FIELD(arg2, f32 *, 4) = var_f25_2;
    M2C_FIELD(arg2, f32 *, 8) = var_f27_2;
    M2C_FIELD(arg1, f32 *, 0) = var_f0_2;
    M2C_FIELD(arg1, f32 *, 4) = var_f2;
    M2C_FIELD(arg1, f32 *, 8) = var_f3;
    M2C_FIELD(arg1, f32 *, 0xC) = var_f4_2;
    M2C_FIELD(arg1, f32 *, 0x10) = var_f5_2;
    M2C_FIELD(arg1, f32 *, 0x14) = var_f6_2;
    M2C_FIELD(arg4, M2C_UNK *, 0) = var_f31;
    M2C_FIELD(arg5, M2C_UNK *, 0) = var_f19;
    if (arg_sp8 != 0) {
        goto block_96;
    }
    M2C_FIELD(arg3, f32 *, 0) = var_f7;
    M2C_FIELD(arg3, f32 *, 4) = var_f8;
    M2C_FIELD(arg3, f32 *, 8) = var_f9;
    return (u32) lbl_80385EEC;
block_96:
    if (arg3 == 0) {
        goto block_98;
    }
    M2C_FIELD(arg3, f32 *, 0) = var_f7;
    M2C_FIELD(arg3, f32 *, 4) = var_f8;
    M2C_FIELD(arg3, f32 *, 8) = var_f9;
block_98:
    return (u32) lbl_80385EEC;
}
