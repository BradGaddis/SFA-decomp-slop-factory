#include "types.h"








#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK CARDClose(M2C_UNK);

extern "C" M2C_UNK memcmp(void *, void *, M2C_UNK);

extern "C" M2C_UNK CARDCheckAsync(M2C_UNK, M2C_UNK);

extern "C" M2C_UNK CARDMountAsync(M2C_UNK, void *, M2C_UNK, M2C_UNK);

extern "C" M2C_UNK CARDProbeEx(M2C_UNK, M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8012CB64(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8012CDF8(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8012D110(M2C_UNK);
extern "C" M2C_UNK fn_801531A4(M2C_UNK);
extern "C" M2C_UNK fn_80153EA8(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801551DC(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" M2C_UNK lbl_80385774;
extern "C" s32 lbl_8038B708;
extern "C" volatile s32 lbl_8038B70C;

extern "C" void fn_80129420(u32 arg0) {
    s32 spC;
    s32 sp8;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_9;
    u32 temp_r0_8;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    if (temp_r0 > 0x1AU) {
        goto block_206;
    }
    switch (temp_r0) {  /* jump table: jumptable_80262288 */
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
    if (CARDMountAsync(M2C_FIELD(arg0, s32 *, 0x6C),(void *)(M2C_FIELD(arg0, void **, 0x108)),0,0) == -1) {
        goto block_207;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 3U;
    return;
case 3:
    fn_8012CDF8(arg0, 6U);
    return;
case 6:
    if (CARDCheckAsync(M2C_FIELD(arg0, s32 *, 0x6C), 0) == -1) {
        goto block_207;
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
        goto block_207;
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
        goto block_207;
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
        goto block_207;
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
    M2C_FIELD(arg0, s32 *, 0x74) = 6;
    temp_r0_3 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_3 >= 0xA) {
        goto block_48;
    }
    if ((s32) temp_r0_3 == 1) {
        goto block_207;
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
        goto block_207;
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
        goto block_207;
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
        goto block_207;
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
        goto block_207;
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
        goto block_207;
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
    *((s32 *) &sp8) = lbl_8038B708;
    *((s32 *) &spC) = lbl_8038B70C;
    /* add `extern f32 fn_801551DC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_3 = fn_801551DC((u32) M2C_FIELD(arg0, s32 *, 0x6C), (u32) &sp8);
    if (temp_r3_3 == -2) {
        goto block_125;
    }
    if (temp_r3_3 >= -2) {
        goto block_92;
    }
    if (temp_r3_3 == -0x80) {
        goto block_125;
    }
    if (temp_r3_3 < -0x80) {
        goto block_125;
    }
    if (temp_r3_3 >= -3) {
        goto block_95;
    }
    goto block_125;
block_92:
    if (temp_r3_3 == 0) {
        goto block_109;
    }
    if (temp_r3_3 >= 0) {
        goto block_125;
    }
    return;
block_95:
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_6 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_6 >= 0xA) {
        goto block_100;
    }
    if ((s32) temp_r0_6 == 1) {
        goto block_207;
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
        goto block_207;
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
    if (memcmp((void *)(&lbl_80385774),(void *)(&sp8),8) == 0) {
        goto block_124;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 0x21;
    temp_r0_7 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_7 >= 0xA) {
        goto block_115;
    }
    if ((s32) temp_r0_7 == 1) {
        goto block_207;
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
        goto block_207;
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
block_124:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_125:
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_8 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_8 >= 0xA) {
        goto block_130;
    }
    if ((s32) temp_r0_8 == 1) {
        goto block_207;
    }
    if ((s32) temp_r0_8 >= 1) {
        goto block_135;
    }
    if ((s32) temp_r0_8 >= 0) {
        goto block_134;
    }
    return;
block_130:
    if ((s32) temp_r0_8 == 0x1A) {
        goto block_138;
    }
    if ((s32) temp_r0_8 >= 0x1A) {
        goto block_207;
    }
    if ((s32) temp_r0_8 >= 0x19) {
        goto block_137;
    }
    goto block_136;
block_134:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_135:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_136:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_137:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_138:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 25:
    temp_r3_4 = CARDClose(arg0 + 0x88);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
        goto block_178;
    }
    if (temp_r3_4 == -2) {
        goto block_164;
    }
    if (temp_r3_4 >= -2) {
        goto block_146;
    }
    if (temp_r3_4 == -0x80) {
        goto block_164;
    }
    if (temp_r3_4 < -0x80) {
        goto block_164;
    }
    if (temp_r3_4 >= -3) {
        goto block_149;
    }
    goto block_164;
block_146:
    if (temp_r3_4 == 0) {
        goto block_163;
    }
    if (temp_r3_4 >= 0) {
        goto block_164;
    }
    goto block_178;
block_149:
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_9 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_9 >= 0xA) {
        goto block_154;
    }
    if ((s32) temp_r0_9 == 1) {
        goto block_178;
    }
    if ((s32) temp_r0_9 >= 1) {
        goto block_159;
    }
    if ((s32) temp_r0_9 >= 0) {
        goto block_158;
    }
    goto block_178;
block_154:
    if ((s32) temp_r0_9 == 0x1A) {
        goto block_162;
    }
    if ((s32) temp_r0_9 >= 0x1A) {
        goto block_178;
    }
    if ((s32) temp_r0_9 >= 0x19) {
        goto block_161;
    }
    goto block_160;
block_158:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_178;
block_159:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_178;
block_160:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    goto block_178;
block_161:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_178;
block_162:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_178;
block_163:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_178;
block_164:
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_10 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_10 >= 0xA) {
        goto block_169;
    }
    if ((s32) temp_r0_10 == 1) {
        goto block_178;
    }
    if ((s32) temp_r0_10 >= 1) {
        goto block_174;
    }
    if ((s32) temp_r0_10 >= 0) {
        goto block_173;
    }
    goto block_178;
block_169:
    if ((s32) temp_r0_10 == 0x1A) {
        goto block_177;
    }
    if ((s32) temp_r0_10 >= 0x1A) {
        goto block_178;
    }
    if ((s32) temp_r0_10 >= 0x19) {
        goto block_176;
    }
    goto block_175;
block_173:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_178;
block_174:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_178;
block_175:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    goto block_178;
block_176:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_178;
block_177:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
block_178:
    if (temp_r3_4 == -1) {
        goto block_207;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
case 26:
    temp_r3_5 = fn_801531A4((u32) M2C_FIELD(arg0, s32 *, 0x6C));
    if (temp_r3_5 == -2) {
        goto block_190;
    }
    if (temp_r3_5 >= -2) {
        goto block_186;
    }
    if (temp_r3_5 == -0x80) {
        goto block_190;
    }
    if (temp_r3_5 < -0x80) {
        goto block_190;
    }
    if (temp_r3_5 >= -3) {
        goto block_189;
    }
    goto block_190;
block_186:
    if (temp_r3_5 == 0) {
        goto block_189;
    }
    if (temp_r3_5 >= 0) {
        goto block_190;
    }
    return;
block_189:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_190:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) != 0) {
        goto block_205;
    }
    M2C_FIELD(arg0, s32 *, 0x74) = 1;
    temp_r0_11 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_11 >= 0xA) {
        goto block_196;
    }
    if ((s32) temp_r0_11 == 1) {
        goto block_205;
    }
    if ((s32) temp_r0_11 >= 1) {
        goto block_201;
    }
    if ((s32) temp_r0_11 >= 0) {
        goto block_200;
    }
    goto block_205;
block_196:
    if ((s32) temp_r0_11 == 0x1A) {
        goto block_204;
    }
    if ((s32) temp_r0_11 >= 0x1A) {
        goto block_205;
    }
    if ((s32) temp_r0_11 >= 0x19) {
        goto block_203;
    }
    goto block_202;
block_200:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    goto block_205;
block_201:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_205;
block_202:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    goto block_205;
block_203:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    goto block_205;
block_204:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
block_205:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
case 4:
case 5:
case 8:
case 10:
case 11:
case 13:
case 14:
case 15:
case 16:
case 17:
case 18:
case 19:
case 20:
case 21:
case 22:
case 23:
case 24:
block_206:
    M2C_FIELD(arg0, M2C_UNK (*)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_207:
    return;
    }
}
