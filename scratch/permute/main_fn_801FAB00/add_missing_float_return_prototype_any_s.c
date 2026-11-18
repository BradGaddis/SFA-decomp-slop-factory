#include "types.h"

extern f64 fn_801F2A4C();                             /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021CB68;
__declspec(section ".data") extern M2C_UNK lbl_8021CB94;
__declspec(section ".data") extern M2C_UNK lbl_80298858;
__declspec(section ".data") extern M2C_UNK lbl_80298A58;
extern u8 *lbl_80298B58;
extern f32 lbl_80385AA8;
extern f32 lbl_80385AAC;
extern f64 lbl_80385AC0;
extern f64 lbl_80385AC8;
extern f64 lbl_80385AD0;
extern const s32 lbl_8038B110;
extern const u8 lbl_8038B114;
extern const f64 lbl_8038B118;
extern const f64 lbl_8038B120;

u32 fn_801FAB00(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0) {
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    u16 sp54;
    s32 sp50;
    s32 var_r14;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    u8 *unksp1D;
    u8 *unksp1C;
    u8 *unksp1B;
    u8 sp11;
    u8 *unksp19;
    u32 saved_reg_r25;
    u8 *unksp2E;
    u8 *unksp31;
    u8 *unksp1F;
    u8 *unksp1E;
    __typeof__(-lbl_80385AC0) __m2c_bw1;
    s32 sp30;                                       /* compiler-managed */
    s32 sp2C;
    u8 sp28;
    s32 sp24;
    u8 sp21;
    s8 sp20;
    f64 sp18;                                       /* compiler-managed */
    u8 sp14;
    u8 *unksp1A;
    s32 var_r29;
    u32 spC;
    u32 sp8;
    f32 var_f1;
    f32 var_f1_2;
    f64 temp_f1;
    f64 temp_f2;
    s32 temp_r28;
    s32 temp_r3_3;
    s16 temp_r4_4;
    s16 var_r22;
    s32 temp_cr0_eq;
    s32 temp_r0;
    s32 temp_r15;
    s32 sp4C;
    s32 var_r15;
    s32 var_r19;
    s32 var_r19_2;
    s32 var_r20;
    s32 var_r23;
    s32 var_r24;
    s32 var_r25;
    s32 var_r27;
    s32 var_r28;
    s8 sp10;
    s32 var_r30;
    s32 var_r31;
    s8 temp_r3_2;
    s8 var_r4;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u8 *var_r15_2;
    u8 *var_r15_3;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r21;
    u8 temp_r3;
    u8 temp_r5;
    u8 temp_r6;
    u8 temp_r6_2;
    u8 var_r0;
    u8 var_r0_2;
    u8 var_r0_3;
    u8 var_r0_4;
    u8 var_r0_5;
    u8 var_r0_6;
    u8 var_r3;
    u8 var_r3_2;
    u8 var_r3_3;
    u8 var_r5;
    u8 var_r5_2;
    u8 var_r5_3;
    u8 var_r5_4;
    u8 *var_r4_2;

    *((s32 *) &var_r25) = saved_reg_r25;
    spC = arg3;
    sp8 = arg0;
    var_r15 = 1;
    var_r31 = 0;
    var_r29 = 0;
    var_r28 = 0;
    var_r27 = 0;
    var_r24 = 0;
    var_r23 = 0;
    sp2C = M2C_FIELD(&lbl_8021CB68, s32 *, 0);
    var_r22 = 0;
    var_r14 = 0;
    sp30 = M2C_FIELD(&lbl_8021CB68, s32 *, 4);
    sp38 = M2C_FIELD(&lbl_8021CB68, s32 *, 0xC);
    sp3C = M2C_FIELD(&lbl_8021CB68, s32 *, 0x10);
    sp60 = 0;
    sp5C = 0;
    sp34 = M2C_FIELD(&lbl_8021CB68, s32 *, 8);
    sp40 = M2C_FIELD(&lbl_8021CB68, s32 *, 0x14);
    sp44 = M2C_FIELD(&lbl_8021CB68, s32 *, 0x18);
    sp48 = M2C_FIELD(&lbl_8021CB68, s32 *, 0x1C);
    sp4C = M2C_FIELD(&lbl_8021CB68, s32 *, 0x20);
    sp50 = M2C_FIELD(&lbl_8021CB68, s32 *, 0x24);
    sp54 = M2C_FIELD(&lbl_8021CB68, u16 *, 0x28);
    temp_r21 = *lbl_80298B58;
    sp58 = 0;
    M2C_FIELD(arg4, M2C_UNK *, 0) = 0;
    var_r30 = 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK, u8 *, u16, s32, s32, s32)) arg1)(arg2, 0, 0, lbl_80298B58, M2C_FIELD(&lbl_8021CB68, u16 *, 0x28), M2C_FIELD(&lbl_8021CB68, s32 *, 0x24), M2C_FIELD(&lbl_8021CB68, s32 *, 0x20), M2C_FIELD(&lbl_8021CB68, s32 *, 0x1C));
    goto loop_214;
block_1:
    if (var_r15 == 0x80) {
        goto block_127;
    }
    if (var_r15 >= 0x80) {
        goto block_18;
    }
    if (var_r15 == 8) {
        goto block_102;
    }
    if (var_r15 >= 8) {
        goto block_12;
    }
    if (var_r15 == 3) {
        goto loop_214;
    }
    if (var_r15 >= 3) {
        goto block_10;
    }
    if (var_r15 == 1) {
        goto block_30;
    }
    if (var_r15 >= 1) {
        goto block_87;
    }
    goto loop_214;
block_10:
    if (var_r15 >= 5) {
        goto loop_214;
    }
    goto block_99;
block_12:
    if (var_r15 == 0x20) {
        goto block_113;
    }
    if (var_r15 >= 0x20) {
        goto block_16;
    }
    if (var_r15 == 0x10) {
        goto block_79;
    }
    goto loop_214;
block_16:
    if (var_r15 == 0x40) {
        goto block_121;
    }
    goto loop_214;
block_18:
    if (var_r15 == 0x2000) {
        goto block_64;
    }
    if (var_r15 >= 0x2000) {
        goto block_26;
    }
    if (var_r15 == 0x200) {
        goto block_137;
    }
    if (var_r15 >= 0x200) {
        goto block_24;
    }
    if (var_r15 == 0x100) {
        goto block_132;
    }
    goto loop_214;
block_24:
    if (var_r15 == 0x400) {
        goto block_140;
    }
    goto loop_214;
block_26:
    if (var_r15 == 0x8000) {
        goto block_145;
    }
    if (var_r15 >= 0x8000) {
        goto loop_214;
    }
    if (var_r15 == 0x4000) {
        goto block_50;
    }
    goto loop_214;
block_30:
    if (!(*((u8 *)&lbl_80298858 + (var_r4 & 0xFF)) & 6)) {
        goto block_32;
    }
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    var_r29 += 1;
    goto loop_214;
block_32:
    if (var_r4 != -1) {
        goto block_34;
    }
    var_r0 = -1U;
    goto block_35;
block_34:
    var_r0 = *((u8 *)&lbl_80298A58 + (u8) var_r4);
block_35:
    if ((s32) var_r0 == 0x49) {
        goto block_47;
    }
    if ((s32) var_r0 >= 0x49) {
        goto block_43;
    }
    if ((s32) var_r0 == 0x2C) {
        goto block_49;
    }
    if ((s32) var_r0 >= 0x2C) {
        goto block_41;
    }
    if ((s32) var_r0 >= 0x2B) {
        goto block_46;
    }
    goto block_49;
block_41:
    if ((s32) var_r0 >= 0x2E) {
        goto block_49;
    }
    goto block_45;
block_43:
    if ((s32) var_r0 == 0x4E) {
        goto block_48;
    }
    goto block_49;
block_45:
    var_r14 = 1;
block_46:
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    sp5C = 1;
    goto loop_214;
block_47:
    var_r30 += 1;
    var_r15 = 0x4000;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_48:
    var_r30 += 1;
    var_r15 = 0x2000;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_49:
    var_r15 = 2;
    goto loop_214;
block_50:
    var_r15_2 = &sp21;
    var_r19 = 1;
    sp20 = M2C_FIELD(&lbl_8021CB94, s32 *, 0);
    sp24 = M2C_FIELD(&lbl_8021CB94, s32 *, 4);
    sp28 = M2C_FIELD(&lbl_8021CB94, u8 *, 8);
    goto loop_52;
block_51:
    var_r15_2 += 1;
    var_r19 += 1;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
loop_52:
    if (var_r19 >= 8) {
        goto block_57;
    }
    if (var_r4 != -1) {
        goto block_55;
    }
    var_r0_2 = -1U;
    goto block_56;
block_55:
    var_r0_2 = *((u8 *)&lbl_80298A58 + (u8) var_r4);
block_56:
    if ((s8) *var_r15_2 == (s32) var_r0_2) {
        goto block_51;
    }
block_57:
    if (var_r19 == 3) {
        goto block_59;
    }
    if (var_r19 != 8) {
        goto block_63;
    }
block_59:
    if (!var_r14) {
        goto block_61;
    }
    var_f1 = -lbl_80385AAC;
    goto block_62;
block_61:
    var_f1 = lbl_80385AAC;
block_62:
    sp18 = (f64) var_f1;
    M2C_FIELD(spC, M2C_UNK *, 0) = (s32) (var_r29 + (var_r19 + sp5C));
    return (*( u32 *)(void *)&(var_f1));
block_63:
    var_r15 = 0x1000;
    goto loop_214;
block_64:
    var_r15_3 = &sp11;
    var_r20 = 1;
    sp10 = lbl_8038B110;
    var_r19_2 = 0;
    sp14 = lbl_8038B114;
    goto loop_66;
block_65:
    var_r15_3 += 1;
    var_r20 += 1;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
loop_66:
    if (var_r20 >= 4) {
        goto block_71;
    }
    if (var_r4 != -1) {
        goto block_69;
    }
    var_r0_3 = -1U;
    goto block_70;
block_69:
    var_r0_3 = *((u8 *)&lbl_80298A58 + (u8) var_r4);
block_70:
    if ((s8) *var_r15_3 == (s32) var_r0_3) {
        goto block_65;
    }
block_71:
    if (var_r20 == 3) {
        goto block_73;
    }
    if (var_r20 != 4) {
        goto block_86;
    }
block_73:
    if (var_r20 != 4) {
        goto block_82;
    }
    goto loop_76;
block_75:
    var_r19_2 += 1;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
loop_76:
    if (var_r19_2 >= 0x20) {
        goto block_110;
    }
    temp_r3 = *((u8 *)&lbl_80298858 + (u8) var_r4);
    if (temp_r3 & 0x10) {
        goto block_75;
    }
    if (temp_r3 & 0xC0) {
        goto block_75;
    }
block_79:
    if (var_r4 == 0x29) {
        goto block_81;
    }
    var_r15 = 0x1000;
    goto loop_214;
block_81:
    var_r19_2 += 1;
block_82:
    if (!var_r14) {
        goto block_84;
    }
    var_f1_2 = -lbl_80385AA8;
    goto block_85;
block_84:
    var_f1_2 = lbl_80385AA8;
block_85:
    sp18 = (f64) var_f1_2;
    M2C_FIELD(spC, M2C_UNK *, 0) = (s32) (var_r29 + (var_r20 + var_r19_2 + sp5C));
    return (*( u32 *)(void *)&(var_f1_2));
block_86:
    var_r15 = 0x1000;
    goto loop_214;
block_87:
    if (var_r4 != (s32) temp_r21) {
        goto block_89;
    }
    var_r15 = 0x10;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_89:
    if (*((u8 *)&lbl_80298858 + (u8) var_r4) & 0x10) {
        goto block_91;
    }
    var_r15 = 0x1000;
    goto loop_214;
block_91:
    if (var_r4 != 0x30) {
        goto block_98;
    }
    var_r30 += 1;
    temp_r3_2 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    var_r4 = temp_r3_2;
    if (temp_r3_2 != -1) {
        goto block_94;
    }
    var_r0_4 = -1U;
    goto block_95;
block_94:
    var_r0_4 = *((u8 *)&lbl_80298A58 + (u8) temp_r3_2);
block_95:
    if ((s32) var_r0_4 != 0x58) {
        goto block_97;
    }
    var_r31 = 1;
    var_r15 = 0x8000;
    goto loop_214;
block_97:
    var_r15 = 4;
    goto loop_214;
block_98:
    var_r15 = 8;
    goto loop_214;
block_99:
    if (var_r4 != 0x30) {
        goto block_101;
    }
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_101:
    var_r15 = 8;
    goto loop_214;
block_102:
    if (*((u8 *)&lbl_80298858 + (u8) var_r4) & 0x10) {
        goto block_106;
    }
    if (var_r4 != (s32) temp_r21) {
        goto block_105;
    }
    var_r15 = 0x20;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_105:
    var_r15 = 0x40;
    goto loop_214;
block_106:
    temp_r5 = sp30;
    if (temp_r5 >= 0x14U) {
        goto block_108;
    }
    sp30 = temp_r5 + 1;
    *(&sp2C + (temp_r5 + 5)) = var_r4;
    goto block_109;
block_108:
    var_r27 += 1;
block_109:
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_110:
    if (*((u8 *)&lbl_80298858 + (u8) var_r4) & 0x10) {
        goto block_112;
    }
    var_r15 = 0x1000;
    goto loop_214;
block_112:
    var_r15 = 0x20;
    goto loop_214;
block_113:
    if (*((u8 *)&lbl_80298858 + (u8) var_r4) & 0x10) {
        goto block_115;
    }
    var_r15 = 0x40;
    goto loop_214;
block_115:
    if ((u8) sp30 >= 0x14U) {
        goto block_120;
    }
    if (var_r4 != 0x30) {
        goto block_118;
    }
    if ((u8) !sp30) {
        goto block_119;
    }
block_118:
    temp_r0 = (u8) sp30 + 5;
    sp30 = (u8) sp30 + 1;
    *(&temp_r0 + sp2C) = var_r4;
block_119:
    var_r27 -= 1;
block_120:
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_121:
    if (var_r4 != -1) {
        goto block_123;
    }
    var_r0_5 = -1U;
    goto block_124;
block_123:
    var_r0_5 = *((u8 *)&lbl_80298A58 + (u8) var_r4);
block_124:
    if ((s32) var_r0_5 != 0x45) {
        goto block_126;
    }
    var_r15 = 0x80;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_126:
    var_r15 = 0x800;
    goto loop_214;
block_127:
    if (var_r4 != 0x2B) {
        goto block_129;
    }
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto block_131;
block_129:
    if (var_r4 != 0x2D) {
        goto block_131;
    }
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    sp60 = 1;
block_131:
    var_r15 = 0x100;
    goto loop_214;
block_132:
    if (*((u8 *)&lbl_80298858 + (u8) var_r4) & 0x10) {
        goto block_134;
    }
    var_r15 = 0x1000;
    goto loop_214;
block_134:
    if (var_r4 != 0x30) {
        goto block_136;
    }
    var_r15 = 0x200;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_136:
    var_r15 = 0x400;
    goto loop_214;
block_137:
    if (var_r4 != 0x30) {
        goto block_139;
    }
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_139:
    var_r15 = 0x400;
    goto loop_214;
block_140:
    if (*((u8 *)&lbl_80298858 + (u8) var_r4) & 0x10) {
        goto block_142;
    }
    var_r15 = 0x800;
    goto loop_214;
block_142:
    var_r28 = (var_r4 + (var_r28 * 0xA)) - 0x30;
    if (var_r28 <= 0x7FFF) {
        goto block_144;
    }
    M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
block_144:
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_145:
    if (var_r31 == 0x10) {
        goto block_193;
    }
    if (var_r31 >= 0x10) {
        goto block_155;
    }
    if (var_r31 == 4) {
        goto block_165;
    }
    if (var_r31 >= 4) {
        goto block_153;
    }
    if (var_r31 == 2) {
        goto block_162;
    }
    if (var_r31 >= 2) {
        goto loop_214;
    }
    if (var_r31 >= 1) {
        goto block_161;
    }
    goto loop_214;
block_153:
    if (var_r31 == 8) {
        goto block_180;
    }
    goto loop_214;
block_155:
    if (var_r31 == 0x40) {
        goto block_204;
    }
    if (var_r31 >= 0x40) {
        goto block_159;
    }
    if (var_r31 == 0x20) {
        goto block_199;
    }
    goto loop_214;
block_159:
    if (var_r31 == 0x100) {
        goto block_209;
    }
    goto loop_214;
block_161:
    sp18 = 0;
    var_r25 = 2;
    var_r31 = 2;
    unksp19 = 0;
    unksp1A = 0;
    unksp1B = 0;
    unksp1C = 0;
    unksp1D = 0;
    unksp1E = 0;
    unksp1F = 0;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_162:
    if (var_r4 != 0x30) {
        goto block_164;
    }
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_164:
    var_r31 = 4;
    goto loop_214;
block_165:
    if (*((u8 *)&lbl_80298858 + (u8) var_r4) & 0x20) {
        goto block_169;
    }
    if (var_r4 != (s32) temp_r21) {
        goto block_168;
    }
    var_r31 = 8;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
        goto block_224;
block_168:
    var_r31 = 0x10;
    goto loop_214;
block_169:
    if (var_r25 >= 0x11) {
        goto block_179;
    }
    var_r23 += 1;
    temp_r6 = *(&sp18 + ((s32) (((u32) var_r25 >> 0x1FU) + var_r25) >> 1));
    if (var_r4 != -1) {
        goto block_172;
    }
    var_r3 = -1U;
    goto block_173;
block_172:
    var_r3 = *((u8 *)&lbl_80298A58 + (u8) var_r4);
block_173:
    if ((s32) var_r3 < 0x41) {
        goto block_175;
    }
    var_r5 = var_r3 - 0x37;
    goto block_176;
block_175:
    var_r5 = var_r3 - 0x30;
block_176:
    temp_r4 = (u32) var_r25 >> 0x1FU;
    var_r5_2 = temp_r6 | ((var_r5 * 0x10) & 0xFF0);
    if ((((var_r25 & 1) ^ temp_r4) - temp_r4) == 0) {
        goto block_178;
    }
    var_r5_2 = temp_r6 | var_r5;
block_178:
    *(&sp18 + ((s32) (((u32) var_r25 >> 0x1FU) + var_r25) >> 1)) = var_r5_2;
    var_r25 += 1;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_179:
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_180:
    if (*((u8 *)&lbl_80298858 + (u8) var_r4) & 0x20) {
        goto block_182;
    }
    var_r31 = 0x10;
    goto loop_214;
block_182:
    if (var_r25 >= 0x11) {
        goto block_192;
    }
    temp_r6_2 = *(&sp18 + ((s32) (((u32) var_r25 >> 0x1FU) + var_r25) >> 1));
    if (var_r4 != -1) {
        goto block_185;
    }
    var_r3_2 = -1U;
    goto block_186;
block_185:
    var_r3_2 = *((u8 *)&lbl_80298A58 + (u8) var_r4);
block_186:
    if ((s32) var_r3_2 < 0x41) {
        goto block_188;
    }
    var_r5_3 = var_r3_2 - 0x37;
    goto block_189;
block_188:
    var_r5_3 = var_r3_2 - 0x30;
block_189:
    temp_r4_2 = (u32) var_r25 >> 0x1FU;
    var_r5_4 = temp_r6_2 | ((var_r5_3 * 0x10) & 0xFF0);
    if ((((var_r25 & 1) ^ temp_r4_2) - temp_r4_2) == 0) {
        goto block_191;
    }
    var_r5_4 = temp_r6_2 | var_r5_3;
block_191:
    *(&sp18 + ((s32) (((u32) var_r25 >> 0x1FU) + var_r25) >> 1)) = var_r5_4;
    var_r25 += 1;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_192:
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_193:
    if (var_r4 != -1) {
        goto block_195;
    }
    var_r0_6 = -1U;
    goto block_196;
block_195:
    var_r0_6 = *((u8 *)&lbl_80298A58 + (u8) var_r4);
block_196:
    if ((s32) var_r0_6 != 0x50) {
        goto block_198;
    }
    var_r31 = 0x20;
    var_r24 += 1;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_198:
    var_r15 = 0x800;
    goto loop_214;
block_199:
    var_r24 += 1;
    if (var_r4 != 0x2D) {
        goto block_201;
    }
    sp58 = 1;
    goto block_203;
block_201:
    if (var_r4 == 0x2B) {
        goto block_203;
    }
    ((M2C_UNK (*)(u32, M2C_UNK)) arg1)(arg2, 1);
    var_r24 -= 1;
block_203:
    var_r31 = 0x40;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_204:
    if (*((u8 *)&lbl_80298858 + (u8) var_r4) & 0x10) {
        goto block_206;
    }
    var_r15 = 0x1000;
    goto loop_214;
block_206:
    if (var_r4 != 0x30) {
        goto block_208;
    }
    var_r31 = 0x80;
    var_r24 += 1;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
    goto loop_214;
block_208:
    var_r31 = 0x100;
    goto loop_214;
block_209:
    if (*((u8 *)&lbl_80298858 + (u8) var_r4) & 0x10) {
        goto block_211;
    }
    var_r15 = 0x800;
    goto loop_214;
block_211:
    var_r22 = (var_r4 + (var_r22 * 0xA)) - 0x30;
    if (var_r28 <= 0x7FFF) {
        goto block_213;
    }
    M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
block_213:
    var_r24 += 1;
    var_r30 += 1;
    var_r4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg1)(arg2, 0, 0);
loop_214:
    if (var_r30 > (s32) sp8) {
        goto block_217;
    }
    if (var_r4 == -1) {
        goto block_217;
    }
    if (!(var_r15 & 0x1800)) {
        goto block_1;
    }
block_217:
    temp_r15 = var_r15 & 0xE2C;
    if (temp_r15 != 0) {
        goto block_219;
    }
    M2C_FIELD(spC, M2C_UNK *, 0) = 0;
    goto block_220;
block_219:
    M2C_FIELD(spC, M2C_UNK *, 0) = (s32) ((var_r30 + var_r29) - 1);
block_220:
    ((M2C_UNK (*)(u32, M2C_UNK)) arg1)(arg2, 1);
    if (var_r31 != 0) {
        goto block_247;
    }
    if (sp60 == 0) {
        goto block_223;
    }
    var_r28 = -var_r28;
block_223:
    var_r3_3 = sp30;
    var_r4_2 = (unsigned char *) (&sp2C + (var_r3_3 + 5));
    goto loop_225;
block_224:
    var_r27 += 1;
loop_225:
    temp_cr0_eq = (s32) var_r3_3 == 0;
    var_r3_3 -= 1;
    if (temp_cr0_eq != 0) {
        goto block_227;
    }
    temp_r0_2 = M2C_FIELD(var_r4_2, u8 *, -1);
    var_r4_2 -= 1;
    if (temp_r0_2 == 0x30) {
    goto loop_214;
    }
block_227:
    temp_r0_3 = var_r3_3 + 1;
    sp30 = temp_r0_3;
    if (temp_r0_3 != 0) {
        goto block_229;
    }
    sp30 = temp_r0_3 + 1;
    *(&unksp31 + temp_r0_3) = (unsigned char *) (0x30);
block_229:
    temp_r28 = var_r28 + var_r27;
    if (temp_r28 < -0x8000) {
        goto block_231;
    }
    if (temp_r28 <= 0x7FFF) {
        goto block_232;
    }
block_231:
    M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
block_232:
    if ((s32) M2C_FIELD(arg4, M2C_UNK *, 0) == 0) {
        goto block_238;
    }
    if (sp60 == 0) {
        goto block_235;
    }
    return (*( u32 *)(void *)&(lbl_8038B118));
block_235:
    if (var_r14 == 0) {
    goto loop_251;
    }
    __m2c_bw1 = (-lbl_80385AC0);
    return (*( u32 *)(void *)&__m2c_bw1);
block_237:
    return (*( u32 *)(void *)&(lbl_80385AC0));
block_238:
    unksp2E = (unsigned char *) (temp_r28);
    /* add `extern f32 fn_801F2A4C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f1 = fn_801F2A4C(&sp2C);
    sp18 = temp_f1;
    if ((f32) lbl_8038B118 == (f32) temp_f1) {
        goto block_241;
    }
    if (!((f32) temp_f1 < (f32) lbl_80385AC8)) {
        goto block_241;
    }
    M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
    goto block_243;
block_241:
    if (!((f32) temp_f1 > (f32) lbl_80385AD0)) {
        goto block_243;
    }
    M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
    sp18 = lbl_80385AC0;
block_243:
    if (var_r14 == 0) {
        goto block_246;
    }
    if (temp_r15 == 0) {
        goto block_246;
    }
    sp18 = -sp18;
block_246:
    return (*( u32 *)(void *)&(sp18));
block_247:
    if ((f32) sp18 == (f32) lbl_8038B120) {
        goto block_259;
    }
    if (sp58 == 0) {
        goto loop_251;
    }
    var_r22 = -var_r22;
        goto block_237;
block_250:
    temp_r4_3 = (*( u32 *)(void *)&(sp18));
    var_r22 += 1;
    sp18 = temp_r4_3 >> 1U;
    unksp1C = (unsigned char *) (((((u32) unksp1C << 0x1F) | ((u32) unksp1C >> 1U)) & ~0x80000000) | (temp_r4_3 << 0x1F));
loop_251:
    temp_r3_3 = (*( s16 *)(void *)&(sp18));
    if ((s32) (temp_r3_3 & 0xF0) != 0x10) {
        goto block_250;
    }
    temp_r4_4 = temp_r3_3 & 0xF;
    sp18 = temp_r4_4;
    sp18 = (temp_r4_4 & ~0xFFFFFFF0) | (((s16) (var_r22 + ((var_r23 - 1) * 4)) + 0x3FF) << 4);
    temp_f2 = (*( f64 *)(void *)&(sp18));
    M2C_FIELD(spC, M2C_UNK *, 0) = (s32) (var_r29 + (sp5C + var_r25 + 1 + var_r24));
    if ((f32) lbl_8038B118 == (f32) temp_f2) {
        goto block_255;
    }
    if (!((f32) temp_f2 < (f32) lbl_80385AC8)) {
        goto block_255;
    }
    sp18 = lbl_8038B118;
    M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
    goto block_257;
block_255:
    if (!((f32) temp_f2 > (f32) lbl_80385AD0)) {
        goto block_257;
    }
    M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
    sp18 = lbl_80385AC0;
block_257:
    if (var_r14 == 0) {
        goto block_260;
    }
    sp18 = (*( s16 *)(void *)&(sp18)) | 0x8000;
    goto block_260;
block_259:
    sp18 = lbl_8038B118;
block_260:
    return (*( u32 *)(void *)&(sp18));
}
