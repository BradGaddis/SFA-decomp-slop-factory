#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385774;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A92C;

void fn_8012A7F4(u32 arg0) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r3_8;
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_12;
    u32 temp_r0_13;
    u32 temp_r0_14;
    u32 temp_r0_15;
    u32 temp_r0_16;
    u32 temp_r0_17;
    u32 temp_r0_18;
    u32 temp_r0_19;
    u32 temp_r0_20;
    u32 temp_r0_21;
    u32 temp_r0_22;
    u32 temp_r0_23;
    u32 temp_r0_24;
    u32 temp_r0_25;
    u32 temp_r0_26;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r0_9;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    if (temp_r0 > 0x1AU) {
        goto block_470;
    }
    switch (temp_r0);                               /* jump table: jumptable_80262360 */
case 0:
    fn_8012D110((s32) arg0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0) {
        goto block_488;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    return;
case 2:
    if (CARDMountAsync(M2C_FIELD(arg0, s32 *, 0x6C), M2C_FIELD(arg0, void **, 0x108), 0, 0) == -1) {
        goto block_488;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 3U;
    return;
case 3:
    fn_8012CDF8(arg0, 8U);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0) {
        goto block_488;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    return;
case 8:
    temp_r3 = fn_8014FAAC((u32) M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x80, arg0 + 0x84);
    if (temp_r3 == -3) {
        goto block_18;
    }
    if (temp_r3 >= -3) {
        goto block_14;
    }
    if (temp_r3 == -6) {
        goto block_33;
    }
    if (temp_r3 >= -6) {
        goto block_47;
    }
    if (temp_r3 == -0x80) {
        goto block_47;
    }
    goto block_47;
block_14:
    if (temp_r3 == 0) {
        goto block_32;
    }
    if (temp_r3 >= 0) {
        goto block_47;
    }
    if (temp_r3 >= -1) {
        goto block_61;
    }
    goto block_47;
block_18:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_2 >= 0xA) {
        goto block_23;
    }
    if ((s32) temp_r0_2 == 1) {
        goto block_61;
    }
    if ((s32) temp_r0_2 >= 1) {
        goto block_28;
    }
    if ((s32) temp_r0_2 >= 0) {
        goto block_27;
    }
    goto block_61;
block_23:
    if ((s32) temp_r0_2 == 0x1A) {
        goto block_31;
    }
    if ((s32) temp_r0_2 >= 0x1A) {
        goto block_61;
    }
    if ((s32) temp_r0_2 >= 0x19) {
        goto block_30;
    }
    goto block_29;
block_27:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_61;
block_28:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_61;
block_29:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    goto block_61;
block_30:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_61;
block_31:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_61;
block_32:
    M2C_FIELD(arg0, u32 *, 0x34) = 9U;
    goto block_61;
block_33:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_3 >= 0xA) {
        goto block_38;
    }
    if ((s32) temp_r0_3 == 1) {
        goto block_61;
    }
    if ((s32) temp_r0_3 >= 1) {
        goto block_43;
    }
    if ((s32) temp_r0_3 >= 0) {
        goto block_42;
    }
    goto block_61;
block_38:
    if ((s32) temp_r0_3 == 0x1A) {
        goto block_46;
    }
    if ((s32) temp_r0_3 >= 0x1A) {
        goto block_61;
    }
    if ((s32) temp_r0_3 >= 0x19) {
        goto block_45;
    }
    goto block_44;
block_42:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_61;
block_43:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_61;
block_44:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    goto block_61;
block_45:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_61;
block_46:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_61;
block_47:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_4 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_4 >= 0xA) {
        goto block_52;
    }
    if ((s32) temp_r0_4 == 1) {
        goto block_61;
    }
    if ((s32) temp_r0_4 >= 1) {
        goto block_57;
    }
    if ((s32) temp_r0_4 >= 0) {
        goto block_56;
    }
    goto block_61;
block_52:
    if ((s32) temp_r0_4 == 0x1A) {
        goto block_60;
    }
    if ((s32) temp_r0_4 >= 0x1A) {
        goto block_61;
    }
    if ((s32) temp_r0_4 >= 0x19) {
        goto block_59;
    }
    goto block_58;
block_56:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_61;
block_57:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_61;
block_58:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    goto block_61;
block_59:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_61;
block_60:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
block_61:
    if (temp_r3 != 0) {
        goto block_488;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x84) > 0) {
        goto block_77;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 8;
    temp_r0_5 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_5 >= 0xA) {
        goto block_68;
    }
    if ((s32) temp_r0_5 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_5 >= 1) {
        goto block_73;
    }
    if ((s32) temp_r0_5 >= 0) {
        goto block_72;
    }
    return;
block_68:
    if ((s32) temp_r0_5 == 0x1A) {
        goto block_76;
    }
    if ((s32) temp_r0_5 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_5 >= 0x19) {
        goto block_75;
    }
    goto block_74;
block_72:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_73:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_74:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_75:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_76:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_77:
    if ((s32) ((s32) M2C_FIELD(arg0, s32 *, 0x80) / (s32) M2C_FIELD(arg0, s32 *, 0x7C)) >= 5) {
        goto block_488;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 8;
    temp_r0_6 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_6 >= 0xA) {
        goto block_83;
    }
    if ((s32) temp_r0_6 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_6 >= 1) {
        goto block_88;
    }
    if ((s32) temp_r0_6 >= 0) {
        goto block_87;
    }
    return;
block_83:
    if ((s32) temp_r0_6 == 0x1A) {
        goto block_91;
    }
    if ((s32) temp_r0_6 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_6 >= 0x19) {
        goto block_90;
    }
    goto block_89;
block_87:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_88:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_89:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_90:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_91:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 9:
    temp_r3_2 = fn_80153EA8((u32) M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x38, arg0 + 0x88);
    if (temp_r3_2 == -5) {
        goto block_137;
    }
    if (temp_r3_2 >= -5) {
        goto block_100;
    }
    if (temp_r3_2 == -0xA) {
        goto block_137;
    }
    if (temp_r3_2 >= -0xA) {
        goto block_98;
    }
    if (temp_r3_2 == -0x80) {
        goto block_137;
    }
    goto block_137;
block_98:
    if (temp_r3_2 >= -6) {
        goto block_122;
    }
    goto block_137;
block_100:
    if (temp_r3_2 == -1) {
        goto block_488;
    }
    if (temp_r3_2 >= -1) {
        goto block_105;
    }
    if (temp_r3_2 == -3) {
        goto block_107;
    }
    if (temp_r3_2 >= -3) {
        goto block_137;
    }
    goto block_121;
block_105:
    if (temp_r3_2 >= 1) {
        goto block_137;
    }
    goto block_136;
block_107:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_7 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_7 >= 0xA) {
        goto block_112;
    }
    if ((s32) temp_r0_7 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_7 >= 1) {
        goto block_117;
    }
    if ((s32) temp_r0_7 >= 0) {
        goto block_116;
    }
    return;
block_112:
    if ((s32) temp_r0_7 == 0x1A) {
        goto block_120;
    }
    if ((s32) temp_r0_7 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_7 >= 0x19) {
        goto block_119;
    }
    goto block_118;
block_116:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_117:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_118:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_119:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_120:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_121:
    M2C_FIELD(arg0, u32 *, 0x34) = 0xCU;
    return;
block_122:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_8 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_8 >= 0xA) {
        goto block_127;
    }
    if ((s32) temp_r0_8 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_8 >= 1) {
        goto block_132;
    }
    if ((s32) temp_r0_8 >= 0) {
        goto block_131;
    }
    return;
block_127:
    if ((s32) temp_r0_8 == 0x1A) {
        goto block_135;
    }
    if ((s32) temp_r0_8 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_8 >= 0x19) {
        goto block_134;
    }
    goto block_133;
block_131:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_132:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_133:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_134:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_135:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_136:
    M2C_FIELD(arg0, u32 *, 0x34) = 0xDU;
    return;
block_137:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_9 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_9 >= 0xA) {
        goto block_142;
    }
    if ((s32) temp_r0_9 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_9 >= 1) {
        goto block_147;
    }
    if ((s32) temp_r0_9 >= 0) {
        goto block_146;
    }
    return;
block_142:
    if ((s32) temp_r0_9 == 0x1A) {
        goto block_150;
    }
    if ((s32) temp_r0_9 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_9 >= 0x19) {
        goto block_149;
    }
    goto block_148;
block_146:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_147:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_148:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_149:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_150:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 12:
    temp_r3_3 = fn_801551DC((u32) M2C_FIELD(arg0, s32 *, 0x6C), (u32) &lbl_80385774);
    if (temp_r3_3 == -2) {
        goto block_175;
    }
    if (temp_r3_3 >= -2) {
        goto block_157;
    }
    if (temp_r3_3 == -0x80) {
        goto block_175;
    }
    if (temp_r3_3 < -0x80) {
        goto block_175;
    }
    if (temp_r3_3 >= -3) {
        goto block_160;
    }
    goto block_175;
block_157:
    if (temp_r3_3 == 0) {
        goto block_174;
    }
    if (temp_r3_3 >= 0) {
        goto block_175;
    }
    goto block_189;
block_160:
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_10 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_10 >= 0xA) {
        goto block_165;
    }
    if ((s32) temp_r0_10 == 1) {
        goto block_189;
    }
    if ((s32) temp_r0_10 >= 1) {
        goto block_170;
    }
    if ((s32) temp_r0_10 >= 0) {
        goto block_169;
    }
    goto block_189;
block_165:
    if ((s32) temp_r0_10 == 0x1A) {
        goto block_173;
    }
    if ((s32) temp_r0_10 >= 0x1A) {
        goto block_189;
    }
    if ((s32) temp_r0_10 >= 0x19) {
        goto block_172;
    }
    goto block_171;
block_169:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_189;
block_170:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_189;
block_171:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    goto block_189;
block_172:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_189;
block_173:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_189;
block_174:
    M2C_FIELD(arg0, u32 *, 0x34) = 0xAU;
    goto block_189;
block_175:
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_11 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_11 >= 0xA) {
        goto block_180;
    }
    if ((s32) temp_r0_11 == 1) {
        goto block_189;
    }
    if ((s32) temp_r0_11 >= 1) {
        goto block_185;
    }
    if ((s32) temp_r0_11 >= 0) {
        goto block_184;
    }
    goto block_189;
block_180:
    if ((s32) temp_r0_11 == 0x1A) {
        goto block_188;
    }
    if ((s32) temp_r0_11 >= 0x1A) {
        goto block_189;
    }
    if ((s32) temp_r0_11 >= 0x19) {
        goto block_187;
    }
    goto block_186;
block_184:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_189;
block_185:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_189;
block_186:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    goto block_189;
block_187:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_189;
block_188:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
block_189:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0) {
        goto block_488;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    return;
case 10:
    CARDCreateAsync(M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x38, M2C_FIELD(arg0, s32 *, 0x7C) * 5, arg0 + 0x88, NULL);
    M2C_FIELD(arg0, s32 *, 0x74) = 9;
    M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    M2C_FIELD(arg0, u32 *, 0x34) = 0xBU;
    return;
case 11:
    temp_r3_4 = fn_8014FA7C(M2C_FIELD(arg0, s32 *, 0x6C), (s32) &jumptable_80262360);
    if (temp_r3_4 == -6) {
        goto block_282;
    }
    if (temp_r3_4 >= -6) {
        goto block_202;
    }
    if (temp_r3_4 == -0xC) {
        goto block_282;
    }
    if (temp_r3_4 >= -0xC) {
        goto block_198;
    }
    if (temp_r3_4 == -0x80) {
        goto block_282;
    }
    goto block_282;
block_198:
    if (temp_r3_4 == -8) {
        goto block_239;
    }
    if (temp_r3_4 >= -8) {
        goto block_225;
    }
    if (temp_r3_4 >= -9) {
        goto block_253;
    }
    goto block_282;
block_202:
    if (temp_r3_4 == -2) {
        goto block_282;
    }
    if (temp_r3_4 >= -2) {
        goto block_207;
    }
    if (temp_r3_4 == -4) {
        goto block_282;
    }
    if (temp_r3_4 >= -4) {
        goto block_210;
    }
    goto block_267;
block_207:
    if (temp_r3_4 == 0) {
        goto block_281;
    }
    if (temp_r3_4 >= 0) {
        goto block_282;
    }
    goto block_224;
block_210:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_12 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_12 >= 0xA) {
        goto block_215;
    }
    if ((s32) temp_r0_12 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_12 >= 1) {
        goto block_220;
    }
    if ((s32) temp_r0_12 >= 0) {
        goto block_219;
    }
    return;
block_215:
    if ((s32) temp_r0_12 == 0x1A) {
        goto block_223;
    }
    if ((s32) temp_r0_12 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_12 >= 0x19) {
        goto block_222;
    }
    goto block_221;
block_219:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_220:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_221:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_222:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_223:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_224:
    M2C_FIELD(arg0, s32 *, 0x74) = 9;
    M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    return;
block_225:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_13 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_13 >= 0xA) {
        goto block_230;
    }
    if ((s32) temp_r0_13 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_13 >= 1) {
        goto block_235;
    }
    if ((s32) temp_r0_13 >= 0) {
        goto block_234;
    }
    return;
block_230:
    if ((s32) temp_r0_13 == 0x1A) {
        goto block_238;
    }
    if ((s32) temp_r0_13 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_13 >= 0x19) {
        goto block_237;
    }
    goto block_236;
block_234:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_235:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_236:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_237:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_238:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_239:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_14 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_14 >= 0xA) {
        goto block_244;
    }
    if ((s32) temp_r0_14 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_14 >= 1) {
        goto block_249;
    }
    if ((s32) temp_r0_14 >= 0) {
        goto block_248;
    }
    return;
block_244:
    if ((s32) temp_r0_14 == 0x1A) {
        goto block_252;
    }
    if ((s32) temp_r0_14 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_14 >= 0x19) {
        goto block_251;
    }
    goto block_250;
block_248:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_249:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_250:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_251:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_252:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_253:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_15 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_15 >= 0xA) {
        goto block_258;
    }
    if ((s32) temp_r0_15 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_15 >= 1) {
        goto block_263;
    }
    if ((s32) temp_r0_15 >= 0) {
        goto block_262;
    }
    return;
block_258:
    if ((s32) temp_r0_15 == 0x1A) {
        goto block_266;
    }
    if ((s32) temp_r0_15 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_15 >= 0x19) {
        goto block_265;
    }
    goto block_264;
block_262:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_263:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_264:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_265:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_266:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_267:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_16 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_16 >= 0xA) {
        goto block_272;
    }
    if ((s32) temp_r0_16 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_16 >= 1) {
        goto block_277;
    }
    if ((s32) temp_r0_16 >= 0) {
        goto block_276;
    }
    return;
block_272:
    if ((s32) temp_r0_16 == 0x1A) {
        goto block_280;
    }
    if ((s32) temp_r0_16 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_16 >= 0x19) {
        goto block_279;
    }
    goto block_278;
block_276:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_277:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_278:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_279:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_280:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_281:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x10U;
    return;
block_282:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_17 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_17 >= 0xA) {
        goto block_287;
    }
    if ((s32) temp_r0_17 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_17 >= 1) {
        goto block_292;
    }
    if ((s32) temp_r0_17 >= 0) {
        goto block_291;
    }
    return;
block_287:
    if ((s32) temp_r0_17 == 0x1A) {
        goto block_295;
    }
    if ((s32) temp_r0_17 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_17 >= 0x19) {
        goto block_294;
    }
    goto block_293;
block_291:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_292:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_293:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_294:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_295:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 13:
    fn_8012C7F4((s32) arg0, 0x10);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0x12) {
        goto block_488;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    return;
case 16:
    M2C_FIELD(arg0, s32 *, 0xD4) = 0;
    M2C_FIELD(arg0, s32 *, 0xCC) = 0x40;
    M2C_FIELD(arg0, u8 *, 0xCA) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCA) & 0xFFFFFFFC) | 1);
    M2C_FIELD(arg0, u8 *, 0xCA) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCA) & 0xFFFFFFFB) | 4);
    M2C_FIELD(arg0, u16 *, 0xD0) = (u16) ((M2C_FIELD(arg0, u16 *, 0xD0) & 0xFFFFFFFC) | 1);
    M2C_FIELD(arg0, u16 *, 0xD2) = (u16) ((M2C_FIELD(arg0, u16 *, 0xD2) & 0xFFFFFFFC) | 3);
    M2C_FIELD(arg0, u16 *, 0xD0) = (u16) ((M2C_FIELD(arg0, u16 *, 0xD0) & 0xFFFFFFF3) | 4);
    M2C_FIELD(arg0, u16 *, 0xD2) = (u16) ((M2C_FIELD(arg0, u16 *, 0xD2) & 0xFFFFFFF3) | 0xC);
    M2C_FIELD(arg0, u16 *, 0xD0) = (u16) ((M2C_FIELD(arg0, u16 *, 0xD0) & 0xFFFFFFCF) | 0x10);
    M2C_FIELD(arg0, u16 *, 0xD2) = (u16) ((M2C_FIELD(arg0, u16 *, 0xD2) & 0xFFFFFFCF) | 0x30);
    M2C_FIELD(arg0, u16 *, 0xD2) = (u16) (M2C_FIELD(arg0, u16 *, 0xD2) & 0xFFFFFF3F);
    CARDWriteAsync(arg0 + 0x88, M2C_FIELD(arg0, s32 *, 0x58), M2C_FIELD(arg0, s32 *, 0x5C), 0, 0);
    M2C_FIELD(arg0, s32 *, 0x74) = 9;
    M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    M2C_FIELD(arg0, u32 *, 0x34) = 0x11U;
    return;
case 17:
    temp_r3_5 = fn_8014FA7C(M2C_FIELD(arg0, s32 *, 0x6C), (s32) &jumptable_80262360);
    if (temp_r3_5 == -5) {
        goto block_331;
    }
    if (temp_r3_5 >= -5) {
        goto block_309;
    }
    if (temp_r3_5 == -0xE) {
        goto block_345;
    }
    if (temp_r3_5 >= -0xE) {
        goto block_305;
    }
    if (temp_r3_5 == -0x80) {
        goto block_360;
    }
    goto block_360;
block_305:
    if (temp_r3_5 == -0xA) {
        goto block_360;
    }
    if (temp_r3_5 >= -0xA) {
        goto block_360;
    }
    if (temp_r3_5 >= -0xB) {
        goto block_345;
    }
    goto block_360;
block_309:
    if (temp_r3_5 == -1) {
        goto block_330;
    }
    if (temp_r3_5 >= -1) {
        goto block_314;
    }
    if (temp_r3_5 == -3) {
        goto block_316;
    }
    if (temp_r3_5 >= -3) {
        goto block_360;
    }
    goto block_345;
block_314:
    if (temp_r3_5 >= 1) {
        goto block_360;
    }
    goto block_359;
block_316:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_18 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_18 >= 0xA) {
        goto block_321;
    }
    if ((s32) temp_r0_18 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_18 >= 1) {
        goto block_326;
    }
    if ((s32) temp_r0_18 >= 0) {
        goto block_325;
    }
    return;
block_321:
    if ((s32) temp_r0_18 == 0x1A) {
        goto block_329;
    }
    if ((s32) temp_r0_18 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_18 >= 0x19) {
        goto block_328;
    }
    goto block_327;
block_325:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_326:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_327:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_328:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_329:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_330:
    M2C_FIELD(arg0, s32 *, 0x74) = 9;
    M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    return;
block_331:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_19 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_19 >= 0xA) {
        goto block_336;
    }
    if ((s32) temp_r0_19 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_19 >= 1) {
        goto block_341;
    }
    if ((s32) temp_r0_19 >= 0) {
        goto block_340;
    }
    return;
block_336:
    if ((s32) temp_r0_19 == 0x1A) {
        goto block_344;
    }
    if ((s32) temp_r0_19 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_19 >= 0x19) {
        goto block_343;
    }
    goto block_342;
block_340:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_341:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_342:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_343:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_344:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_345:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_20 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_20 >= 0xA) {
        goto block_350;
    }
    if ((s32) temp_r0_20 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_20 >= 1) {
        goto block_355;
    }
    if ((s32) temp_r0_20 >= 0) {
        goto block_354;
    }
    return;
block_350:
    if ((s32) temp_r0_20 == 0x1A) {
        goto block_358;
    }
    if ((s32) temp_r0_20 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_20 >= 0x19) {
        goto block_357;
    }
    goto block_356;
block_354:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_355:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_356:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_357:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_358:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_359:
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
    M2C_FIELD(arg0, u32 *, 0x34) = 0x12U;
    return;
block_360:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_21 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_21 >= 0xA) {
        goto block_365;
    }
    if ((s32) temp_r0_21 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_21 >= 1) {
        goto block_370;
    }
    if ((s32) temp_r0_21 >= 0) {
        goto block_369;
    }
    return;
block_365:
    if ((s32) temp_r0_21 == 0x1A) {
        goto block_373;
    }
    if ((s32) temp_r0_21 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_21 >= 0x19) {
        goto block_372;
    }
    goto block_371;
block_369:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_370:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_371:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_372:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_373:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 18:
    if (CARDSetStatusAsync(M2C_FIELD(arg0, s32 *, 0x6C), M2C_FIELD(arg0, s32 *, 0x8C), arg0 + 0x9C, 0) == -1) {
        goto block_488;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 0x13U;
    return;
case 19:
    temp_r3_6 = fn_8014FA7C(M2C_FIELD(arg0, s32 *, 0x6C), (s32) &jumptable_80262360);
    if (temp_r3_6 == -4) {
        goto block_404;
    }
    if (temp_r3_6 >= -4) {
        goto block_384;
    }
    if (temp_r3_6 == -0xA) {
        goto block_433;
    }
    if (temp_r3_6 >= -0xA) {
        goto block_382;
    }
    if (temp_r3_6 == -0x80) {
        goto block_433;
    }
    goto block_433;
block_382:
    if (temp_r3_6 >= -5) {
        goto block_418;
    }
    goto block_433;
block_384:
    if (temp_r3_6 == -1) {
        goto block_488;
    }
    if (temp_r3_6 >= -1) {
        goto block_388;
    }
    if (temp_r3_6 >= -2) {
        goto block_433;
    }
    goto block_390;
block_388:
    if (temp_r3_6 >= 1) {
        goto block_433;
    }
    goto block_432;
block_390:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_22 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_22 >= 0xA) {
        goto block_395;
    }
    if ((s32) temp_r0_22 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_22 >= 1) {
        goto block_400;
    }
    if ((s32) temp_r0_22 >= 0) {
        goto block_399;
    }
    return;
block_395:
    if ((s32) temp_r0_22 == 0x1A) {
        goto block_403;
    }
    if ((s32) temp_r0_22 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_22 >= 0x19) {
        goto block_402;
    }
    goto block_401;
block_399:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_400:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_401:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_402:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_403:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_404:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_23 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_23 >= 0xA) {
        goto block_409;
    }
    if ((s32) temp_r0_23 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_23 >= 1) {
        goto block_414;
    }
    if ((s32) temp_r0_23 >= 0) {
        goto block_413;
    }
    return;
block_409:
    if ((s32) temp_r0_23 == 0x1A) {
        goto block_417;
    }
    if ((s32) temp_r0_23 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_23 >= 0x19) {
        goto block_416;
    }
    goto block_415;
block_413:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_414:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_415:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_416:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_417:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_418:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_24 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_24 >= 0xA) {
        goto block_423;
    }
    if ((s32) temp_r0_24 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_24 >= 1) {
        goto block_428;
    }
    if ((s32) temp_r0_24 >= 0) {
        goto block_427;
    }
    return;
block_423:
    if ((s32) temp_r0_24 == 0x1A) {
        goto block_431;
    }
    if ((s32) temp_r0_24 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_24 >= 0x19) {
        goto block_430;
    }
    goto block_429;
block_427:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_428:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_429:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_430:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_431:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_432:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 2);
    return;
block_433:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_25 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_25 >= 0xA) {
        goto block_438;
    }
    if ((s32) temp_r0_25 == 1) {
        goto block_488;
    }
    if ((s32) temp_r0_25 >= 1) {
        goto block_443;
    }
    if ((s32) temp_r0_25 >= 0) {
        goto block_442;
    }
    return;
block_438:
    if ((s32) temp_r0_25 == 0x1A) {
        goto block_446;
    }
    if ((s32) temp_r0_25 >= 0x1A) {
        goto block_488;
    }
    if ((s32) temp_r0_25 >= 0x19) {
        goto block_445;
    }
    goto block_444;
block_442:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_443:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_444:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_445:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_446:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 25:
    temp_r3_7 = CARDClose(arg0 + 0x88);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
        goto block_457;
    }
    if (temp_r3_7 == -2) {
        goto block_457;
    }
    if (temp_r3_7 >= -2) {
        goto block_454;
    }
    if (temp_r3_7 == -0x80) {
        goto block_457;
    }
    if (temp_r3_7 < -0x80) {
        goto block_457;
    }
    if (temp_r3_7 >= -3) {
        goto block_456;
    }
    goto block_457;
block_454:
    if (temp_r3_7 == 0) {
        goto block_456;
    }
    goto block_457;
block_456:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
block_457:
    if (temp_r3_7 == -1) {
        goto block_488;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
case 26:
    temp_r3_8 = fn_801531A4((u32) M2C_FIELD(arg0, s32 *, 0x6C));
    if (temp_r3_8 == -2) {
        goto block_469;
    }
    if (temp_r3_8 >= -2) {
        goto block_465;
    }
    if (temp_r3_8 == -0x80) {
        goto block_469;
    }
    if (temp_r3_8 < -0x80) {
        goto block_469;
    }
    if (temp_r3_8 >= -3) {
        goto block_468;
    }
    goto block_469;
block_465:
    if (temp_r3_8 == 0) {
        goto block_468;
    }
    if (temp_r3_8 >= 0) {
        goto block_469;
    }
    return;
block_468:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_469:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 1:
case 4:
case 5:
case 6:
case 7:
case 14:
case 15:
case 20:
case 21:
case 22:
case 23:
case 24:
block_470:
    if (!(M2C_FIELD(arg0, s32 *, 0x10C) & 2)) {
        goto block_487;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0xA;
    temp_r0_26 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_26 >= 0xA) {
        goto block_476;
    }
    if ((s32) temp_r0_26 == 1) {
        goto block_485;
    }
    if ((s32) temp_r0_26 >= 1) {
        goto block_481;
    }
    if ((s32) temp_r0_26 >= 0) {
        goto block_480;
    }
    goto block_485;
block_476:
    if ((s32) temp_r0_26 == 0x1A) {
        goto block_484;
    }
    if ((s32) temp_r0_26 >= 0x1A) {
        goto block_485;
    }
    if ((s32) temp_r0_26 >= 0x19) {
        goto block_483;
    }
    goto block_482;
block_480:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_485;
block_481:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_485;
block_482:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    goto block_485;
block_483:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_485;
block_484:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
block_485:
    M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x110) != lbl_8038A92C) {
        goto block_488;
    }
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
    return;
block_487:
    M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_488:
    return;
}