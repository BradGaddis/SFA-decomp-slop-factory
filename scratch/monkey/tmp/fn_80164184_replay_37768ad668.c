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
extern const f32 lbl_8038AC68;
extern const f32 lbl_8038AC6C;
extern const f32 lbl_8038AC70;

void fn_80164184(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0) {
    f32 sp84;
    M2C_UNK sp58;
    u32 sp54;
    s32 sp50;
    u32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    M2C_UNK sp20;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f1;
    f32 var_f1_2;
    s32 *var_r5;
    s32 temp_r0;
    s32 var_ctr_2;
    s32 var_r0;
    s32 var_r24;
    u16 temp_r22;
    u16 temp_r4;
    u32 temp_r3;
    u32 temp_r5;
    u32 temp_ret;
    u32 var_ctr;
    u32 var_r0_2;
    u32 var_r16_2;
    u32 var_r17_2;
    u32 var_r18;
    u32 var_r25;
    u32 var_r27;
    u32 var_r3;
    u32 var_r4;
    u8 var_r16;
    void *temp_r18;
    u8 *var_r17;
    u8 *var_r29;

    __typeof__(fn_801884DC((u32) &lbl_802FA1F0, 1U)) __m2c_bw1;
    __typeof__(fn_801884DC((u32) &sp58, 0U)) __m2c_bw2;
    __typeof__(fn_801884DC((u32) &sp58, 0U)) __m2c_bw3;
    __typeof__(fn_801884DC((u32) &lbl_802FA1F0, 0U)) __m2c_bw4;
    if ((u8) M2C_FIELD(arg0, u8 *, 8) < 4U) {
        goto block_108;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0) != lbl_8038AC60) {
        goto block_14;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) != lbl_8038AC60) {
        goto block_14;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) != lbl_8038AC60) {
        goto block_14;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) != lbl_8038AC60) {
        goto block_14;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) != lbl_8038AC60) {
        goto block_14;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) != lbl_8038AC60) {
        goto block_14;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) != lbl_8038AC60) {
        goto block_14;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) != lbl_8038AC60) {
        goto block_14;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) != lbl_8038AC60) {
        goto block_14;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) != lbl_8038AC60) {
        goto block_14;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) != lbl_8038AC60) {
        goto block_14;
    }
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) != lbl_8038AC60) {
        goto block_14;
    }
    var_r0 = -1;
    goto block_15;
block_14:
    fn_8015CE60(lbl_8038AC60, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015CD34();
    fn_8015D214((s32) &lbl_802FA3C0);
    fn_8015DD34(((s32)0), ((s32)0), ((s32)0));
    fn_8015DCC8();
    fn_8015D25C(&lbl_802FA400);
    fn_8015CD98();
    fn_8015CE60(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r0 = 0;
block_15:
    if (var_r0 != 0) {
        goto block_108;
    }
    temp_r22 = M2C_FIELD(arg0, u16 *, 0xA);
    var_r27 = arg5;
    var_r25 = arg6;
    var_r29 = (unsigned char *) (arg0 + 0x20);
    var_r24 = 0;
    goto loop_104;
block_17:
    var_f1 = M2C_FIELD(var_r29, f32 *, 4);
    temp_f2 = M2C_FIELD(var_r29, f32 *, 0);
    temp_f3 = M2C_FIELD(var_r29, f32 *, 8);
    temp_f31 = M2C_FIELD(&lbl_802FA3C0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA3C0, f32 *, 0x18) * var_f1)));
    if ((u32) lbl_80385938 != 1U) {
        goto block_20;
    }
    var_f1 = temp_f31 - M2C_FIELD(var_r29, f32 *, 0xC);
    ((s32)0);
    if (var_f1 != lbl_8038AC60) {
        goto block_33;
    }
    var_r0_2 = 1U;
    goto block_34;
block_20:
    if ((u32) lbl_80385938 != 2U) {
        goto block_33;
    }
    temp_f0 = M2C_FIELD(var_r29, f32 *, 0xC);
    ((s32)0);
    if ((temp_f31 - temp_f0) != lbl_803868F4) {
        goto block_23;
    }
    var_r0_2 = 1U;
    goto block_34;
block_23:
    ((s32)0);
    if ((temp_f31 + temp_f0) != lbl_803868F0) {
        goto block_25;
    }
    var_r0_2 = 1U;
    goto block_34;
block_25:
    ((s32)0);
    if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x30) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x20) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x10) * var_f1)))) != temp_f0) {
        goto block_27;
    }
    var_r0_2 = 1U;
    goto block_34;
block_27:
    ((s32)0);
    if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x18) * var_f1)))) != temp_f0) {
        goto block_29;
    }
    var_r0_2 = 1U;
    goto block_34;
block_29:
    ((s32)0);
    if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x34) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x24) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 4) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x14) * var_f1)))) != temp_f0) {
        goto block_31;
    }
    var_r0_2 = 1U;
    goto block_34;
block_31:
    var_f1 = M2C_FIELD(&lbl_802FA380, f32 *, 0x3C) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x2C) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0xC) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x1C) * var_f1)));
    ((s32)0);
    if (var_f1 != temp_f0) {
        goto block_33;
    }
    var_r0_2 = 1U;
    goto block_34;
block_33:
    var_r0_2 = 0U;
block_34:
    if (var_r0_2 != 0U) {
        goto block_103;
    }
    fn_801658B0((u32) var_r29, arg1, arg2, arg3, (u32) &spC, (u32) &sp8, var_r27, var_r25, var_f1);
    var_r4 = 0;
    if (arg1 <= 0U) {
        goto block_41;
    }
    temp_r5 = arg1 - 8;
    if (arg1 <= 8U) {
        goto block_39;
    }
    var_r3 = arg2;
    var_ctr = (u32) (temp_r5 + 7) >> 3U;
    if (temp_r5 <= 0U) {
        goto block_39;
    }
loop_38:
    var_r4 += 8;
    M2C_FIELD(var_r3, s32 *, 0) = (s32) (M2C_FIELD(var_r3, s32 *, 0) + 0x80);
    M2C_FIELD(var_r3, s32 *, 4) = (s32) (M2C_FIELD(var_r3, s32 *, 4) + 0x80);
    M2C_FIELD(var_r3, s32 *, 8) = (s32) (M2C_FIELD(var_r3, s32 *, 8) + 0x80);
    M2C_FIELD(var_r3, s32 *, 0xC) = (s32) (M2C_FIELD(var_r3, s32 *, 0xC) + 0x80);
    M2C_FIELD(var_r3, s32 *, 0x10) = (s32) (M2C_FIELD(var_r3, s32 *, 0x10) + 0x80);
    M2C_FIELD(var_r3, s32 *, 0x14) = (s32) (M2C_FIELD(var_r3, s32 *, 0x14) + 0x80);
    M2C_FIELD(var_r3, s32 *, 0x18) = (s32) (M2C_FIELD(var_r3, s32 *, 0x18) + 0x80);
    M2C_FIELD(var_r3, s32 *, 0x1C) = (s32) (M2C_FIELD(var_r3, s32 *, 0x1C) + 0x80);
    var_r3 += 0x20;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_38;
    }
block_39:
    var_r5 = (int *) (arg2 + (var_r4 * 4));
    var_ctr_2 = arg1 - var_r4;
    if (var_r4 >= arg1) {
        goto block_41;
    }
loop_40:
    *var_r5 += 0x80;
    var_r5 += 4;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_40;
    }
block_41:
    if (var_r27 == 0) {
        goto block_44;
    }
    temp_r4 = M2C_FIELD(var_r29, u16 *, 0x6C);
    var_r27 += M2C_FIELD(var_r29, u16 *, 0x64) * M2C_FIELD(var_r29, u8 *, 0x67) * 4;
    if (temp_r4 == 0) {
        goto block_44;
    }
    var_r25 += temp_r4 * M2C_FIELD(var_r29, u8 *, 0x6F) * 4;
block_44:
    var_r16 = M2C_FIELD(var_r29, u8 *, 0x1B);
    var_r17 = M2C_FIELD(var_r29, void **, 0x20);
    goto loop_53;
block_45:
    temp_r0 = M2C_FIELD(var_r17, s32 *, 0) & 0x0FFFFF00;
    if (temp_r0 == 0x300) {
        goto block_51;
    }
    if (temp_r0 >= 0x300) {
        goto block_49;
    }
    if (temp_r0 == 0x200) {
        goto block_51;
    }
    goto block_52;
block_49:
    if (temp_r0 == 0x500) {
        goto block_51;
    }
    goto block_52;
block_51:
    temp_r18 = (void *) (M2C_FIELD(var_r29, s32 *, 0x1C) + (M2C_FIELD(var_r17, u8 *, 0x19) * 8));
    M2C_FIELD(temp_r18, u16 *, 4) = (u16) M2C_FIELD(var_r29, u16 *, 0x64);
    M2C_FIELD(temp_r18, s32 *, 0) = fn_8017528C();
    fn_80175298(M2C_FIELD(temp_r18, s32 *, 0) + (M2C_FIELD(temp_r18, u8 *, 7) * (M2C_FIELD(temp_r18, u16 *, 4) * fn_801656FC(M2C_FIELD(temp_r18, u8 *, 6) & 0xF))));
    fn_801818A4();
block_52:
    var_r16 -= 1;
    var_r17 += 0x20;
loop_53:
    if ((s32) var_r16 != 0) {
        goto block_45;
    }
    sp40 = fn_8017528C();
    fn_80189934();
    if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) == lbl_8038AC60) {
        goto block_56;
    }
    __m2c_bw1 = (fn_801884DC((u32) &lbl_802FA1F0, 1U));
    var_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_61;
block_56:
    if (!(M2C_FIELD(var_r29, u32 *, 0x10) & 0xF0000000)) {
        goto block_58;
    }
    memcpy(&sp58, &lbl_802FA1F0, 0x40);
    sp84 = -((lbl_8038AC64 * -sp84 * (f32) ((u32) M2C_FIELD(var_r29, u32 *, 0x10) >> 0x1CU)) - sp84);
    __m2c_bw2 = (fn_801884DC((u32) &sp58, 0U));
    var_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_61;
block_58:
    if (arg4 != 2) {
        goto block_60;
    }
    memcpy(&sp58, &lbl_802FA1F0, 0x40);
    sp84 = -((lbl_8038AC68 * (lbl_8038AC64 * -sp84)) - sp84);
    __m2c_bw3 = (fn_801884DC((u32) &sp58, 0U));
    var_f1_2 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_61;
block_60:
    __m2c_bw4 = (fn_801884DC((u32) &lbl_802FA1F0, 0U));
    var_f1_2 = (*( f32 *)(void *)&__m2c_bw4);
block_61:
    temp_ret = fn_801695A4((u32) var_r29, var_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8016265C(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0), ((s32)0), ((s32)0));
    fn_8018898C((s32) &lbl_802FA3C0, 0);
    fn_80188B60((s32) &lbl_802FA400, 0);
    if ((u32) lbl_80386A6C == 0U) {
        goto block_63;
    }
    fn_8018507C(0, 0, 0);
    goto block_64;
block_63:
    fn_8018507C(1, 3, (s32) (u8) lbl_8038594C);
block_64:
    fn_80189950((s32) (u8) lbl_80385940, (s32) (u8) lbl_80385944, (s32) (u8) lbl_80385948);
    if (arg4 != 0) {
        goto block_74;
    }
    if ((u8) M2C_FIELD(var_r29, u8 *, 0x19) == 0) {
        goto block_74;
    }
    ((s32)0);
    if (farg0 != lbl_8038AC6C) {
        goto block_74;
    }
    if (fn_801624D4((u32) var_r29) == 0) {
        goto block_74;
    }
    fn_80182178(9, spC, (s32) (u8) (M2C_FIELD(var_r29, u8 *, 0x67) * fn_801656FC(M2C_FIELD(var_r29, u8 *, 0x66) & 0xF)));
    if ((u16) M2C_FIELD(var_r29, u16 *, 0x6C) == 0) {
        goto block_70;
    }
    fn_80182178(0xA, sp8, (s32) (u8) (M2C_FIELD(var_r29, u8 *, 0x6F) * fn_801656FC(M2C_FIELD(var_r29, u8 *, 0x6E) & 0xF)));
block_70:
    fn_801818A4();
    sp44 = fn_8017528C() - sp40;
    if ((u8) M2C_FIELD(var_r29, u8 *, 0x7F) == 0) {
        goto block_72;
    }
    if ((u8) M2C_FIELD(var_r29, u8 *, 0x18) == 1) {
        goto block_73;
    }
block_72:
    M2C_FIELD(var_r29, u8 *, 0x18) = 3U;
    fn_80181810(M2C_FIELD(var_r29, s32 *, 0x78), 0x1000);
    fn_801651D0((u32) var_r29, (u32) &sp20, 0U, 0U, 0U, 0U, ((s32)0));
    fn_80169C44(var_r29, fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r29, f32 *, 0x4C)), ((s32)0)), (s32) &sp20, 0, NULL);
    M2C_FIELD(var_r29, u16 *, 0x7C) = fn_80181854();
    M2C_FIELD(var_r29, u8 *, 0x7F) = 1U;
    DCFlushRange((void *) M2C_FIELD(var_r29, s32 *, 0x78), (s32) M2C_FIELD(var_r29, u16 *, 0x7C));
block_73:
    var_r16_2 = 3;
    var_r17_2 = 0;
    var_r18 = 1;
    sp48 = M2C_FIELD(var_r29, s32 *, 0x78);
    sp4C = (u32) M2C_FIELD(var_r29, u16 *, 0x7C);
    sp50 = M2C_FIELD(var_r29, s32 *, 0x58);
    sp54 = M2C_FIELD(var_r29, u32 *, 0x5C);
    goto block_79;
block_74:
    M2C_FIELD(var_r29, u8 *, 0x7F) = 0U;
    var_r17_2 = fn_801651D0((u32) var_r29, (u32) &sp20, arg4, (u32) &sp10, (u32) spC, (u32) sp8, ((s32)0));
    if (var_r17_2 == 4) {
        goto block_76;
    }
    fn_80169C44(var_r29, fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r29, f32 *, 0x4C)), ((s32)0)), (s32) &sp20, (s32) var_r17_2, &sp10);
block_76:
    fn_801818A4();
    sp44 = fn_8017528C() - sp40;
    sp48 = M2C_FIELD(var_r29, s32 *, 0x58);
    sp4C = M2C_FIELD(var_r29, u32 *, 0x5C);
    temp_r3 = fn_80169BE8(&sp50);
    sp54 = temp_r3;
    if (temp_r3 == 0U) {
        goto block_78;
    }
    var_r16_2 = 3;
    var_r18 = 5;
    goto block_79;
block_78:
    var_r16_2 = 2;
    var_r18 = 1;
block_79:
    if ((s32) var_r17_2 == 4) {
        goto block_103;
    }
    if ((s32) var_r17_2 >= 4) {
        goto block_84;
    }
    if ((s32) var_r17_2 >= 2) {
        goto block_83;
    }
    goto block_84;
block_83:
    fn_80176A14((u32) &sp40, var_r16_2, var_r18, -temp_f31);
    goto block_103;
block_84:
    if ((u32) lbl_80386A6C == 0U) {
        goto block_86;
    }
    fn_80176990(&sp40, (s32) var_r16_2, (s32) var_r18);
    goto block_103;
block_86:
    if ((s32) lbl_80386A68 == 1) {
        goto block_98;
    }
    if ((s32) lbl_80386A68 >= 1) {
        goto block_90;
    }
    if ((s32) lbl_80386A68 >= 0) {
        goto block_92;
    }
    goto block_103;
block_90:
    if ((s32) lbl_80386A68 >= 3) {
        goto block_103;
    }
    goto block_99;
block_92:
    if (!(M2C_FIELD(var_r29, u32 *, 0x10) & 8)) {
        goto block_94;
    }
    fn_80176990(&sp40, (s32) var_r16_2, (s32) var_r18);
    goto block_103;
block_94:
    if (fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r29, f32 *, 0x4C)), ((s32)0)) < 0xFFU) {
        goto block_96;
    }
    if ((u8) M2C_FIELD(M2C_FIELD(var_r29, void **, 0x20), u8 *, 0x1E) > 0xFU) {
        goto block_97;
    }
block_96:
    fn_80176A14((u32) &sp40, var_r16_2, var_r18, -temp_f31);
    goto block_103;
block_97:
    fn_80176834((u32) &sp40, var_r16_2, var_r18, -temp_f31);
    goto block_103;
block_98:
    fn_80176990(&sp40, (s32) var_r16_2, (s32) var_r18);
    goto block_103;
block_99:
    if (fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r29, f32 *, 0x4C)), ((s32)0)) < 0xFFU) {
        goto block_101;
    }
    if ((u8) M2C_FIELD(M2C_FIELD(var_r29, void **, 0x20), u8 *, 0x1E) > 0xFU) {
        goto block_102;
    }
block_101:
    fn_80176B70(&sp40, (s32) var_r16_2, (s32) var_r18);
    goto block_103;
block_102:
    fn_80176834((u32) &sp40, var_r16_2, var_r18, lbl_80386944);
block_103:
    var_r24 += 1;
    var_r29 += 0x80;
loop_104:
    if (var_r24 < (s32) temp_r22) {
        goto block_17;
    }
    if ((u32) lbl_80386A6C != 0U) {
        goto block_108;
    }
    if ((u32) lbl_80386A68 != 2U) {
        goto block_108;
    }
    fn_80176BF0(((s32)0));
block_108:
    return;
}
