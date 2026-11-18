#include "types.h"
extern u32 jumptable_802623CC[27];
extern f64 lbl_80215BE4;
extern f64 lbl_802B2900[16];
extern u32 lbl_80385774[3];
extern u32 lbl_80385B08;
extern u32 lbl_80386470;
extern u32 lbl_8038A92C;

extern M2C_UNK memcpy();                   /* extern */

void fn_8012BC34(u32 arg0) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 __attribute__((aligned(16))) temp_r3_4;
    s32 __attribute__((aligned(16))) temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_12;
    u32 temp_r0_13;
    u32 temp_r0_14;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r0_9;
    u32 temp_r4;
    u32 var_r28;
    u32 var_r29;
    u32 var_r3;
    u8 *var_r30;
    u8 *var_r31;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    if (temp_r0 > 0x1AU) {
        goto block_268;
    }
    switch (jumptable_802623CC[temp_r0]) {  /* unable to parse jump table */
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
    return;
case 2:
    if (CARDMountAsync(M2C_FIELD(arg0, s32 *, 0x6C), M2C_FIELD(arg0, u8 **, 0x108), 0, 0) == -1) {
        goto block_286;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 3U;
    return;
case 3:
    fn_8012CDF8(arg0, 6U);
    return;
case 6:
    if (CARDCheckAsync(M2C_FIELD(arg0, s32 *, 0x6C), 0) == -1) {
        goto block_286;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 7U;
    return;
case 7:
    fn_8012CB64((s32) arg0, 9);
    return;
case 9:
    temp_r3_2 = fn_80153EA8((u32) M2C_FIELD(arg0, s32 *, 0x6C), arg0 + 0x38, arg0 + 0x88);
    if (temp_r3_2 == -5) {
        goto block_72;
    }
    if (temp_r3_2 >= -5) {
        goto block_22;
    }
    if (temp_r3_2 == -0xA) {
        goto block_72;
    }
    if (temp_r3_2 >= -0xA) {
        goto block_20;
    }
    if (temp_r3_2 == -0x80) {
        goto block_72;
    }
    goto block_72;
block_20:
    if (temp_r3_2 >= -6) {
        goto block_57;
    }
    goto block_72;
block_22:
    if (temp_r3_2 == -1) {
        goto block_286;
    }
    if (temp_r3_2 >= -1) {
        goto block_27;
    }
    if (temp_r3_2 == -3) {
        goto block_29;
    }
    if (temp_r3_2 >= -3) {
        goto block_72;
    }
    goto block_43;
block_27:
    if (temp_r3_2 >= 1) {
        goto block_72;
    }
    goto block_71;
block_29:
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_2 >= 0xA) {
        goto block_34;
    }
    if ((s32) temp_r0_2 == 1) {
        goto block_286;
    }
    if ((s32) temp_r0_2 >= 1) {
        goto block_39;
    }
    if ((s32) temp_r0_2 >= 0) {
        goto block_38;
    }
    return;
block_34:
    if ((s32) temp_r0_2 == 0x1A) {
        goto block_42;
    }
    if ((s32) temp_r0_2 >= 0x1A) {
        goto block_286;
    }
    if ((s32) temp_r0_2 >= 0x19) {
        goto block_41;
    }
    goto block_40;
block_38:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_39:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_40:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_41:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_42:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_43:
    M2C_FIELD(arg0, s32 *, 0x74) = 7;
    temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_3 >= 0xA) {
        goto block_48;
    }
    if ((s32) temp_r0_3 == 1) {
        goto block_286;
    }
    if ((s32) temp_r0_3 >= 1) {
        goto block_53;
    }
    if ((s32) temp_r0_3 >= 0) {
        goto block_52;
    }
    return;
block_48:
    if ((s32) temp_r0_3 == 0x1A) {
        goto block_56;
    }
    if ((s32) temp_r0_3 >= 0x1A) {
        goto block_286;
    }
    if ((s32) temp_r0_3 >= 0x19) {
        goto block_55;
    }
    goto block_54;
block_52:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_53:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_54:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_55:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_56:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_57:
    M2C_FIELD(arg0, s32 *, 0x74) = 5;
    temp_r0_4 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_4 >= 0xA) {
        goto block_62;
    }
    if ((s32) temp_r0_4 == 1) {
        goto block_286;
    }
    if ((s32) temp_r0_4 >= 1) {
        goto block_67;
    }
    if ((s32) temp_r0_4 >= 0) {
        goto block_66;
    }
    return;
block_62:
    if ((s32) temp_r0_4 == 0x1A) {
        goto block_70;
    }
    if ((s32) temp_r0_4 >= 0x1A) {
        goto block_286;
    }
    if ((s32) temp_r0_4 >= 0x19) {
        goto block_69;
    }
    goto block_68;
block_66:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_67:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_68:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_69:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_70:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_71:
    M2C_FIELD(arg0, u32 *, 0x34) = 0xCU;
    return;
block_72:
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_5 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_5 >= 0xA) {
        goto block_77;
    }
    if ((s32) temp_r0_5 == 1) {
        goto block_286;
    }
    if ((s32) temp_r0_5 >= 1) {
        goto block_82;
    }
    if ((s32) temp_r0_5 >= 0) {
        goto block_81;
    }
    return;
block_77:
    if ((s32) temp_r0_5 == 0x1A) {
        goto block_85;
    }
    if ((s32) temp_r0_5 >= 0x1A) {
        goto block_286;
    }
    if ((s32) temp_r0_5 >= 0x19) {
        goto block_84;
    }
    goto block_83;
block_81:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_82:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_83:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_84:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_85:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 12:
    /* add `extern f32 fn_801551DC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_3 = fn_801551DC((u32) M2C_FIELD(arg0, s32 *, 0x6C), (u32) lbl_80385774);
    if (temp_r3_3 == -2) {
        goto block_110;
    }
    if (temp_r3_3 >= -2) {
        goto block_92;
    }
    if (temp_r3_3 == -0x80) {
        goto block_110;
    }
    if (temp_r3_3 < -0x80) {
        goto block_110;
    }
    if (temp_r3_3 >= -3) {
        goto block_95;
    }
    goto block_110;
block_92:
    if (temp_r3_3 == 0) {
        goto block_109;
    }
    if (temp_r3_3 >= 0) {
        goto block_110;
    }
    return;
block_95:
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_6 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_6 >= 0xA) {
        goto block_100;
    }
    if ((s32) temp_r0_6 == 1) {
        goto block_286;
    }
    if ((s32) temp_r0_6 >= 1) {
        goto block_105;
    }
    if ((s32) temp_r0_6 >= 0) {
        goto block_104;
    }
    return;
block_100:
    if ((s32) temp_r0_6 == 0x1A) {
        goto block_108;
    }
    if ((s32) temp_r0_6 >= 0x1A) {
        goto block_286;
    }
    if ((s32) temp_r0_6 >= 0x19) {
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
    M2C_FIELD(arg0, u32 *, 0x34) = 0xDU;
    return;
block_110:
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_7 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_7 >= 0xA) {
        goto block_115;
    }
    if ((s32) temp_r0_7 == 1) {
        goto block_286;
    }
    if ((s32) temp_r0_7 >= 1) {
        goto block_120;
    }
    if ((s32) temp_r0_7 >= 0) {
        goto block_119;
    }
    return;
block_115:
    if ((s32) temp_r0_7 == 0x1A) {
        goto block_123;
    }
    if ((s32) temp_r0_7 >= 0x1A) {
        goto block_286;
    }
    if ((s32) temp_r0_7 >= 0x19) {
        goto block_122;
    }
    goto block_121;
block_119:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_120:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_121:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_122:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_123:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 13:
    fn_8012C7F4((s32) arg0, 0x14);
    return;
case 20:
    fn_80154658(arg0 + 0x88, M2C_FIELD(arg0, u32 *, 0x58), M2C_FIELD(arg0, u32 *, 0x5C), 0U, 0U);
    M2C_FIELD(arg0, s32 *, 0x74) = 0xF;
    M2C_FIELD(arg0, M2C_UNK (*)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    M2C_FIELD(arg0, u32 *, 0x34) = 0x15U;
    return;
case 21:
    temp_r3_4 = fn_8014FA7C(M2C_FIELD(arg0, s32 *, 0x6C));
    if (temp_r3_4 == -0xA) {
        goto block_186;
    }
    if (temp_r3_4 >= -0xA) {
        goto block_134;
    }
    if (temp_r3_4 == -0xE) {
        goto block_171;
    }
    if (temp_r3_4 >= -0xE) {
        goto block_132;
    }
    if (temp_r3_4 == -0x80) {
        goto block_186;
    }
    goto block_186;
block_132:
    if (temp_r3_4 >= -0xB) {
        goto block_171;
    }
    goto block_186;
block_134:
    if (temp_r3_4 == -2) {
        goto block_186;
    }
    if (temp_r3_4 >= -2) {
        goto block_139;
    }
    if (temp_r3_4 == -4) {
        goto block_157;
    }
    if (temp_r3_4 >= -4) {
        goto block_142;
    }
    goto block_186;
block_139:
    if (temp_r3_4 == 0) {
        goto block_185;
    }
    if (temp_r3_4 >= 0) {
        goto block_186;
    }
    goto block_156;
block_142:
    M2C_FIELD(arg0, s32 *, 0x74) = 0x11;
    temp_r0_8 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_8 >= 0xA) {
        goto block_147;
    }
    if ((s32) temp_r0_8 == 1) {
        goto block_286;
    }
    if ((s32) temp_r0_8 >= 1) {
        goto block_152;
    }
    if ((s32) temp_r0_8 >= 0) {
        goto block_151;
    }
    return;
block_147:
    if ((s32) temp_r0_8 == 0x1A) {
        goto block_155;
    }
    if ((s32) temp_r0_8 >= 0x1A) {
        goto block_286;
    }
    if ((s32) temp_r0_8 >= 0x19) {
        goto block_154;
    }
    goto block_153;
block_151:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_152:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_153:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_154:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_155:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_156:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xF;
    M2C_FIELD(arg0, M2C_UNK (*)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    return;
block_157:
    M2C_FIELD(arg0, s32 *, 0x74) = 7;
    temp_r0_9 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_9 >= 0xA) {
        goto block_162;
    }
    if ((s32) temp_r0_9 == 1) {
        goto block_286;
    }
    if ((s32) temp_r0_9 >= 1) {
        goto block_167;
    }
    if ((s32) temp_r0_9 >= 0) {
        goto block_166;
    }
    return;
block_162:
    if ((s32) temp_r0_9 == 0x1A) {
        goto block_170;
    }
    if ((s32) temp_r0_9 >= 0x1A) {
        goto block_286;
    }
    if ((s32) temp_r0_9 >= 0x19) {
        goto block_169;
    }
    goto block_168;
block_166:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_167:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_168:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_169:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_170:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_171:
    M2C_FIELD(arg0, s32 *, 0x74) = 0x11;
    temp_r0_10 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_10 >= 0xA) {
        goto block_176;
    }
    if ((s32) temp_r0_10 == 1) {
        goto block_286;
    }
    if ((s32) temp_r0_10 >= 1) {
        goto block_181;
    }
    if ((s32) temp_r0_10 >= 0) {
        goto block_180;
    }
    return;
block_176:
    if ((s32) temp_r0_10 == 0x1A) {
        goto block_184;
    }
    if ((s32) temp_r0_10 >= 0x1A) {
        goto block_286;
    }
    if ((s32) temp_r0_10 >= 0x19) {
        goto block_183;
    }
    goto block_182;
block_180:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_181:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_182:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_183:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_184:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_185:
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
    M2C_FIELD(arg0, u32 *, 0x34) = 0x16U;
    return;
block_186:
    M2C_FIELD(arg0, s32 *, 0x74) = 0x11;
    temp_r0_11 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_11 >= 0xA) {
        goto block_191;
    }
    if ((s32) temp_r0_11 == 1) {
        goto block_286;
    }
    if ((s32) temp_r0_11 >= 1) {
        goto block_196;
    }
    if ((s32) temp_r0_11 >= 0) {
        goto block_195;
    }
    return;
block_191:
    if ((s32) temp_r0_11 == 0x1A) {
        goto block_199;
    }
    if ((s32) temp_r0_11 >= 0x1A) {
        goto block_286;
    }
    if ((s32) temp_r0_11 >= 0x19) {
        goto block_198;
    }
    goto block_197;
block_195:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_196:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_197:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_198:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_199:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 22:
    temp_r4 = M2C_FIELD(arg0, u32 *, 0x58);
    temp_r3_5 = M2C_FIELD(arg0, s32 *, 0x64) + 0x2027;
    var_r31 = (unsigned char *)(temp_r4 + 0x2000);
    var_r29 = M2C_FIELD(temp_r4, u32 *, 0x200C);
    var_r28 = *(var_r31 + (((temp_r3_5 / 8192) << 0xD) + 0xC));
    if (var_r29 != 0U) {
        goto block_203;
    }
    if ((u32) (var_r28 + 0x10000) != 0xFFFF) {
        goto block_203;
    }
    var_r29 = 2U;
    var_r28 = 1U;
block_203:
    if (var_r29 < var_r28) {
        goto block_205;
    }
    var_r30 = var_r31 + ((temp_r3_5 / 8192) << 0xD);
    goto block_206;
block_205:
    var_r30 = var_r31;
    var_r31 += (temp_r3_5 / 8192) << 0xD;
block_206:
    lbl_80386470 = M2C_FIELD(var_r31, u32 *, 0xC);
    if (memcmp(var_r31 + 4, &lbl_80215BE4, 8) == 0) {
        goto block_208;
    }
    var_r3 = 0;
    goto block_209;
block_208:
    var_r3 = fn_8001EBF4(M2C_FIELD(var_r31, s32 *, 0x10) + 0x10);
block_209:
    if (var_r3 != (u32) M2C_FIELD(var_r31, u32 *, 0)) {
        goto block_211;
    }
    if (memcmp(var_r31 + 4, &lbl_80215BE4, 8) == 0) {
        goto block_230;
    }
block_211:
    lbl_80386470 = M2C_FIELD(var_r30, u32 *, 0xC);
    if (memcmp(var_r30 + 4, &lbl_80215BE4, 8) != 0) {
        goto block_216;
    }
    if (fn_8001EBF4(M2C_FIELD(var_r30, s32 *, 0x10) + 0x10) != (u32) M2C_FIELD(var_r30, u32 *, 0)) {
        goto block_216;
    }
    if (var_r29 != 0U) {
        goto block_215;
    }
    if (var_r28 == 0U) {
        goto block_216;
    }
block_215:
    memcpy(M2C_FIELD(arg0, s32 *, 0x60), var_r30 + 0x14, M2C_FIELD(var_r30, s32 *, 0x10));
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    if (M2C_FIELD(arg0, u32 *, 0x34)) M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 2);
    return;
block_216:
    M2C_FIELD(arg0, s32 *, 0x74) = 0x12;
    temp_r0_12 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_12 >= 0xA) {
        goto block_221;
    }
    if ((s32) temp_r0_12 == 1) {
        goto block_286;
    }
    if ((s32) temp_r0_12 >= 1) {
        goto block_226;
    }
    if ((s32) temp_r0_12 >= 0) {
        goto block_225;
    }
    return;
block_221:
    if ((s32) temp_r0_12 == 0x1A) {
        goto block_229;
    }
    if ((s32) temp_r0_12 >= 0x1A) {
        goto block_286;
    }
    if ((s32) temp_r0_12 >= 0x19) {
        goto block_228;
    }
    goto block_227;
block_225:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_226:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_227:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_228:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_229:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_230:
    memcpy(M2C_FIELD(arg0, s32 *, 0x60), var_r31 + 0x14, M2C_FIELD(var_r31, s32 *, 0x10));
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    if (M2C_FIELD(arg0, u32 *, 0x34)) M2C_FIELD(arg0, s32 *, 0x10C) = (s32) (M2C_FIELD(arg0, s32 *, 0x10C) | 2);
    return;
case 25:
    temp_r3_6 = CARDClose(arg0 + 0x88);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
        goto block_255;
    }
    if (temp_r3_6 == -2) {
        goto block_255;
    }
    if (temp_r3_6 >= -2) {
        goto block_238;
    }
    if (temp_r3_6 == -0x80) {
        goto block_255;
    }
    if (temp_r3_6 < -0x80) {
        goto block_255;
    }
    if (temp_r3_6 >= -3) {
        goto block_240;
    }
    goto block_255;
block_238:
    if (temp_r3_6 == 0) {
        goto block_254;
    }
    goto block_255;
block_240:
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_13 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_13 >= 0xA) {
        goto block_245;
    }
    if ((s32) temp_r0_13 == 1) {
        goto block_255;
    }
    if ((s32) temp_r0_13 >= 1) {
        goto block_250;
    }
    if ((s32) temp_r0_13 >= 0) {
        goto block_249;
    }
    goto block_255;
block_245:
    if ((s32) temp_r0_13 == 0x1A) {
        goto block_253;
    }
    if ((s32) temp_r0_13 >= 0x1A) {
        goto block_255;
    }
    if ((s32) temp_r0_13 >= 0x19) {
        goto block_252;
    }
    goto block_251;
block_249:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_255;
block_250:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_255;
block_251:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    goto block_255;
block_252:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_255;
block_253:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_255;
block_254:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
block_255:
    if (temp_r3_6 == -1) {
        goto block_286;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
case 26:
    temp_r3_7 = fn_801531A4((u32) M2C_FIELD(arg0, s32 *, 0x6C));
    if (temp_r3_7 == -2) {
        goto block_267;
    }
    if (temp_r3_7 >= -2) {
        goto block_263;
    }
    if (temp_r3_7 == -0x80) {
        goto block_267;
    }
    if (temp_r3_7 < -0x80) {
        goto block_267;
    }
    if (temp_r3_7 >= -3) {
        goto block_266;
    }
    goto block_267;
block_263:
    if (temp_r3_7 == 0) {
        goto block_266;
    }
    if (temp_r3_7 >= 0) {
        goto block_267;
    }
    return;
block_266:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_267:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 4:
case 5:
case 8:
case 10:
case 11:
case 14:
case 15:
case 16:
case 17:
case 18:
case 19:
case 23:
case 24:
block_268:
    if (!(M2C_FIELD(arg0, s32 *, 0x10C) & 2)) {
        goto block_285;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0x10;
    temp_r0_14 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_14 >= 0xA) {
        goto block_274;
    }
    if ((s32) temp_r0_14 == 1) {
        goto block_283;
    }
    if ((s32) temp_r0_14 >= 1) {
        goto block_279;
    }
    if ((s32) temp_r0_14 >= 0) {
        goto block_278;
    }
    goto block_283;
block_274:
    if ((s32) temp_r0_14 == 0x1A) {
        goto block_282;
    }
    if ((s32) temp_r0_14 >= 0x1A) {
        goto block_283;
    }
    if ((s32) temp_r0_14 >= 0x19) {
        goto block_281;
    }
    goto block_280;
block_278:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_283;
block_279:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_283;
block_280:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    goto block_283;
block_281:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_283;
block_282:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
block_283:
    M2C_FIELD(arg0, M2C_UNK (*)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) - (*( f32 *)(u8 *)&(lbl_80385B08)));
    if (!(M2C_FIELD(arg0, f32 *, 0x110) <= (*( f32 *)(u8 *)&(lbl_8038A92C)))) {
        goto block_286;
    }
    fn_8003CFD0((u32) lbl_802B2900, arg0);
    return;
block_285:
    M2C_FIELD(arg0, M2C_UNK (*)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    fn_8003CFD0((u32) lbl_802B2900, arg0);
block_286:
    return;
    }
}
