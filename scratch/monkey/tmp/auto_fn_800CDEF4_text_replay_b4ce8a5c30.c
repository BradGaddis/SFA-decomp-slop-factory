#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802134B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D2700;
__declspec(section ".data") extern M2C_UNK lbl_802D2740;
__declspec(section ".data") extern M2C_UNK lbl_802D2790;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern f32 lbl_803854E0;
extern u8 lbl_803854E8;
extern s32 *lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern u8 lbl_8038618C;
extern s32 lbl_80386190;
extern u8 lbl_80386194;
extern s32 lbl_803862B4;
extern const s32 lbl_80389370;
extern const f32 lbl_8038938C;
extern const f32 lbl_80389394;
extern const f64 lbl_80389398;
extern const f32 lbl_803893BC;
extern const f32 lbl_803893CC;
extern const f32 lbl_803893D4;
extern const f64 lbl_80389430;
extern const f32 lbl_80389438;
extern const f32 lbl_80389440;
extern s32 lbl_8038B6A0;
extern u16 lbl_8038B6A4;
extern s32 lbl_8038B6A8;
extern u16 lbl_8038B6AC;

extern void *memcpy(...);
    extern M2C_UNK fn_800CA318;
void fn_800CDEF4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 *unkspC2;
    u8 *unkspCA;
    u8 *spE8;
    u8 sp_frame[16] __attribute__((aligned(16)));


    f32 spE4;
    f32 spE0;
    f32 spDC;
    f32 spD8;
    f32 spD4;
    f32 spD0;
    u16 spCC;
    s32 spC8;                                       /* compiler-managed */
    u16 spC4;
    s32 spC0;                                       /* compiler-managed */
    u32 spBC;
    u32 *spB8;                                      /* compiler-managed */
    u32 spB4;
    u32 *spB0;
    u32 spAC;
    u32 *spA8;
    u32 spA4;
    u32 *spA0;
    u32 sp9C;
    u32 *sp98;
    u32 sp94;
    u32 *sp90;
    u32 sp8C;
    u32 *sp88;
    u32 sp84;
    u32 *sp80;
    u32 sp7C;
    u32 *sp78;
    u32 sp74;
    u32 *sp70;
    u32 sp6C;
    u32 *sp68;
    u32 sp64;
    u32 *sp60;
    u32 sp5C;
    u32 *sp58;
    u32 sp54;
    u32 *sp50;
    u32 sp4C;
    u32 *sp48;
    u32 sp44;
    u32 *sp40;
    u32 sp3C;
    u32 *sp38;
    u32 sp34;
    u32 *sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    M2C_UNK *var_r6;
    M2C_UNK *var_r7_2;
    f32 temp_f0;
    f32 var_f1;
    f32 var_f2;
    f32 var_f3;
    f32 var_f4;
    f32 var_f5;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r27;
    s32 *temp_r23;
    s32 *temp_r23_2;
    s32 *temp_r3_10;
    s32 *temp_r4_2;
    s32 *temp_r6;
    s32 temp_r0;
    s32 temp_r28;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 var_ctr;
    s32 var_r0_11;
    s32 var_r0_4;
    s32 var_r0_7;
    s32 var_r25_2;
    s32 var_r3_14;
    s32 var_r5;
    s8 var_r26;
    u16 temp_r25;
    u16 temp_r27;
    u32 *temp_r3_11;
    u32 *temp_r3_3;
    u32 *temp_r3_4;
    u32 *temp_r3_6;
    u32 *temp_r3_7;
    u32 *temp_r3_9;
    u32 *var_r3_10;
    u32 *var_r3_12;
    u32 *var_r3_13;
    u32 *var_r3_16;
    u32 *var_r3_18;
    u32 *var_r3_20;
    u32 *var_r3_22;
    u32 *var_r3_24;
    u32 *var_r3_26;
    u32 *var_r3_28;
    u32 *var_r3_30;
    u32 *var_r3_32;
    u32 *var_r3_34;
    u32 *var_r3_36;
    u32 *var_r3_37;
    u32 *var_r3_4;
    u32 *var_r3_9;
    u32 *var_r5_3;
    u32 *var_r5_4;
    u32 *var_r5_5;
    u32 *var_r5_6;
    u32 *var_r6_2;
    u32 temp_r3_12;
    u32 temp_r3_13;
    u32 temp_r3_8;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r4_5;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r5_3;
    u32 temp_r5_4;
    u32 temp_r5_5;
    u32 temp_r5_6;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r0_10;
    u32 var_r0_5;
    u32 var_r0_6;
    u32 var_r0_9;
    u32 var_r24;
    u32 var_r24_2;
    u32 var_r25;
    u32 var_r30;
    u32 var_r3_11;
    u32 var_r7;
    u32 var_r7_3;
    u8 temp_r3;
    u8 temp_r3_2;
    u8 temp_r4;
    u8 var_r0_8;
    u8 var_r28;
    u8 var_r3;
    u8 var_r3_15;
    u8 var_r3_17;
    u8 var_r3_19;
    u8 var_r3_21;
    u8 var_r3_23;
    u8 var_r3_25;
    u8 var_r3_27;
    u8 var_r3_29;
    u8 var_r3_2;
    u8 var_r3_31;
    u8 var_r3_33;
    u8 var_r3_35;
    u8 var_r3_3;
    u8 var_r3_5;
    u8 var_r3_6;
    u8 var_r3_7;
    u8 var_r3_8;
    u8 var_r4;
    u8 var_r4_10;
    u8 var_r4_11;
    u8 var_r4_12;
    u8 var_r4_13;
    u8 var_r4_14;
    u8 var_r4_15;
    u8 var_r4_16;
    u8 var_r4_17;
    u8 var_r4_18;
    u8 var_r4_19;
    u8 var_r4_20;
    u8 var_r4_21;
    u8 var_r4_22;
    u8 var_r4_23;
    u8 var_r4_24;
    u8 var_r4_2;
    u8 var_r4_3;
    u8 var_r4_4;
    u8 var_r4_5;
    u8 var_r4_6;
    u8 var_r4_7;
    u8 var_r4_8;
    u8 var_r4_9;
    u8 var_r5_10;
    u8 var_r5_11;
    u8 var_r5_12;
    u8 var_r5_2;
    u8 var_r5_7;
    u8 var_r5_8;
    u8 var_r5_9;
    u8 *temp_r3_5;
    u8 *temp_r6_2;
    u8 *temp_r7;
    u8 *temp_r8;
    u8 *var_r31;

    var_r7 = arg4;
    var_f1 = farg0;
    var_f2 = farg1;
    var_r25 = arg0;
    if (arg5 == 0) {
        goto block_2;
    }
    var_r0 = M2C_FIELD(((u8 *)&lbl_802A3050 + (arg1 * 0x28)), s16 *, 0x22);
    goto block_3;
block_2:
    var_r0 = (s16) arg1;
block_3:
    if (arg5 == 0) {
        goto block_5;
    }
    var_f2 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (arg1 * 0x28)), s16 *, 0x24);
    var_f3 = var_f2 / lbl_80389394;
    goto block_6;
block_5:
    var_f3 = lbl_803893D4;
block_6:
    if (arg5 == 0) {
        goto block_8;
    }
    var_f2 = (f32) lbl_80389430;
    var_f4 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (arg1 * 0x28)), s16 *, 6);
    goto block_9;
block_8:
    var_f4 = lbl_803893D4;
block_9:
    if (arg5 == 0) {
        goto block_11;
    }
    temp_f0 = var_f4 * var_f1;
    var_f1 = lbl_803854E0;
    var_f5 = var_f1 * temp_f0;
    goto block_12;
block_11:
    var_f5 = lbl_803854E0;
block_12:
    M2C_STRUCT_COPY((s32) &spE4 + 4, (s32) (&lbl_802134B0 - 4) + 4, 0xF0);
    temp_r6 = (int *) (&(&spE8[0])[var_r0]);
    temp_r4 = M2C_FIELD(temp_r6, u8 *, 2);
    var_r27 = 0;
    var_r30 = 0U;
    var_r26 = 0;
    var_r28 = 0;
    if ((s32) temp_r4 == 3) {
        goto block_40;
    }
    if ((s32) temp_r4 >= 3) {
        goto block_47;
    }
    if ((s32) temp_r4 >= 0) {
        goto block_16;
    }
    goto block_47;
block_16:
    if ((s32) (u16) arg2 == 0x1C) {
        goto block_26;
    }
    if ((s32) (u16) arg2 >= 0x1C) {
        goto block_23;
    }
    if ((s32) (u16) arg2 == 0xD) {
        goto block_25;
    }
    if ((s32) (u16) arg2 >= 0xD) {
        goto block_35;
    }
    if ((s32) (u16) arg2 >= 6) {
        goto block_35;
    }
    if ((s32) (u16) arg2 >= 4) {
        goto block_27;
    }
    goto block_35;
block_23:
    if ((s32) (u16) arg2 == 0x1E) {
        goto block_32;
    }
    if ((s32) (u16) arg2 >= 0x1E) {
        goto block_35;
    }
block_25:
    var_r27 = 0x16E;
    goto block_36;
block_26:
    var_r27 = 0xA2;
    goto block_36;
block_27:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x1E) {
        goto block_29;
    }
    var_r27 = 0xB7;
    goto block_36;
block_29:
    var_r0_2 = 0x220;
    if (temp_r4 != 0) {
        goto block_31;
    }
    var_r0_2 = 0x21F;
block_31:
    var_r27 = var_r0_2;
    goto block_36;
block_32:
    var_r0_3 = 0x30;
    if (temp_r4 != 2) {
        goto block_34;
    }
    var_r0_3 = 0x33;
block_34:
    var_r27 = var_r0_3;
    goto block_36;
block_35:
    var_r27 = M2C_FIELD(temp_r6, s16 *, 0);
block_36:
    temp_r3 = M2C_FIELD(temp_r6, u8 *, 3);
    if (temp_r3 == 0) {
        goto block_38;
    }
    var_f2 = (f32) lbl_80389398;
    var_f1 = (f32) temp_r3;
    goto block_39;
block_38:
block_39:
    goto block_47;
block_40:
    var_r30 = 1U;
    var_r27 = M2C_FIELD(temp_r6, s16 *, 0);
    if (lbl_8038938C == var_f5) {
        goto block_42;
    }
    var_f1 = var_f5 / lbl_803893CC;
    goto block_45;
block_42:
    temp_r3_2 = M2C_FIELD(temp_r6, u8 *, 3);
    if (temp_r3_2 == 0) {
        goto block_44;
    }
    var_f2 = (f32) lbl_80389398;
    var_f1 = (f32) temp_r3_2 / lbl_803893BC;
    goto block_45;
block_44:
    var_f1 = lbl_803893D4;
block_45:
    if (var_r27 != 0x2A2) {
        goto block_47;
    }
block_47:
    if (var_r27 == 0x16E) {
        goto block_64;
    }
    if (var_r27 >= 0x16E) {
        goto block_55;
    }
    if (var_r27 == 0x1D) {
        goto block_61;
    }
    if (var_r27 >= 0x1D) {
        goto block_53;
    }
    if (var_r27 >= 0x1B) {
        goto block_60;
    }
    goto block_73;
block_53:
    if (var_r27 == 0xA2) {
        goto block_68;
    }
    goto block_73;
block_55:
    if (var_r27 == 0x2A2) {
        goto block_62;
    }
    if (var_r27 >= 0x2A2) {
        goto block_73;
    }
    if (var_r27 >= 0x221) {
        goto block_73;
    }
    if (var_r27 >= 0x21F) {
        goto block_72;
    }
    goto block_73;
block_60:
    var_f2 = (f32) lbl_80389398;
    var_f1 = (f32) lbl_803854E8;
    var_r26 = (s8) ((var_f1 / lbl_80389438) * var_f4);
    goto block_73;
block_61:
    goto block_73;
block_62:
    if (lbl_8038938C != var_f5) {
        goto block_73;
    }
    goto block_73;
block_64:
    var_r3 = 0;
    if (var_r25 == 0) {
        goto block_67;
    }
    if (!(M2C_FIELD(var_r25, u8 *, 5) & 1)) {
        goto block_67;
    }
    var_r3 = 1;
block_67:
    var_r28 = var_r3;
    goto block_73;
block_68:
    var_r3_2 = 0;
    if (var_r25 == 0) {
        goto block_71;
    }
    if (!(M2C_FIELD(var_r25, u8 *, 5) & 1)) {
        goto block_71;
    }
    var_r3_2 = 1;
block_71:
    var_r28 = var_r3_2;
    goto block_73;
block_72:
    var_r7 = 0;
block_73:
    if (var_r28 != 0) {
        goto block_75;
    }
    var_r25 = 0;
block_75:
    if (var_r27 == 0) {
        goto block_436;
    }
    if (var_r27 != 0x53) {
        goto block_266;
    }
    if ((s32 *) lbl_80386178 == NULL) {
        goto block_266;
    }
    spC8 = lbl_8038B6A0;
    spCC = lbl_8038B6A4;
    spC8 = (s16) ((s32) (fn_801F9500() << 0x10) / 32768);
    unkspCA = (unsigned char *) ((s16) ((s32) (fn_801F9500() << 0x10) / 32768));
    spCC = (u16) ((s32) (fn_801F9500() << 0x10) / 32768);
    temp_r28 = (s32) (M2C_FIELD(lbl_80386178, f32 *, 0x50) / lbl_80389440);
    if ((s8) lbl_8038618C != 0) {
        goto block_80;
    }
    fn_801EF254((u32) &lbl_802D2740, (u32) fn_800CA318, 0U, 8U, 0xAU);
    lbl_8038618C = 1;
block_80:
    var_r5 = 0;
    var_r6 = &lbl_802D2740;
    var_r7_2 = &lbl_802D2790;
    var_ctr = 5;
loop_81:
    temp_r3_3 = M2C_FIELD(var_r6, u32 **, 0);
    var_r4 = 0;
    if (temp_r3_3 == NULL) {
        goto block_84;
    }
    if ((u32) *temp_r3_3 != (u32) M2C_FIELD(var_r6, u32 *, 4)) {
        goto block_84;
    }
    var_r4 = 1;
block_84:
    if (var_r4 == 0) {
        goto block_88;
    }
    if ((u32) var_r27 != (u32) M2C_FIELD(var_r7_2, u32 *, 0)) {
        goto block_88;
    }
    if (temp_r28 != (s32) M2C_FIELD(var_r7_2, s32 *, 4)) {
        goto block_88;
    }
    var_r31 = (u8 *)&lbl_802D2740 + (var_r5 * 8);
    goto block_110;
block_88:
    temp_r3_4 = M2C_FIELD(var_r6, u32 **, 8);
    temp_r6_2 = (unsigned char *) (var_r6 + 8);
    var_r4_2 = 0;
    temp_r7 = (unsigned char *) (var_r7_2 + 8);
    temp_r5 = var_r5 + 1;
    if (temp_r3_4 == NULL) {
        goto block_91;
    }
    if ((u32) *temp_r3_4 != (u32) M2C_FIELD(temp_r6_2, u32 *, 4)) {
        goto block_91;
    }
    var_r4_2 = 1;
block_91:
    if (var_r4_2 == 0) {
        goto block_95;
    }
    if ((u32) var_r27 != (u32) M2C_FIELD(var_r7_2, u32 *, 8)) {
        goto block_95;
    }
    if (temp_r28 != (s32) M2C_FIELD(temp_r7, s32 *, 4)) {
        goto block_95;
    }
    var_r31 = (u8 *)&lbl_802D2740 + (temp_r5 * 8);
    goto block_110;
block_95:
    var_r6 = (int *) (temp_r6_2 + 8);
    var_r7_2 = (int *) (temp_r7 + 8);
    var_r5 = temp_r5 + 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_81;
    }
    if ((s8) lbl_80386194 != 0) {
        goto block_98;
    }
    lbl_80386190 = 0;
    lbl_80386194 = 1;
block_98:
    var_r7_3 = 0U;
    goto loop_105;
block_99:
    temp_r0 = (lbl_80386190 + 1) % 10;
    lbl_80386190 = temp_r0;
    if (var_r7_3 != 0xAU) {
        goto block_104;
    }
    temp_r3_5 = (u8 *)&lbl_802D2740 + (temp_r0 * 8);
    M2C_FIELD(temp_r3_5, s32 **, 0) = NULL;
    temp_r4_2 = M2C_FIELD(temp_r3_5, s32 **, 0);
    if (temp_r4_2 == NULL) {
        goto block_102;
    }
    var_r0_4 = *temp_r4_2;
    goto block_103;
block_102:
    var_r0_4 = -1;
block_103:
    M2C_FIELD(temp_r3_5, s32 *, 4) = var_r0_4;
block_104:
    var_r7_3 += 1;
loop_105:
    var_r4_3 = 0;
    temp_r8 = (u8 *)&lbl_802D2740 + (lbl_80386190 * 8);
    temp_r3_6 = M2C_FIELD(temp_r8, u32 **, 0);
    if (temp_r3_6 == NULL) {
        goto block_108;
    }
    if ((u32) *temp_r3_6 != (u32) M2C_FIELD(temp_r8, u32 *, 4)) {
        goto block_108;
    }
    var_r4_3 = 1;
block_108:
    if (var_r4_3 != 0) {
        goto block_99;
    }
    temp_r5_2 = lbl_80386190 * 8;
    *((u8 *)&lbl_802D2790 + temp_r5_2) = (s32) var_r27;
    var_r31 = (u8 *)&lbl_802D2740 + temp_r5_2;
    M2C_FIELD(((u8 *)&lbl_802D2790 + temp_r5_2), s32 *, 4) = temp_r28;
block_110:
    var_r25_2 = 1;
    goto loop_250;
block_111:
    if (var_r31 == NULL) {
        goto block_116;
    }
    M2C_FIELD(var_r31, u32 **, 0) = NULL;
    temp_r3_7 = M2C_FIELD(var_r31, u32 **, 0);
    if (temp_r3_7 == NULL) {
        goto block_114;
    }
    var_r0_5 = *temp_r3_7;
    goto block_115;
block_114:
    var_r0_5 = -1U;
block_115:
    M2C_FIELD(var_r31, u32 *, 4) = var_r0_5;
block_116:
    temp_r23 = lbl_80386178;
    if (temp_r23 == NULL) {
        goto block_137;
    }
    temp_r25 = *((u8 *)&lbl_802D3FE0 + (var_r27 * 2));
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r23, -1, 0x400);
    temp_r3_8 = temp_ret;
    var_r24 = temp_r3_8;
    if (var_r24 != 0) {
        goto block_119;
    }
    var_r24 = 0;
    goto block_123;
block_119:
    fn_800D664C(temp_r3_8, lbl_803862B4 + (temp_r25 * 4), (u32) (temp_r23 + 0x58), (u32) (temp_r23 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret)));
    if ((u8) M2C_FIELD(var_r24, u8 *, 0x1D6) != 0) {
        goto block_123;
    }
    if (var_r24 == 0) {
        goto block_122;
    }
    fn_800D65BC(var_r24);
block_122:
    var_r24 = 0;
block_123:
    if (var_r24 == 0) {
        goto block_137;
    }
    if (var_r31 == NULL) {
        goto block_129;
    }
    M2C_FIELD(var_r31, u32 **, 0) = (u32 *) var_r24;
    temp_r3_9 = M2C_FIELD(var_r31, u32 **, 0);
    if (temp_r3_9 == NULL) {
        goto block_127;
    }
    var_r0_6 = *temp_r3_9;
    goto block_128;
block_127:
    var_r0_6 = -1U;
block_128:
    M2C_FIELD(var_r31, u32 *, 4) = var_r0_6;
block_129:
    fn_800D56C4(var_r24);
    M2C_FIELD(var_r24, s32 **, 0x1AC) = (s32 *) lbl_80386178;
    temp_r3_10 = M2C_FIELD(var_r24, s32 **, 0x1AC);
    if (temp_r3_10 == NULL) {
        goto block_131;
    }
    var_r0_7 = *temp_r3_10;
    goto block_132;
block_131:
    var_r0_7 = -1;
block_132:
    M2C_FIELD(var_r24, s32 *, 0x1B0) = var_r0_7;
    fn_800D637C((void *) var_r24, NULL);
    fn_800D631C((void *) var_r24, 0, 0);
    fn_800D624C((void *) var_r24, ((s32)0));
    if ((u32) lbl_8038617C == 0U) {
        goto block_134;
    }
    M2C_FIELD(var_r24, u8 *, 0x46) = (u8) (M2C_FIELD(var_r24, u8 *, 0x46) | 1);
block_134:
    if ((u32) lbl_80386180 == 0U) {
        goto block_136;
    }
    fn_800D5B34((void *) var_r24, 0);
block_136:
    fn_800D59A0((void *) var_r24, 1, ((s32)0), ((s32)0));
    M2C_FIELD(var_r24, u16 *, 0x44) = (u16) (M2C_FIELD(var_r24, u16 *, 0x44) | 0x100);
block_137:
    temp_r3_11 = M2C_FIELD(var_r31, u32 **, 0);
    var_r4_4 = 0;
    if (temp_r3_11 == NULL) {
        goto block_140;
    }
    if ((u32) *temp_r3_11 != (u32) M2C_FIELD(var_r31, u32 *, 4)) {
        goto block_140;
    }
    var_r4_4 = 1;
block_140:
    if (var_r4_4 == 0) {
        goto block_249;
    }
    var_r6_2 = M2C_FIELD(var_r31, u32 **, 0);
    var_r3_3 = 0;
    temp_r4_3 = M2C_FIELD(var_r31, u32 *, 4);
    spB0 = var_r6_2;
    spB4 = temp_r4_3;
    if (var_r6_2 == NULL) {
        goto block_144;
    }
    if ((u32) *var_r6_2 != temp_r4_3) {
        goto block_144;
    }
    var_r3_3 = 1;
block_144:
    if (var_r3_3 == 0) {
        goto block_152;
    }
    var_r4_5 = 0;
    if (var_r6_2 == NULL) {
        goto block_148;
    }
    if ((u32) *var_r6_2 != spB4) {
        goto block_148;
    }
    var_r4_5 = 1;
block_148:
    if (var_r4_5 == 0) {
        goto block_150;
    }
    goto block_151;
block_150:
    var_r6_2 = NULL;
block_151:
    M2C_FIELD(var_r6_2, s8 *, 0x48) = 1;
block_152:
    var_r3_4 = M2C_FIELD(var_r31, u32 **, 0);
    var_r4_6 = 0;
    temp_r5_3 = M2C_FIELD(var_r31, u32 *, 4);
    spA8 = var_r3_4;
    spAC = temp_r5_3;
    if (var_r3_4 == NULL) {
        goto block_155;
    }
    if ((u32) *var_r3_4 != temp_r5_3) {
        goto block_155;
    }
    var_r4_6 = 1;
block_155:
    if (var_r4_6 == 0) {
        goto block_163;
    }
    var_r5_2 = 0;
    if (var_r3_4 == NULL) {
        goto block_159;
    }
    if ((u32) *var_r3_4 != spAC) {
        goto block_159;
    }
    var_r5_2 = 1;
block_159:
    if (var_r5_2 == 0) {
        goto block_161;
    }
    goto block_162;
block_161:
    var_r3_4 = NULL;
block_162:
    fn_800D58B8(var_r3_4, 1, -1);
block_163:
    var_r5_3 = M2C_FIELD(var_r31, u32 **, 0);
    var_r3_5 = 0;
    temp_r4_4 = M2C_FIELD(var_r31, u32 *, 4);
    spA0 = var_r5_3;
    spA4 = temp_r4_4;
    if (var_r5_3 == NULL) {
        goto block_166;
    }
    if ((u32) *var_r5_3 != temp_r4_4) {
        goto block_166;
    }
    var_r3_5 = 1;
block_166:
    if (var_r3_5 == 0) {
        goto block_176;
    }
    var_r4_7 = 0;
    if (var_r5_3 == NULL) {
        goto block_170;
    }
    if ((u32) *var_r5_3 != spA4) {
        goto block_170;
    }
    var_r4_7 = 1;
block_170:
    if (var_r4_7 == 0) {
        goto block_172;
    }
    goto block_173;
block_172:
    var_r5_3 = NULL;
block_173:
    if (var_r30 == 0U) {
        goto block_175;
    }
    M2C_FIELD(var_r5_3, u16 *, 0x44) = (u16) (M2C_FIELD(var_r5_3, u16 *, 0x44) | 0x10);
    goto block_176;
block_175:
    M2C_FIELD(var_r5_3, u16 *, 0x44) = (u16) (M2C_FIELD(var_r5_3, u16 *, 0x44) & 0xFFFFFFEF);
block_176:
    var_r5_4 = M2C_FIELD(var_r31, u32 **, 0);
    var_r3_6 = 0;
    temp_r4_5 = M2C_FIELD(var_r31, u32 *, 4);
    sp98 = var_r5_4;
    sp9C = temp_r4_5;
    if (var_r5_4 == NULL) {
        goto block_179;
    }
    if ((u32) *var_r5_4 != temp_r4_5) {
        goto block_179;
    }
    var_r3_6 = 1;
block_179:
    if (var_r3_6 == 0) {
        goto block_189;
    }
    var_r4_8 = 0;
    if (var_r5_4 == NULL) {
        goto block_183;
    }
    if ((u32) *var_r5_4 != sp9C) {
        goto block_183;
    }
    var_r4_8 = 1;
block_183:
    if (var_r4_8 == 0) {
        goto block_185;
    }
    goto block_186;
block_185:
    var_r5_4 = NULL;
block_186:
    if (var_r30 == 0U) {
        goto block_188;
    }
    M2C_FIELD(var_r5_4, u16 *, 0x44) = (u16) (M2C_FIELD(var_r5_4, u16 *, 0x44) | 0x20);
    goto block_189;
block_188:
    M2C_FIELD(var_r5_4, u16 *, 0x44) = (u16) (M2C_FIELD(var_r5_4, u16 *, 0x44) & 0xFFFFFFDF);
block_189:
    var_r5_5 = M2C_FIELD(var_r31, u32 **, 0);
    var_r3_7 = 0;
    temp_r4_6 = M2C_FIELD(var_r31, u32 *, 4);
    sp90 = var_r5_5;
    sp94 = temp_r4_6;
    if (var_r5_5 == NULL) {
        goto block_192;
    }
    if ((u32) *var_r5_5 != temp_r4_6) {
        goto block_192;
    }
    var_r3_7 = 1;
block_192:
    if (var_r3_7 == 0) {
        goto block_200;
    }
    var_r4_9 = 0;
    if (var_r5_5 == NULL) {
        goto block_196;
    }
    if ((u32) *var_r5_5 != sp94) {
        goto block_196;
    }
    var_r4_9 = 1;
block_196:
    if (var_r4_9 == 0) {
        goto block_198;
    }
    goto block_199;
block_198:
    var_r5_5 = NULL;
block_199:
    M2C_FIELD(var_r5_5, s8 *, 0x4D) = var_r26;
block_200:
    var_r5_6 = M2C_FIELD(var_r31, u32 **, 0);
    var_r3_8 = 0;
    temp_r4_7 = M2C_FIELD(var_r31, u32 *, 4);
    sp88 = var_r5_6;
    sp8C = temp_r4_7;
    if (var_r5_6 == NULL) {
        goto block_203;
    }
    if ((u32) *var_r5_6 != temp_r4_7) {
        goto block_203;
    }
    var_r3_8 = 1;
block_203:
    if (var_r3_8 == 0) {
        goto block_213;
    }
    var_r4_10 = 0;
    if (var_r5_6 == NULL) {
        goto block_207;
    }
    if ((u32) *var_r5_6 != sp8C) {
        goto block_207;
    }
    var_r4_10 = 1;
block_207:
    if (var_r4_10 == 0) {
        goto block_209;
    }
    goto block_210;
block_209:
    var_r5_6 = NULL;
block_210:
    if (var_r30 == 0U) {
        goto block_212;
    }
    M2C_FIELD(var_r5_6, u16 *, 0x44) = (u16) (M2C_FIELD(var_r5_6, u16 *, 0x44) | 8);
    goto block_213;
block_212:
    M2C_FIELD(var_r5_6, u16 *, 0x44) = (u16) (M2C_FIELD(var_r5_6, u16 *, 0x44) & 0xFFFFFFF7);
block_213:
    var_r3_9 = M2C_FIELD(var_r31, u32 **, 0);
    var_r4_11 = 0;
    temp_r5_4 = M2C_FIELD(var_r31, u32 *, 4);
    sp80 = var_r3_9;
    sp84 = temp_r5_4;
    if (var_r3_9 == NULL) {
        goto block_216;
    }
    if ((u32) *var_r3_9 != temp_r5_4) {
        goto block_216;
    }
    var_r4_11 = 1;
block_216:
    if (var_r4_11 == 0) {
        goto block_224;
    }
    var_r5_7 = 0;
    if (var_r3_9 == NULL) {
        goto block_220;
    }
    var_r4_11 = (u8) *var_r3_9;
    if (var_r4_11 != sp84) {
        goto block_220;
    }
    var_r5_7 = 1;
block_220:
    if (var_r5_7 == 0) {
        goto block_222;
    }
    goto block_223;
block_222:
    var_r3_9 = NULL;
block_223:
    fn_800D5B64(var_r3_9, (s32) var_r4_11);
block_224:
    var_r3_10 = M2C_FIELD(var_r31, u32 **, 0);
    var_r4_12 = 0;
    temp_r5_5 = M2C_FIELD(var_r31, u32 *, 4);
    sp78 = var_r3_10;
    sp7C = temp_r5_5;
    if (var_r3_10 == NULL) {
        goto block_227;
    }
    if ((u32) *var_r3_10 != temp_r5_5) {
        goto block_227;
    }
    var_r4_12 = 1;
block_227:
    if (var_r4_12 == 0) {
        goto block_235;
    }
    var_r5_8 = 0;
    if (var_r3_10 == NULL) {
        goto block_231;
    }
    if ((u32) *var_r3_10 != sp7C) {
        goto block_231;
    }
    var_r5_8 = 1;
block_231:
    if (var_r5_8 == 0) {
        goto block_233;
    }
    goto block_234;
block_233:
    var_r3_10 = NULL;
block_234:
    var_r3_11 = fn_800D3B44(var_r3_10, 0x700);
    goto block_236;
block_235:
    var_r3_11 = 0;
block_236:
    if ((s32) var_r3_11 != 0) {
        goto block_249;
    }
    var_r3_12 = M2C_FIELD(var_r31, u32 **, 0);
    var_r5_9 = 0;
    if (var_r3_12 == NULL) {
        goto block_240;
    }
    if ((u32) *var_r3_12 != (u32) M2C_FIELD(var_r31, u32 *, 4)) {
        goto block_240;
    }
    var_r5_9 = 1;
block_240:
    if (var_r5_9 == 0) {
        goto block_248;
    }
    var_r5_10 = 0;
    if (var_r3_12 == NULL) {
        goto block_244;
    }
    if ((u32) *var_r3_12 != (u32) M2C_FIELD(var_r31, u32 *, 4)) {
        goto block_244;
    }
    var_r5_10 = 1;
block_244:
    if (var_r5_10 == 0) {
        goto block_246;
    }
    goto block_247;
block_246:
    var_r3_12 = NULL;
block_247:
    fn_800D65BC((u32) var_r3_12);
block_248:
    M2C_FIELD(var_r31, u32 **, 0) = NULL;
block_249:
    var_r25_2 = 0;
loop_250:
    var_r3_13 = M2C_FIELD(var_r31, u32 **, 0);
    var_r4_13 = 0;
    temp_r5_6 = M2C_FIELD(var_r31, u32 *, 4);
    sp70 = var_r3_13;
    sp74 = temp_r5_6;
    spC = lbl_80389370;
    if (var_r3_13 == NULL) {
        goto block_253;
    }
    if ((u32) *var_r3_13 != temp_r5_6) {
        goto block_253;
    }
    var_r4_13 = 1;
block_253:
    if (var_r4_13 != 0) {
        goto block_255;
    }
    var_r3_14 = -1;
    goto block_262;
block_255:
    var_r5_11 = 0;
    sp8 = spC;
    if (var_r3_13 == NULL) {
        goto block_258;
    }
    if ((u32) *var_r3_13 != sp74) {
        goto block_258;
    }
    var_r5_11 = 1;
block_258:
    if (var_r5_11 == 0) {
        goto block_260;
    }
    goto block_261;
block_260:
    var_r3_13 = NULL;
block_261:
    var_r3_14 = fn_800D3944(var_r3_13, (s32) arg3, (s32) &spC8, 0, &sp8);
block_262:
    var_r0_8 = var_r3_14 == -1;
    if ((u8) (var_r3_14 == -1) == 0) {
        goto block_264;
    }
    var_r0_8 = var_r25_2 != 0;
block_264:
    if (var_r0_8 != 0) {
        goto block_111;
    }
    return;
block_266:
    sp14 = 0;
    sp10 = 0;
    if (var_r7 == 0) {
        goto block_268;
    }
    fn_800319F0((u32) &sp14, (u32) &sp10, var_r7, var_f1, var_f2, var_f3, var_f4);
block_268:
    spC0 = lbl_8038B6A8;
    spC4 = lbl_8038B6AC;
    spC0 = (s16) sp14;
    unkspC2 = (unsigned char *) ((s16) sp10);
    spB8 = NULL;
    spBC = -1U;
    if (&spB8 == NULL) {
        goto block_276;
    }
    spB8 = NULL;
    spBC = -1U;
block_276:
    temp_r23_2 = lbl_80386178;
    if (temp_r23_2 == NULL) {
        goto block_300;
    }
    temp_r27 = *((u8 *)&lbl_802D3FE0 + (var_r27 * 2));
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r23_2, -1, 0x400);
    temp_r3_12 = temp_ret_2;
    var_r24_2 = temp_r3_12;
    if (var_r24_2 != 0) {
        goto block_279;
    }
    var_r24_2 = 0;
    goto block_283;
block_279:
    fn_800D664C(temp_r3_12, lbl_803862B4 + (temp_r27 * 4), (u32) (temp_r23_2 + 0x58), (u32) (temp_r23_2 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret_2)));
    if ((u8) M2C_FIELD(var_r24_2, u8 *, 0x1D6) != 0) {
        goto block_283;
    }
    if (var_r24_2 == 0) {
        goto block_282;
    }
    fn_800D65BC(var_r24_2);
block_282:
    var_r24_2 = 0;
block_283:
    if (var_r24_2 == 0) {
        goto block_300;
    }
    if (&spB8 == NULL) {
        goto block_289;
    }
    spB8 = (unsigned int *) (var_r24_2);
    if (var_r24_2 == 0) {
        goto block_287;
    }
    var_r0_9 = M2C_FIELD(var_r24_2, u32 *, 0);
    goto block_288;
block_287:
    var_r0_9 = -1U;
block_288:
    spBC = var_r0_9;
block_289:
    fn_800D56C4(var_r24_2);
    if (var_r25 == 0) {
        goto block_291;
    }
    var_r0_10 = var_r25;
    goto block_292;
block_291:
    var_r0_10 = (u32) lbl_80386178;
block_292:
    M2C_FIELD(var_r24_2, u32 *, 0x1AC) = var_r0_10;
    temp_r3_13 = M2C_FIELD(var_r24_2, u32 *, 0x1AC);
    if (temp_r3_13 == 0) {
        goto block_294;
    }
    var_r0_11 = M2C_FIELD(temp_r3_13, M2C_UNK *, 0);
    goto block_295;
block_294:
    var_r0_11 = -1;
block_295:
    M2C_FIELD(var_r24_2, s32 *, 0x1B0) = var_r0_11;
    fn_800D637C((void *) var_r24_2, (void *) arg3);
    fn_800D631C((void *) var_r24_2, (s32) &spC0, 4);
    fn_800D624C((void *) var_r24_2, ((s32)0));
    if ((u32) lbl_8038617C == 0U) {
        goto block_297;
    }
    M2C_FIELD(var_r24_2, u8 *, 0x46) = (u8) (M2C_FIELD(var_r24_2, u8 *, 0x46) | 1);
block_297:
    if ((u32) lbl_80386180 == 0U) {
        goto block_299;
    }
    fn_800D5B34((void *) var_r24_2, 0);
block_299:
    fn_800D59A0((void *) var_r24_2, 1, ((s32)0), ((s32)0));
    M2C_FIELD(var_r24_2, u16 *, 0x44) = (u16) (M2C_FIELD(var_r24_2, u16 *, 0x44) | 0x100);
block_300:
    var_r3_15 = 0;
    sp68 = (u32 *) spB8;
    sp6C = spBC;
    if (spB8 == 0) {
        goto block_303;
    }
    if ((u32) *spB8 != spBC) {
        goto block_303;
    }
    var_r3_15 = 1;
block_303:
    if (var_r3_15 == 0) {
        goto block_311;
    }
    var_r4_14 = 0;
    if (sp68 == NULL) {
        goto block_307;
    }
    if ((u32) *sp68 != sp6C) {
        goto block_307;
    }
    var_r4_14 = 1;
block_307:
    if (var_r4_14 == 0) {
        goto block_309;
    }
    var_r3_16 = sp68;
    goto block_310;
block_309:
    var_r3_16 = NULL;
block_310:
    M2C_FIELD(var_r3_16, s8 *, 0x48) = 1;
block_311:
    var_r3_17 = 0;
    sp60 = (u32 *) spB8;
    sp64 = spBC;
    if (spB8 == 0) {
        goto block_314;
    }
    if ((u32) *spB8 != spBC) {
        goto block_314;
    }
    var_r3_17 = 1;
block_314:
    if (var_r3_17 == 0) {
        goto block_322;
    }
    var_r4_15 = 0;
    if (sp60 == NULL) {
        goto block_318;
    }
    if ((u32) *sp60 != sp64) {
        goto block_318;
    }
    var_r4_15 = 1;
block_318:
    if (var_r4_15 == 0) {
        goto block_320;
    }
    var_r3_18 = sp60;
    goto block_321;
block_320:
    var_r3_18 = NULL;
block_321:
    fn_800D58B8(var_r3_18, 1, -1);
block_322:
    var_r3_19 = 0;
    sp58 = (u32 *) spB8;
    sp5C = spBC;
    if (spB8 == 0) {
        goto block_325;
    }
    if ((u32) *spB8 != spBC) {
        goto block_325;
    }
    var_r3_19 = 1;
block_325:
    if (var_r3_19 == 0) {
        goto block_335;
    }
    var_r4_16 = 0;
    if (sp58 == NULL) {
        goto block_329;
    }
    if ((u32) *sp58 != sp5C) {
        goto block_329;
    }
    var_r4_16 = 1;
block_329:
    if (var_r4_16 == 0) {
        goto block_331;
    }
    var_r3_20 = sp58;
    goto block_332;
block_331:
    var_r3_20 = NULL;
block_332:
    if (var_r30 == 0U) {
        goto block_334;
    }
    M2C_FIELD(var_r3_20, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_20, u16 *, 0x44) | 0x10);
    goto block_335;
block_334:
    M2C_FIELD(var_r3_20, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_20, u16 *, 0x44) & 0xFFFFFFEF);
block_335:
    var_r3_21 = 0;
    sp50 = (u32 *) spB8;
    sp54 = spBC;
    if (spB8 == 0) {
        goto block_338;
    }
    if ((u32) *spB8 != spBC) {
        goto block_338;
    }
    var_r3_21 = 1;
block_338:
    if (var_r3_21 == 0) {
        goto block_348;
    }
    var_r4_17 = 0;
    if (sp50 == NULL) {
        goto block_342;
    }
    if ((u32) *sp50 != sp54) {
        goto block_342;
    }
    var_r4_17 = 1;
block_342:
    if (var_r4_17 == 0) {
        goto block_344;
    }
    var_r3_22 = sp50;
    goto block_345;
block_344:
    var_r3_22 = NULL;
block_345:
    if (var_r30 == 0U) {
        goto block_347;
    }
    M2C_FIELD(var_r3_22, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_22, u16 *, 0x44) | 0x20);
    goto block_348;
block_347:
    M2C_FIELD(var_r3_22, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_22, u16 *, 0x44) & 0xFFFFFFDF);
block_348:
    var_r3_23 = 0;
    sp48 = (u32 *) spB8;
    sp4C = spBC;
    if (spB8 == 0) {
        goto block_351;
    }
    if ((u32) *spB8 != spBC) {
        goto block_351;
    }
    var_r3_23 = 1;
block_351:
    if (var_r3_23 == 0) {
        goto block_359;
    }
    var_r4_18 = 0;
    if (sp48 == NULL) {
        goto block_355;
    }
    if ((u32) *sp48 != sp4C) {
        goto block_355;
    }
    var_r4_18 = 1;
block_355:
    if (var_r4_18 == 0) {
        goto block_357;
    }
    var_r3_24 = sp48;
    goto block_358;
block_357:
    var_r3_24 = NULL;
block_358:
    M2C_FIELD(var_r3_24, s8 *, 0x4D) = var_r26;
block_359:
    var_r3_25 = 0;
    sp40 = (u32 *) spB8;
    sp44 = spBC;
    if (spB8 == 0) {
        goto block_362;
    }
    if ((u32) *spB8 != spBC) {
        goto block_362;
    }
    var_r3_25 = 1;
block_362:
    if (var_r3_25 == 0) {
        goto block_372;
    }
    var_r4_19 = 0;
    if (sp40 == NULL) {
        goto block_366;
    }
    if ((u32) *sp40 != sp44) {
        goto block_366;
    }
    var_r4_19 = 1;
block_366:
    if (var_r4_19 == 0) {
        goto block_368;
    }
    var_r3_26 = sp40;
    goto block_369;
block_368:
    var_r3_26 = NULL;
block_369:
    if (var_r30 == 0U) {
        goto block_371;
    }
    M2C_FIELD(var_r3_26, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_26, u16 *, 0x44) | 8);
    goto block_372;
block_371:
    M2C_FIELD(var_r3_26, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_26, u16 *, 0x44) & 0xFFFFFFF7);
block_372:
    var_r3_27 = 0;
    sp38 = (u32 *) spB8;
    sp3C = spBC;
    if (spB8 == 0) {
        goto block_375;
    }
    if ((u32) *spB8 != spBC) {
        goto block_375;
    }
    var_r3_27 = 1;
block_375:
    if (var_r3_27 == 0) {
        goto block_383;
    }
    var_r4_20 = 0;
    if (sp38 == NULL) {
        goto block_379;
    }
    if ((u32) *sp38 != sp3C) {
        goto block_379;
    }
    var_r4_20 = 1;
block_379:
    if (var_r4_20 == 0) {
        goto block_381;
    }
    var_r3_28 = sp38;
    goto block_382;
block_381:
    var_r3_28 = NULL;
block_382:
    fn_800D59A0(var_r3_28, 0, (s32) spB8, ((s32)0));
block_383:
    var_r3_29 = 0;
    sp30 = (u32 *) spB8;
    sp34 = spBC;
    if (spB8 == 0) {
        goto block_386;
    }
    if ((u32) *spB8 != spBC) {
        goto block_386;
    }
    var_r3_29 = 1;
block_386:
    if (var_r3_29 == 0) {
        goto block_394;
    }
    var_r4_21 = 0;
    if (sp30 == NULL) {
        goto block_390;
    }
    if ((u32) *sp30 != sp34) {
        goto block_390;
    }
    var_r4_21 = 1;
block_390:
    if (var_r4_21 == 0) {
        goto block_392;
    }
    var_r3_30 = sp30;
    goto block_393;
block_392:
    var_r3_30 = NULL;
block_393:
    fn_800D59A0(var_r3_30, 1, (s32) spB8, ((s32)0));
block_394:
    var_r3_31 = 0;
    sp28 = (u32 *) spB8;
    sp2C = spBC;
    if (spB8 == 0) {
        goto block_397;
    }
    if ((u32) *spB8 != spBC) {
        goto block_397;
    }
    var_r3_31 = 1;
block_397:
    if (var_r3_31 == 0) {
        goto block_405;
    }
    var_r4_22 = 0;
    if (sp28 == NULL) {
        goto block_401;
    }
    if ((u32) *sp28 != sp2C) {
        goto block_401;
    }
    var_r4_22 = 1;
block_401:
    if (var_r4_22 == 0) {
        goto block_403;
    }
    var_r3_32 = sp28;
    goto block_404;
block_403:
    var_r3_32 = NULL;
block_404:
    fn_800D5B64(var_r3_32, (s32) var_r4_22);
block_405:
    if (var_r28 == 0) {
        goto block_436;
    }
    var_r3_33 = 0;
    spD0 = M2C_FIELD(arg3, f32 *, 0) - M2C_FIELD(var_r25, f32 *, 0x70);
    spD4 = M2C_FIELD(arg3, f32 *, 4) - M2C_FIELD(var_r25, f32 *, 0x74);
    spD8 = M2C_FIELD(arg3, f32 *, 8) - M2C_FIELD(var_r25, f32 *, 0x78);
    spDC = spD0;
    spE0 = spD4;
    spE4 = spD8;
    sp20 = (u32 *) spB8;
    sp24 = spBC;
    if (spB8 == 0) {
        goto block_409;
    }
    if ((u32) *spB8 != spBC) {
        goto block_409;
    }
    var_r3_33 = 1;
block_409:
    if (var_r3_33 == 0) {
        goto block_417;
    }
    var_r5_12 = 0;
    if (sp20 == NULL) {
        goto block_413;
    }
    if ((u32) *sp20 != sp24) {
        goto block_413;
    }
    var_r5_12 = 1;
block_413:
    if (var_r5_12 == 0) {
        goto block_415;
    }
    var_r3_34 = sp20;
    goto block_416;
block_415:
    var_r3_34 = NULL;
block_416:
    fn_800D6470((s32) var_r3_34, var_r25 + 0x70);
block_417:
    var_r3_35 = 0;
    sp18 = (u32 *) spB8;
    sp1C = spBC;
    if (spB8 == 0) {
        goto block_420;
    }
    if ((u32) *spB8 != spBC) {
        goto block_420;
    }
    var_r3_35 = 1;
block_420:
    if (var_r3_35 == 0) {
        goto block_436;
    }
    if (&spDC == NULL) {
        goto block_429;
    }
    var_r4_23 = 0;
    if (sp18 == NULL) {
        goto block_425;
    }
    if ((u32) *sp18 != sp1C) {
        goto block_425;
    }
    var_r4_23 = 1;
block_425:
    if (var_r4_23 == 0) {
        goto block_427;
    }
    var_r3_36 = sp18;
    goto block_428;
block_427:
    var_r3_36 = NULL;
block_428:
    fn_800D637C(var_r3_36, &spDC);
    return;
block_429:
    var_r4_24 = 0;
    if (sp18 == NULL) {
        goto block_432;
    }
    if ((u32) *sp18 != sp1C) {
        goto block_432;
    }
    var_r4_24 = 1;
block_432:
    if (var_r4_24 == 0) {
        goto block_434;
    }
    var_r3_37 = sp18;
    goto block_435;
block_434:
    var_r3_37 = NULL;
block_435:
    fn_800D637C(var_r3_37, &lbl_802D2700);
block_436:
    return;
}
