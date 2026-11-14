#include "types.h"

extern M2C_UNK fn_801818A4();                              /* extern */
extern M2C_UNK fn_801819CC();                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80235098;
__declspec(section ".data") extern M2C_UNK lbl_802CF9C0;
__declspec(section ".data") extern M2C_UNK lbl_802FA170;
extern s32 lbl_80385FC0;
extern f32 lbl_80386908;
extern f32 lbl_8038690C;
extern f32 lbl_80386910;
extern f32 lbl_80386914;
extern f32 lbl_80386918;
extern f32 lbl_8038691C;
extern void *lbl_803869E0;
extern void *lbl_80386AF0;
extern const f32 lbl_80388A50;
extern const f32 lbl_80388A54;
extern const f32 lbl_80388A58;
extern const f32 lbl_80388A5C;
extern f32 lbl_80388A60;
extern const f32 lbl_80388A78;

void fn_8009ECC8(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, u8 *arg0) {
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
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f8;
    f32 temp_f9;
    s8 *temp_r3;
    s8 *temp_r3_2;
    s8 *temp_r3_3;
    s8 *temp_r3_4;
    s8 *temp_r3_5;
    s8 *temp_r4;
    s8 *temp_r4_10;
    s8 *temp_r4_11;
    s8 *temp_r4_12;
    s8 *temp_r4_13;
    s8 *temp_r4_14;
    s8 *temp_r4_15;
    s8 *temp_r4_16;
    s8 *temp_r4_17;
    s8 *temp_r4_2;
    s8 *temp_r4_3;
    s8 *temp_r4_4;
    s8 *temp_r4_5;
    s8 *temp_r4_6;
    s8 *temp_r4_7;
    s8 *temp_r4_8;
    s8 *temp_r4_9;

    f32 __m2c_bw1;
    sp4C = lbl_80388A5C;
    temp_r4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4 + 1);
    *temp_r4 = 0x98;
    sp38 = lbl_80388A5C;
    temp_r4_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_2 + 2);
    *temp_r4_2 = 4;
    temp_r4_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x10);
    temp_f8 = M2C_FIELD(arg0, f32 *, 0x14);
    sp54 = M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_3 + 4);
    temp_f5 = (lbl_80388A50 + temp_f2) * lbl_80388A54;
    temp_f9 = (lbl_80388A50 + temp_f8) * lbl_80388A54;
    *temp_r4_3 = sp54;
    sp50 = M2C_FIELD(arg0, f32 *, 4);
    temp_r4_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    temp_f6 = ((lbl_80388A58 + temp_f2) - lbl_80388A50) * lbl_80388A54;
    sp48 = temp_f5;
    temp_f4 = ((lbl_80388A58 + temp_f8) - lbl_80388A50) * lbl_80388A54;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_4 + 4);
    *temp_r4_4 = sp50;
    sp44 = temp_f9;
    temp_r4_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_5 + 4);
    *temp_r4_5 = sp4C;
    temp_r4_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_6 + 4);
    *temp_r4_6 = sp48;
    temp_r4_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_7 + 4);
    *temp_r4_7 = sp44;
    temp_r4_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp3C = M2C_FIELD(arg0, f32 *, 4);
    sp40 = lbl_80388A58 + M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_8 + 4);
    *temp_r4_8 = sp40;
    temp_r4_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_9 + 4);
    *temp_r4_9 = sp3C;
    sp34 = temp_f6;
    temp_r4_10 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp30 = temp_f9;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_10 + 4);
    *temp_r4_10 = sp38;
    sp24 = lbl_80388A5C;
    temp_r4_11 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp20 = temp_f5;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_11 + 4);
    *temp_r4_11 = sp34;
    sp1C = temp_f4;
    temp_r4_12 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp10 = lbl_80388A5C;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_12 + 4);
    *temp_r4_12 = sp30;
    temp_r4_13 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp2C = M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_13 + 4);
    *temp_r4_13 = sp2C;
    sp28 = lbl_80388A58 + M2C_FIELD(arg0, f32 *, 4);
    temp_r4_14 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    spC = temp_f6;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_14 + 4);
    *temp_r4_14 = sp28;
    sp8 = temp_f4;
    temp_r4_15 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_15 + 4);
    *temp_r4_15 = sp24;
    temp_r4_16 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_16 + 4);
    *temp_r4_16 = sp20;
    temp_r4_17 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_17 + 4);
    *temp_r4_17 = sp1C;
    temp_r3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp18 = lbl_80388A58 + M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3 + 4);
    sp14 = lbl_80388A58 + M2C_FIELD(arg0, f32 *, 4);
    *temp_r3 = sp18;
    temp_r3_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_2 + 4);
    *temp_r3_2 = sp14;
    temp_r3_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_3 + 4);
    *temp_r3_3 = sp10;
    temp_r3_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_4 + 4);
    *temp_r3_4 = spC;
    temp_r3_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_5 + 4);
    *temp_r3_5 = sp8;
    return;
}

f32 fn_8009EFA4(u32 arg0) {
    M2C_UNK sp20;
    s8 sp1F;
    s8 sp1E;
    s8 sp1D;
    s8 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    u32 temp_r28;
    u32 temp_r29;
    u32 temp_r30;
    u8 var_r3;

    if ((u8) M2C_FIELD(lbl_803869E0, u8 *, 0x18) == 0) {
        goto block_2;
    }
    var_r3 = fn_80141898() == 0;
    goto block_3;
block_2:
    var_r3 = 1;
block_3:
    fn_801891D4((u32) var_r3, lbl_8038691C, lbl_80386918, lbl_80386914, lbl_80386910, lbl_8038690C, lbl_80386908);
    temp_r28 = fn_801EFB1C(lbl_80386910);
    temp_r29 = fn_801EFB1C(lbl_80386914);
    temp_r30 = fn_801EFB1C(lbl_80386918);
    fn_80189314(fn_801EFB1C(lbl_8038691C), (s32) temp_r30, (s32) temp_r29, (s32) temp_r28);
    fn_801884DC((u32) &lbl_802FA170, 1U);
    fn_8017F550(0, 0x100005E2, 0, 0);
    sp8 = 0x3C;
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, ((s32)0));
    fn_80181D70(0U);
    fn_80182604(1U, 1U, 1U, 0U, 0U);
    fn_80182218(0U, 1U, 4U, 0U, 0x7DU);
    fn_801862C0(0, 0, 0, 4, 0xFF, 0xFF, 0xFF);
    fn_801849A4(4U, 0U, 0U, 0U, 0U, 0U, 2U);
    fn_801849A4(5U, 0U, 0U, 0U, 0U, 0U, 2U);
    fn_801861BC(7U, 0U, 0U, 7U, 0U);
    fn_8018507C(0, 0, 0);
    fn_80184F1C(1U, 4U, 5U, 0U);
    fn_801819CC(&lbl_80235098);
    if (!(M2C_FIELD(arg0, s32 *, 0x40) & 4)) {
        goto block_5;
    }
    fn_8016F308((s32) &sp1C, arg0 + 0x30);
    goto block_6;
block_5:
    sp1F = 0xFF;
    sp1E = 0xFF;
    sp1D = 0xFF;
    sp1C = 0xFF;
block_6:
    sp18 = (s32) sp1C;
    fn_80184810(4, &sp18);
    if (!(M2C_FIELD(arg0, s32 *, 0x40) & 0x01000000)) {
        goto block_8;
    }
    sp8 = 1;
    spC = 0;
    fn_80185370(0U, 0xFU, 0xFU, 0xFU, 0xAU, 0U, 0U, 0U);
    sp8 = 1;
    spC = 0;
    sp10 = 0;
    sp14 = 0;
    fn_801855BC(0U, 7U, 7U, 7U, 4U, 0U, 0U, 0U);
    goto block_9;
block_8:
    sp8 = 1;
    spC = 0;
    fn_80185370(0U, 0xFU, 0xAU, 9U, 0xFU, 0U, 0U, 0U);
    sp8 = 1;
    spC = 0;
    sp10 = 0;
    sp14 = 0;
    fn_801855BC(0U, 7U, 7U, 7U, 6U, 0U, 0U, 0U);
block_9:
    PSMTXIdentity((s32) &sp20);
    fn_80187990((u32) &sp20, 0U, 1U);
    PSMTXScale((s32) &sp20);
    fn_80187260((u32) &sp20, 0U);
    return 0;
}

void fn_8009F308(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, M2C_UNK arg_sp8) {
    u8 sp84;
    u32 *sp80;
    M2C_UNK *sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    void *sp68;
    f64 sp60;
    f64 sp58;
    f64 sp50;
    f64 sp48;
    f64 sp40;
    f64 sp38;
    f64 sp30;
    f64 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    f32 var_f1;
    s32 var_r27;
    u32 temp_r6;
    u32 temp_r7;
    u8 *var_r28;
    u8 temp_r3;
    u8 var_r7;
    void *temp_r29;
    void *temp_r30;
    f32 __m2c_bw1;

    if (((s32)0)) {
        goto block_2;
    }
    sp28 = (f64) farg0;
    sp30 = (f64) farg1;
    sp38 = (f64) farg2;
    sp40 = (f64) farg3;
    sp48 = (f64) farg4;
    sp50 = (f64) farg5;
    sp58 = (f64) farg6;
    sp60 = (f64) farg7;
block_2:
    sp8 = arg0;
    spC = arg1;
    temp_r29 = (u8 *)&lbl_802CF9C0 + 0x2C0;
    var_r27 = 1;
    sp10 = arg2;
    sp14 = arg3;
    sp18 = arg4;
    sp1C = arg5;
    sp20 = arg6;
    sp24 = arg7;
    sp78 = 0x01000000;
    sp7C = &arg_sp8;
    sp80 = &sp8;
    fn_801F7400(&sp84, (s32) arg0, (s32) &sp78);
    var_r28 = &sp84;
    temp_r30 = (u8 *)&lbl_802CF9C0 + 0x260;
    goto loop_24;
block_3:
    if ((s32) temp_r3 == 0xD) {
        goto block_23;
    }
    if ((s32) temp_r3 >= 0xD) {
        goto block_7;
    }
    if ((s32) temp_r3 == 0xA) {
        goto block_9;
    }
    goto block_11;
block_7:
    if ((s32) temp_r3 == 0x20) {
        goto block_10;
    }
    goto block_11;
block_9:
    M2C_FIELD(&lbl_802CF9C0, u16 *, 0x2C0) = (u16) M2C_FIELD(temp_r29, s32 *, 4);
    M2C_FIELD(temp_r29, u16 *, 2) = (u16) (M2C_FIELD(temp_r29, u16 *, 2) + 1);
    goto block_23;
block_10:
    M2C_FIELD(&lbl_802CF9C0, u16 *, 0x2C0) = (u16) (M2C_FIELD(&lbl_802CF9C0, u16 *, 0x2C0) + 1);
    goto block_23;
block_11:
    if ((s32) temp_r3 >= 0x20) {
        goto block_13;
    }
    var_r7 = 0x2E;
    goto block_19;
block_13:
    if (!(temp_r3 & 0x80)) {
        goto block_15;
    }
    var_r7 = 0x2E;
    var_r28 += 1;
    goto block_19;
block_15:
    if ((s32) temp_r3 < 0x21) {
        goto block_18;
    }
    if ((s32) temp_r3 > 0x7E) {
        goto block_18;
    }
    var_r7 = temp_r3;
    goto block_19;
block_18:
    var_r7 = -1U;
block_19:
    if ((s32) var_r7 == -1) {
        goto block_23;
    }
    temp_r7 = var_r7 >> 0x1FU;
    temp_r6 = (var_r7 << 0x1C) - temp_r7;
    var_f1 = (f32) M2C_FIELD(temp_r29, u8 *, 0x11) / lbl_80388A60;
    M2C_FIELD(&lbl_802CF9C0, f32 *, 0x260) = (f32) (lbl_80388A58 * (f32) M2C_FIELD(&lbl_802CF9C0, u16 *, 0x2C0));
    M2C_FIELD(temp_r30, f32 *, 4) = (f32) (lbl_80388A58 * (f32) M2C_FIELD(temp_r29, u16 *, 2));
    M2C_FIELD(temp_r30, f32 *, 0x10) = (f32) (lbl_80388A58 * (f32) (((temp_r6 << 4) | (temp_r6 >> 0x1CU)) + temp_r7));
    M2C_FIELD(temp_r30, f32 *, 0x14) = (f32) (lbl_80388A58 * (f32) ((s32) var_r7 / 16));
    M2C_FIELD(temp_r30, f32 *, 0x20) = (f32) ((f32) M2C_FIELD(temp_r29, u16 *, 0xC) * lbl_80388A78 * lbl_80388A50);
    if (M2C_FIELD(temp_r30, f32 *, 0x20)) M2C_FIELD(temp_r30, f32 *, 0x24) = (f32) ((f32) M2C_FIELD(temp_r29, u16 *, 0xE) * lbl_80388A78);
    M2C_FIELD(temp_r30, f32 *, 0x30) = (f32) ((f32) M2C_FIELD(temp_r29, u8 *, 0x10) / lbl_80388A60);
    if (M2C_FIELD(temp_r30, f32 *, 0x30)) M2C_FIELD(temp_r30, f32 *, 0x34) = var_f1;
    M2C_FIELD(temp_r30, f32 *, 0x38) = (f32) ((f32) M2C_FIELD(temp_r29, u8 *, 0x12) / lbl_80388A60);
    if (!var_r27) {
        goto block_22;
    }
    sp70 = fn_8017528C();
    __m2c_bw1 = (fn_8009EFA4((u32) ((u8 *)&lbl_802CF9C0 + 0x260)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    var_r27 = 0;
block_22:
    M2C_FIELD(&lbl_802CF9C0, u16 *, 0x2C0) = (u16) (M2C_FIELD(&lbl_802CF9C0, u16 *, 0x2C0) + 1);
block_23:
    var_r28 += 1;
loop_24:
    temp_r3 = *var_r28;
    if (temp_r3 != 0) {
        goto block_3;
    }
    fn_801818A4();
    sp74 = fn_8017528C() - sp70;
    if (var_r27 != 0) {
        goto block_27;
    }
    sp68 = (u8 *)&lbl_802CF9C0 + 0x2E0;
    sp6C = lbl_80385FC0;
    fn_80176734(&sp68, 2, 2);
block_27:
    return;
}
