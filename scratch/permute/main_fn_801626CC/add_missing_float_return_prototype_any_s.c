#include "types.h"

extern M2C_UNK fn_801818A4();                              /* extern */
extern M2C_UNK memcpy();      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80215D18;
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
extern const f32 lbl_8038AC68;
extern const f32 lbl_8038AC6C;
extern const f32 lbl_8038AC70;

void fn_801626CC(u32 arg0, u32 arg1, f32 farg0) {
    f32 sp7C;
    M2C_UNK sp50;
    u32 sp4C;
    s32 sp48;
    u32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    M2C_UNK sp18;
    M2C_UNK sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f1;
    s32 temp_r0_2;
    s32 temp_ret_2;
    s32 var_r0;
    s32 var_r28;
    u16 temp_r27;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r0_2;
    u32 var_r21;
    u32 var_r21_3;
    u32 var_r22_2;
    u32 var_r23;
    u8 var_r21_2;
    void *temp_r23;
    u8 *var_r22;
    u8 *var_r26;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    var_r21 = arg0;
    if ((u8) M2C_FIELD(arg0, u8 *, 8) >= 4U) {
        goto block_3;
    }
    temp_r0 = M2C_FIELD(var_r21, u32 *, 0xC);
    if (temp_r0 == 0) {
        goto block_3;
    }
    var_r21 = temp_r0;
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
        goto block_102;
    }
    temp_r27 = M2C_FIELD(var_r21, u16 *, 0xA);
    var_r26 = (unsigned char *) (var_r21 + 0x20);
    var_r28 = 0;
    goto loop_98;
block_19:
    temp_f1 = M2C_FIELD(var_r26, f32 *, 4);
    temp_f2 = M2C_FIELD(var_r26, f32 *, 0);
    temp_f3 = M2C_FIELD(var_r26, f32 *, 8);
    temp_f31 = M2C_FIELD(&lbl_802FA3C0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA3C0, f32 *, 0x18) * temp_f1)));
    if ((u32) lbl_80385938 != 1U) {
        goto block_22;
    }
    ((s32)0);
    if ((temp_f31 - M2C_FIELD(var_r26, f32 *, 0xC)) != lbl_8038AC60) {
        goto block_35;
    }
    var_r0_2 = 1U;
    goto block_36;
block_22:
    if ((u32) lbl_80385938 != 2U) {
        goto block_35;
    }
    temp_f0 = M2C_FIELD(var_r26, f32 *, 0xC);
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
        goto block_97;
    }
    var_r21_2 = M2C_FIELD(var_r26, u8 *, 0x1B);
    var_r22 = M2C_FIELD(var_r26, void **, 0x20);
    goto loop_46;
block_38:
    temp_r0_2 = M2C_FIELD(var_r22, s32 *, 0) & 0x0FFFFF00;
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
    temp_r23 = (void *) (M2C_FIELD(var_r26, s32 *, 0x1C) + (M2C_FIELD(var_r22, u8 *, 0x19) * 8));
    M2C_FIELD(temp_r23, u16 *, 4) = (u16) M2C_FIELD(var_r26, u16 *, 0x64);
    M2C_FIELD(temp_r23, s32 *, 0) = fn_8017528C();
    fn_80175298(M2C_FIELD(temp_r23, s32 *, 0) + (M2C_FIELD(temp_r23, u8 *, 7) * (M2C_FIELD(temp_r23, u16 *, 4) * fn_801656FC(M2C_FIELD(temp_r23, u8 *, 6) & 0xF))));
    fn_801818A4();
block_45:
    var_r21_2 -= 1;
    var_r22 += 0x20;
loop_46:
    if ((s32) var_r21_2 != 0) {
        goto block_38;
    }
    sp38 = fn_8017528C();
    if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) == lbl_8038AC60) {
        goto block_49;
    }
    __m2c_bw1 = (fn_801884DC((u32) &lbl_802FA1F0, 1U));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_54;
block_49:
    if (!(M2C_FIELD(var_r26, u32 *, 0x10) & 0xF0000000)) {
        goto block_51;
    }
    memcpy(&sp50, &lbl_802FA1F0, 0x40);
    sp7C = -((lbl_8038AC64 * -sp7C * (f32) ((u32) M2C_FIELD(var_r26, u32 *, 0x10) >> 0x1CU)) - sp7C);
    __m2c_bw2 = (fn_801884DC((u32) &sp50, 0U));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_54;
block_51:
    if (arg1 != 2) {
        goto block_53;
    }
    memcpy(&sp50, &lbl_802FA1F0, 0x40);
    sp7C = -((lbl_8038AC68 * (lbl_8038AC64 * -sp7C)) - sp7C);
    __m2c_bw3 = (fn_801884DC((u32) &sp50, 0U));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_54;
block_53:
    __m2c_bw4 = (fn_801884DC((u32) &lbl_802FA1F0, 0U));
    var_f1 = (*( f32 *)(void *)&__m2c_bw4);
block_54:
    temp_ret = fn_801695A4((u32) var_r26, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8016265C(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0), ((s32)0), ((s32)0));
    fn_8018898C((s32) &lbl_802FA3C0, 0);
    fn_80188B60((s32) &lbl_802FA400, 0);
    if ((u32) lbl_80386A6C == 0U) {
        goto block_56;
    }
    fn_8018507C(0, 0, 0);
    goto block_57;
block_56:
    fn_8018507C(1, 3, (s32) (lbl_8038594C & 0xFF));
block_57:
    fn_80189950((s32) (u8) lbl_80385940, (s32) (lbl_80385944 & 0xFF), (s32) (lbl_80385948 & 0xFF));
    fn_80189934();
    if (arg1 != 0) {
        goto block_68;
    }
    if ((u8) M2C_FIELD(var_r26, u8 *, 0x19) == 0) {
        goto block_68;
    }
    ((s32)0);
    if (farg0 != lbl_8038AC6C) {
        goto block_68;
    }
    if (fn_801624D4((u32) var_r26) == 0) {
        goto block_68;
    }
    fn_801818A4();
    temp_ret_2 = fn_8017528C();
    sp3C = temp_ret_2 - sp38;
    if ((u8) M2C_FIELD(var_r26, u8 *, 0x7F) == 0) {
        goto block_63;
    }
    if ((u8) M2C_FIELD(var_r26, u8 *, 0x18) == 1) {
        goto block_67;
    }
block_63:
    if ((u8) M2C_FIELD(var_r26, u8 *, 0x1B) <= 8U) {
        goto block_66;
    }
    fn_801F75F0((u32) &lbl_80215D18, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
loop_65:
    goto loop_65;
block_66:
    M2C_FIELD(var_r26, u8 *, 0x18) = 1U;
    fn_80181810(M2C_FIELD(var_r26, s32 *, 0x78), 0x1000);
    fn_801651D0((u32) var_r26, (u32) &sp18, 0U, 0U, M2C_FIELD(var_r26, u32 *, 0x60), M2C_FIELD(var_r26, u32 *, 0x68), ((s32)0));
    fn_80169C44(var_r26, fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r26, f32 *, 0x4C)), ((s32)0)), (s32) &sp18, 0, NULL);
    M2C_FIELD(var_r26, u16 *, 0x7C) = fn_80181854();
    M2C_FIELD(var_r26, u8 *, 0x7F) = 1U;
    DCFlushRange((void *) M2C_FIELD(var_r26, s32 *, 0x78), (s32) M2C_FIELD(var_r26, u16 *, 0x7C));
block_67:
    var_r21_3 = 3;
    var_r23 = 1;
    var_r22_2 = 0;
    sp40 = M2C_FIELD(var_r26, s32 *, 0x78);
    sp44 = (u32) M2C_FIELD(var_r26, u16 *, 0x7C);
    sp48 = M2C_FIELD(var_r26, s32 *, 0x58);
    sp4C = M2C_FIELD(var_r26, u32 *, 0x5C);
    goto block_73;
block_68:
    M2C_FIELD(var_r26, u8 *, 0x7F) = 0U;
    var_r22_2 = fn_801651D0((u32) var_r26, (u32) &sp18, arg1, (u32) &sp8, M2C_FIELD(var_r26, u32 *, 0x60), M2C_FIELD(var_r26, u32 *, 0x68), ((s32)0));
    if (var_r22_2 == 4) {
        goto block_70;
    }
    fn_80169C44(var_r26, fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r26, f32 *, 0x4C)), ((s32)0)), (s32) &sp18, (s32) var_r22_2, &sp8);
block_70:
    fn_801818A4();
    sp3C = fn_8017528C() - sp38;
    sp40 = M2C_FIELD(var_r26, s32 *, 0x58);
    sp44 = M2C_FIELD(var_r26, u32 *, 0x5C);
    /* add `extern f32 fn_80169BE8(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_80169BE8(&sp48);
    sp4C = temp_r3;
    if (temp_r3 == 0U) {
        goto block_72;
    }
    var_r21_3 = 3;
    var_r23 = 5;
    goto block_73;
block_72:
    var_r21_3 = 2;
    var_r23 = 1;
block_73:
    if ((s32) var_r22_2 == 4) {
        goto block_97;
    }
    if ((s32) var_r22_2 >= 4) {
        goto block_78;
    }
    if ((s32) var_r22_2 >= 2) {
        goto block_77;
    }
    goto block_78;
block_77:
    fn_80176A14((u32) &sp38, var_r21_3, var_r23, -temp_f31);
    goto block_97;
block_78:
    if ((u32) lbl_80386A6C == 0U) {
        goto block_80;
    }
    fn_80176990(&sp38, (s32) var_r21_3, (s32) var_r23);
    goto block_97;
block_80:
    if ((s32) lbl_80386A68 == 1) {
        goto block_92;
    }
    if ((s32) lbl_80386A68 >= 1) {
        goto block_84;
    }
    if ((s32) lbl_80386A68 >= 0) {
        goto block_86;
    }
    goto block_97;
block_84:
    if ((s32) lbl_80386A68 >= 3) {
        goto block_97;
    }
    goto block_93;
block_86:
    if (!(M2C_FIELD(var_r26, u32 *, 0x10) & 8)) {
        goto block_88;
    }
    fn_80176990(&sp38, (s32) var_r21_3, (s32) var_r23);
    goto block_97;
block_88:
    if (fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r26, f32 *, 0x4C)), ((s32)0)) < 0xFFU) {
        goto block_90;
    }
    if ((u8) M2C_FIELD(M2C_FIELD(var_r26, void **, 0x20), u8 *, 0x1E) > 0xFU) {
        goto block_91;
    }
block_90:
    fn_80176A14((u32) &sp38, var_r21_3, var_r23, -temp_f31);
    goto block_97;
block_91:
    fn_80176834((u32) &sp38, var_r21_3, var_r23, -temp_f31);
    goto block_97;
block_92:
    fn_80176990(&sp38, (s32) var_r21_3, (s32) var_r23);
    goto block_97;
block_93:
    if (fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r26, f32 *, 0x4C)), ((s32)0)) < 0xFFU) {
        goto block_95;
    }
    if ((u8) M2C_FIELD(M2C_FIELD(var_r26, void **, 0x20), u8 *, 0x1E) > 0xFU) {
        goto block_96;
    }
block_95:
    fn_80176B70(&sp38, (s32) var_r21_3, (s32) var_r23);
    goto block_97;
block_96:
    fn_80176834((u32) &sp38, var_r21_3, var_r23, lbl_80386944);
block_97:
    var_r28 += 1;
    var_r26 += 0x80;
loop_98:
    if (var_r28 < (s32) temp_r27) {
        goto block_19;
    }
    if ((u32) lbl_80386A6C != 0U) {
        goto block_102;
    }
    if ((u32) lbl_80386A68 != 2U) {
        goto block_102;
    }
    fn_80176BF0(((s32)0));
block_102:
    return;
}
