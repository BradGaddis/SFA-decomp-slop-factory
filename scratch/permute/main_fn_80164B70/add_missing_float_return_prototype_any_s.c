#include "types.h"

extern M2C_UNK fn_801818A4();                              /* extern */
extern M2C_UNK memcpy();      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA380;
__declspec(section ".data") extern M2C_UNK lbl_802FA3C0;
__declspec(section ".data") extern M2C_UNK lbl_802FA400;
extern u32 lbl_80385938;
extern s32 lbl_80385940;
extern s32 lbl_80385944;
extern s32 lbl_80385948;
extern s32 lbl_8038594C;
extern f32 lbl_803868F0;
extern f32 lbl_803868F4;
extern f32 lbl_80386944;
extern s32 lbl_80386A68;
extern u32 lbl_80386A6C;
extern const f32 lbl_8038AC60;
extern const f32 lbl_8038AC64;
extern const f32 lbl_8038AC6C;
extern const f32 lbl_8038AC70;

void fn_80164B70(u32 arg0, u32 arg1) {
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    f32 sp44;
    M2C_UNK sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    s32 temp_r0_2;
    s32 var_r0;
    s32 var_r25_2;
    u16 temp_r24;
    u32 temp_r0;
    u32 var_r0_2;
    u32 var_r25;
    u8 var_r26;
    void *temp_r22;
    u8 *var_r23;
    u8 *var_r27;

    var_r25 = arg0;
    if ((u8) M2C_FIELD(arg0, u8 *, 8) >= 4U) {
        goto block_3;
    }
    temp_r0 = M2C_FIELD(var_r25, u32 *, 0xC);
    if (!temp_r0) {
        goto block_3;
    }
    var_r25 = temp_r0;
block_3:
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0) != lbl_8038AC60) {
        goto block_16;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) != lbl_8038AC60) {
        goto block_16;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) != lbl_8038AC60) {
        goto block_16;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) != lbl_8038AC60) {
        goto block_16;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) != lbl_8038AC60) {
        goto block_16;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) != lbl_8038AC60) {
        goto block_16;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) != lbl_8038AC60) {
        goto block_16;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) != lbl_8038AC60) {
        goto block_16;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) != lbl_8038AC60) {
        goto block_16;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) != lbl_8038AC60) {
        goto block_16;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) != lbl_8038AC60) {
        goto block_16;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) != lbl_8038AC60) {
        goto block_16;
    }
    var_r0 = -1;
    goto block_17;
block_16:
    fn_8015CE60(lbl_8038AC60, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015CD34();
    fn_8015D214((s32) &lbl_802FA3C0);
    fn_8015DD34(((s32)0), ((s32)0), ((s32)0));
    fn_8015DCC8();
    fn_8015D25C(&lbl_802FA400);
    fn_8015CD98();
    fn_8015CE60(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r0 = 0;
block_17:
    if (var_r0 != 0) {
        goto block_76;
    }
    temp_r24 = M2C_FIELD(var_r25, u16 *, 0xA);
    var_r23 = (unsigned char *) (var_r25 + 0x20);
    var_r25_2 = 0;
    goto loop_75;
block_19:
    temp_f1 = M2C_FIELD(var_r23, f32 *, 4);
    temp_f2 = M2C_FIELD(var_r23, f32 *, 0);
    temp_f3 = M2C_FIELD(var_r23, f32 *, 8);
    temp_f31 = M2C_FIELD(&lbl_802FA3C0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA3C0, f32 *, 0x18) * temp_f1)));
    if ((u32) lbl_80385938 != 1U) {
        goto block_22;
    }
    ((s32)0);
    if ((temp_f31 - M2C_FIELD(var_r23, f32 *, 0xC)) != lbl_8038AC60) {
        goto block_35;
    }
    var_r0_2 = 1U;
    goto block_36;
block_22:
    if ((u32) lbl_80385938 != 2U) {
        goto block_35;
    }
    temp_f0 = M2C_FIELD(var_r23, f32 *, 0xC);
    ((s32)0);
    if ((temp_f31 - temp_f0) != lbl_803868F4) {
        goto block_25;
    }
    var_r0_2 = 1U;
    goto block_36;
block_25:
    ((s32)0);
    if ((temp_f31 + temp_f0) != lbl_803868F0) {
        goto block_27;
    }
    var_r0_2 = 1U;
    goto block_36;
block_27:
    ((s32)0);
    if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x30) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x20) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x10) * temp_f1)))) != temp_f0) {
        goto block_29;
    }
    var_r0_2 = 1U;
    goto block_36;
block_29:
    ((s32)0);
    if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x18) * temp_f1)))) != temp_f0) {
        goto block_31;
    }
    var_r0_2 = 1U;
    goto block_36;
block_31:
    ((s32)0);
    if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x34) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x24) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 4) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x14) * temp_f1)))) != temp_f0) {
        goto block_33;
    }
    var_r0_2 = 1U;
    goto block_36;
block_33:
    ((s32)0);
    if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x3C) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x2C) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0xC) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x1C) * temp_f1)))) != temp_f0) {
        goto block_35;
    }
    var_r0_2 = 1U;
    goto block_36;
block_35:
    var_r0_2 = 0U;
block_36:
    if (var_r0_2 != 0U) {
        goto block_74;
    }
    var_r26 = M2C_FIELD(var_r23, u8 *, 0x1B);
    var_r27 = M2C_FIELD(var_r23, void **, 0x20);
    goto loop_46;
block_38:
    temp_r0_2 = M2C_FIELD(var_r27, s32 *, 0) & 0x0FFFFF00;
    if (temp_r0_2 == 0x300) {
        goto block_44;
    }
    if (temp_r0_2 >= 0x300) {
        goto block_42;
    }
    if (temp_r0_2 == 0x200) {
        goto block_44;
    }
    goto block_45;
block_42:
    if (temp_r0_2 == 0x500) {
        goto block_44;
    }
    goto block_45;
block_44:
    temp_r22 = (void *) (M2C_FIELD(var_r23, s32 *, 0x1C) + (M2C_FIELD(var_r27, u8 *, 0x19) * 8));
    M2C_FIELD(temp_r22, u16 *, 4) = (u16) M2C_FIELD(var_r23, u16 *, 0x64);
    M2C_FIELD(temp_r22, s32 *, 0) = fn_8017528C();
    fn_80175298(M2C_FIELD(temp_r22, s32 *, 0) + (M2C_FIELD(temp_r22, u8 *, 7) * (M2C_FIELD(temp_r22, u16 *, 4) * fn_801656FC(M2C_FIELD(temp_r22, u8 *, 6) & 0xF))));
    fn_801818A4();
block_45:
    var_r26 -= 1;
    var_r27 += 0x20;
loop_46:
    if ((s32) var_r26 != 0) {
        goto block_38;
    }
    sp58 = fn_8017528C();
    if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) == lbl_8038AC60) {
        goto block_49;
    }
    fn_801884DC((u32) &lbl_802FA1F0, 1U);
    goto block_52;
block_49:
    if (!(M2C_FIELD(var_r23, u32 *, 0x10) & 0xF0000000)) {
        goto block_51;
    }
    memcpy(&sp18, &lbl_802FA1F0, 0x40);
    sp44 = -((lbl_8038AC64 * -sp44 * (f32) ((u32) M2C_FIELD(var_r23, u32 *, 0x10) >> 0x1CU)) - sp44);
    fn_801884DC((u32) &sp18, 0U);
    goto block_52;
block_51:
    fn_801884DC((u32) &lbl_802FA1F0, 0U);
block_52:
    fn_8018898C((s32) &lbl_802FA3C0, 0);
    fn_80188B60((s32) &lbl_802FA400, 0);
    if ((u32) lbl_80386A6C == 0U) {
        goto block_54;
    }
    fn_8018507C(0, 0, 0);
    goto block_55;
block_54:
    fn_8018507C(1, 3, (s32) (u8) lbl_8038594C);
block_55:
    fn_80189950((s32) (u8) lbl_80385940, (s32) (u8) lbl_80385944, (s32) (u8) lbl_80385948);
    fn_801651D0((u32) var_r23, 0U, -1U, 0U, M2C_FIELD(var_r23, u32 *, 0x60), M2C_FIELD(var_r23, u32 *, 0x68), ((s32)0));
    sp8 = M2C_FIELD(arg1, s32 *, 0);
    spC = M2C_FIELD(arg1, s32 *, 4);
    sp10 = M2C_FIELD(arg1, s32 *, 8);
    sp14 = M2C_FIELD(arg1, s32 *, 0xC);
    fn_8016EBDC(&sp8);
    fn_801818A4();
    /* add `extern f32 fn_8017528C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    sp5C = fn_8017528C() - sp58;
    sp60 = M2C_FIELD(var_r23, s32 *, 0x58);
    sp64 = M2C_FIELD(var_r23, s32 *, 0x5C);
    if ((u32) lbl_80386A6C == 0U) {
        goto block_57;
    }
    fn_80176990(&sp58, 2, 1);
    goto block_74;
block_57:
    if ((s32) lbl_80386A68 == 1) {
        goto block_69;
    }
    if ((s32) lbl_80386A68 >= 1) {
        goto block_61;
    }
    if ((s32) lbl_80386A68 >= 0) {
        goto block_63;
    }
    goto block_74;
block_61:
    if ((s32) lbl_80386A68 >= 3) {
        goto block_74;
    }
    goto block_70;
block_63:
    if (!(M2C_FIELD(var_r23, u32 *, 0x10) & 8)) {
        goto block_65;
    }
    fn_80176990(&sp58, 2, 1);
    goto block_74;
block_65:
    if (fn_801EFB1C(lbl_8038AC70 * (lbl_8038AC6C * M2C_FIELD(var_r23, f32 *, 0x4C)), lbl_8038AC70) < 0xFFU) {
        goto block_67;
    }
    if ((u8) M2C_FIELD(M2C_FIELD(var_r23, void **, 0x20), u8 *, 0x1E) > 0xFU) {
        goto block_68;
    }
block_67:
    fn_80176A14((u32) &sp58, 2U, 1U, -temp_f31);
    goto block_74;
block_68:
    fn_80176834((u32) &sp58, 2U, 1U, -temp_f31);
    goto block_74;
block_69:
    fn_80176990(&sp58, 2, 1);
    goto block_74;
block_70:
    if (fn_801EFB1C(lbl_8038AC70 * (lbl_8038AC6C * M2C_FIELD(var_r23, f32 *, 0x4C)), lbl_8038AC70) < 0xFFU) {
        goto block_72;
    }
    if ((u8) M2C_FIELD(M2C_FIELD(var_r23, void **, 0x20), u8 *, 0x1E) > 0xFU) {
        goto block_73;
    }
block_72:
    fn_80176B70(&sp58, 2, 1);
    goto block_74;
block_73:
    fn_80176834((u32) &sp58, 2U, 1U, lbl_80386944);
block_74:
    var_r25_2 += 1;
    var_r23 += 0x80;
loop_75:
    if (var_r25_2 < (s32) temp_r24) {
        goto block_19;
    }
block_76:
    return;
}
