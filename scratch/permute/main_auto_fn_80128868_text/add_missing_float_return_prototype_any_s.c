#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80386470;
extern const f32 lbl_8038A92C;

void fn_80128868(u32 arg0) {
extern u8 jumptable_8026221C[];
    s32 temp_r3;
    s32 __attribute__((aligned(16))) temp_r3_2;
    s32 __attribute__((aligned(16))) temp_r3_3;
    s32 __attribute__((aligned(16))) temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r6;
    u32 temp_r0;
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
        goto block_175;
    }
    switch (temp_r0) {  /* jump table: jumptable_8026221C */
case 1:
    M2C_FIELD(arg0, s32 *, 0x6C) = 1;
    temp_r3 = CARDProbeEx(M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x78, arg0 + 0x7C);
    if (temp_r3 == -1) {
        goto block_4;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 0U;
block_4:
    if (temp_r3 == 0) {
        goto block_6;
    }
    return;
block_6:
    M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 1);
    return;
case 0:
    fn_8012D110((s32) arg0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0) {
        goto block_193;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    return;
case 2:
    if (CARDMountAsync(M2C_FIELD(arg0, s32 *, 0x6C), M2C_FIELD(arg0, void **, 0x108), 0, 0) == -1) {
        goto block_193;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 3U;
    return;
case 3:
    fn_8012CDF8(arg0, 6U);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0) {
        goto block_193;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    return;
case 6:
    if (CARDCheckAsync(M2C_FIELD(arg0, s32 *, 0x6C), 0) == -1) {
        goto block_193;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 7U;
    return;
case 7:
    fn_8012CB64((s32) arg0, 9);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 0) {
        goto block_193;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    return;
case 9:
    temp_r3_2 = fn_80153EA8((u32) M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x38, arg0 + 0x88);
    if (temp_r3_2 == -5) {
        goto block_61;
    }
    if (temp_r3_2 >= -5) {
        goto block_25;
    }
    if (temp_r3_2 == -0xA) {
        goto block_61;
    }
    if (temp_r3_2 >= -0xA) {
        goto block_23;
    }
    if (temp_r3_2 == -0x80) {
        goto block_61;
    }
    goto block_61;
block_23:
    if (temp_r3_2 >= -6) {
        goto block_32;
    }
    goto block_61;
block_25:
    if (temp_r3_2 == -1) {
        goto block_193;
    }
    if (temp_r3_2 >= -1) {
        goto block_30;
    }
    if (temp_r3_2 == -3) {
        goto block_32;
    }
    if (temp_r3_2 >= -3) {
        goto block_61;
    }
    goto block_46;
block_30:
    if (temp_r3_2 >= 1) {
        goto block_61;
    }
    goto block_60;
block_32:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_2 >= 0xA) {
        goto block_37;
    }
    if ((s32) temp_r0_2 == 1) {
        goto block_193;
    }
    if ((s32) temp_r0_2 >= 1) {
        goto block_42;
    }
    if ((s32) temp_r0_2 >= 0) {
        goto block_41;
    }
    return;
block_37:
    if ((s32) temp_r0_2 == 0x1A) {
        goto block_45;
    }
    if ((s32) temp_r0_2 >= 0x1A) {
        goto block_193;
    }
    if ((s32) temp_r0_2 >= 0x19) {
        goto block_44;
    }
    goto block_43;
block_41:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_42:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_43:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_44:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_45:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_46:
    M2C_FIELD(arg0, s32 *, 0x74) = 6;
    temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_3 >= 0xA) {
        goto block_51;
    }
    if ((s32) temp_r0_3 == 1) {
        goto block_193;
    }
    if ((s32) temp_r0_3 >= 1) {
        goto block_56;
    }
    if ((s32) temp_r0_3 >= 0) {
        goto block_55;
    }
    return;
block_51:
    if ((s32) temp_r0_3 == 0x1A) {
        goto block_59;
    }
    if ((s32) temp_r0_3 >= 0x1A) {
        goto block_193;
    }
    if ((s32) temp_r0_3 >= 0x19) {
        goto block_58;
    }
    goto block_57;
block_55:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_56:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_57:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_58:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_59:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_60:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x10U;
    return;
block_61:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_4 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_4 >= 0xA) {
        goto block_66;
    }
    if ((s32) temp_r0_4 == 1) {
        goto block_193;
    }
    if ((s32) temp_r0_4 >= 1) {
        goto block_71;
    }
    if ((s32) temp_r0_4 >= 0) {
        goto block_70;
    }
    return;
block_66:
    if ((s32) temp_r0_4 == 0x1A) {
        goto block_74;
    }
    if ((s32) temp_r0_4 >= 0x1A) {
        goto block_193;
    }
    if ((s32) temp_r0_4 >= 0x19) {
        goto block_73;
    }
    goto block_72;
block_70:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_71:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_72:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_73:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_74:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 16:
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x64) + 0x2027;
    CARDWriteAsync(arg0 + 0x88, M2C_FIELD(arg0, s32 *, 0x58) + 0x2000, (temp_r6 / 8192) << 0xD, ((lbl_80386470 & 1) * ((temp_r6 / 8192) << 0xD)) + 0x2000, 0);
    M2C_FIELD(arg0, s32 *, 0x74) = 9;
    M2C_FIELD(arg0, M2C_UNK (*)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    M2C_FIELD(arg0, u32 *, 0x34) = 0x11U;
    return;
case 17:
    fn_80129128(arg0, 0xEU);
    return;
case 14:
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
    CARDWriteAsync(arg0 + 0x88, M2C_FIELD(arg0, s32 *, 0x58), 0x2000, 0, 0);
    M2C_FIELD(arg0, s32 *, 0x74) = 9;
    M2C_FIELD(arg0, M2C_UNK (*)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    M2C_FIELD(arg0, u32 *, 0x34) = 0xFU;
    return;
case 15:
    fn_80129128(arg0, 0x12U);
    return;
case 18:
    if (CARDSetStatusAsync(M2C_FIELD(arg0, s32 *, 0x6C), M2C_FIELD(arg0, s32 *, 0x8C), arg0 + 0x9C, 0) == -1) {
        goto block_193;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 0x13U;
    return;
case 19:
    /* add `extern f32 fn_8014FA7C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_3 = fn_8014FA7C(M2C_FIELD(arg0, s32 *, 0x6C), (s32) &jumptable_8026221C);
    if (temp_r3_3 == -4) {
        goto block_109;
    }
    if (temp_r3_3 >= -4) {
        goto block_89;
    }
    if (temp_r3_3 == -0xA) {
        goto block_138;
    }
    if (temp_r3_3 >= -0xA) {
        goto block_87;
    }
    if (temp_r3_3 == -0x80) {
        goto block_138;
    }
    goto block_138;
block_87:
    if (temp_r3_3 >= -5) {
        goto block_123;
    }
    goto block_138;
block_89:
    if (temp_r3_3 == -1) {
        goto block_193;
    }
    if (temp_r3_3 >= -1) {
        goto block_93;
    }
    if (temp_r3_3 >= -2) {
        goto block_138;
    }
    goto block_95;
block_93:
    if (temp_r3_3 >= 1) {
        goto block_138;
    }
    goto block_137;
block_95:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_5 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_5 >= 0xA) {
        goto block_100;
    }
    if ((s32) temp_r0_5 == 1) {
        goto block_193;
    }
    if ((s32) temp_r0_5 >= 1) {
        goto block_105;
    }
    if ((s32) temp_r0_5 >= 0) {
        goto block_104;
    }
    return;
block_100:
    if ((s32) temp_r0_5 == 0x1A) {
        goto block_108;
    }
    if ((s32) temp_r0_5 >= 0x1A) {
        goto block_193;
    }
    if ((s32) temp_r0_5 >= 0x19) {
        goto block_107;
    }
    goto block_106;
block_104:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_105:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_106:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_107:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_108:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_109:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_6 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_6 >= 0xA) {
        goto block_114;
    }
    if ((s32) temp_r0_6 == 1) {
        goto block_193;
    }
    if ((s32) temp_r0_6 >= 1) {
        goto block_119;
    }
    if ((s32) temp_r0_6 >= 0) {
        goto block_118;
    }
    return;
block_114:
    if ((s32) temp_r0_6 == 0x1A) {
        goto block_122;
    }
    if ((s32) temp_r0_6 >= 0x1A) {
        goto block_193;
    }
    if ((s32) temp_r0_6 >= 0x19) {
        goto block_121;
    }
    goto block_120;
block_118:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_119:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_120:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_121:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_122:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_123:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_7 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_7 >= 0xA) {
        goto block_128;
    }
    if ((s32) temp_r0_7 == 1) {
        goto block_193;
    }
    if ((s32) temp_r0_7 >= 1) {
        goto block_133;
    }
    if ((s32) temp_r0_7 >= 0) {
        goto block_132;
    }
    return;
block_128:
    if ((s32) temp_r0_7 == 0x1A) {
        goto block_136;
    }
    if ((s32) temp_r0_7 >= 0x1A) {
        goto block_193;
    }
    if ((s32) temp_r0_7 >= 0x19) {
        goto block_135;
    }
    goto block_134;
block_132:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_133:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_134:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_135:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_136:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_137:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 2);
    return;
block_138:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_8 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_8 >= 0xA) {
        goto block_143;
    }
    if ((s32) temp_r0_8 == 1) {
        goto block_193;
    }
    if ((s32) temp_r0_8 >= 1) {
        goto block_148;
    }
    if ((s32) temp_r0_8 >= 0) {
        goto block_147;
    }
    return;
block_143:
    if ((s32) temp_r0_8 == 0x1A) {
        goto block_151;
    }
    if ((s32) temp_r0_8 >= 0x1A) {
        goto block_193;
    }
    if ((s32) temp_r0_8 >= 0x19) {
        goto block_150;
    }
    goto block_149;
block_147:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_148:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_149:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_150:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_151:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 25:
    temp_r3_4 = CARDClose(arg0 + 0x88);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
        goto block_162;
    }
    if (temp_r3_4 == -2) {
        goto block_162;
    }
    if (temp_r3_4 >= -2) {
        goto block_159;
    }
    if (temp_r3_4 == -0x80) {
        goto block_162;
    }
    if (temp_r3_4 < -0x80) {
        goto block_162;
    }
    if (temp_r3_4 >= -3) {
        goto block_161;
    }
    goto block_162;
block_159:
    if (temp_r3_4 == 0) {
        goto block_161;
    }
    goto block_162;
block_161:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
block_162:
    if (temp_r3_4 == -1) {
        goto block_193;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
case 26:
    temp_r3_5 = fn_801531A4((u32) M2C_FIELD(arg0, s32 *, 0x6C));
    if (temp_r3_5 == -2) {
        goto block_174;
    }
    if (temp_r3_5 >= -2) {
        goto block_170;
    }
    if (temp_r3_5 == -0x80) {
        goto block_174;
    }
    if (temp_r3_5 < -0x80) {
        goto block_174;
    }
    if (temp_r3_5 >= -3) {
        goto block_173;
    }
    goto block_174;
block_170:
    if (temp_r3_5 == 0) {
        goto block_173;
    }
    if (temp_r3_5 >= 0) {
        goto block_174;
    }
    return;
block_173:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_174:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 4:
case 5:
case 8:
case 10:
case 11:
case 12:
case 13:
case 20:
case 21:
case 22:
case 23:
case 24:
block_175:
    if (!(M2C_FIELD(arg0, s32 *, 0x10C) & 2)) {
        goto block_192;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0xA;
    temp_r0_9 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_9 >= 0xA) {
        goto block_181;
    }
    if ((s32) temp_r0_9 == 1) {
        goto block_190;
    }
    if ((s32) temp_r0_9 >= 1) {
        goto block_186;
    }
    if ((s32) temp_r0_9 >= 0) {
        goto block_185;
    }
    goto block_190;
block_181:
    if ((s32) temp_r0_9 == 0x1A) {
        goto block_189;
    }
    if ((s32) temp_r0_9 >= 0x1A) {
        goto block_190;
    }
    if ((s32) temp_r0_9 >= 0x19) {
        goto block_188;
    }
    goto block_187;
block_185:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_190;
block_186:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_190;
block_187:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    goto block_190;
block_188:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_190;
block_189:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
block_190:
    M2C_FIELD(arg0, M2C_UNK (*)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    0;
    if (M2C_FIELD(arg0, f32 *, 0x110) != lbl_8038A92C) {
        goto block_193;
    }
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
    return;
block_192:
    M2C_FIELD(arg0, M2C_UNK (*)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_193:
    return;
    }
}
