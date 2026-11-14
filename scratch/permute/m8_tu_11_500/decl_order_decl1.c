#include "types.h"

extern M2C_UNK fn_11_30664();                           /* extern */
extern u32 fn_11_31198();                           /* extern */
extern M2C_UNK fn_11_34918();        /* extern */
extern M2C_UNK fn_80019C7C();                              /* extern */
extern M2C_UNK fn_80057E9C();                              /* extern */
extern M2C_UNK fn_800C29C4();                              /* extern */
extern void fn_11_D50();                   /* static */
extern void fn_11_27C();
extern void fn_11_334();
extern void fn_11_348();
extern void fn_11_35C();
__declspec(section ".data") extern u32 lbl_11_bss_0;
__declspec(section ".data") extern f32 lbl_11_rodata_348;
__declspec(section ".data") extern f32 lbl_11_rodata_34C;
extern M2C_UNK lbl_80223560;
extern u8 lbl_802A2B60;
extern u8 lbl_802A2D20;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_500(void *arg0) {
    s32 sp1C;
    M2C_UNK sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_7;
    s32 var_r28;
    u32 *var_r5;
    u32 temp_r0;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r30;
    u8 temp_r3;
    u8 temp_r0_6;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    u8 *sp24;
    u8 *sp20;
    fn_8001DCD4();
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14C) == 0) {
        goto block_2;
    }
    fn_8001D398(7);
    return;
block_2:
    if ((u16) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) != 0) {
        goto block_4;
    }
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) = (s32) (M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) + 1);
block_4:
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_115;
    }
    if ((u32) lbl_11_bss_0 == 0U) {
        goto block_9;
    }
    if (fn_8001AF34() > 0) {
        goto block_9;
    }
    if (fn_80059138(0x1000U) == 0) {
        goto block_9;
    }
    fn_80057E9C();
block_9:
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_115;
    }
    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    if (temp_r0 > 9U) {
        goto block_115;
    }
    switch (temp_r0) {                               /* jump table: jumptable_11_data_0 */
case 0:
    fn_8001D398(1);
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) = 0;
    fn_11_D50(arg0, &lbl_802A2B60);
    fn_8003E878(0);
    fn_8003E828(0U);
    fn_8010C758();
    fn_80114454();
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
    M2C_FIELD(arg0, u32 *, 0x34) = 1U;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
case 1:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 3U) {
        goto block_115;
    }
    fn_8003E878(1);
    fn_8001D398(4);
    fn_8001D398(5);
    M2C_FIELD(arg0, u32 *, 0x34) = 2U;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
case 2:
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x38);
    if (temp_r0_2 == 1) {
        goto block_20;
    }
    if (temp_r0_2 >= 1) {
        goto block_115;
    }
    if (temp_r0_2 >= 0) {
        goto block_19;
    }
    return;
block_19:
    fn_8003E828(1U);
    lbl_11_bss_0 = 1U;
    fn_8001D4F8();
    M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) = 0U;
    M2C_FIELD(&lbl_802A2D20, s8 *, 0xB8) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
block_20:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) != 5) {
        goto block_31;
    }
    temp_f1 = M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) + lbl_80385B08;
    lbl_11_bss_0 = 1U;
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) = temp_f1;
    if (!(temp_f1 > lbl_11_rodata_34C)) {
        goto block_23;
    }
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) = (f32) lbl_11_rodata_34C;
block_23:
    temp_f1_2 = M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) - lbl_80385B08;
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = temp_f1_2;
    if (!(temp_f1_2 < lbl_11_rodata_348)) {
        goto block_25;
    }
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = (f32) lbl_11_rodata_348;
block_25:
    var_r5 = M2C_FIELD(&lbl_802A2B60, u32 **, 0);
    if (var_r5 == NULL) {
        goto block_28;
    }
    if ((u32) *var_r5 != (u32) M2C_FIELD(&lbl_802A2B60, u32 *, 4)) {
        goto block_28;
    }
    goto block_29;
block_28:
    var_r5 = NULL;
block_29:
    if (var_r5 != NULL) {
        goto block_115;
    }
    fn_8001D100((s32) &lbl_11_rodata_348);
    return;
block_31:
    lbl_11_bss_0 = 0U;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 6U) {
        goto block_39;
    }
    if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) == 0) {
        goto block_38;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x19) {
        goto block_35;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x1A) {
        goto block_37;
    }
block_35:
    if ((s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x1C) <= 0) {
        goto block_37;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 9U;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
block_37:
    M2C_FIELD(arg0, u32 *, 0x34) = 4U;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
block_38:
    M2C_FIELD(arg0, u32 *, 0x34) = 3U;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
block_39:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 5U) {
        goto block_115;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 1U;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
case 3:
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x38);
    if (temp_r0_3 == 1) {
        goto block_48;
    }
    if (temp_r0_3 >= 1) {
        goto block_115;
    }
    if (temp_r0_3 >= 0) {
        goto block_45;
    }
    return;
block_45:
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x16F) >> 1U) & 1) {
        goto block_115;
    }
    temp_f1_3 = M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) - lbl_80385B08;
    M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) = temp_f1_3;
    ((s32)0);
    if (temp_f1_3 != lbl_11_rodata_348) {
        goto block_115;
    }
    M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) = (f32) lbl_11_rodata_348;
    fn_8001D398(7);
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
block_48:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 9U) {
        goto block_50;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) > 5U) {
        goto block_115;
    }
block_50:
    M2C_FIELD(arg0, u32 *, 0x34) = 1U;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
case 4:
    temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x38);
    if (temp_r0_4 == 1) {
        goto block_63;
    }
    if (temp_r0_4 >= 1) {
        goto block_55;
    }
    if (temp_r0_4 >= 0) {
        goto block_57;
    }
    return;
block_55:
    if (temp_r0_4 >= 3) {
        goto block_115;
    }
    goto block_68;
block_57:
    if ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0) > 0) {
        goto block_59;
    }
    M2C_FIELD(&lbl_802A2D20, s8 *, 1) = 1;
block_59:
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x16F) >> 1U) & 1) {
        goto block_115;
    }
    if ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0) > 0) {
        goto block_62;
    }
    fn_8008FD50(6, 2);
block_62:
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
block_63:
    temp_f1_4 = M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) - lbl_80385B08;
    M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) = temp_f1_4;
    ((s32)0);
    if (temp_f1_4 != lbl_11_rodata_348) {
        goto block_115;
    }
    M2C_FIELD(&lbl_802A2D20, f32 *, 0xB4) = (f32) lbl_11_rodata_348;
    if ((s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x18) > 0) {
        goto block_66;
    }
    if ((s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x1C) <= 0) {
        goto block_67;
    }
block_66:
    M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) = (u16) (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) | 0x400);
    fn_80114188();
    M2C_FIELD(arg0, s32 *, 0x38) = 2;
    return;
block_67:
    M2C_FIELD(arg0, u32 *, 0x34) = 6U;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
block_68:
    if (fn_80114404() != 0) {
        goto block_115;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 6U;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
case 9:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x38) == 0) {
        goto block_72;
    }
    goto block_75;
block_72:
    if ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0) > 0) {
        goto block_74;
    }
    M2C_FIELD(&lbl_802A2D20, s8 *, 1) = 1;
block_74:
    fn_800A9C40(0x21);
    fn_8001D398(1);
    fn_80114188();
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
    return;
block_75:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 3U) {
        goto block_115;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 6U;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    fn_80114454();
    return;
case 6:
    temp_r0_5 = M2C_FIELD(arg0, s32 *, 0x38);
    if (temp_r0_5 == 1) {
        goto block_103;
    }
    if (temp_r0_5 >= 1) {
        goto block_115;
    }
    if (temp_r0_5 >= 0) {
        goto block_81;
    }
    return;
block_81:
    fn_8003CE84((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x17C));
    fn_8003CE84((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x188));
    fn_8001E04C();
    if ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0) > 0) {
        goto block_83;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 7U;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
block_83:
    temp_r0_6 = M2C_FIELD(&lbl_802A2D20, u8 *, 0) - 1;
    M2C_FIELD(&lbl_802A2D20, u8 *, 0) = temp_r0_6;
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) = temp_r0_6;
    fn_80073C40();
    var_r30 = 0;
    if ((s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0) < 0) {
        goto block_102;
    }
    fn_8001D458(0);
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0);
    fn_11_34918(&sp10, &sp1C, &lbl_802A2D20);
    temp_r3 = M2C_FIELD((&lbl_80223560 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) * 0x14)), u8 *, 6);
    if (!(temp_r3 & 4)) {
        goto block_86;
    }
    var_r28 = 1;
    goto block_89;
block_86:
    if (!(temp_r3 & 2)) {
        goto block_88;
    }
    var_r28 = 3;
    goto block_89;
block_88:
    var_r28 = 0;
block_89:
    if (var_r28 == 0) {
        goto block_92;
    }
    var_r30 = fn_8003AB80((s32) &sp10, (s32) &sp1C, var_r28);
    if (var_r30 != 0) {
        goto block_92;
    }
    var_r28 = 0;
block_92:
    sp8 = (s16) sp1C;
    spA = (s16) sp20;
    spC = (s16) sp24;
    temp_r3_2 = fn_800796A4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x17C));
    if (var_r28 == 2) {
        goto block_101;
    }
    if (var_r28 >= 2) {
        goto block_97;
    }
    if (var_r28 == 0) {
        goto block_101;
    }
    if (var_r28 >= 0) {
        goto block_99;
    }
    goto block_101;
block_97:
    if (var_r28 >= 4) {
        goto block_101;
    }
    goto block_100;
block_99:
    fn_80042068(0U, var_r30);
    goto block_102;
block_100:
    fn_80042DE4(0, (void *) var_r30);
    goto block_102;
block_101:
    fn_80040EFC(0, (s32) temp_r3_2);
block_102:
    fn_8003E828(1U);
    fn_8003E878(1);
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
    return;
block_103:
    temp_ret = fn_11_31198(0);
    fn_800B4028(temp_ret, (u32) (u64) temp_ret);
    fn_8010C758();
    fn_80114454();
    __m2c_bw1 = (fn_8007323C(0U));
    fn_8007323C(1U, (*( f32 *)(void *)&__m2c_bw1));
    fn_80096ECC();
    fn_8008FD50(7, 0);
    fn_80177900(3U);
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) >= 0xB) {
        goto block_107;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) >= 9) {
        goto block_106;
    }
    goto block_107;
block_106:
    M2C_FIELD(&lbl_802A2B60, s8 *, 0x154) = 1;
block_107:
    fn_8001D398(4);
    fn_8001D398(5);
    M2C_FIELD(arg0, u32 *, 0x34) = 2U;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
case 7:
    temp_r0_7 = M2C_FIELD(arg0, s32 *, 0x38);
    if (temp_r0_7 == 1) {
        goto block_113;
    }
    if (temp_r0_7 >= 1) {
        goto block_115;
    }
    if (temp_r0_7 >= 0) {
        goto block_112;
    }
    return;
block_112:
    M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) = (u16) (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) | 0x400);
    fn_801143CC();
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
block_113:
    if (fn_8011442C() != 0) {
        goto block_115;
    }
    fn_8001D398(7);
block_115:
    return;
}
}

void fn_11_D50(void *arg0) {
    s32 sp1C;
    M2C_UNK sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    s32 var_r26;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 var_r29;
    u8 temp_r3_4;
    u8 *sp20;
    u8 *sp24;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;

    fn_80019C7C();
    fn_80162610(0);
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, 0, -1, 0x38);
    if (temp_r3 == 0) {
        goto block_27;
    }
    M2C_FIELD(arg0, u32 *, 0x40) = temp_r3;
    fn_8003E968((u32) arg0, temp_r3);
    fn_801075BC((s32) arg0);
    fn_800A9984(arg0, (s32) temp_r3);
    __m2c_bw2 = (fn_80032DF8((s32) temp_r3));
    fn_8008D8A8(temp_r3, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E), (*( f32 *)(void *)&__m2c_bw2));
    fn_80092358(temp_r3);
    fn_80073084(temp_r3, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
    fn_8001F840((s32) temp_r3);
    fn_80057378(M2C_FIELD(&lbl_802A2B60, u32 *, 0x180));
    fn_801272AC((s32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x180));
    fn_11_30664(M2C_FIELD(&lbl_802A2B60, u32 *, 0x180));
    fn_801101BC((s32) temp_r3);
    temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x38);
    if (temp_r3_2 == 0) {
        goto block_3;
    }
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (void *) &fn_11_35C;
block_3:
    M2C_FIELD(&lbl_802A2B60, u32 *, 0x188) = temp_r3_2;
    temp_r3_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x38);
    if (temp_r3_3 == 0) {
        goto block_5;
    }
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x28) = (void *) &fn_11_348;
block_5:
    M2C_FIELD(&lbl_802A2B60, u32 *, 0x17C) = temp_r3_3;
    var_r29 = 0;
    if ((s8) lbl_802A2D20 < 0) {
        goto block_24;
    }
    fn_8001D458(0, (s32) &lbl_802A2D20, (s32) &lbl_802A2B60);
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) = (u8) lbl_802A2D20;
    fn_11_34918(&sp10, &sp1C, &lbl_802A2B60);
    temp_r3_4 = M2C_FIELD((&lbl_80223560 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) * 0x14)), u8 *, 6);
    if (!(temp_r3_4 & 4)) {
        goto block_8;
    }
    var_r26 = 1;
    goto block_11;
block_8:
    if (!(temp_r3_4 & 2)) {
        goto block_10;
    }
    var_r26 = 3;
    goto block_11;
block_10:
    var_r26 = 0;
block_11:
    if (var_r26 == 0) {
        goto block_14;
    }
    var_r29 = fn_8003AB80((s32) &sp10, (s32) &sp1C, var_r26);
    if (var_r29 != 0) {
        goto block_14;
    }
    var_r26 = 0;
block_14:
    sp8 = (s16) sp1C;
    spA = (s16) sp20;
    spC = (s16) sp24;
    temp_r3_5 = fn_800796A4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x17C));
    if (var_r26 == 2) {
        goto block_23;
    }
    if (var_r26 >= 2) {
        goto block_19;
    }
    if (var_r26 == 0) {
        goto block_23;
    }
    if (var_r26 >= 0) {
        goto block_21;
    }
    goto block_23;
block_19:
    if (var_r26 >= 4) {
        goto block_23;
    }
    goto block_22;
block_21:
    fn_80042068(0U, var_r29);
    goto block_24;
block_22:
    fn_80042DE4(0, (void *) var_r29);
    goto block_24;
block_23:
    fn_80040EFC(0, (s32) temp_r3_5);
block_24:
    fn_80029108((s32) temp_r3);
    fn_80028FCC((s32) temp_r3);
    temp_r3_6 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
    if (temp_r3_6 == 0) {
        goto block_26;
    }
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0x20) = (void *) &fn_11_27C;
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0x28) = (void *) &fn_11_334;
block_26:
    M2C_FIELD(&lbl_802A2B60, u32 *, 0x184) = temp_r3_6;
    fn_80096CD4(temp_r3);
    fn_800A2164(0xA0, 0xA0);
    fn_800A1878((s32) arg0);
    fn_800A9904((s32) temp_r3, 0);
    fn_80072F98(temp_r3, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
    __m2c_bw3 = (fn_800A16BC(temp_r3));
    fn_800F4F34((*( f32 *)(void *)&__m2c_bw3));
    fn_800D35D0((s32) temp_r3, 0x2EE, 1);
    fn_800D134C(fn_800D35B8(), (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
    fn_800EB2E4(temp_r3);
    fn_800A9904((s32) temp_r3, 1);
    fn_80101D0C((s32) temp_r3);
    fn_800369CC((s32) temp_r3);
    __m2c_bw4 = (fn_80115BB8((s32) temp_r3));
    fn_800B16D4(temp_r3, (*( f32 *)(void *)&__m2c_bw4));
    fn_800C29C4();
    fn_8008FEF8((void *) temp_r3, (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
block_27:
    return;
}
