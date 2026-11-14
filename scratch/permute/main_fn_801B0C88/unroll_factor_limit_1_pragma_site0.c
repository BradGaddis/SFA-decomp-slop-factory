#pragma ppc_unroll_factor_limit 1
#include "types.h"


u32 fn_801B0C88(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s32 temp_r0;
    s32 temp_r7;
    s32 temp_r9;
    s32 var_r0_16;
    s32 var_r10_3;
    s32 var_r11;
    s32 var_r12;
    s32 var_r6;
    s32 var_r7;
    s32 var_r7_10;
    s32 var_r7_11;
    s32 var_r7_12;
    s32 var_r7_13;
    s32 var_r7_14;
    s32 var_r7_15;
    s32 var_r7_16;
    s32 var_r7_17;
    s32 var_r7_18;
    s32 var_r7_19;
    s32 var_r7_20;
    s32 var_r7_21;
    s32 var_r7_22;
    s32 var_r7_23;
    s32 var_r7_2;
    s32 var_r7_3;
    s32 var_r7_4;
    s32 var_r7_5;
    s32 var_r7_6;
    s32 var_r7_7;
    s32 var_r7_8;
    s32 var_r7_9;
    u32 *var_r9;
    u32 temp_r0_2;
    u32 var_r0;
    u32 var_r0_10;
    u32 var_r0_11;
    u32 var_r0_12;
    u32 var_r0_13;
    u32 var_r0_14;
    u32 var_r0_15;
    u32 var_r0_17;
    u32 var_r0_18;
    u32 var_r0_19;
    u32 var_r0_20;
    u32 var_r0_21;
    u32 var_r0_2;
    u32 var_r0_3;
    u32 var_r0_4;
    u32 var_r0_5;
    u32 var_r0_6;
    u32 var_r0_7;
    u32 var_r0_8;
    u32 var_r0_9;
    u32 var_r10;
    u32 var_r10_2;
    u32 var_r10_4;
    u32 var_r11_2;
    u32 var_r11_3;
    u32 var_r11_4;
    u32 var_r11_5;
    u32 var_r11_6;
    u32 var_r12_2;
    u32 var_r12_3;
    u32 var_r12_4;
    u32 var_r30;
    u32 var_r30_2;
    u32 var_r31;
    u32 var_r8;

    temp_r0 = arg1 + 3;
    temp_r9 = temp_r0 & 0xFFFFFFFC;
  var_r8 = M2C_FIELD(temp_r9, u32 *, 4);
   temp_r7 = (temp_r0 - temp_r9) * 8;
    var_r9 = (unsigned int *) (temp_r9 + 8);
    temp_r0_2 = M2C_FIELD(temp_r9, s32 *, 0) << temp_r7;
    if (temp_r7 < 0x18) {
        goto block_5;
    }
    var_r7 = temp_r7 - 0x18;
    if (var_r7 == 0) {
        goto block_3;
    }
    var_r10 = (u32) (temp_r0_2 | (var_r8 >> (8 - var_r7))) >> 0x18U;
    var_r0 = var_r8 << var_r7;
    goto block_4;
block_3:
    var_r10 = temp_r0_2 >> 0x18U;
    var_r0 = var_r8;
block_4:
    var_r8 = M2C_FIELD(temp_r9, u32 *, 8);
    var_r9 += 4;
    goto block_6;
block_5:
    var_r10 = temp_r0_2 >> 0x18U;
    var_r0 = temp_r0_2 << 8;
    var_r7 = temp_r7 + 8;
block_6:
    M2C_FIELD(arg0, u32 *, 0xB8) = var_r10;
    if ((s32) var_r10 < 0xE0) {
        goto block_9;
    }
    if ((s32) var_r10 > 0xEF) {
        goto block_9;
    }
    var_r12 = var_r10 - 0xE0;
    var_r11 = 1;
    goto block_19;
block_9:
    if ((s32) var_r10 < 0xC0) {
        goto block_12;
    }
    if ((s32) var_r10 > 0xDF) {
        goto block_12;
    }
    var_r12 = var_r10 - 0xC0;
    var_r11 = 0;
    goto block_19;
block_12:
    if ((s32) var_r10 != 0xBD) {
        goto block_14;
    }
    var_r11 = 2;
    var_r12 = 1;
    goto block_19;
block_14:
    if ((s32) var_r10 != 0xBF) {
        goto block_16;
    }
    var_r11 = 2;
    var_r12 = 2;
    goto block_19;
block_16:
    if ((s32) var_r10 != 0xBE) {
        goto block_18;
    }
    var_r11 = 3;
    var_r12 = 0;
    goto block_19;
block_18:
    var_r11 = 4;
    var_r12 = 0;
block_19:
    M2C_FIELD(arg0, s32 *, 0xBC) = var_r11;
    M2C_FIELD(arg0, s32 *, 0xC0) = var_r12;
    if ((s32) arg3 != 2) {
        goto block_27;
    }
    if (var_r7 < 0x10) {
        goto block_25;
    }
    var_r7 -= 0x10;
    if (var_r7 == 0) {
        goto block_23;
    }
    M2C_FIELD(arg0, u32 *, 0xC4) = (u32) ((u32) (var_r0 | (var_r8 >> (0x10 - var_r7))) >> 0x10U);
    var_r0_2 = var_r8 << var_r7;
    goto block_24;
block_23:
    var_r0_2 = var_r8;
    M2C_FIELD(arg0, u32 *, 0xC4) = (u32) (var_r0 >> 0x10U);
block_24:
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_26;
block_25:
    var_r0_2 = var_r0 << 0x10;
    M2C_FIELD(arg0, u32 *, 0xC4) = (u32) (var_r0 >> 0x10U);
    var_r7 += 0x10;
block_26:
    var_r6 = 6;
    goto block_31;
block_27:
    if (var_r7 == 0) {
        goto block_29;
    }
    var_r0_2 = var_r8 << var_r7;
    M2C_FIELD(arg0, u32 *, 0xC4) = (u32) (var_r0 | (var_r8 >> (0x20 - var_r7)));
    goto block_30;
block_29:
    M2C_FIELD(arg0, u32 *, 0xC4) = var_r0;
    var_r0_2 = var_r8;
block_30:
    var_r8 = *var_r9;
    var_r6 = 8;
    var_r9 += 4;
block_31:
    if ((s32) var_r10 == 0xBF) {
        goto block_33;
    }
    if ((s32) var_r10 != 0xBE) {
        goto loop_34;
    }
block_33:
    M2C_FIELD(arg2, M2C_UNK *, 0) = var_r6;
    M2C_FIELD(arg0, u32 *, 0xCC) = (u32) M2C_FIELD(arg0, u32 *, 0xC4);
    return arg0;
loop_34:
    var_r11_2 = var_r0_2 >> 0x18U;
    if (var_r7 <= 0x18) {
        goto block_36;
    }
    var_r11_2 |= var_r8 >> (0x38 - var_r7);
block_36:
    if (var_r11_2 != 0xFF) {
        goto block_40;
    }
    var_r7 += 8;
    if (var_r7 < 0x20) {
        goto block_39;
    }
    var_r7 -= 0x20;
    var_r0_2 = var_r8 << var_r7;
    var_r8 = *var_r9;
    var_r9 += 4;
    goto loop_34;
block_39:
    var_r0_2 <<= 8;
    goto loop_34;
block_40:
    var_r11_3 = var_r0_2 >> 0x1EU;
    if (var_r7 <= 0x1E) {
        goto block_42;
    }
    var_r11_3 |= var_r8 >> (0x3E - var_r7);
block_42:
    if (var_r11_3 != 1) {
        goto block_58;
    }
    var_r7_2 = var_r7 + 2;
    if (var_r7_2 < 0x20) {
        goto block_45;
    }
    var_r7_2 -= 0x20;
    var_r0_3 = var_r8 << var_r7_2;
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_46;
block_45:
    var_r0_3 = var_r0_2 * 4;
block_46:
    if (var_r7_2 != 0x1F) {
        goto block_48;
    }
    var_r0_4 = var_r8;
    var_r8 = *var_r9;
    var_r7_3 = 0;
    var_r9 += 4;
    goto block_49;
block_48:
    var_r0_4 = var_r0_3 * 2;
    var_r7_3 = var_r7_2 + 1;
block_49:
    if (var_r7_3 < 0x13) {
        goto block_54;
    }
    var_r7 = var_r7_3 - 0x13;
    if (var_r7 == 0) {
        goto block_52;
    }
    var_r10_2 = (u32) (var_r0_4 | (var_r8 >> (0xD - var_r7))) >> 0x13U;
    var_r0_2 = var_r8 << var_r7;
    goto block_53;
block_52:
    var_r10_2 = var_r0_4 >> 0x13U;
    var_r0_2 = var_r8;
block_53:
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_55;
block_54:
    var_r10_2 = var_r0_4 >> 0x13U;
    var_r0_2 = var_r0_4 << 0xD;
    var_r7 = var_r7_3 + 0xD;
block_55:
    var_r10_3 = var_r10_2 << 7;
    if ((s32) (var_r0_3 >> 0x1FU) == 0) {
        goto block_57;
    }
    var_r10_3 *= 8;
block_57:
    M2C_FIELD(arg0, s32 *, 0xC8) = var_r10_3;
block_58:
    var_r11_4 = var_r0_2 >> 0x1CU;
    if (var_r7 <= 0x1C) {
        goto block_60;
    }
    var_r11_4 |= var_r8 >> (0x3C - var_r7);
block_60:
    if (var_r11_4 != 2) {
        goto block_91;
    }
    var_r7_4 = var_r7 + 4;
    if (var_r7_4 < 0x20) {
        goto block_63;
    }
    var_r7_4 -= 0x20;
    var_r0_5 = var_r8 << var_r7_4;
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_64;
block_63:
    var_r0_5 = var_r0_2 * 0x10;
block_64:
    if (var_r7_4 < 0x1D) {
        goto block_69;
    }
    var_r7_5 = var_r7_4 - 0x1D;
    if (var_r7_5 == 0) {
        goto block_67;
    }
    var_r12_2 = (u32) (var_r0_5 | (var_r8 >> (3 - var_r7_5))) >> 0x1DU;
    var_r0_6 = var_r8 << var_r7_5;
    goto block_68;
block_67:
    var_r12_2 = var_r0_5 >> 0x1DU;
    var_r0_6 = var_r8;
block_68:
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_70;
block_69:
    var_r12_2 = var_r0_5 >> 0x1DU;
    var_r0_6 = var_r0_5 * 8;
    var_r7_5 = var_r7_4 + 3;
block_70:
    var_r7_6 = var_r7_5 + 1;
    if (var_r7_6 < 0x20) {
        goto block_72;
    }
    var_r7_6 -= 0x20;
    var_r0_7 = var_r8 << var_r7_6;
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_73;
block_72:
    var_r0_7 = var_r0_6 * 2;
block_73:
    if (var_r7_6 < 0x11) {
        goto block_78;
    }
    var_r7_7 = var_r7_6 - 0x11;
    if (var_r7_7 == 0) {
        goto block_76;
    }
    var_r30 = (u32) (var_r0_7 | (var_r8 >> (0xF - var_r7_7))) >> 0x11U;
    var_r0_8 = var_r8 << var_r7_7;
    goto block_77;
block_76:
    var_r30 = var_r0_7 >> 0x11U;
    var_r0_8 = var_r8;
block_77:
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_79;
block_78:
    var_r30 = var_r0_7 >> 0x11U;
    var_r0_8 = var_r0_7 << 0xF;
    var_r7_7 = var_r7_6 + 0xF;
block_79:
    var_r7_8 = var_r7_7 + 1;
    if (var_r7_8 < 0x20) {
        goto block_81;
    }
    var_r7_8 -= 0x20;
    var_r0_9 = var_r8 << var_r7_8;
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_82;
block_81:
    var_r0_9 = var_r0_8 * 2;
block_82:
    if (var_r7_8 < 0x11) {
        goto block_87;
    }
    var_r7_9 = var_r7_8 - 0x11;
    if (var_r7_9 == 0) {
        goto block_85;
    }
    var_r11_5 = (u32) (var_r0_9 | (var_r8 >> (0xF - var_r7_9))) >> 0x11U;
    goto block_86;
block_85:
    var_r11_5 = var_r0_9 >> 0x11U;
block_86:
    var_r9 += 4;
    goto block_88;
block_87:
    var_r11_5 = var_r0_9 >> 0x11U;
    var_r7_9 = var_r7_8 + 0xF;
block_88:
    var_r7_10 = var_r7_9 + 1;
    if (var_r7_10 < 0x20) {
        goto block_90;
    }
    var_r7_10 -= 0x20;
    var_r9 += 4;
block_90:
    M2C_FIELD(arg0, s32 *, 0xAC) = (s32) (var_r11_5 | ((var_r12_2 << 0x1E) | (var_r30 << 0xF)));
    if (M2C_FIELD(arg0, s32 *, 0xAC)) M2C_FIELD(arg0, s32 *, 0xA8) = (s32) ((0 & ~0x3FFFFFFF) | (var_r12_2 >> 2U) | ((0 & ~0x7FFF) | (var_r30 >> 0x11U)));
    M2C_FIELD(arg0, s32 *, 0xB4) = -1;
    if (M2C_FIELD(arg0, s32 *, 0xB4)) M2C_FIELD(arg0, s32 *, 0xB0) = -1;
    goto block_155;
block_91:
    if (var_r11_4 != 3) {
        goto block_152;
    }
    var_r7_11 = var_r7 + 4;
    if (var_r7_11 < 0x20) {
        goto block_94;
    }
    var_r7_11 -= 0x20;
    var_r0_10 = var_r8 << var_r7_11;
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_95;
block_94:
    var_r0_10 = var_r0_2 * 0x10;
block_95:
    if (var_r7_11 < 0x1D) {
        goto block_100;
    }
    var_r7_12 = var_r7_11 - 0x1D;
    if (var_r7_12 == 0) {
        goto block_98;
    }
    var_r31 = (u32) (var_r0_10 | (var_r8 >> (3 - var_r7_12))) >> 0x1DU;
    var_r0_11 = var_r8 << var_r7_12;
    goto block_99;
block_98:
    var_r31 = var_r0_10 >> 0x1DU;
    var_r0_11 = var_r8;
block_99:
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_101;
block_100:
    var_r31 = var_r0_10 >> 0x1DU;
    var_r0_11 = var_r0_10 * 8;
    var_r7_12 = var_r7_11 + 3;
block_101:
    var_r7_13 = var_r7_12 + 1;
    if (var_r7_13 < 0x20) {
        goto block_103;
    }
    var_r7_13 -= 0x20;
    var_r0_12 = var_r8 << var_r7_13;
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_104;
block_103:
    var_r0_12 = var_r0_11 * 2;
block_104:
    if (var_r7_13 < 0x11) {
        goto block_109;
    }
    var_r7_14 = var_r7_13 - 0x11;
    if (var_r7_14 == 0) {
        goto block_107;
    }
    var_r30_2 = (u32) (var_r0_12 | (var_r8 >> (0xF - var_r7_14))) >> 0x11U;
    var_r0_13 = var_r8 << var_r7_14;
    goto block_108;
block_107:
    var_r30_2 = var_r0_12 >> 0x11U;
    var_r0_13 = var_r8;
block_108:
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_110;
block_109:
    var_r30_2 = var_r0_12 >> 0x11U;
    var_r0_13 = var_r0_12 << 0xF;
    var_r7_14 = var_r7_13 + 0xF;
block_110:
    var_r7_15 = var_r7_14 + 1;
    if (var_r7_15 < 0x20) {
        goto block_112;
    }
    var_r7_15 -= 0x20;
    var_r0_14 = var_r8 << var_r7_15;
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_113;
block_112:
    var_r0_14 = var_r0_13 * 2;
block_113:
    if (var_r7_15 < 0x11) {
        goto block_118;
    }
    var_r7_16 = var_r7_15 - 0x11;
    if (var_r7_16 == 0) {
        goto block_116;
    }
    var_r12_3 = (u32) (var_r0_14 | (var_r8 >> (0xF - var_r7_16))) >> 0x11U;
    var_r0_15 = var_r8 << var_r7_16;
    goto block_117;
block_116:
    var_r12_3 = var_r0_14 >> 0x11U;
    var_r0_15 = var_r8;
block_117:
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_119;
block_118:
    var_r12_3 = var_r0_14 >> 0x11U;
    var_r0_15 = var_r0_14 << 0xF;
    var_r7_16 = var_r7_15 + 0xF;
block_119:
    var_r7_17 = var_r7_16 + 1;
    if (var_r7_17 < 0x20) {
        goto block_121;
    }
    var_r7_17 -= 0x20;
    var_r0_16 = var_r8 << var_r7_17;
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_122;
block_121:
    var_r0_16 = var_r0_15 * 2;
block_122:
    var_r7_18 = var_r7_17 + 4;
    M2C_FIELD(arg0, s32 *, 0xAC) = (s32) (var_r12_3 | ((var_r31 << 0x1E) | (var_r30_2 << 0xF)));
    M2C_FIELD(arg0, s32 *, 0xA8) = (s32) ((0 & ~0x3FFFFFFF) | (var_r31 >> 2U) | ((0 & ~0x7FFF) | (var_r30_2 >> 0x11U)));
    if (var_r7_18 < 0x20) {
        goto block_124;
    }
    var_r7_18 -= 0x20;
    var_r0_17 = var_r8 << var_r7_18;
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_125;
block_124:
    var_r0_17 = var_r0_16 * 0x10;
block_125:
    if (var_r7_18 < 0x1D) {
        goto block_130;
    }
    var_r7_19 = var_r7_18 - 0x1D;
    if (var_r7_19 == 0) {
        goto block_128;
    }
    var_r11_6 = (u32) (var_r0_17 | (var_r8 >> (3 - var_r7_19))) >> 0x1DU;
    var_r0_18 = var_r8 << var_r7_19;
    goto block_129;
block_128:
    var_r11_6 = var_r0_17 >> 0x1DU;
    var_r0_18 = var_r8;
block_129:
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_131;
block_130:
    var_r11_6 = var_r0_17 >> 0x1DU;
    var_r0_18 = var_r0_17 * 8;
    var_r7_19 = var_r7_18 + 3;
block_131:
    var_r7_20 = var_r7_19 + 1;
    if (var_r7_20 < 0x20) {
        goto block_133;
    }
    var_r7_20 -= 0x20;
    var_r0_19 = var_r8 << var_r7_20;
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_134;
block_133:
    var_r0_19 = var_r0_18 * 2;
block_134:
    if (var_r7_20 < 0x11) {
        goto block_139;
    }
    var_r7_21 = var_r7_20 - 0x11;
    if (var_r7_21 == 0) {
        goto block_137;
    }
    var_r12_4 = (u32) (var_r0_19 | (var_r8 >> (0xF - var_r7_21))) >> 0x11U;
    var_r0_20 = var_r8 << var_r7_21;
    goto block_138;
block_137:
    var_r12_4 = var_r0_19 >> 0x11U;
    var_r0_20 = var_r8;
block_138:
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_140;
block_139:
    var_r12_4 = var_r0_19 >> 0x11U;
    var_r0_20 = var_r0_19 << 0xF;
    var_r7_21 = var_r7_20 + 0xF;
block_140:
    var_r7_22 = var_r7_21 + 1;
    if (var_r7_22 < 0x20) {
        goto block_142;
    }
    var_r7_22 -= 0x20;
    var_r0_21 = var_r8 << var_r7_22;
    var_r8 = *var_r9;
    var_r9 += 4;
    goto block_143;
block_142:
    var_r0_21 = var_r0_20 * 2;
block_143:
    if (var_r7_22 < 0x11) {
        goto block_148;
    }
    var_r7_23 = var_r7_22 - 0x11;
    if (var_r7_23 == 0) {
        goto block_146;
    }
    var_r10_4 = (u32) (var_r0_21 | (var_r8 >> (0xF - var_r7_23))) >> 0x11U;
    goto block_147;
block_146:
    var_r10_4 = var_r0_21 >> 0x11U;
block_147:
    var_r9 += 4;
    goto block_149;
block_148:
    var_r10_4 = var_r0_21 >> 0x11U;
    var_r7_23 = var_r7_22 + 0xF;
block_149:
    var_r7_10 = var_r7_23 + 1;
    if (var_r7_10 < 0x20) {
        goto block_151;
    }
    var_r7_10 -= 0x20;
    var_r9 += 4;
block_151:
    M2C_FIELD(arg0, s32 *, 0xB4) = (s32) (var_r10_4 | ((var_r11_6 << 0x1E) | (var_r12_4 << 0xF)));
    M2C_FIELD(arg0, s32 *, 0xB0) = (s32) ((0 & ~0x3FFFFFFF) | (var_r11_6 >> 2U) | ((0 & ~0x7FFF) | (var_r12_4 >> 0x11U)));
    goto block_155;
block_152:
    var_r7_10 = var_r7 + 8;
    if (var_r7_10 < 0x20) {
        goto block_154;
    }
    var_r7_10 -= 0x20;
    var_r9 += 4;
block_154:
    M2C_FIELD(arg0, s32 *, 0xAC) = -1;
    M2C_FIELD(arg0, s32 *, 0xA8) = -1;
    M2C_FIELD(arg0, s32 *, 0xB4) = -1;
    M2C_FIELD(arg0, s32 *, 0xB0) = -1;
block_155:
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) (((var_r9 + ((s32) (var_r7_10 + 7) >> 3)) - 8) - arg1);
    M2C_FIELD(arg0, u8 ***, 0xCC) = (unsigned char **) ((u32) ((M2C_FIELD(arg0, u32 *, 0xC4) + var_r6) - M2C_FIELD(arg2, M2C_UNK *, 0)));
    return arg0;
}
