#include "types.h"

extern M2C_UNK @stringBase0_8021CB18;
__declspec(section ".data") extern M2C_UNK lbl_80298858;
extern const f64 lbl_8038B108;

u32 float2str_801F7F10(u8 *arg0, void *arg1, u32 arg2, u32 arg3, f32 farg0) {
    u8 sp11;
    u8 sp10;
    s16 spE;
    u8 spC;
    s16 spA;
    s8 sp8;
    s16 var_r6;
    s32 temp_r0_3;
    s32 temp_r0_6;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 var_ctr_2;
    s32 var_r3;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r4_2;
    s32 var_r6_2;
    s32 var_r7;
    s32 var_r7_2;
    s8 var_r8;
    u32 temp_r0_10;
    u32 temp_r0_7;
    u32 temp_r0_9;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_5;
    u32 var_ctr_6;
    u32 var_r28_2;
    u32 var_r3_5;
    u32 var_r3_6;
    u8 *var_r4;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 temp_r0;
    u8 temp_r0_11;
    u8 temp_r0_12;
    u8 temp_r0_13;
    u8 temp_r0_2;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_8;
    u8 var_r3_2;
    void *var_r28;
    u8 *var_r30;
    u8 *var_r30_2;

    if ((s32) M2C_FIELD(arg1, s32 *, 0xC) <= 0x1FD) {
        goto block_2;
    }
    return 0U;
block_2:
    sp8 = 0;
    spA = 0x20;
    fn_801F3ACC((u32) &sp8, (u32) &spC, arg2, arg3);
    var_r5 = &(&sp11)[sp10];
    goto loop_4;
block_3:
    sp10 -= 1;
    spE += 1;
loop_4:
    if (sp10 <= 1U) {
        goto block_6;
    }
    temp_r0 = M2C_FIELD(var_r5, u8 *, -1);
    var_r5 -= 1;
    if ((s32) temp_r0 == 0x30) {
        goto block_3;
    }
block_6:
    if ((s32) sp11 == 0x49) {
        goto block_13;
    }
    if ((s32) sp11 >= 0x49) {
        goto block_10;
    }
    if ((s32) sp11 == 0x30) {
        goto block_12;
    }
    goto block_29;
block_10:
    if ((s32) sp11 == 0x4E) {
        goto block_21;
    }
    goto block_29;
block_12:
    spE = 0;
    goto block_29;
block_13:
    if (!(farg0 < (f32) lbl_8038B108)) {
        goto block_17;
    }
    var_r28 = arg0 - 5;
    if (!(*((u8 *)&lbl_80298858 + M2C_FIELD(arg1, u8 *, 5)) & 0x80)) {
        goto block_16;
    }
    fn_801FA8E4((u32) var_r28, (u32) (&@stringBase0_8021CB18 + 1), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
    goto block_20;
block_16:
    fn_801FA8E4((u32) var_r28, (u32) (&@stringBase0_8021CB18 + 6), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
    goto block_20;
block_17:
    var_r28 = arg0 - 4;
    if (!(*((u8 *)&lbl_80298858 + M2C_FIELD(arg1, u8 *, 5)) & 0x80)) {
        goto block_19;
    }
    fn_801FA8E4((u32) var_r28, (u32) (&@stringBase0_8021CB18 + 0xB), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
    goto block_20;
block_19:
    fn_801FA8E4((u32) var_r28, (u32) (&@stringBase0_8021CB18 + 0xF), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
block_20:
    return (u32) var_r28;
block_21:
    if ((s8) spC == 0) {
        goto block_25;
    }
    var_r28_2 = arg0 - 5;
    if (!(*((u8 *)&lbl_80298858 + M2C_FIELD(arg1, u8 *, 5)) & 0x80)) {
        goto block_24;
    }
    fn_801FA8E4(var_r28_2, (u32) (&@stringBase0_8021CB18 + 0x13), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
    goto block_28;
block_24:
    fn_801FA8E4(var_r28_2, (u32) (&@stringBase0_8021CB18 + 0x18), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
    goto block_28;
block_25:
    var_r28_2 = arg0 - 4;
    if (!(*((u8 *)&lbl_80298858 + M2C_FIELD(arg1, u8 *, 5)) & 0x80)) {
        goto block_27;
    }
    fn_801FA8E4(var_r28_2, (u32) (&@stringBase0_8021CB18 + 0x1D), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
    goto block_28;
block_27:
    fn_801FA8E4(var_r28_2, (u32) (&@stringBase0_8021CB18 + 0x21), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */));
block_28:
    return var_r28_2;
block_29:
    var_r30 = arg0 - 1;
    temp_r0_2 = M2C_FIELD(arg1, u8 *, 5);
    spE = (sp10 + spE) - 1;
    M2C_FIELD(arg0, s8 *, -1) = 0;
    if ((s32) temp_r0_2 == 0x65) {
        goto block_54;
    }
    if ((s32) temp_r0_2 >= 0x65) {
        goto block_37;
    }
    if ((s32) temp_r0_2 == 0x46) {
        goto block_80;
    }
    if ((s32) temp_r0_2 >= 0x46) {
        goto block_35;
    }
    if ((s32) temp_r0_2 >= 0x45) {
        goto block_54;
    }
    goto block_126;
block_35:
    if ((s32) temp_r0_2 >= 0x48) {
        goto block_126;
    }
    goto block_40;
block_37:
    if ((s32) temp_r0_2 == 0x67) {
        goto block_40;
    }
    if ((s32) temp_r0_2 >= 0x67) {
        goto block_126;
    }
    goto block_80;
block_40:
    temp_r4 = M2C_FIELD(arg1, s32 *, 0xC);
    if ((s32) sp10 <= temp_r4) {
        goto block_42;
    }
    fn_801F862C((u32) &spC, (u32) temp_r4);
block_42:
    if (spE < -4) {
        goto block_44;
    }
    temp_r3 = M2C_FIELD(arg1, s32 *, 0xC);
    if (spE < temp_r3) {
        goto block_50;
    }
block_44:
    if ((u8) M2C_FIELD(arg1, u8 *, 3) == 0) {
        goto block_46;
    }
    M2C_FIELD(arg1, s32 *, 0xC) = (s32) (M2C_FIELD(arg1, s32 *, 0xC) - 1);
    goto block_47;
block_46:
    M2C_FIELD(arg1, s32 *, 0xC) = (s32) (sp10 - 1);
block_47:
    if ((u8) M2C_FIELD(arg1, u8 *, 5) != 0x67) {
        goto block_49;
    }
    M2C_FIELD(arg1, u8 *, 5) = 0x65U;
    goto block_54;
block_49:
    M2C_FIELD(arg1, u8 *, 5) = 0x45U;
    goto block_54;
block_50:
    if ((u8) M2C_FIELD(arg1, u8 *, 3) == 0) {
        goto block_52;
    }
    M2C_FIELD(arg1, s32 *, 0xC) = (s32) (temp_r3 - (spE + 1));
    goto block_80;
block_52:
    temp_r0_3 = sp10 - (spE + 1);
    M2C_FIELD(arg1, s32 *, 0xC) = temp_r0_3;
    if (temp_r0_3 >= 0) {
        goto block_80;
    }
    M2C_FIELD(arg1, s32 *, 0xC) = 0;
    goto block_80;
block_54:
    temp_r4_2 = M2C_FIELD(arg1, s32 *, 0xC) + 1;
    if ((s32) sp10 <= temp_r4_2) {
        goto block_56;
    }
    fn_801F862C((u32) &spC, (u32) temp_r4_2);
block_56:
    var_r6 = spE;
    var_r8 = 0x2B;
    if (var_r6 >= 0) {
        goto block_58;
    }
    var_r6 = -var_r6;
    var_r8 = 0x2D;
block_58:
    var_r7 = 0;
    goto loop_60;
block_59:
    var_r7 += 1;
    temp_r4_3 = var_r6 % 10;
    var_r6 = (s16) (var_r6 / 10);
    M2C_FIELD(var_r30, s8 *, -1) = (s8) (temp_r4_3 + 0x30);
    var_r30 -= 1;
loop_60:
    if (var_r6 != 0) {
        goto block_59;
    }
    if (var_r7 < 2) {
        goto block_59;
    }
    M2C_FIELD(var_r30, s8 *, -1) = var_r8;
    temp_r3_2 = M2C_FIELD(arg1, s32 *, 0xC);
    var_r30_2 = var_r30 - 2;
    M2C_FIELD(var_r30, u8 *, -2) = (u8) M2C_FIELD(arg1, u8 *, 5);
    if ((s32) (temp_r3_2 + (arg0 - var_r30_2)) <= 0x1FD) {
        goto block_64;
    }
    return 0U;
block_64:
    if ((s32) sp10 >= (s32) (temp_r3_2 + 1)) {
        goto block_68;
    }
    var_r3 = (temp_r3_2 + 2) - sp10;
    goto loop_67;
block_66:
    var_r30_2 -= 1;
    M2C_FIELD(var_r30_2, s8 *, -1) = 0x30;
loop_67:
    var_r3 -= 1;
    if (var_r3 != 0) {
        goto block_66;
    }
block_68:
    var_r3_2 = sp10;
    var_r4 = &(&sp11)[var_r3_2];
    goto loop_70;
block_69:
    temp_r0_4 = M2C_FIELD(var_r4, u8 *, -1);
    var_r4 -= 1;
    var_r30_2 -= 1;
    M2C_FIELD(var_r30_2, u8 *, -1) = temp_r0_4;
loop_70:
    var_r3_2 -= 1;
    if (var_r3_2 != 0) {
        goto block_69;
    }
    if ((s32) M2C_FIELD(arg1, s32 *, 0xC) != 0) {
        goto block_73;
    }
    if ((u8) M2C_FIELD(arg1, u8 *, 3) == 0) {
        goto block_74;
    }
block_73:
    var_r30_2 -= 1;
    M2C_FIELD(var_r30_2, u8 *, -1) = 0x2EU;
block_74:
    var_r30 = var_r30_2 - 1;
    M2C_FIELD(var_r30_2, u8 *, -1) = sp11;
    if ((s8) spC == 0) {
        goto block_76;
    }
    var_r30 -= 1;
    M2C_FIELD(var_r30, s8 *, -1) = 0x2D;
    goto block_126;
block_76:
    temp_r0_5 = M2C_FIELD(arg1, u8 *, 1);
    if (temp_r0_5 != 1) {
        goto block_78;
    }
    var_r30 -= 1;
    M2C_FIELD(var_r30, s8 *, -1) = 0x2B;
    goto block_126;
block_78:
    if (temp_r0_5 != 2) {
        goto block_126;
    }
    var_r30 -= 1;
    M2C_FIELD(var_r30, s8 *, -1) = 0x20;
    goto block_126;
block_80:
    var_r7_2 = (sp10 - spE) - 1;
    if (var_r7_2 >= 0) {
        goto block_82;
    }
    var_r7_2 = 0;
block_82:
    temp_r0_6 = M2C_FIELD(arg1, s32 *, 0xC);
    if (var_r7_2 <= temp_r0_6) {
        goto block_85;
    }
    fn_801F862C((u32) &spC, sp10 - (var_r7_2 - temp_r0_6));
    var_r7_2 = (sp10 - spE) - 1;
    if (var_r7_2 >= 0) {
        goto block_85;
    }
    var_r7_2 = 0;
block_85:
    var_r6_2 = spE + 1;
    if (var_r6_2 >= 0) {
        goto block_87;
    }
    var_r6_2 = 0;
block_87:
    if ((s32) (var_r6_2 + var_r7_2) <= 0x1FD) {
        goto block_89;
    }
    return 0U;
block_89:
    var_r3_3 = M2C_FIELD(arg1, s32 *, 0xC) - var_r7_2;
    var_r5_2 = &(&sp11)[sp10];
    if (var_r3_3 <= 0) {
        goto block_95;
    }
    temp_r0_7 = (u32) var_r3_3 >> 3U;
    var_ctr = temp_r0_7;
    if (temp_r0_7 == 0) {
        goto block_93;
    }
loop_91:
    M2C_FIELD(var_r30, s8 *, -1) = 0x30;
    M2C_FIELD(var_r30, s8 *, -2) = 0x30;
    M2C_FIELD(var_r30, s8 *, -3) = 0x30;
    M2C_FIELD(var_r30, s8 *, -4) = 0x30;
    M2C_FIELD(var_r30, s8 *, -5) = 0x30;
    M2C_FIELD(var_r30, s8 *, -6) = 0x30;
    M2C_FIELD(var_r30, s8 *, -7) = 0x30;
    var_r30 -= 8;
    M2C_FIELD(var_r30, s8 *, -8) = 0x30;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_91;
    }
    var_r3_3 &= 7;
    if (var_r3_3 == 0) {
        goto block_95;
    }
block_93:
    var_ctr_2 = var_r3_3;
loop_94:
    var_r30 -= 1;
    M2C_FIELD(var_r30, s8 *, -1) = 0x30;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_94;
    }
block_95:
    var_r3_4 = 0;
    goto loop_97;
block_96:
    temp_r0_8 = M2C_FIELD(var_r5_2, u8 *, -1);
    var_r5_2 -= 1;
    var_r3_4 += 1;
    var_r30 -= 1;
    M2C_FIELD(var_r30, u8 *, -1) = temp_r0_8;
loop_97:
    if (var_r3_4 >= var_r7_2) {
        goto block_99;
    }
    if (var_r3_4 < (s32) sp10) {
        goto block_96;
    }
block_99:
    var_r3_5 = var_r7_2 - var_r3_4;
    if (var_r3_4 >= var_r7_2) {
        goto block_105;
    }
    temp_r0_9 = var_r3_5 >> 3U;
    var_ctr_3 = temp_r0_9;
    if (temp_r0_9 == 0) {
        goto block_103;
    }
loop_101:
    M2C_FIELD(var_r30, s8 *, -1) = 0x30;
    M2C_FIELD(var_r30, s8 *, -2) = 0x30;
    M2C_FIELD(var_r30, s8 *, -3) = 0x30;
    M2C_FIELD(var_r30, s8 *, -4) = 0x30;
    M2C_FIELD(var_r30, s8 *, -5) = 0x30;
    M2C_FIELD(var_r30, s8 *, -6) = 0x30;
    M2C_FIELD(var_r30, s8 *, -7) = 0x30;
    var_r30 -= 8;
    M2C_FIELD(var_r30, s8 *, -8) = 0x30;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_101;
    }
    var_r3_5 &= 7;
    if (var_r3_5 == 0) {
        goto block_105;
    }
block_103:
    var_ctr_4 = var_r3_5;
loop_104:
    var_r30 -= 1;
    M2C_FIELD(var_r30, s8 *, -1) = 0x30;
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_104;
    }
block_105:
    if ((s32) M2C_FIELD(arg1, s32 *, 0xC) != 0) {
        goto block_107;
    }
    if ((u8) M2C_FIELD(arg1, u8 *, 3) == 0) {
        goto block_108;
    }
block_107:
    var_r30 -= 1;
    M2C_FIELD(var_r30, s8 *, -1) = 0x2E;
block_108:
    if (var_r6_2 == 0) {
        goto block_119;
    }
    var_r4_2 = 0;
    goto loop_111;
block_110:
    var_r30 -= 1;
    M2C_FIELD(var_r30, s8 *, -1) = 0x30;
    var_r4_2 += 1;
loop_111:
    if (var_r4_2 < (s32) (var_r6_2 - sp10)) {
        goto block_110;
    }
    var_r3_6 = var_r6_2 - var_r4_2;
    if (var_r4_2 >= var_r6_2) {
        goto block_120;
    }
    temp_r0_10 = var_r3_6 >> 3U;
    var_ctr_5 = temp_r0_10;
    if (temp_r0_10 == 0) {
        goto block_116;
    }
loop_114:
    M2C_FIELD(var_r30, u8 *, -1) = (u8) M2C_FIELD(var_r5_2, u8 *, -1);
    M2C_FIELD(var_r30, u8 *, -2) = (u8) M2C_FIELD(var_r5_2, u8 *, -2);
    M2C_FIELD(var_r30, u8 *, -3) = (u8) M2C_FIELD(var_r5_2, u8 *, -3);
    M2C_FIELD(var_r30, u8 *, -4) = (u8) M2C_FIELD(var_r5_2, u8 *, -4);
    M2C_FIELD(var_r30, u8 *, -5) = (u8) M2C_FIELD(var_r5_2, u8 *, -5);
    M2C_FIELD(var_r30, u8 *, -6) = (u8) M2C_FIELD(var_r5_2, u8 *, -6);
    M2C_FIELD(var_r30, u8 *, -7) = (u8) M2C_FIELD(var_r5_2, u8 *, -7);
    temp_r0_11 = M2C_FIELD(var_r5_2, u8 *, -8);
    var_r5_2 -= 8;
    var_r30 -= 8;
    M2C_FIELD(var_r30, u8 *, -8) = temp_r0_11;
    var_ctr_5 -= 1;
    if (var_ctr_5 != 0) {
        goto loop_114;
    }
    var_r3_6 &= 7;
    if (var_r3_6 == 0) {
        goto block_120;
    }
block_116:
    var_ctr_6 = var_r3_6;
loop_117:
    temp_r0_12 = M2C_FIELD(var_r5_2, u8 *, -1);
    var_r5_2 -= 1;
    var_r30 -= 1;
    M2C_FIELD(var_r30, u8 *, -1) = temp_r0_12;
    var_ctr_6 -= 1;
    if (var_ctr_6 != 0) {
        goto loop_117;
    }
    goto block_120;
block_119:
    var_r30 -= 1;
    M2C_FIELD(var_r30, s8 *, -1) = 0x30;
block_120:
    if ((s8) spC == 0) {
        goto block_122;
    }
    var_r30 -= 1;
    M2C_FIELD(var_r30, s8 *, -1) = 0x2D;
    goto block_126;
block_122:
    temp_r0_13 = M2C_FIELD(arg1, u8 *, 1);
    if (temp_r0_13 != 1) {
        goto block_124;
    }
    var_r30 -= 1;
    M2C_FIELD(var_r30, s8 *, -1) = 0x2B;
    goto block_126;
block_124:
    if (temp_r0_13 != 2) {
        goto block_126;
    }
    var_r30 -= 1;
    M2C_FIELD(var_r30, s8 *, -1) = 0x20;
block_126:
    return (u32) var_r30;
}