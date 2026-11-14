#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80298858;

u32 fn_801F9674(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0) {
    s32 sp1C;
    u8 sp18;
    s32 sp14;
    s32 sp10;
    M2C_UNK spC;
    f64 __m2c_bw1;
    u8 *sp1B;
    u32 saved_reg_r25;
    u32 saved_reg_r24;
    u32 saved_reg_r23;
    u32 saved_reg_r21;
    u32 saved_reg_r20;
    u32 saved_reg_r19;
    u8 *sp1A;
    u8 *sp19;
    u8 sp8;                                         /* compiler-managed */
    f32 temp_ret_3;
    f32 var_f1;
    f64 temp_f1;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    s32 temp_cr0_eq_3;
    s32 temp_cr0_eq_4;
    s32 var_r27;
    s8 temp_r3_2;
    s8 temp_r3_3;
    s8 temp_r3_4;
    s8 temp_r3_6;
    s8 temp_r3_7;
    s8 var_r29;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 var_r0;
    u32 var_r17;
    u32 var_r17_2;
    u32 var_r19;
    u32 var_r20;
    u32 var_r21;
    u32 var_r22;
    u32 var_r23;
    u32 var_r24;
    u32 var_r25;
    u32 var_r26;
    u32 var_r28;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r3;
    u8 temp_r3_5;

    var_r19 = saved_reg_r19;
    var_r20 = saved_reg_r20;
    var_r21 = saved_reg_r21;
    var_r23 = saved_reg_r23;
    var_r24 = saved_reg_r24;
    var_r25 = saved_reg_r25;
    var_r26 = arg2;
    var_r29 = 0;
    var_r28 = 0;
    var_r27 = 0;
    goto loop_190;
block_1:
    if (!(*((u8 *)&lbl_80298858 + (u8) (s8) temp_r0) & 6)) {
        goto block_8;
    }
loop_3:
    temp_r0_2 = M2C_FIELD(var_r26, u8 *, 1);
    var_r26 += 1;
    if (*((u8 *)&lbl_80298858 + temp_r0_2) & 6) {
        goto loop_3;
    }
    goto loop_6;
block_5:
    var_r29 += 1;
loop_6:
    temp_r3 = ((u8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
    sp8 = temp_r3;
    if (*((u8 *)&lbl_80298858 + temp_r3) & 6) {
        goto block_5;
    }
    ((M2C_UNK (*)(u32, s8, M2C_UNK)) arg0)(arg1, (s8) temp_r3, 1);
    goto loop_190;
block_8:
    if ((s8) temp_r0 == 0x25) {
        goto block_12;
    }
    temp_r3_2 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
    sp8 = temp_r3_2;
    if ((s32) (u8) (s8) temp_r0 == temp_r3_2) {
        goto block_11;
    }
    ((M2C_UNK (*)(u32, s8, M2C_UNK)) arg0)(arg1, (s8) (u8) temp_r3_2, 1);
    goto block_191;
block_11:
    var_r29 += 1;
    var_r26 += 1;
    goto loop_190;
block_12:
    temp_ret = fn_801FA020(var_r26, (u32) &sp18, ((s32)0));
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    var_r26 = temp_ret;
    if (sp18 != 0) {
        goto block_15;
    }
    if ((u32) sp1B == 0x25) {
        goto block_15;
    }
    temp_ret_2 = __va_arg(arg3, 1U);
    var_f1 = (*( f32 *)(void *)&(temp_ret_2));
    var_r22 = M2C_FIELD(temp_ret_2, M2C_UNK *, 0);
    goto block_16;
block_15:
    var_r22 = 0;
block_16:
    if ((u32) sp1B == 0x6E) {
        goto block_18;
    }
    temp_ret_3 = ((f32 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 2);
    var_f1 = temp_ret_3;
    if ((*( s32 *)(void *)&(temp_ret_3)) != 0) {
        goto block_191;
    }
block_18:
    if ((s32) sp1B == 0x64) {
        goto block_50;
    }
    if ((s32) sp1B >= 0x64) {
        goto block_34;
    }
    if ((s32) sp1B == 0x58) {
        goto block_83;
    }
    if ((s32) sp1B >= 0x58) {
        goto block_28;
    }
    if ((s32) sp1B == 0x45) {
        goto block_109;
    }
    if ((s32) sp1B >= 0x45) {
        goto block_26;
    }
    if ((s32) sp1B == 0x25) {
        goto block_140;
    }
    goto block_191;
block_26:
    if ((s32) sp1B == 0x47) {
        goto block_109;
    }
    goto block_191;
block_28:
    if ((s32) sp1B == 0x61) {
        goto block_109;
    }
    if ((s32) sp1B >= 0x61) {
        goto block_32;
    }
    if ((s32) sp1B == 0x5B) {
        goto block_150;
    }
    goto block_191;
block_32:
    if ((s32) sp1B >= 0x63) {
        goto block_122;
    }
    goto block_191;
block_34:
    if ((s32) sp1B == 0x73) {
        goto block_146;
    }
    if ((s32) sp1B >= 0x73) {
        goto block_44;
    }
    if ((s32) sp1B == 0x6E) {
        goto block_176;
    }
    if ((s32) sp1B >= 0x6E) {
        goto block_42;
    }
    if ((s32) sp1B == 0x69) {
        goto block_51;
    }
    if ((s32) sp1B >= 0x69) {
        goto block_191;
    }
    if ((s32) sp1B >= 0x68) {
        goto block_191;
    }
    goto block_109;
block_42:
    if ((s32) sp1B >= 0x70) {
        goto block_191;
    }
    goto block_81;
block_44:
    if ((s32) sp1B == 0x78) {
        goto block_83;
    }
    if ((s32) sp1B >= 0x78) {
        goto block_48;
    }
    if ((s32) sp1B == 0x75) {
        goto block_82;
    }
    goto block_191;
block_48:
    if ((s32) sp1B == 0xFF) {
        goto block_191;
    }
    goto block_191;
block_50:
    var_r17 = 0xA;
    goto block_52;
block_51:
    var_r17 = 0;
block_52:
    if ((u32) sp1A != 4) {
        goto block_54;
    }
    temp_ret_4 = fn_801FBCBC(var_r17, (u32) sp1C, arg0, arg1, (u32) &sp14, (u32) &sp10, (u32) &spC);
    var_r24 = (u32) (u64) temp_ret_4;
    var_r23 = temp_ret_4;
block_54:
    if ((u32) sp1A == 4) {
        goto block_56;
    }
    var_r25 = fn_801FC0C8(var_r17, (u32) sp1C, arg0, arg1, (u32) &sp14, (u32) &sp10, (u32) &spC);
block_56:
    if (sp14 == 0) {
        goto block_191;
    }
    var_r29 += sp14;
    if ((u32) sp1A != 4) {
        goto block_62;
    }
    if (sp10 == 0) {
        goto block_60;
    }
    var_r20 = 0 - var_r24;
    var_r0 = -(s32) var_r23 - !M2C_CARRY;
    goto block_61;
block_60:
    var_r20 = var_r24;
    var_r0 = var_r23;
block_61:
    var_r19 = var_r0;
    goto block_65;
block_62:
    var_r3 = var_r25;
    if (sp10 == 0) {
        goto block_64;
    }
    var_r3 = (u32) -(s32) var_r25;
block_64:
    var_r21 = var_r3;
block_65:
    if (var_r22 == 0) {
        goto block_80;
    }
    if ((s32) sp1A == 2) {
        goto block_76;
    }
    if ((s32) sp1A >= 2) {
        goto block_71;
    }
    if ((s32) sp1A == 0) {
        goto block_74;
    }
    if ((s32) sp1A >= 0) {
        goto block_75;
    }
    goto block_79;
block_71:
    if ((s32) sp1A == 4) {
        goto block_78;
    }
    if ((s32) sp1A >= 4) {
        goto block_79;
    }
    goto block_77;
block_74:
    M2C_FIELD(var_r22, s8 *, 0) = var_r21;
    goto block_79;
block_75:
    M2C_FIELD(var_r22, s8 *, 0) = (s8) var_r21;
    goto block_79;
block_76:
    M2C_FIELD(var_r22, s8 *, 0) = (s16) var_r21;
    goto block_79;
block_77:
    M2C_FIELD(var_r22, s8 *, 0) = var_r21;
    goto block_79;
block_78:
    M2C_FIELD(var_r22, u32 *, 4) = var_r20;
    M2C_FIELD(var_r22, s8 *, 0) = var_r19;
block_79:
    var_r28 += 1;
block_80:
    var_r27 += 1;
    goto loop_190;
block_81:
    var_r17_2 = 8;
    goto block_84;
block_82:
    var_r17_2 = 0xA;
    goto block_84;
block_83:
    var_r17_2 = 0x10;
block_84:
    if ((u32) sp1A != 4) {
        goto block_86;
    }
    temp_ret_5 = fn_801FBCBC(var_r17_2, (u32) sp1C, arg0, arg1, (u32) &sp14, (u32) &sp10, (u32) &spC);
    var_r24 = (u32) (u64) temp_ret_5;
    var_r23 = temp_ret_5;
block_86:
    if ((u32) sp1A == 4) {
        goto block_88;
    }
    var_r25 = fn_801FC0C8(var_r17_2, (u32) sp1C, arg0, arg1, (u32) &sp14, (u32) &sp10, (u32) &spC);
block_88:
    if (sp14 == 0) {
        goto block_191;
    }
    var_r29 += sp14;
    if (sp10 == 0) {
        goto block_93;
    }
    if ((u32) sp1A != 4) {
        goto block_92;
    }
    var_r24 = 0 - var_r24;
    var_r23 = -(s32) var_r23 - !M2C_CARRY;
    goto block_93;
block_92:
    var_r25 = (u32) -(s32) var_r25;
block_93:
    if (var_r22 == 0) {
        goto block_108;
    }
    if ((s32) sp1A == 2) {
        goto block_104;
    }
    if ((s32) sp1A >= 2) {
        goto block_99;
    }
    if ((s32) sp1A == 0) {
        goto block_102;
    }
    if ((s32) sp1A >= 0) {
        goto block_103;
    }
    goto block_107;
block_99:
    if ((s32) sp1A == 4) {
        goto block_106;
    }
    if ((s32) sp1A >= 4) {
        goto block_107;
    }
    goto block_105;
block_102:
    M2C_FIELD(var_r22, s8 *, 0) = var_r25;
    goto block_107;
block_103:
    M2C_FIELD(var_r22, s8 *, 0) = (s8) var_r25;
    goto block_107;
block_104:
    M2C_FIELD(var_r22, s8 *, 0) = (s16) var_r25;
    goto block_107;
block_105:
    M2C_FIELD(var_r22, s8 *, 0) = var_r25;
    goto block_107;
block_106:
    M2C_FIELD(var_r22, u32 *, 4) = var_r24;
    M2C_FIELD(var_r22, s8 *, 0) = var_r23;
block_107:
    var_r28 += 1;
block_108:
    var_r27 += 1;
    goto loop_190;
block_109:
    __m2c_bw1 = (fn_801FAB00((u32) sp1C, arg0, arg1, (u32) &sp14, (u32) &spC, var_f1));
    temp_f1 = (*( f64 *)(void *)&__m2c_bw1);
    if (sp14 == 0) {
        goto block_191;
    }
    var_r29 += sp14;
    if (var_r22 == 0) {
        goto block_121;
    }
    if ((s32) sp1A == 5) {
        goto block_118;
    }
    if ((s32) sp1A >= 5) {
        goto block_115;
    }
    if ((s32) sp1A == 0) {
        goto block_117;
    }
    goto block_120;
block_115:
    if ((s32) sp1A >= 7) {
        goto block_120;
    }
    goto block_119;
block_117:
    M2C_FIELD(var_r22, s8 *, 0) = (f32) temp_f1;
    goto block_120;
block_118:
    M2C_FIELD(var_r22, s8 *, 0) = temp_f1;
    goto block_120;
block_119:
    M2C_FIELD(var_r22, s8 *, 0) = temp_f1;
block_120:
    var_r28 += 1;
block_121:
    var_r27 += 1;
    goto loop_190;
block_122:
    if (sp19 != 0) {
        goto block_124;
    }
    sp1C = 1;
block_124:
    if (var_r22 == 0) {
        goto block_134;
    }
    sp14 = 0;
    goto loop_130;
block_126:
    sp8 = temp_r3_3;
    if ((u32) sp1A != 7) {
        goto block_128;
    }
    fn_801F6CC4(var_r22, (u32) &sp8, 1U);
    var_r22 += 1;
    goto block_129;
block_128:
    M2C_FIELD(var_r22, M2C_UNK *, 0) = temp_r3_3;
    var_r22 += 1;
block_129:
    sp14 += 1;
loop_130:
    temp_cr0_eq = sp1C == 0;
    sp1C -= 1;
    if (temp_cr0_eq != 0) {
        goto block_132;
    }
    temp_r3_3 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
    if (temp_r3_3 != -1) {
        goto block_126;
    }
block_132:
    if (sp14 == 0) {
        goto block_191;
    }
    var_r29 += sp14;
    var_r28 += 1;
    goto block_139;
block_134:
    sp14 = 0;
    goto loop_136;
block_135:
    sp14 += 1;
loop_136:
    temp_cr0_eq_2 = sp1C == 0;
    sp1C -= 1;
    if (temp_cr0_eq_2 != 0) {
        goto block_138;
    }
    temp_r3_4 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
    sp8 = temp_r3_4;
    if (temp_r3_4 != -1) {
        goto block_135;
    }
block_138:
    if (sp14 == 0) {
        goto block_191;
    }
block_139:
    var_r27 += 1;
    goto loop_190;
block_140:
    goto loop_142;
block_141:
    var_r29 += 1;
loop_142:
    temp_r3_5 = ((u8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
    sp8 = temp_r3_5;
    if (*((u8 *)&lbl_80298858 + temp_r3_5) & 6) {
        goto block_141;
    }
    if ((s8) temp_r3_5 == 0x25) {
        goto block_145;
    }
    ((M2C_UNK (*)(u32, M2C_UNK)) arg0)(arg1, 1);
    goto block_191;
block_145:
    var_r29 += 1;
    goto loop_190;
block_146:
    sp8 = ((u8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
    goto loop_148;
block_147:
    var_r29 += 1;
    sp8 = ((u8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
loop_148:
    if (*((u8 *)&lbl_80298858 + (u8) (s8) sp8) & 6) {
        goto block_147;
    }
    ((M2C_UNK (*)(u32, M2C_UNK)) arg0)(arg1, 1);
block_150:
    if (var_r22 == 0) {
        goto block_165;
    }
    sp14 = 0;
    goto loop_156;
block_152:
    if ((u32) sp1A != 7) {
        goto block_154;
    }
    fn_801F6CC4(var_r22, (u32) &sp8, 1U);
    var_r22 += 2;
    goto block_155;
block_154:
    M2C_FIELD(var_r22, M2C_UNK *, 0) = (u8) temp_r3_6;
    var_r22 += 1;
block_155:
    sp14 += 1;
loop_156:
    temp_cr0_eq_3 = sp1C == 0;
    sp1C -= 1;
    if (temp_cr0_eq_3 != 0) {
        goto block_159;
    }
    temp_r3_6 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
    sp8 = temp_r3_6;
    if (temp_r3_6 == -1) {
        goto block_159;
    }
    if (M2C_FIELD(&(&sp18)[((u32) temp_r3_6 >> 3U) & 0x1F], u8 *, 8) & (1 << ((u8) temp_r3_6 & 7))) {
        goto block_152;
    }
block_159:
    if (sp14 != 0) {
        goto block_161;
    }
    ((M2C_UNK (*)(u32, s8, M2C_UNK)) arg0)(arg1, (s8) (u8) sp8, 1);
    goto block_191;
block_161:
    var_r29 += sp14;
    if ((u32) sp1A != 7) {
        goto block_163;
    }
    M2C_FIELD(var_r22, M2C_UNK *, 0) = 0;
    goto block_164;
block_163:
    M2C_FIELD(var_r22, M2C_UNK *, 0) = 0U;
block_164:
    var_r28 += 1;
    goto block_173;
block_165:
    sp14 = 0;
    goto loop_167;
block_166:
    sp14 += 1;
loop_167:
    temp_cr0_eq_4 = sp1C == 0;
    sp1C -= 1;
    if (temp_cr0_eq_4 != 0) {
        goto block_170;
    }
    temp_r3_7 = ((s8 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 0);
    sp8 = temp_r3_7;
    if (temp_r3_7 == -1) {
        goto block_170;
    }
    if (M2C_FIELD(&(&sp18)[((u32) temp_r3_7 >> 3U) & 0x1F], u8 *, 8) & (1 << ((u8) temp_r3_7 & 7))) {
        goto block_166;
    }
block_170:
    if (sp14 != 0) {
        goto block_172;
    }
    ((M2C_UNK (*)(u32, s8, M2C_UNK)) arg0)(arg1, (s8) (u8) sp8, 1);
    goto loop_190;
block_172:
    var_r29 += sp14;
block_173:
    if (sp1C < 0) {
        goto block_175;
    }
    ((M2C_UNK (*)(u32, s8, M2C_UNK)) arg0)(arg1, (s8) (u8) sp8, 1);
block_175:
    var_r27 += 1;
    goto loop_190;
block_176:
    if (var_r22 == 0) {
        goto loop_190;
    }
    if ((s32) sp1A == 2) {
        goto block_186;
    }
    if ((s32) sp1A >= 2) {
        goto block_182;
    }
    if ((s32) sp1A == 0) {
        goto block_185;
    }
    if ((s32) sp1A >= 0) {
        goto block_188;
    }
    goto loop_190;
block_182:
    if ((s32) sp1A == 4) {
        goto block_189;
    }
    if ((s32) sp1A >= 4) {
        goto loop_190;
    }
    goto block_187;
block_185:
    M2C_FIELD(var_r22, s8 *, 0) = (s32) var_r29;
    goto loop_190;
block_186:
    M2C_FIELD(var_r22, s8 *, 0) = (s16) var_r29;
    goto loop_190;
block_187:
    M2C_FIELD(var_r22, s8 *, 0) = (s32) var_r29;
    goto loop_190;
block_188:
    M2C_FIELD(var_r22, s8 *, 0) = var_r29;
    goto loop_190;
block_189:
    M2C_FIELD(var_r22, u32 *, 4) = (u32) var_r29;
    M2C_FIELD(var_r22, s8 *, 0) = (s32) (var_r29 >> 0x1F);
loop_190:
    temp_r0 = M2C_FIELD(var_r26, M2C_UNK *, 0);
    if ((s8) temp_r0 != 0) {
        goto block_1;
    }
block_191:
    if (((s32 (*)(u32, M2C_UNK, M2C_UNK)) arg0)(arg1, 0, 2) == 0) {
        goto block_194;
    }
    if (var_r27 != 0) {
        goto block_194;
    }
    return -1U;
block_194:
    return var_r28;
}
