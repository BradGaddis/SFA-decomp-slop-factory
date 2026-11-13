#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8016F2BC(M2C_UNK);
extern "C" M2C_UNK fn_8016F410(M2C_UNK);
extern "C" M2C_UNK fn_80171594(void *);
extern "C" M2C_UNK fn_80172EF8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017528C();
extern "C" M2C_UNK fn_80176734(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80176834(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80176990(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80176A14(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017A97C(M2C_UNK);
extern "C" M2C_UNK fn_8017AD2C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, f32, f32);
extern "C" M2C_UNK fn_8017B5CC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017B684(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017F550(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801818A4();
extern "C" M2C_UNK fn_80182774(M2C_UNK, f32, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801884DC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8018898C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

M2C_UNK fn_801818A4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA820;
__declspec(section ".data") extern M2C_UNK lbl_802FA8E0;
extern "C" s32 lbl_80386980;
extern "C" s32 lbl_80386984;
extern "C" void *__restrict lbl_80386AF0;
extern "C" const f32 lbl_8038AD40;
extern "C" const f32 lbl_8038AD44;
extern "C" const f32 lbl_8038AD54;

extern "C" u32 fn_80170E7C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    s32 sp94;
    s32 sp90;
    s32 sp8C;
    M2C_UNK *sp88;
    u32 sp84;
    u32 sp80;
    u32 sp7C;
    u32 sp78;
    s32 sp74;
    s32 sp70;
    u32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    f32 var_f30;
    s8 *temp_r3_10;
    s8 *temp_r3_11;
    s8 *temp_r3_12;
    s8 *temp_r3_13;
    s8 *temp_r3_14;
    s8 *temp_r3_15;
    s8 *temp_r3_16;
    s8 *temp_r3_17;
    s8 *temp_r3_18;
    s8 *temp_r3_19;
    s8 *temp_r3_20;
    s8 *temp_r3_21;
    s8 *temp_r3_22;
    s8 *temp_r3_23;
    s8 *temp_r3_24;
    s8 *temp_r3_25;
    s8 *temp_r3_26;
    s8 *temp_r3_27;
    s8 *temp_r3_28;
    s8 *temp_r3_29;
    s8 *temp_r3_2;
    s8 *temp_r3_30;
    s8 *temp_r3_3;
    s8 *temp_r3_4;
    s8 *temp_r3_5;
    s8 *temp_r3_6;
    s8 *temp_r3_7;
    s8 *temp_r3_8;
    s8 *temp_r3_9;
    u32 temp_r0;
    u32 temp_r31;
    u32 temp_r3;
    u32 temp_r3_31;

    temp_f1 = M2C_BITWISE(f32, fn_8016F410(arg0));
    if (!(temp_f1 < lbl_8038AD40)) {
        goto block_2;
    }
    return 0U;
block_2:
    if (fn_80171594((void *) arg0) >= 0) {
        goto block_4;
    }
    return 0U;
block_4:
    sp90 = fn_8017528C();
    if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) == lbl_8038AD40) {
        goto block_6;
    }
    fn_801884DC((u32) &lbl_802FA1F0, 1U);
    goto block_7;
block_6:
    fn_801884DC((u32) &lbl_802FA1F0, 0U);
block_7:
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x44);
    temp_r0 = temp_r3 + 0x10000;
    if (temp_r0 != -0xFU) {
        goto block_9;
    }
    fn_8017A97C(temp_r3);
    fn_8017AD2C((u32) &sp84, (u32) &sp80, (u32) &sp7C, (u32) &sp78, M2C_FIELD(arg0, f32 *, 0x10), M2C_FIELD(arg0, f32 *, 0x14), M2C_FIELD(arg0, f32 *, 0x18), M2C_FIELD(arg0, f32 *, 0x1C));
    var_f30 = (f32) sp84 / (f32) sp7C;
    var_f29 = (f32) sp80 / (f32) sp78;
    sp70 = 0;
    sp74 = 0;
    var_f28 = var_f30 + (M2C_FIELD(arg0, f32 *, 0x18) / (f32) sp7C);
    var_f27 = var_f29 + (M2C_FIELD(arg0, f32 *, 0x1C) / (f32) sp78);
    goto block_12;
block_9:
    if (temp_r0 != -0x10U) {
        goto block_11;
    }
    fn_8017A97C(temp_r3);
block_11:
    fn_8017B5CC(M2C_FIELD(arg0, u32 *, 0x44), (u32) &sp7C, (u32) &sp78, (u32) &sp74, (u32) &sp70);
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x10);
    temp_f7 = lbl_8038AD44 / (f32) sp7C;
    temp_f6 = M2C_FIELD(arg0, f32 *, 0x14);
    temp_f2 = lbl_8038AD44 / (f32) sp78;
    var_f30 = temp_f5 * temp_f7;
    var_f29 = temp_f6 * temp_f2;
    var_f28 = temp_f7 * (temp_f5 + M2C_FIELD(arg0, f32 *, 0x18));
    var_f27 = temp_f2 * (temp_f6 + M2C_FIELD(arg0, f32 *, 0x1C));
block_12:
    fn_8016F2BC(M2C_FIELD(arg0, u32 *, 0x40));
    temp_r31 = fn_8017F550(0, (s32) M2C_FIELD(arg0, u32 *, 0x44), sp74, sp70);
    fn_8017B684(M2C_FIELD(arg0, u32 *, 0x44), 0U, 0U, (u32) &sp6C);
    if ((s32) temp_r31 == 0xD) {
        goto block_14;
    }
    goto block_15;
block_14:
    fn_80172EF8(2U, M2C_FIELD(arg0, u32 *, 0x40), arg0 + 0x30, sp6C, 1U);
    goto block_16;
block_15:
    fn_80172EF8(0U, M2C_FIELD(arg0, u32 *, 0x40), arg0 + 0x30, sp6C, 1U);
block_16:
    fn_8018898C((u32) &lbl_802FA0B0, 0U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    if (!(M2C_FIELD(arg0, u32 *, 0x40) & 0x2000)) {
        goto block_18;
    }
    fn_80182774(0U, (u32) (s32) (M2C_FIELD(arg0, f32 *, 0x18) / lbl_8038AD54), 5U, 5U, 0U);
    temp_r3_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp68 = lbl_8038AD40;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_2 + 1);
    *temp_r3_2 = 0xB8;
    sp64 = lbl_8038AD40;
    temp_r3_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp60 = lbl_8038AD40;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_3 + 2);
    *temp_r3_3 = 1;
    sp5C = lbl_8038AD40;
    temp_r3_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp58 = lbl_8038AD40;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_4 + 4);
    *temp_r3_4 = sp68;
    temp_r3_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_5 + 4);
    *temp_r3_5 = sp64;
    temp_r3_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_6 + 4);
    *temp_r3_6 = sp60;
    temp_r3_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_7 + 4);
    *temp_r3_7 = sp5C;
    temp_r3_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_8 + 4);
    *temp_r3_8 = sp58;
    goto block_19;
block_18:
    temp_r3_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp54 = lbl_8038AD40;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_9 + 1);
    *temp_r3_9 = 0x98;
    sp50 = lbl_8038AD40;
    temp_r3_10 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp4C = lbl_8038AD40;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_10 + 2);
    *temp_r3_10 = 4;
    sp48 = var_f30;
    temp_r3_11 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp44 = var_f29;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_11 + 4);
    *temp_r3_11 = sp54;
    sp3C = lbl_8038AD40;
    temp_r3_12 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp38 = lbl_8038AD40;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_12 + 4);
    *temp_r3_12 = sp50;
    sp34 = var_f28;
    temp_r3_13 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp30 = var_f29;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_13 + 4);
    *temp_r3_13 = sp4C;
    temp_r3_14 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_14 + 4);
    *temp_r3_14 = sp48;
    temp_r3_15 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_15 + 4);
    *temp_r3_15 = sp44;
    temp_r3_16 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp40 = M2C_FIELD(arg0, f32 *, 0x18);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_16 + 4);
    *temp_r3_16 = sp40;
    temp_r3_17 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_17 + 4);
    *temp_r3_17 = sp3C;
    temp_r3_18 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_18 + 4);
    *temp_r3_18 = sp38;
    temp_r3_19 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_19 + 4);
    *temp_r3_19 = sp34;
    temp_r3_20 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_20 + 4);
    *temp_r3_20 = sp30;
    sp2C = lbl_8038AD40;
    temp_r3_21 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp28 = -M2C_FIELD(arg0, f32 *, 0x1C);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_21 + 4);
    *temp_r3_21 = sp2C;
    sp24 = lbl_8038AD40;
    temp_r3_22 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp20 = var_f30;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_22 + 4);
    *temp_r3_22 = sp28;
    sp1C = var_f27;
    temp_r3_23 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp10 = lbl_8038AD40;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_23 + 4);
    *temp_r3_23 = sp24;
    spC = var_f28;
    temp_r3_24 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp8 = var_f27;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_24 + 4);
    *temp_r3_24 = sp20;
    temp_r3_25 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_25 + 4);
    *temp_r3_25 = sp1C;
    temp_r3_26 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp18 = M2C_FIELD(arg0, f32 *, 0x18);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_26 + 4);
    *temp_r3_26 = sp18;
    sp14 = -M2C_FIELD(arg0, f32 *, 0x1C);
    temp_r3_27 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_27 + 4);
    *temp_r3_27 = sp14;
    temp_r3_28 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_28 + 4);
    *temp_r3_28 = sp10;
    temp_r3_29 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_29 + 4);
    *temp_r3_29 = spC;
    temp_r3_30 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_30 + 4);
    *temp_r3_30 = sp8;
block_19:
    fn_801818A4();
    sp94 = fn_8017528C() - sp90;
    if ((s32) temp_r31 == 0xD) {
        goto block_21;
    }
    goto block_22;
block_21:
    sp88 = &lbl_802FA8E0;
    sp8C = lbl_80386980;
    goto block_23;
block_22:
    sp88 = &lbl_802FA820;
    sp8C = lbl_80386984;
block_23:
    temp_r3_31 = M2C_FIELD(arg0, u32 *, 0x40);
    if (!(temp_r3_31 & 0x20000)) {
        goto block_25;
    }
    fn_80176734((u32) &sp88, 2U, 2U);
    goto block_30;
block_25:
    if (!(temp_r3_31 & 0x400)) {
        goto block_27;
    }
    fn_80176990((u32) &sp88, 2U, 2U);
    goto block_30;
block_27:
    if (!(temp_r3_31 & 0x0F000000)) {
        goto block_29;
    }
    fn_80176A14((u32) &sp88, 2U, 2U, temp_f1);
    goto block_30;
block_29:
    fn_80176834((u32) &sp88, 2U, 2U, temp_f1);
block_30:
    return 0U;
}
