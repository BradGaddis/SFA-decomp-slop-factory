#include "types.h"

extern M2C_UNK fn_11_35DFC();                    /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1638;
__declspec(section ".data") extern f32 lbl_11_rodata_163C;
extern M2C_UNK lbl_802A65C0;
extern void *lbl_80386450;

extern f32 fn_8015ECE4();
void fn_11_3CB28(u8 *arg0, f32 *arg1) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __attribute__((aligned(16))) __m2c_bw4;
    f32 __attribute__((aligned(16))) __m2c_bw5;
    f32 __attribute__((aligned(16))) __m2c_bw6;
    u8 sp_frame[80] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 var_f27;
    f32 var_f27_2;
    f32 var_f28;
    s16 *var_r25;
    s16 *var_r26_2;
    s16 *var_r26_3;
    s16 *var_r28;
    s16 *var_r29;
    s16 *var_r3;
    s16 *var_r3_10;
    s16 *var_r3_2;
    s16 *var_r3_3;
    s16 *var_r3_4;
    s16 *var_r3_5;
    s16 *var_r3_7;
    s16 *var_r3_8;
    s16 *var_r3_9;
    s16 *var_r4;
    s16 *var_r4_2;
    s16 *var_r4_3;
    s16 temp_r0;
    s16 temp_r0_10;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r0_7;
    s16 temp_r0_8;
    s16 temp_r0_9;
    s16 var_ctr;
    s16 var_ctr_10;
    s16 var_ctr_2;
    s16 var_ctr_3;
    s16 var_ctr_4;
    s16 var_ctr_5;
    s16 var_ctr_6;
    s16 var_ctr_7;
    s16 var_ctr_8;
    s16 var_ctr_9;
    s16 var_r0;
    s16 var_r5;
    s32 temp_cr0_eq;
    s32 temp_r28;
    s32 var_r25_2;
    s32 var_r25_3;
    s32 var_r26;
    s32 var_r27;
    s32 var_r27_2;
    s32 var_r27_3;
    s32 var_r28_4;
    s32 var_r3_6;
    s32 var_r5_2;
    s32 var_r5_3;
    u8 *var_r28_2;
    u8 *var_r28_3;

    fn_801269FC(NULL, &arg_sp30);
    temp_cr0_eq = arg0 == NULL;
    if (temp_cr0_eq == 0) {
        goto block_2;
    }
    M2C_FIELD(arg1, f32 *, 0) = arg_sp30;
    M2C_FIELD(arg1, f32 *, 4) = arg_sp34;
    M2C_FIELD(arg1, f32 *, 8) = arg_sp38;
    return;
block_2:
    if (temp_cr0_eq == 0) {
        goto block_4;
    }
    var_r4 = NULL;
    goto block_10;
block_4:
    temp_r0 = M2C_FIELD(arg0, s16 *, 2);
    var_r4 = (short *) (arg0 + 0x20);
    var_ctr = temp_r0;
    if (temp_r0 <= 0) {
        goto block_9;
    }
loop_5:
    if (var_r4 == NULL) {
        goto block_8;
    }
    if ((s16) *var_r4 != 0xA) {
        goto block_8;
    }
    goto block_10;
block_8:
    var_r4 += 0x20;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_5;
    }
block_9:
    var_r4 = NULL;
block_10:
    var_r5 = M2C_FIELD(var_r4, s16 *, 2);
    var_r29 = var_r4;
    if ((void *) lbl_80386450 == NULL) {
        goto block_12;
    }
    if ((s32) (M2C_FIELD(lbl_80386450, u8 *, 0xC4) & 0xF0) == 0x40) {
        goto block_14;
    }
block_12:
    if (var_r5 != 4) {
        goto block_14;
    }
    var_r5 = 0;
block_14:
    if (var_r5 == 2) {
        goto block_82;
    }
    if (var_r5 >= 2) {
        goto block_19;
    }
    if (var_r5 == 0) {
        goto block_44;
    }
    if (var_r5 >= 0) {
        goto block_63;
    }
    return;
block_19:
    if (var_r5 == 4) {
        goto block_22;
    }
    if (var_r5 >= 4) {
        goto block_165;
    }
    goto block_124;
block_22:
    var_f28 = lbl_11_rodata_1638;
    temp_f31 = M2C_FIELD(&lbl_802A65C0, f32 *, 0);
    temp_f30 = M2C_FIELD(&lbl_802A65C0, f32 *, 4);
    var_r25 = var_r29;
    temp_f29 = M2C_FIELD(&lbl_802A65C0, f32 *, 8);
    temp_f27 = lbl_11_rodata_163C;
    var_r27 = -1;
loop_23:
    var_r26 = 0;
    var_r28 = var_r29;
    goto loop_29;
block_24:
    if ((s16) M2C_FIELD(var_r28, s16 *, 4) == 0) {
        goto block_30;
    }
    fn_11_35DFC(&arg_sp20);
    temp_f2 = arg_sp20 - temp_f31;
    temp_f1 = arg_sp24 - temp_f30;
    arg_sp10 = temp_f2;
    arg_sp14 = temp_f1;
    arg_sp18 = arg_sp28 - temp_f29;
    __m2c_bw1 = (fn_8015ECE4(temp_f1, temp_f2));
    if ((*( f32 *)(void *)&__m2c_bw1) < temp_f27) {
        goto block_28;
    }
    temp_f4 = arg_sp20 - arg_sp30;
    temp_f2_2 = arg_sp24 - arg_sp34;
    arg_sp10 = temp_f4;
    arg_sp14 = temp_f2_2;
    arg_sp18 = arg_sp28 - arg_sp38;
    __m2c_bw2 = (fn_8015ECE4(arg_sp28, temp_f2_2, arg_sp24, temp_f4));
    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
    if (!(temp_f1_2 < var_f28)) {
        goto block_28;
    }
    var_f28 = temp_f1_2;
    var_r27 = var_r26;
    var_r25 = var_r29;
block_28:
    var_r28 += 2;
    var_r26 += 1;
loop_29:
    if (var_r26 < 0xA) {
        goto block_24;
    }
block_30:
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) == 0) {
        goto block_41;
    }
    if (arg0 != NULL) {
        goto block_33;
    }
    var_r3 = NULL;
    goto block_39;
block_33:
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 2);
    var_r3 = (short *) (arg0 + 0x20);
    var_ctr_2 = temp_r0_2;
    if (temp_r0_2 <= 0) {
        goto block_38;
    }
loop_34:
    if (var_r3 == var_r29) {
        goto block_37;
    }
    if ((s16) *var_r3 != 0xA) {
        goto block_37;
    }
    goto block_39;
block_37:
    var_r3 += 0x20;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_34;
    }
block_38:
    var_r3 = NULL;
block_39:
    if (var_r3 == NULL) {
        goto block_41;
    }
    var_r29 = var_r3;
    goto loop_23;
block_41:
    if (var_r27 < 0) {
        goto block_43;
    }
    fn_11_35DFC(arg1, M2C_FIELD((var_r25 + (var_r27 * 2)), s16 *, 4));
    return;
block_43:
    fn_11_35DFC(arg1, M2C_FIELD(var_r29, s16 *, 4));
    return;
block_44:
    fn_11_35DFC(&arg_sp20, M2C_FIELD(var_r29, s16 *, 4));
    temp_f4_2 = arg_sp20 - arg_sp30;
    temp_f2_3 = arg_sp24 - arg_sp34;
    arg_sp10 = temp_f4_2;
    arg_sp14 = temp_f2_3;
    arg_sp18 = arg_sp28 - arg_sp38;
    __m2c_bw3 = (fn_8015ECE4(arg_sp28, temp_f2_3, arg_sp24, temp_f4_2));
    var_f27 = (*( f32 *)(void *)&__m2c_bw3);
    var_r26_2 = var_r29;
    var_r27_2 = 0;
    var_r25_2 = 1;
loop_45:
    var_r28_2 = (unsigned char *) (var_r29 + (var_r25_2 * 2));
    goto loop_50;
block_46:
    if ((s16) M2C_FIELD(var_r28_2, s16 *, 4) == 0) {
        goto block_51;
    }
    fn_11_35DFC(&arg_sp20);
    temp_f4_3 = arg_sp20 - arg_sp30;
    temp_f2_4 = arg_sp24 - arg_sp34;
    arg_sp10 = temp_f4_3;
    arg_sp14 = temp_f2_4;
    arg_sp18 = arg_sp28 - arg_sp38;
    __m2c_bw4 = (fn_8015ECE4(arg_sp28, temp_f2_4, arg_sp24, temp_f4_3));
    temp_f1_3 = (*( f32 *)(void *)&__m2c_bw4);
    if (!(temp_f1_3 < var_f27)) {
        goto block_49;
    }
    var_f27 = temp_f1_3;
    var_r27_2 = var_r25_2;
    var_r26_2 = var_r29;
block_49:
    var_r28_2 += 2;
    var_r25_2 += 1;
loop_50:
    if (var_r25_2 < 0xA) {
        goto block_46;
    }
block_51:
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) == 0) {
        goto block_62;
    }
    if (arg0 != NULL) {
        goto block_54;
    }
    var_r3_2 = NULL;
    goto block_60;
block_54:
    temp_r0_3 = M2C_FIELD(arg0, s16 *, 2);
    var_r3_2 = (short *) (arg0 + 0x20);
    var_ctr_3 = temp_r0_3;
    if (temp_r0_3 <= 0) {
        goto block_59;
    }
loop_55:
    if (var_r3_2 == var_r29) {
        goto block_58;
    }
    if ((s16) *var_r3_2 != 0xA) {
        goto block_58;
    }
    goto block_60;
block_58:
    var_r3_2 += 0x20;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_55;
    }
block_59:
    var_r3_2 = NULL;
block_60:
    if (var_r3_2 == NULL) {
        goto block_62;
    }
    var_r29 = var_r3_2;
    var_r25_2 = 0;
    goto loop_45;
block_62:
    fn_11_35DFC(arg1, M2C_FIELD((var_r26_2 + (var_r27_2 * 2)), s16 *, 4));
    return;
block_63:
    fn_11_35DFC(&arg_sp20, M2C_FIELD(var_r29, s16 *, 4));
    temp_f4_4 = arg_sp20 - arg_sp30;
    temp_f2_5 = arg_sp24 - arg_sp34;
    arg_sp10 = temp_f4_4;
    arg_sp14 = temp_f2_5;
    arg_sp18 = arg_sp28 - arg_sp38;
    __m2c_bw5 = (fn_8015ECE4(arg_sp28, temp_f2_5, arg_sp24, temp_f4_4));
    var_f27_2 = (*( f32 *)(void *)&__m2c_bw5);
    var_r26_3 = var_r29;
    var_r27_3 = 0;
    var_r25_3 = 1;
loop_64:
    var_r28_3 = (unsigned char *) (var_r29 + (var_r25_3 * 2));
    goto loop_69;
block_65:
    if ((s16) M2C_FIELD(var_r28_3, s16 *, 4) == 0) {
        goto block_70;
    }
    fn_11_35DFC(&arg_sp20);
    temp_f4_5 = arg_sp20 - arg_sp30;
    temp_f2_6 = arg_sp24 - arg_sp34;
    arg_sp10 = temp_f4_5;
    arg_sp14 = temp_f2_6;
    arg_sp18 = arg_sp28 - arg_sp38;
    __m2c_bw6 = (fn_8015ECE4(arg_sp28, temp_f2_6, arg_sp24, temp_f4_5));
    temp_f1_4 = (*( f32 *)(void *)&__m2c_bw6);
    if (!(temp_f1_4 > var_f27_2)) {
        goto block_68;
    }
    var_f27_2 = temp_f1_4;
    var_r27_3 = var_r25_3;
    var_r26_3 = var_r29;
block_68:
    var_r28_3 += 2;
    var_r25_3 += 1;
loop_69:
    if (var_r25_3 < 0xA) {
        goto block_65;
    }
block_70:
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) == 0) {
        goto block_81;
    }
    if (arg0 != NULL) {
        goto block_73;
    }
    var_r3_3 = NULL;
    goto block_79;
block_73:
    temp_r0_4 = M2C_FIELD(arg0, s16 *, 2);
    var_r3_3 = (short *) (arg0 + 0x20);
    var_ctr_4 = temp_r0_4;
    if (temp_r0_4 <= 0) {
        goto block_78;
    }
loop_74:
    if (var_r3_3 == var_r29) {
        goto block_77;
    }
    if ((s16) *var_r3_3 != 0xA) {
        goto block_77;
    }
    goto block_79;
block_77:
    var_r3_3 += 0x20;
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_74;
    }
block_78:
    var_r3_3 = NULL;
block_79:
    if (var_r3_3 == NULL) {
        goto block_81;
    }
    var_r29 = var_r3_3;
    var_r25_3 = 0;
    goto loop_64;
block_81:
    fn_11_35DFC(arg1, M2C_FIELD((var_r26_3 + (var_r27_3 * 2)), s16 *, 4));
    return;
block_82:
    var_r5_2 = 0;
    var_r4_2 = var_r29;
loop_83:
    if ((s16) M2C_FIELD(var_r4_2, s16 *, 0x18) == 0x3FF) {
        goto block_85;
    }
    var_r5_2 = 1;
block_85:
    if ((s32) M2C_FIELD(var_r4_2, s32 *, 0x1C) == 0) {
        goto block_95;
    }
    if (arg0 != NULL) {
        goto block_88;
    }
    var_r3_4 = NULL;
    goto block_94;
block_88:
    temp_r0_5 = M2C_FIELD(arg0, s16 *, 2);
    var_r3_4 = (short *) (arg0 + 0x20);
    var_ctr_5 = temp_r0_5;
    if (temp_r0_5 <= 0) {
        goto block_93;
    }
loop_89:
    if (var_r3_4 == var_r4_2) {
        goto block_92;
    }
    if ((s16) *var_r3_4 != 0xA) {
        goto block_92;
    }
    goto block_94;
block_92:
    var_r3_4 += 0x20;
    var_ctr_5 -= 1;
    if (var_ctr_5 != 0) {
        goto loop_89;
    }
block_93:
    var_r3_4 = NULL;
block_94:
    var_r4_2 = var_r3_4;
    if (var_r3_4 != NULL) {
        goto loop_83;
    }
block_95:
    if (var_r5_2 != 0) {
        goto loop_106;
    }
    var_r3_5 = NULL;
    M2C_FIELD(var_r29, s16 *, 0x18) = 0;
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) == 0) {
        goto block_165;
    }
    if (arg0 != NULL) {
        goto block_99;
    }
    goto block_105;
block_99:
    temp_r0_6 = M2C_FIELD(arg0, s16 *, 2);
    var_r3_5 = (short *) (arg0 + 0x20);
    var_ctr_6 = temp_r0_6;
    if (temp_r0_6 <= 0) {
        goto block_104;
    }
loop_100:
    if (var_r3_5 == var_r29) {
        goto block_103;
    }
    if ((s16) *var_r3_5 != 0xA) {
        goto block_103;
    }
    goto block_105;
block_103:
    var_r3_5 += 0x20;
    var_ctr_6 -= 1;
    if (var_ctr_6 != 0) {
        goto loop_100;
    }
block_104:
    var_r3_5 = NULL;
block_105:
    if (var_r3_5 == NULL) {
        goto block_165;
    }
loop_106:
    if ((s16) M2C_FIELD(var_r29, s16 *, 0x18) == 0x3FF) {
        goto block_112;
    }
    var_r3_6 = fn_80015AB8(0) % 10;
loop_108:
    temp_r28 = 1 << var_r3_6;
    if (M2C_FIELD(var_r29, s16 *, 0x18) & temp_r28) {
        goto block_110;
    }
    fn_11_35DFC(arg1, M2C_FIELD((var_r29 + (var_r3_6 * 2)), s16 *, 4));
    M2C_FIELD(var_r29, s16 *, 0x18) = (s16) (M2C_FIELD(var_r29, s16 *, 0x18) | temp_r28);
    return;
block_110:
    var_r3_6 -= 1;
    if (var_r3_6 >= 0) {
        goto loop_108;
    }
    var_r3_6 = 9;
    goto loop_108;
block_112:
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) == 0) {
        goto block_123;
    }
    if (arg0 != NULL) {
        goto block_115;
    }
    var_r3_7 = NULL;
    goto block_121;
block_115:
    temp_r0_7 = M2C_FIELD(arg0, s16 *, 2);
    var_r3_7 = (short *) (arg0 + 0x20);
    var_ctr_7 = temp_r0_7;
    if (temp_r0_7 <= 0) {
        goto block_120;
    }
loop_116:
    if (var_r3_7 == var_r29) {
        goto block_119;
    }
    if ((s16) *var_r3_7 != 0xA) {
        goto block_119;
    }
    goto block_121;
block_119:
    var_r3_7 += 0x20;
    var_ctr_7 -= 1;
    if (var_ctr_7 != 0) {
        goto loop_116;
    }
block_120:
    var_r3_7 = NULL;
block_121:
    if (var_r3_7 == NULL) {
        goto block_123;
    }
    var_r29 = var_r3_7;
    goto loop_106;
block_123:
    fn_11_35DFC(arg1, M2C_FIELD((var_r29 + ((fn_80015AB8(0) % 10) * 2)), s16 *, 4));
    return;
block_124:
    var_r5_3 = 0;
    var_r4_3 = var_r29;
loop_125:
    if ((s16) M2C_FIELD(var_r4_3, s16 *, 0x18) == 0x3FF) {
        goto block_127;
    }
    var_r5_3 = 1;
block_127:
    if ((s32) M2C_FIELD(var_r4_3, s32 *, 0x1C) == 0) {
        goto block_137;
    }
    if (arg0 != NULL) {
        goto block_130;
    }
    var_r3_8 = NULL;
    goto block_136;
block_130:
    temp_r0_8 = M2C_FIELD(arg0, s16 *, 2);
    var_r3_8 = (short *) (arg0 + 0x20);
    var_ctr_8 = temp_r0_8;
    if (temp_r0_8 <= 0) {
        goto block_135;
    }
loop_131:
    if (var_r3_8 == var_r4_3) {
        goto block_134;
    }
    if ((s16) *var_r3_8 != 0xA) {
        goto block_134;
    }
    goto block_136;
block_134:
    var_r3_8 += 0x20;
    var_ctr_8 -= 1;
    if (var_ctr_8 != 0) {
        goto loop_131;
    }
block_135:
    var_r3_8 = NULL;
block_136:
    var_r4_3 = var_r3_8;
    if (var_r3_8 != NULL) {
        goto loop_125;
    }
block_137:
    if (var_r5_3 != 0) {
        goto loop_148;
    }
    var_r3_9 = NULL;
    M2C_FIELD(var_r29, s16 *, 0x18) = 0;
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) == 0) {
        goto block_165;
    }
    if (arg0 != NULL) {
        goto block_141;
    }
    goto block_147;
block_141:
    temp_r0_9 = M2C_FIELD(arg0, s16 *, 2);
    var_r3_9 = (short *) (arg0 + 0x20);
    var_ctr_9 = temp_r0_9;
    if (temp_r0_9 <= 0) {
        goto block_146;
    }
loop_142:
    if (var_r3_9 == var_r29) {
        goto block_145;
    }
    if ((s16) *var_r3_9 != 0xA) {
        goto block_145;
    }
    goto block_147;
block_145:
    var_r3_9 += 0x20;
    var_ctr_9 -= 1;
    if (var_ctr_9 != 0) {
        goto loop_142;
    }
block_146:
    var_r3_9 = NULL;
block_147:
    if (var_r3_9 == NULL) {
        goto block_165;
    }
loop_148:
    var_r0 = M2C_FIELD(var_r29, s16 *, 0x18);
    if (var_r0 == 0x3FF) {
        goto block_153;
    }
    var_r28_4 = 0;
    goto loop_151;
block_150:
    var_r0 = (s16) (var_r0 >> 1);
    var_r28_4 += 1;
loop_151:
    if (var_r0 != 0) {
        goto block_150;
    }
    fn_11_35DFC(arg1, M2C_FIELD((var_r29 + (var_r28_4 * 2)), s16 *, 4));
    M2C_FIELD(var_r29, s16 *, 0x18) = (s16) (M2C_FIELD(var_r29, s16 *, 0x18) | (1 << var_r28_4));
    return;
block_153:
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x1C) == 0) {
        goto block_164;
    }
    if (arg0 != NULL) {
        goto block_156;
    }
    var_r3_10 = NULL;
    goto block_162;
block_156:
    temp_r0_10 = M2C_FIELD(arg0, s16 *, 2);
    var_r3_10 = (short *) (arg0 + 0x20);
    var_ctr_10 = temp_r0_10;
    if (temp_r0_10 <= 0) {
        goto block_161;
    }
loop_157:
    if (var_r3_10 == var_r29) {
        goto block_160;
    }
    if ((s16) *var_r3_10 != 0xA) {
        goto block_160;
    }
    goto block_162;
block_160:
    var_r3_10 += 0x20;
    var_ctr_10 -= 1;
    if (var_ctr_10 != 0) {
        goto loop_157;
    }
block_161:
    var_r3_10 = NULL;
block_162:
    if (var_r3_10 == NULL) {
        goto block_164;
    }
    var_r29 = var_r3_10;
    goto loop_148;
block_164:
    fn_11_35DFC(arg1, M2C_FIELD((var_r29 + ((fn_80015AB8(0) % 10) * 2)), s16 *, 4));
block_165:
    return;
}
