#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80248BB0;
__declspec(section ".data") extern M2C_UNK lbl_802D1650;
extern s32 lbl_80386020;
extern u8 lbl_80386024;
extern volatile f32 lbl_80388C20;
extern f32 lbl_80388C38;
extern f32 lbl_80388C44;
extern f32 lbl_80388C48;
extern f32 lbl_80388C98;
extern f32 lbl_80388DD0;
extern f32 lbl_80388DE8;

void fn_800A5D6C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 q[4] __attribute__((aligned(16)));
    u8 fr[744] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(fr - 0x10))
#define arg_sp10 (*(M2C_UNK *)(fr + 0x0))
#define arg_sp18 (*(f32 *)(fr + 0x8))
#define arg_sp20 (*(f32 *)(fr + 0x10))
#define arg_sp24 (*(f32 *)(fr + 0x14))
#define arg_sp28 (*(f32 *)(fr + 0x18))
#define arg_sp2C (*(f32 *)(fr + 0x1C))
#define arg_sp30 (*(f32 *)(fr + 0x20))
#define arg_sp34 (*(f32 *)(fr + 0x24))
#define arg_sp38 (*(f32 *)(fr + 0x28))
#define arg_sp3C (*(f32 *)(fr + 0x2C))
#define arg_sp40 (*(M2C_UNK *)(fr + 0x30))
#define arg_spA0 (*(M2C_UNK *)(fr + 0x90))
#define arg_spE0 (*(M2C_UNK *)(fr + 0xD0))
#define arg_sp120 (*(f32 *)(fr + 0x110))
#define arg_sp124 (*(f32 *)(fr + 0x114))
#define arg_sp128 (*(f32 *)(fr + 0x118))
#define arg_sp144 (*(f32 *)(fr + 0x134))
#define arg_sp148 (*(f32 *)(fr + 0x138))
#define arg_sp14C (*(f32 *)(fr + 0x13C))
#define arg_sp150 (*(f32 *)(fr + 0x140))
#define arg_sp154 (*(f32 *)(fr + 0x144))
#define arg_sp158 (*(f32 *)(fr + 0x148))
#define arg_sp174 (*(f32 *)(fr + 0x164))
#define arg_sp178 (*(f32 *)(fr + 0x168))
#define arg_sp17C (*(f32 *)(fr + 0x16C))
#define arg_sp180 (*(M2C_UNK *)(fr + 0x170))

    u8 *var_r19_3;
    u8 *var_r19_4;
    u8 *var_r20;
    u8 *var_r29;
    u8 *var_r29_2;
    u8 *var_r5;
    u8 *var_r19_b;
    u8 *var_r20_2;
    u8 *var_r20_3;
    u8 *var_r21;
    u8 *var_r21_2;
    u8 *var_r30;
    f32 *var_r6;
    f32 *var_r7;
    f32 temp_f31;
    f32 temp_f30;
    f32 temp_f29;
    f32 temp_f28_2;
    f32 temp_f0;
    f32 __attribute__((aligned(16))) temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f28;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f3;
    f32 var_f1;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r18;
    s32 var_r18_2;
    s32 var_r18_3;
    s32 var_r20_4;
    s32 var_r4;
    s32 var_r8;
    u32 var_r19_2;
    u32 var_r23;
    u32 var_r28;
    u32 var_r3_2;
    u8 *var_r3;
    u8 *temp_r4;
    u8 *gb;
    u8 *var_i6;
    u8 *var_pb;
    u8 *var_slot;

    gb = (u8 *) &lbl_80248BB0;
    if ((s8) lbl_80386024 != 0) {
        goto block_2;
    }
    lbl_80386020 = 0;
    lbl_80386024 = 1;
block_2:
    fn_8015CDF8();
    var_r30 = (u8 *)(&arg_sp120);
    var_r29 = (u8 *)(&arg_spA0);
    temp_f28 = lbl_80388DD0;
    var_r23 = arg0;
    var_r21 = var_r30;
    var_r20 = (u8 *)(var_r29);
    var_r19_b = (u8 *)(&arg_sp20);
    var_r18 = 0;
loop_3:
    M2C_FIELD(var_r21, f32 *, 0) = M2C_FIELD(var_r23, f32 *, 0);
    M2C_FIELD(var_r21, f32 *, 4) = (f32) M2C_FIELD(var_r23, f32 *, 4);
    M2C_FIELD(var_r21, f32 *, 8) = (f32) M2C_FIELD(var_r23, f32 *, 8);
    fn_8015E974(var_r20, var_r21);
    temp_f4 = M2C_FIELD(var_r20, f32 *, 8);
    if (temp_f4 > temp_f28) {
        goto block_55;
    }
    var_r18 += 1;
    var_r23 += 0xC;
    temp_f3 = M2C_FIELD(&lbl_802D1650, f32 *, 0) - M2C_FIELD(var_r20, f32 *, 0);
    var_r21 += 0xC;
    temp_f0 = M2C_FIELD(&lbl_802D1650, f32 *, 4) - M2C_FIELD(var_r20, f32 *, 4);
    var_r20 += 0x10;
    temp_f2 = M2C_FIELD(&lbl_802D1650, f32 *, 8) - temp_f4;
    temp_f1 = temp_f3 * temp_f3;
    temp_f6 = temp_f0 * temp_f0;
    temp_f2 = temp_f2 * temp_f2;
    M2C_FIELD(var_r19_b, f32 *, 0) = temp_f2 + (temp_f6 + temp_f1);
    var_r19_b += 4;
    if (var_r18 < 4) {
        goto loop_3;
    }
    var_r19_2 = arg0;
    var_r20_2 = var_r30;
    var_r18_2 = 0;
loop_6:
    fn_8015E874(var_r20_2 + 0x30, (void *) var_r19_2, (void *) arg1);
    var_r18_2 += 1;
    var_r20_2 += 0xC;
    var_r19_2 += 0xC;
    if (var_r18_2 < 4) {
        goto loop_6;
    }
    var_r21_2 = (u8 *)(&arg_sp150);
    var_r19_3 = (u8 *)(&arg_spE0);
    var_r20_3 = (u8 *)(&arg_sp30);
    temp_f31 = (arg_sp150 + arg_sp174) * lbl_80388C48;
    temp_f30 = (arg_sp154 + arg_sp178) * lbl_80388C48;
    temp_f28_2 = lbl_80388DD0;
    var_r18_3 = 4;
    temp_f29 = (arg_sp158 + arg_sp17C) * lbl_80388C48;
loop_8:
    M2C_FIELD(var_r21_2, f32 *, 0) = (M2C_FIELD(arg4, f32 *, 0) * (M2C_FIELD(var_r21_2, f32 *, 0) - temp_f31)) + temp_f31;
    M2C_FIELD(var_r21_2, f32 *, 4) = (f32) ((M2C_FIELD(arg4, f32 *, 4) * (M2C_FIELD(var_r21_2, f32 *, 4) - temp_f30)) + temp_f30);
    M2C_FIELD(var_r21_2, f32 *, 8) = (f32) ((M2C_FIELD(arg4, f32 *, 8) * (M2C_FIELD(var_r21_2, f32 *, 8) - temp_f29)) + temp_f29);
    fn_8015E974(var_r19_3, var_r21_2);
    temp_f4_2 = M2C_FIELD(var_r19_3, f32 *, 8);
    if (temp_f4_2 > temp_f28_2) {
        goto block_55;
    }
    var_r18_3 += 1;
    var_r21_2 += 0xC;
    temp_f3_2 = M2C_FIELD(&lbl_802D1650, f32 *, 0) - M2C_FIELD(var_r19_3, f32 *, 0);
    var_r19_3 += 0x10;
    temp_f0_3 = M2C_FIELD(&lbl_802D1650, f32 *, 4) - M2C_FIELD(var_r19_3 - 0x10, f32 *, 4);
    temp_f2_2 = M2C_FIELD(&lbl_802D1650, f32 *, 8) - temp_f4_2;
    temp_f1_2 = temp_f3_2 * temp_f3_2;
    temp_f6_2 = temp_f0_3 * temp_f0_3;
    temp_f2_2 = temp_f2_2 * temp_f2_2;
    M2C_FIELD(var_r20_3, f32 *, 0) = temp_f2_2 + (temp_f1_2 + temp_f6_2);
    var_r20_3 += 4;
    if (var_r18_3 < 8) {
        goto loop_8;
    }
    var_f1 = arg_sp20;
    var_r28 = 0;
    if (!(var_f1 > arg_sp24)) {
        goto block_12;
    }
    var_f1 = arg_sp24;
    var_r28 = 1;
block_12:
    if (!(var_f1 > arg_sp28)) {
        goto block_14;
    }
    var_f1 = arg_sp28;
    var_r28 = 2;
block_14:
    if (!(var_f1 > arg_sp2C)) {
        goto block_16;
    }
    var_f1 = arg_sp2C;
    var_r28 = 3;
block_16:
    if (!(var_f1 > arg_sp30)) {
        goto block_18;
    }
    var_f1 = arg_sp30;
    var_r28 = 4;
block_18:
    if (!(var_f1 > arg_sp34)) {
        goto block_20;
    }
    var_f1 = arg_sp34;
    var_r28 = 5;
block_20:
    if (!(var_f1 > arg_sp38)) {
        goto block_22;
    }
    var_f1 = arg_sp38;
    var_r28 = 6;
block_22:
    if (!(var_f1 > arg_sp3C)) {
        goto block_24;
    }
    var_r28 = 7;
block_24:
    if (var_r28 < 4U) {
        goto block_26;
    }
    var_r28 = 7 - var_r28;
block_26:
    fn_8015EAE8(&arg_sp10, (void *) arg1);
    fn_8015E904(&arg_sp10, &arg_sp10);
    temp_f29_2 = lbl_80388C44 - arg_sp18;
    fn_8015CE2C();
    var_r19_4 = (u8 *)(&arg_sp40);
    var_r20_4 = 0;
loop_27:
    fn_8015EA1C(var_r19_4, var_r30);
    var_r20_4 += 1;
    var_r30 += 0xC;
    temp_f0_4 = -M2C_FIELD(var_r29, f32 *, 8);
    var_r29 += 0x10;
    M2C_FIELD(var_r19_4, f32 *, 8) = temp_f0_4;
    var_r19_4 += 0xC;
    if (var_r20_4 < 8) {
        goto loop_27;
    }
    var_i6 = (u8 *) (var_r28 * 6);
    var_pb = gb + 0x30;
    var_r29_2 = (u8 *)(&arg_sp180);
    var_r5 = (u8 *)(var_r29_2);
    var_r6 = (float *) (gb + 0x60);
    var_r7 = (float *) (gb + 0x78);
    var_r3 = var_pb + (u32) var_i6;
    for (var_r8 = 0; var_r8 < 8; var_r8++) {
loop_29:
    if (!var_r28) {
        goto block_31;
    }
    if (var_r28 != 2) {
        goto block_34;
    }
block_31:
    if (var_r8 < 3) {
        goto block_33;
    }
    M2C_FIELD(var_r5, f32 *, 0x10) = (f32) M2C_FIELD(arg3, f32 *, 0);
    M2C_FIELD(var_r5, f32 *, 0x14) = (f32) M2C_FIELD(arg3, f32 *, 4);
    M2C_FIELD(var_r5, f32 *, 0x18) = (f32) M2C_FIELD(arg3, f32 *, 8);
    M2C_FIELD(var_r5, f32 *, 0x1C) = (f32) M2C_FIELD(arg3, f32 *, 0xC);
    goto block_37;
block_33:
    M2C_FIELD(var_r5, f32 *, 0x10) = (f32) M2C_FIELD(arg2, f32 *, 0);
    M2C_FIELD(var_r5, f32 *, 0x14) = (f32) M2C_FIELD(arg2, f32 *, 4);
    M2C_FIELD(var_r5, f32 *, 0x18) = (f32) M2C_FIELD(arg2, f32 *, 8);
    M2C_FIELD(var_r5, f32 *, 0x1C) = (f32) M2C_FIELD(arg2, f32 *, 0xC);
    goto block_37;
block_34:
    if (var_r8 < 3) {
        goto block_36;
    }
    M2C_FIELD(var_r5, f32 *, 0x10) = (f32) M2C_FIELD(arg3, f32 *, 0);
    M2C_FIELD(var_r5, f32 *, 0x14) = (f32) M2C_FIELD(arg3, f32 *, 4);
    M2C_FIELD(var_r5, f32 *, 0x18) = (f32) M2C_FIELD(arg3, f32 *, 8);
    M2C_FIELD(var_r5, f32 *, 0x1C) = (f32) M2C_FIELD(arg3, f32 *, 0xC);
    goto block_37;
block_36:
    M2C_FIELD(var_r5, f32 *, 0x10) = (f32) M2C_FIELD(arg2, f32 *, 0);
    M2C_FIELD(var_r5, f32 *, 0x14) = (f32) M2C_FIELD(arg2, f32 *, 4);
    M2C_FIELD(var_r5, f32 *, 0x18) = (f32) M2C_FIELD(arg2, f32 *, 8);
    M2C_FIELD(var_r5, f32 *, 0x1C) = (f32) M2C_FIELD(arg2, f32 *, 0xC);
block_37:
    temp_f1 = *var_r6;
    temp_f0_5 = *var_r7;
    var_r6 += 4;
    var_r7 += 4;
    temp_r4 = (u8 *) &((f32 (*)[3]) (fr + 0x20))[(s8) *var_r3][0];
    M2C_FIELD(var_r5, f32 *, 0x1C) = (f32) (M2C_FIELD(var_r5, f32 *, 0x1C) * temp_f29_2);
    var_r3 += 1;
    M2C_FIELD(var_r5, f32 *, 0) = (f32) M2C_FIELD(temp_r4, f32 *, 0);
    M2C_FIELD(var_r5, f32 *, 4) = (f32) M2C_FIELD(temp_r4, f32 *, 4);
    M2C_FIELD(var_r5, f32 *, 8) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
    M2C_FIELD(var_r5, f32 *, 0x20) = temp_f1;
    M2C_FIELD(var_r5, f32 *, 0x24) = temp_f0_5;
    var_r5 += 0x30;
    }
    fn_80171A34((u32) &arg_sp180, 6U, 0x1000126DU, 0x02000114U);
    if (!(temp_f29_2 < lbl_80388C44)) {
        goto block_55;
    }
    var_r3_2 = arg0;
    var_r4 = 0;
    temp_f6 = (arg_sp120 + arg_sp144) * lbl_80388C48;
    temp_f4_3 = (arg_sp124 + arg_sp148) * lbl_80388C48;
    temp_f5 = (arg_sp128 + arg_sp14C) * lbl_80388C48;
    for (var_r4 = 0; var_r4 < 8; var_r4++) {
loop_40:
    M2C_FIELD(var_r29_2, f32 *, 0x10) = (f32) M2C_FIELD(arg2, f32 *, 0);
    M2C_FIELD(var_r29_2, f32 *, 0x14) = (f32) M2C_FIELD(arg2, f32 *, 4);
    M2C_FIELD(var_r29_2, f32 *, 0x18) = (f32) M2C_FIELD(arg2, f32 *, 8);
    M2C_FIELD(var_r29_2, f32 *, 0x1C) = (f32) M2C_FIELD(arg2, f32 *, 0xC);
    M2C_FIELD(var_r29_2, f32 *, 0x1C) = (f32) (M2C_FIELD(var_r29_2, f32 *, 0x1C) * (lbl_80388C20 * (lbl_80388C44 - temp_f29_2)));
    if (!(M2C_FIELD(var_r29_2, f32 *, 0x1C) > lbl_80388C44)) {
        goto block_42;
    }
    M2C_FIELD(var_r29_2, f32 *, 0x1C) = (f32) lbl_80388C44;
block_42:
    M2C_FIELD(var_r29_2, f32 *, 0) = (f32) ((lbl_80388C98 * (M2C_FIELD(var_r3_2, f32 *, 0) - temp_f6)) + temp_f6);
    M2C_FIELD(var_r29_2, f32 *, 4) = (f32) ((lbl_80388C98 * (M2C_FIELD(var_r3_2, f32 *, 4) - temp_f4_3)) + temp_f4_3);
    M2C_FIELD(var_r29_2, f32 *, 8) = (f32) ((lbl_80388C98 * (M2C_FIELD(var_r3_2, f32 *, 8) - temp_f5)) + temp_f5);
    if (var_r4 == 2) {
        goto block_51;
    }
    if (var_r4 >= 2) {
        goto block_47;
    }
    if (var_r4 == 0) {
        goto block_49;
    }
    keep the source, add -opt nocse so 0 is reloaded per chain {
        goto block_50;
    }
    goto block_53;
block_47:
    if (var_r4 >= 4) {
        goto block_53;
    }
    goto block_52;
block_49:
    M2C_FIELD(var_r29_2, f32 *, 0x20) = (f32) lbl_80388C38;
    M2C_FIELD(var_r29_2, f32 *, 0x24) = (f32) lbl_80388C38;
    goto block_53;
block_50:
    M2C_FIELD(var_r29_2, f32 *, 0x20) = (f32) lbl_80388C38;
    M2C_FIELD(var_r29_2, f32 *, 0x24) = (f32) lbl_80388DE8;
    goto block_53;
block_51:
    M2C_FIELD(var_r29_2, f32 *, 0x20) = (f32) lbl_80388DE8;
    M2C_FIELD(var_r29_2, f32 *, 0x24) = (f32) lbl_80388C38;
    goto block_53;
block_52:
    M2C_FIELD(var_r29_2, f32 *, 0x20) = (f32) lbl_80388DE8;
    M2C_FIELD(var_r29_2, f32 *, 0x24) = (f32) lbl_80388DE8;
block_53:
    var_r29_2 += 0x30;
    var_r3_2 += 0xC;
    }
    fn_8015D1C4();
    fn_801723C0((s32) &arg_sp180, 4, 0x1000126F, 0x02000114);
block_55:
    return;
}
