#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 spC4;
extern u32 spC0;
extern u32 spB8;
extern u32 spB4;
extern u32 spAE;

__declspec(section ".data") extern M2C_UNK lbl_80227558;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B08;
extern const f32 lbl_8038775C;
extern const f32 lbl_80387770;
extern const f32 lbl_8038777C;
extern f32 lbl_80387784;
extern f32 lbl_80387790;
extern const f32 lbl_80387794;

void fn_800489A8(u32 arg0) {
    f32 spBC;
    f32 spB0;
    M2C_UNK spA8;
    M2C_UNK sp9C;
    M2C_UNK sp90;
    s16 sp8A;
    s16 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    M2C_UNK sp68;
    s32 sp64;
    s32 sp60;
    M2C_UNK sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    M2C_UNK sp40;
    M2C_UNK sp38;
    s32 sp34;
    s32 sp30;
    M2C_UNK sp28;
    M2C_UNK sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f31;
    s32 *temp_r4;
    s32 *temp_r4_2;
    s32 temp_r3;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 var_r19;
    s32 var_r20;
    s32 var_r20_2;
    s32 var_r21;
    s32 var_r21_3;
    s32 var_r21_4;
    s32 var_r22_2;
    s32 var_r4;
    s32 var_r4_2;
    u32 var_r21_2;
    u32 var_r22;
    u32 var_r23;
    u32 var_r24;
    u32 var_r26_2;
    u32 var_r27;
    u32 var_r29;
    u8 temp_r0;
    void *temp_r19;
    u8 *temp_r31;
    void *temp_r4_3;
    u8 *temp_r5;
    void *temp_r5_2;
    u8 *var_r20_3;
    u8 *var_r24_2;
    u8 *var_r24_3;
    u8 *var_r25;
    u8 *var_r25_2;
    u8 *var_r25_3;
    u8 *var_r26;
    u8 *var_r26_3;
    u8 *var_r27_2;

    f32 __m2c_bw1;
    temp_r31 = M2C_FIELD(arg0, void **, 0x10);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 0) {
        goto block_8;
    }
    M2C_FIELD(arg0, s32 *, 0x340) = 0;
    temp_r5 = (u8 *)&lbl_80227558 + 0x2C8;
    M2C_FIELD(arg0, s32 **, 0x348) = NULL;
    temp_r4 = M2C_FIELD(arg0, s32 **, 0x348);
    if (temp_r4 == NULL) {
        goto block_3;
    }
    var_r4 = *temp_r4;
    goto block_4;
block_3:
    var_r4 = -1;
block_4:
    M2C_FIELD(arg0, s32 *, 0x34C) = var_r4;
    M2C_FIELD(arg0, f32 *, 0x358) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x360) = (f32) M2C_FIELD(&lbl_80227558, f32 *, 0x2C8);
    M2C_FIELD(arg0, f32 *, 0x364) = (f32) M2C_FIELD(temp_r5, f32 *, 4);
    temp_r5_2 = temp_r5 + 0xC;
    M2C_FIELD(arg0, f32 *, 0x368) = (f32) M2C_FIELD(temp_r5, f32 *, 8);
    if (M2C_FIELD(arg0, f32 *, 0x368)) M2C_FIELD(arg0, s32 *, 0x344) = 0;
    M2C_FIELD(arg0, s32 **, 0x350) = NULL;
    temp_r4_2 = M2C_FIELD(arg0, s32 **, 0x350);
    if (temp_r4_2 == NULL) {
        goto block_6;
    }
    var_r4_2 = *temp_r4_2;
    goto block_7;
block_6:
    var_r4_2 = -1;
block_7:
    M2C_FIELD(arg0, s32 *, 0x354) = var_r4_2;
    if (M2C_FIELD(arg0, s32 *, 0x354)) M2C_FIELD(arg0, f32 *, 0x35C) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, f32 *, 0x36C) = (f32) M2C_FIELD(temp_r5, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x370) = (f32) M2C_FIELD(temp_r5_2, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x374) = (f32) M2C_FIELD(temp_r5_2, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x378) = (f32) lbl_8038775C;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_8:
    if (!(M2C_FIELD(temp_r31, u8 *, 0x10D) & 1)) {
        goto block_67;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x100) != 0) {
        goto block_13;
    }
    if ((s8) M2C_FIELD(fn_8005751C(), u8 *, 0x1C) != 0) {
        goto block_12;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x156) != 0) {
        goto block_15;
    }
block_12:
    M2C_FIELD(temp_r31, f32 *, 0x1A4) = (f32) lbl_8038775C;
    goto block_15;
block_13:
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x156) != 0) {
        goto block_15;
    }
    M2C_FIELD(temp_r31, f32 *, 0x1A4) = (f32) lbl_8038775C;
block_15:
    temp_f1 = M2C_FIELD(temp_r31, f32 *, 0x1A4);
    if (!(temp_f1 > lbl_8038775C)) {
        goto block_27;
    }
    var_r29 = arg0;
    var_r27 = arg0;
    var_r24 = arg0;
    var_r26 = (u8 *)&lbl_80227558 + 0x2E0;
    var_r25 = (u8 *)&lbl_80227558 + 0x2F8;
    var_r21 = 0;
    var_r20 = 0x100;
    M2C_FIELD(temp_r31, f32 *, 0x1A4) = (f32) (temp_f1 - lbl_80385B08);
loop_17:
    if ((u8) *(temp_r31 + (var_r21 + 0x159)) == 0) {
        goto block_20;
    }
    if ((u32) M2C_FIELD(var_r29, u32 *, 0x340) == 0U) {
        goto block_25;
    }
    temp_r5_3 = M2C_FIELD(var_r27, s32 *, 0x348);
    sp70 = temp_r5_3;
    sp74 = M2C_FIELD(var_r27, s32 *, 0x34C);
    fn_800D32DC(&sp70, 0, temp_r5_3);
    M2C_FIELD(var_r29, u32 *, 0x340) = 0U;
    goto block_25;
block_20:
    if ((u32) M2C_FIELD(var_r29, u32 *, 0x340) != 0U) {
        goto block_25;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x154) != 2) {
        goto block_23;
    }
    fn_800D335C((u32) &sp68, var_r27 + 0x348, arg0, 0x18AU, (u32) var_r26, 0U, 0U, 1U, lbl_80387770);
    sp60 = M2C_FIELD(var_r27, s32 *, 0x348);
    sp64 = M2C_FIELD(var_r27, s32 *, 0x34C);
    fn_800D2EF8(&sp60, arg0 + (var_r20 + 0x40));
    goto block_24;
block_23:
    fn_800D335C((u32) &sp58, var_r27 + 0x348, arg0, 0x18AU, (u32) var_r25, 0U, 0U, 1U, lbl_80387770);
    sp50 = M2C_FIELD(var_r27, s32 *, 0x348);
    sp54 = M2C_FIELD(var_r27, s32 *, 0x34C);
    fn_800D2EF8(&sp50, var_r24 + 0x40);
block_24:
    M2C_FIELD(var_r29, u32 *, 0x340) = 1U;
block_25:
    var_r21 += 1;
    var_r27 += 8;
    var_r26 += 0xC;
    var_r20 += 0x100;
    var_r25 += 0xC;
    var_r24 += 0x80;
    var_r29 += 4;
    if (var_r21 < 2) {
        goto loop_17;
    }
    goto block_31;
block_27:
    var_r19 = 0;
    var_r21_2 = arg0;
    var_r22 = arg0;
loop_28:
    if ((u32) M2C_FIELD(var_r21_2, u32 *, 0x340) == 0U) {
        goto block_30;
    }
    temp_r5_4 = M2C_FIELD(var_r22, s32 *, 0x348);
    sp48 = temp_r5_4;
    sp4C = M2C_FIELD(var_r22, s32 *, 0x34C);
    fn_800D32DC(&sp48, 0, temp_r5_4);
    M2C_FIELD(var_r21_2, u32 *, 0x340) = 0U;
block_30:
    var_r19 += 1;
    var_r22 += 8;
    var_r21_2 += 4;
    if (var_r19 < 2) {
        goto loop_28;
    }
block_31:
    temp_f31 = lbl_8038777C;
    var_r24_2 = temp_r31;
    var_r26_2 = arg0;
    var_r25_2 = (u8 *)&lbl_80227558 + 0x310;
    var_r27_2 = (u8 *)&lbl_80227558 + 0x340;
    var_r21_3 = 0;
    var_r20_2 = 0x100;
loop_32:
    M2C_FIELD(var_r24_2, f32 *, 0x1BC) = temp_f31;
    temp_r4_3 = temp_r31 + var_r21_3;
    if ((u8) M2C_FIELD(temp_r4_3, u8 *, 0x248) == 0) {
        goto block_42;
    }
    if ((s32) (M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) & 3) != (s32) M2C_FIELD(temp_r31, u8 *, 0xE6)) {
        goto block_42;
    }
    if ((u8) M2C_FIELD(temp_r4_3, u8 *, 0x159) != 0) {
        goto block_42;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x154) != 2) {
        goto block_37;
    }
    temp_r19 = (void *)(arg0 + (var_r20_2 + 0x40));
    fn_80015884(&sp9C, var_r25_2, temp_r19);
    fn_80015884(&sp90, var_r25_2 + 0xC, temp_r19);
    goto block_38;
block_37:
    fn_80015884(&sp9C, var_r27_2, var_r26_2 + 0x40);
    fn_80015884(&sp90, var_r27_2 + 0xC, var_r26_2 + 0x40);
block_38:
    __m2c_bw1 = (fn_80061EE4(lbl_80387790));
    M2C_FIELD(var_r24_2, f32 *, 0x1BC) = (*( f32 *)(void *)&__m2c_bw1);
    if (!(M2C_FIELD(var_r24_2, f32 *, 0x1BC) > lbl_8038775C)) {
        goto block_42;
    }
    if (spAE & 0x1F) {
        goto block_41;
    }
    M2C_FIELD(var_r24_2, f32 *, 0x1BC) = (f32) lbl_8038777C;
    goto block_42;
block_41:
    fn_8003C4D4((s32) &sp88, (s32) &spB0);
    sp88 = -sp88;
    sp8A += 0x8000;
    fn_800D335C((u32) &sp40, 0U, 0U, 0x127U, (u32) &spBC, (u32) &sp88, 4U, 1U, lbl_80387784);
    M2C_FIELD(temp_r31, f32 *, 0x1C4) = spB0;
    M2C_FIELD(temp_r31, f32 *, 0x1C8) = spB4;
    M2C_FIELD(temp_r31, f32 *, 0x1CC) = spB8;
    M2C_FIELD(temp_r31, f32 *, 0x1D0) = spBC;
    M2C_FIELD(temp_r31, f32 *, 0x1D4) = spC0;
    M2C_FIELD(temp_r31, f32 *, 0x1D8) = spC4;
block_42:
    var_r21_3 += 1;
    var_r20_2 += 0x100;
    var_r25_2 += 0x18;
    var_r26_2 += 0x80;
    var_r27_2 += 0x18;
    var_r24_2 += 4;
    if (var_r21_3 < 2) {
        goto loop_32;
    }
    var_r20_3 = temp_r31;
    var_r23 = arg0;
    var_r24_3 = (u8 *)&lbl_80227558 + 0x370;
    var_r25_3 = (u8 *)&lbl_80227558 + 0x388;
    var_r26_3 = (u8 *)&lbl_80227558 + 0x3A0;
    var_r22_2 = 0;
    var_r21_4 = 0x100;
loop_44:
    if (fn_80045FD4((s32) M2C_FIELD(var_r20_3, s16 *, 0x264)) < 2) {
        goto block_46;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x156) != 0) {
        goto block_47;
    }
block_46:
    M2C_FIELD(var_r23, f32 *, 0x358) = (f32) lbl_8038775C;
    goto block_57;
block_47:
    M2C_FIELD(var_r23, f32 *, 0x358) = (f32) (M2C_FIELD(var_r23, f32 *, 0x358) - lbl_80385B08);
    if (!(M2C_FIELD(var_r23, f32 *, 0x358) < lbl_8038775C)) {
        goto block_57;
    }
    sp80 = 0;
    sp84 = -1;
    M2C_FIELD(var_r23, f32 *, 0x358) = fn_8003C92C(0);
    temp_r0 = M2C_FIELD(temp_r31, u8 *, 0x154);
    if (temp_r0 != 2) {
        goto block_53;
    }
    fn_800D335C((u32) &sp38, (u32) &sp80, (u32) temp_r31, 0x128U, (u32) var_r24_3, 0U, 0U, 1U, lbl_80387770);
    sp30 = sp80;
    sp34 = sp84;
    fn_800D2EF8(&sp30, arg0 + (var_r21_4 + 0x40));
    goto block_57;
block_53:
    if (temp_r0 == 1) {
        goto block_55;
    }
    fn_800D335C((u32) &sp28, (u32) &sp80, (u32) temp_r31, 0x128U, (u32) var_r25_3, 0U, 0U, 1U, lbl_80387770);
    goto block_56;
block_55:
    fn_800D335C((u32) &sp20, (u32) &sp80, (u32) temp_r31, 0x128U, (u32) var_r26_3, 0U, 0U, 1U, lbl_80387770);
block_56:
    sp18 = sp80;
    sp1C = sp84;
    fn_800D2EF8(&sp18, (s32) (temp_r31 + 0x40));
block_57:
    var_r22_2 += 1;
    var_r23 += 4;
    var_r24_3 += 0xC;
    var_r21_4 += 0x100;
    var_r25_3 += 0xC;
    var_r26_3 += 0xC;
    var_r20_3 += 2;
    if (var_r22_2 < 2) {
        goto loop_44;
    }
    if ((s16) M2C_FIELD(temp_r31, s16 *, 0x268) > 0xC8) {
        goto block_67;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x156) == 0) {
        goto block_67;
    }
    M2C_FIELD(arg0, f32 *, 0x378) = (f32) (M2C_FIELD(arg0, f32 *, 0x378) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x378) <= lbl_8038775C)) {
        goto block_67;
    }
    sp78 = 0;
    sp7C = -1;
    fn_8003C92C(0);
    fn_800D335C((u32) &sp10, (u32) &sp78, (u32) temp_r31, 0x129U, (u32) ((u8 *)&lbl_80227558 + 0x3B8), 0U, 0U, 1U);
    sp8 = sp78;
    spC = sp7C;
    fn_800D2EF8(&sp8, (s32) (temp_r31 + 0x40));
    temp_r3 = fn_8015F430();
    if ((s32) (temp_r3 & 7) >= 2) {
        goto block_66;
    }
    M2C_FIELD(arg0, f32 *, 0x378) = (f32) lbl_80387794;
    return;
block_66:
    M2C_FIELD(arg0, f32 *, 0x378) = fn_8003C92C(temp_r3);
block_67:
    return;
}
