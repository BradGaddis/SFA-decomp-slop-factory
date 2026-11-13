#include "types.h"

extern s32 fn_801B48A8();                         /* extern */
extern M2C_UNK memcpy();                /* extern */

u32 fn_801D4CE4(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 sp30;
    M2C_UNK sp28;
    M2C_UNK sp20;
    M2C_UNK sp18;
    M2C_UNK sp10;
    u8 *sp3C;
    s32 var_r24_4;
    u8 *sp38;
    s32 spC;                                        /* compiler-managed */
    u32 sp8;
    M2C_UNK *var_r22_3;
    M2C_UNK *var_r22_5;
    M2C_UNK *var_r22_7;
    M2C_UNK *var_r23;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r24;
    s32 var_r24_2;
    s32 var_r24_3;
    u8 *sp34;
    s32 var_r25;
    s32 var_r25_2;
    s32 var_r25_3;
    s32 var_r25_4;
    s32 var_r25_5;
    s32 var_r25_6;
    s32 var_r25_7;
    s32 var_r25_8;
    s32 var_r30;
    u32 temp_r25;
    u32 temp_r25_2;
    u32 temp_r25_3;
    u32 temp_r26;
    u32 temp_r26_2;
    u32 temp_r26_3;
    u32 temp_r28;
    u32 var_r22;
    u32 var_r22_2;
    u32 var_r22_4;
    u32 var_r22_6;
    u32 var_r3;

    temp_r28 = M2C_FIELD(arg0, u32 *, 0x1FC0);
    M2C_FIELD(arg1, M2C_UNK *, 0) = 0;
    M2C_FIELD(arg2, M2C_UNK *, 0) = 0;
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
    temp_r3 = fn_801CD020(arg0, temp_r28, (u32) &sp30);
    if (temp_r3 == 0) {
        goto block_2;
    }
    return (u32) temp_r3;
block_2:
    if (sp34 != 0) {
        goto block_4;
    }
    return 0U;
block_4:
    var_r30 = 0;
    var_r22 = fn_801B46BC(sp30, (u32) sp34, 0xCEU);
    if (!(var_r22 == 0)) {
        return 0U;
    }
        goto block_6;
        }
        var_r30 = fn_801B48A8();
        goto block_22;
        block_6:
        if (sp3C != 0) {
        goto block_8;
        }
        var_r22 = 0;
        goto block_22;
        block_8:
        var_r24 = (int) (sp34);
        if (var_r24 >= 3) {
        goto block_10;
        }
        goto block_11;
        block_10:
        var_r24 = 3;
        block_11:
        if ((int) (u32) sp3C >= 3) {
        goto block_13;
        }
        var_r25 = (int) (sp3C);
        goto block_14;
        block_13:
        var_r25 = 3;
        block_14:
        memcpy(&sp28, (sp30 + sp34) - var_r24, var_r24);
        memcpy(&sp28 + var_r24, sp38, var_r25);
        var_r23 = &sp28;
        var_r25_2 = 0;
        goto loop_18;
        block_15:
        temp_r3_2 = fn_801B48A8(var_r23);
        if (!(temp_r3_2 & 0xCE)) {
        goto block_17;
        }
        var_r30 = temp_r3_2;
        var_r22 = (unsigned int) (((sp30 + sp34) - var_r24) + var_r25_2);
        goto block_22;
        block_17:
        var_r23 += 1;
        var_r25_2 += 1;
        loop_18:
        if (var_r25_2 < (s32) (var_r24 + (var_r25 - 3))) {
        goto block_15;
        }
        var_r22 = fn_801B46BC(sp38, (u32) sp3C, 0xCEU);
        if (var_r22 == 0) {
        goto block_21;
        }
        var_r30 = fn_801B48A8();
        goto block_22;
        block_21:
        var_r22 = 0;
        block_22:
        if (var_r22 == sp30) {
        goto block_36;
        }
        if (var_r22 == 0) {
        goto block_32;
        }
        if (sp30 > var_r22) {
        goto block_27;
        }
        if (var_r22 >= (u32) (sp30 + sp34)) {
        goto block_27;
        }
        var_r0 = var_r22 - sp30;
        goto block_31;
        block_27:
        if ((u32) sp38 > (unsigned int) var_r22) {
        goto block_30;
        }
        if (var_r22 >= (u32) ((u32) sp38 + sp3C)) {
        goto block_30;
        }
        var_r0 = (u32) sp34 + (var_r22 - (u32) sp38);
        goto block_31;
        block_30:
        var_r0 = 0;
        block_31:
        M2C_FIELD(arg1, M2C_UNK *, 0) = var_r0;
        goto block_33;
        block_32:
        temp_r3_3 = (int) ((u32) sp34 + (sp3C - 3));
        M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (temp_r3_3 & ~(temp_r3_3 >> 0x1F));
        block_33:
        if ((s32) M2C_FIELD(arg1, M2C_UNK *, 0) <= 0) {
        goto block_35;
        }
        M2C_FIELD(arg3, M2C_UNK *, 0) = 1;
        block_35:
        return 0U;
        block_36:
        M2C_FIELD(arg2, M2C_UNK *, 0) = var_r30;
        M2C_FIELD(arg1, M2C_UNK *, 0) = 4;
        if (!(var_r30 & 0x80)) {
        goto block_38;
block_38:
    fn_801CCC5C((void *) arg0, (s32) temp_r28, &spC, &sp8);
    if (fn_801D495C((s32) &sp30, var_r30, spC) == 0) {
        goto block_61;
    }
    spC = 0;
    if (sp3C != 0) {
        goto block_41;
    }
    var_r3 = (unsigned int) (sp30 + sp34);
    goto block_42;
block_41:
    var_r3 = (unsigned int) ((u32) sp38 + sp3C);
block_42:
    if (sp8 == var_r3) {
        goto block_61;
    }
    sp8 = var_r3;
    if (sp3C == 0) {
        goto block_57;
    }
    var_r22_2 = fn_801B47A8((u32) sp38 + sp3C, (u32) sp3C, 0xCCU);
    if (var_r22_2 == 0) {
        goto block_46;
    }
    fn_801B48A8();
    goto block_60;
block_46:
    var_r24_2 = (int) (sp34);
    if (var_r24_2 >= 3) {
        goto block_48;
    }
    goto block_49;
block_48:
    var_r24_2 = 3;
block_49:
    var_r25_3 = (int) (sp3C);
    if (var_r25_3 >= 3) {
        goto block_51;
    }
    goto block_52;
block_51:
    var_r25_3 = 3;
block_52:
    memcpy(&sp20, (sp30 + sp34) - var_r24_2, var_r24_2);
    memcpy(&sp20 + var_r24_2, sp38, var_r25_3);
    var_r22_3 = &sp20;
    var_r25_4 = 0;
    goto loop_56;
block_53:
    if (!(fn_801B48A8(var_r22_3) & 0xCC)) {
        goto block_55;
    }
    var_r22_2 = (unsigned int) (((sp30 + sp34) - var_r24_2) + var_r25_4);
    goto block_60;
block_55:
    var_r22_3 += 1;
    var_r25_4 += 1;
loop_56:
    if (var_r25_4 < (s32) (var_r24_2 + (var_r25_3 - 3))) {
        goto block_53;
    }
block_57:
    var_r22_2 = fn_801B47A8(sp30 + sp34, (u32) sp34, 0xCCU);
    if (var_r22_2 == 0) {
        goto block_59;
    }
    fn_801B48A8();
    goto block_60;
block_59:
    var_r22_2 = 0;
block_60:
    spC = var_r22_2;
    fn_801CCC00((s32) arg0, (s32) temp_r28, (s32) var_r22_2, (s32) sp8);
block_61:
    if (spC != 0) {
        goto block_65;
    }
    temp_r25 = M2C_FIELD(arg0, u32 *, 0x1FC0);
    temp_r26 = fn_801CCBF0((s32) arg0, (s32) temp_r25);
    if ((s32) (temp_r26 - fn_801CC8D0((s32) arg0, (s32) temp_r25)) >= (s32) M2C_FIELD(arg0, s32 *, 0x28)) {
        goto block_64;
    }
    return fn_801CEB3C((s32) arg0, -0xFFF0E4);
block_64:
    return 0U;
block_65:
    temp_r3_4 = fn_801B48A8();
    if (temp_r3_4 == 0x40) {
        goto block_121;
    }
    if (temp_r3_4 >= 0x40) {
        goto block_71;
    }
    if (temp_r3_4 == 8) {
        goto block_73;
    }
    if (temp_r3_4 >= 8) {
        goto block_121;
    }
    if (temp_r3_4 == 4) {
        goto block_97;
    }
    goto block_121;
block_71:
    if (temp_r3_4 == 0x80) {
        goto block_121;
    }
    goto block_121;
block_73:
    if (!(var_r30 & 0x40)) {
        goto block_121;
    }
    var_r22_4 = fn_801B46BC(sp30, (u32) sp34, 8U);
    if (var_r22_4 == 0) {
        goto block_76;
    }
    fn_801B48A8();
    goto block_92;
block_76:
    if (sp3C != 0) {
        goto block_78;
    }
    var_r22_4 = 0;
    goto block_92;
block_78:
    var_r24_3 = (int) (sp34);
    if (var_r24_3 >= 3) {
        goto block_80;
    }
    goto block_81;
block_80:
    var_r24_3 = 3;
block_81:
    if ((int) (u32) sp3C >= 3) {
        goto block_83;
    }
    var_r25_5 = (int) (sp3C);
    goto block_84;
block_83:
    var_r25_5 = 3;
block_84:
    memcpy(&sp18, (sp30 + sp34) - var_r24_3, var_r24_3);
    memcpy(&sp18 + var_r24_3, sp38, var_r25_5);
    var_r22_5 = &sp18;
    var_r25_6 = 0;
    goto loop_88;
block_85:
    if (!(fn_801B48A8(var_r22_5) & 8)) {
        goto block_87;
    }
    var_r22_4 = (unsigned int) (((sp30 + sp34) - var_r24_3) + var_r25_6);
    goto block_92;
block_87:
    var_r22_5 += 1;
    var_r25_6 += 1;
loop_88:
    if (var_r25_6 < (s32) (var_r24_3 + (var_r25_5 - 3))) {
        goto block_85;
    }
    var_r22_4 = fn_801B46BC(sp38, (u32) sp3C, 8U);
    if (var_r22_4 == 0) {
        goto block_91;
    }
    fn_801B48A8();
    goto block_92;
block_91:
    var_r22_4 = 0;
block_92:
    if (var_r22_4 == 0) {
        goto block_94;
    }
    if (var_r22_4 != spC) {
        goto block_121;
    }
block_94:
    temp_r25_2 = M2C_FIELD(arg0, u32 *, 0x1FC0);
    temp_r26_2 = fn_801CCBF0((s32) arg0, (s32) temp_r25_2);
    if ((s32) (temp_r26_2 - fn_801CC8D0((s32) arg0, (s32) temp_r25_2)) >= (s32) M2C_FIELD(arg0, s32 *, 0x28)) {
        goto block_96;
    }
    return fn_801CEB3C((s32) arg0, -0xFFF0E4);
block_96:
    return 0U;
block_97:
    if (!(var_r30 & 0x48)) {
        goto block_121;
    }
    var_r22_6 = fn_801B46BC(sp30, (u32) sp34, 4U);
    if (var_r22_6 == 0) {
        goto block_100;
    }
    fn_801B48A8();
    goto block_116;
block_100:
    if (sp3C != 0) {
        goto block_102;
    }
    var_r22_6 = 0;
    goto block_116;
block_102:
    var_r24_4 = (int) (sp34);
    if (var_r24_4 >= 3) {
        goto block_104;
    }
    goto block_105;
block_104:
    var_r24_4 = 3;
block_105:
    if ((int) (u32) sp3C >= 3) {
        goto block_107;
    }
    var_r25_7 = (int) (sp3C);
    goto block_108;
block_107:
    var_r25_7 = 3;
block_108:
    memcpy(&sp10, (sp30 + sp34) - var_r24_4, var_r24_4);
    memcpy(&sp10 + var_r24_4, sp38, var_r25_7);
    var_r22_7 = &sp10;
    var_r25_8 = 0;
    goto loop_112;
block_109:
    if (!(fn_801B48A8(var_r22_7) & 4)) {
        goto block_111;
    }
    var_r22_6 = (unsigned int) (((sp30 + sp34) - var_r24_4) + var_r25_8);
    goto block_116;
block_111:
    var_r22_7 += 1;
    var_r25_8 += 1;
loop_112:
    if (var_r25_8 < (s32) (var_r24_4 + (var_r25_7 - 3))) {
        goto block_109;
    }
    var_r22_6 = fn_801B46BC(sp38, (u32) sp3C, 4U);
    if (var_r22_6 == 0) {
        goto block_115;
    }
    fn_801B48A8();
    goto block_116;
block_115:
    var_r22_6 = 0;
block_116:
    if (var_r22_6 == 0) {
        goto block_118;
    }
    if (var_r22_6 != spC) {
        goto block_121;
    }
block_118:
    temp_r25_3 = M2C_FIELD(arg0, u32 *, 0x1FC0);
    temp_r26_3 = fn_801CCBF0((s32) arg0, (s32) temp_r25_3);
    if ((s32) (temp_r26_3 - fn_801CC8D0((s32) arg0, (s32) temp_r25_3)) >= (s32) M2C_FIELD(arg0, s32 *, 0x28)) {
        goto block_120;
    }
    return fn_801CEB3C((s32) arg0, -0xFFF0E4);
block_120:
    return 0U;
block_121:
    if (sp30 > spC) {
        goto block_124;
    }
    if (spC >= (u32) (sp30 + sp34)) {
        goto block_124;
    }
    var_r0_2 = spC - sp30;
    goto block_128;
block_124:
    if ((u32) sp38 > (int) spC) {
        goto block_127;
    }
    if (spC >= (u32) ((u32) sp38 + sp3C)) {
        goto block_127;
    }
    var_r0_2 = (u32) sp34 + (spC - (u32) sp38);
    goto block_128;
block_127:
    var_r0_2 = 0;
block_128:
    M2C_FIELD(arg1, M2C_UNK *, 0) = var_r0_2;
    return 0U;
}
