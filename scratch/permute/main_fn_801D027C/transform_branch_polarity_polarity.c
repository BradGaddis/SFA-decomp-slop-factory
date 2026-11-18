#include "types.h"


u32 fn_801D027C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 var_r0;
    s32 temp_r0_2;
    s32 temp_r23;
    s32 temp_r4_3;
    void *temp_r5;
    M2C_UNK sp20;
    u32 temp_r22_2;
    u32 temp_r4;
    s32 sp1C;
    s32 temp_r3_2;
    void *temp_r21_2;
    s32 var_r24_2;
    s32 *var_r4;
    u32 var_r27;
    u32 var_r24_3;
    s32 var_r24;
    s32 var_r0_3;
    s32 var_r0_2;
    s32 var_r21;
    s32 var_r3_2;
    u8 temp_r0;
    u32 var_r31;
    s32 temp_r5_2;
    s32 sp18;
    s32 temp_r21;
    s32 var_ctr;
    u32 var_r5;
    s32 sp8;
    s32 var_r3;
    s32 spC;
    s32 sp14;
    s32 temp_r3;
    u32 var_r4_2;
    s32 *temp_r30;
    u32 temp_r22;
    s32 *temp_r4_2;
    s32 var_r0_4;
    s32 sp10;

    u8 *sp28;
    u8 *sp2C;
    var_r24 = 0;
    var_r27 = arg2;
    var_r31 = 0;
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
    M2C_FIELD(arg4, M2C_UNK *, 0) = 0;
    temp_r30 = M2C_FIELD(arg0, s32 **, 0x1F74);
    temp_r21 = M2C_FIELD(arg0, s32 *, 0x1F7C);
    temp_r23 = M2C_FIELD(temp_r30, s32 *, 0);
    if ((s32) var_r27 < 4) {
        goto block_7;
    }
    var_r24 = fn_801B1F08((void *) arg1);
    if ((u32) (var_r24 + 0xFFF80000) != 0U) {
        goto block_5;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1F8C) >= 0) {
        goto block_4;
    }
    M2C_FIELD(arg0, s32 *, 0x1F8C) = (s32) (fn_801CCBE0((void *) arg0, temp_r21) + 4);
block_4:
    M2C_FIELD(temp_r30, s32 *, 0x3C) = 1;
    goto block_7;
block_5:
    if (!(!var_r24)) {
        return 0U;
    }
        goto block_7;
        }
        M2C_FIELD(temp_r30, s32 *, 0x3C) = 0;
        block_7:
        if ((u32) (var_r24 + 0xFFF80000) == 0U) {
        goto block_9;
        }
        var_r0 = 0;
        goto block_13;
        block_9:
        if (fn_801CDF30((s32) arg0) != 0) {
        goto block_11;
        }
        if (fn_801CDED8((s32) arg0) == 0) {
        goto block_12;
        }
        block_11:
        var_r0 = 0;
        goto block_13;
        block_12:
        var_r0 = 1;
        block_13:
        if (var_r0 == 0) {
        goto block_15;
        }
        fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F84), 1);
        fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F80), 1);
        fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F88), 1);
        var_r0_2 = 0;
        goto block_31;
        block_15:
        if ((s32) arg5 >= 4) {
        goto block_23;
        }
        if (fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F7C)) != 1) {
        goto block_18;
        }
        fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F84), 1);
        fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F80), 1);
        fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F88), 1);
        var_r3 = 1;
        goto block_19;
        block_18:
        var_r3 = 0;
        block_19:
        if (&sp8 == NULL) {
        goto block_21;
        }
        *((s32 *) &sp8) = var_r3;
        block_21:
        if (sp8 == 0) {
        goto block_23;
        }
        var_r0_2 = 0;
        goto block_31;
        block_23:
        if ((s32) var_r27 >= 0x40) {
        goto block_30;
        }
        if ((u32) (var_r24 + 0xFFFF0000) == 0U) {
        goto block_26;
        }
        if ((u32) (var_r24 + 0xFFFC0000) != 0U) {
        goto block_29;
        }
        block_26:
        if (fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F7C)) != 1) {
        goto block_28;
        }
        fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F84), 1);
        fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F80), 1);
        fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F88), 1);
        block_28:
        var_r0_2 = 0;
        goto block_31;
        block_29:
        var_r0_2 = 1;
        goto block_31;
        block_30:
        var_r0_2 = 1;
        block_31:
        if (var_r0_2 != 0) {
        goto block_33;
block_33:
    if ((s32) var_r27 < 4) {
        goto block_35;
    }
    var_r24_2 = fn_801B1F08((void *) arg1);
    goto block_36;
block_35:
    var_r24_2 = 0;
block_36:
    temp_r22 = fn_801D946C((void *) arg0, 0x58);
    fn_801B1E58(temp_r23, fn_801D946C((void *) arg0, 0x57), (s32) temp_r22);
    temp_r22_2 = fn_801D946C((void *) arg0, 0x5C);
    fn_801B1E04(temp_r23, fn_801D946C((void *) arg0, 0x5B), (s32) temp_r22_2);
    fn_801B1D80((void *) temp_r23, (s32) arg1, (s32) var_r27, &sp18, &sp1C);
    if ((s32) ((s32)0) == 0) {
        goto block_38;
    }
    var_r31 = fn_801CEB3C((s32) arg0, -0xFFF2FD);
block_38:
    if (!(sp1C & 0x20000)) {
        goto block_53;
    }
    temp_r4 = M2C_FIELD(arg0, u32 *, 0x34C8);
    if (temp_r4 != 0U) {
        goto block_41;
    }
    var_r4 = NULL;
    goto block_44;
block_41:
    if ((s32) M2C_FIELD(M2C_FIELD(arg0, s32 **, 0x1F74), s32 *, 0x20) <= 0) {
        goto block_43;
    }
    var_r4 = NULL;
    goto block_44;
block_43:
    var_r4 = (int *) (temp_r4 + 0x8A0);
block_44:
    if (var_r4 == NULL) {
        goto block_53;
    }
    if ((s32) *var_r4 != 0) {
        goto block_53;
    }
    temp_r21_2 = var_r4 + 0x30;
    fn_801B2004(temp_r23, (s32) &sp20);
    var_r5 = 0xB0;
    if ((s32) var_r27 >= 0xB0) {
        goto block_48;
    }
    var_r5 = var_r27;
block_48:
    if ((int) (u32) sp2C <= 0) {
        goto block_50;
    }
    M2C_FIELD(temp_r21_2, u32 *, 0x160) = var_r5;
    goto block_52;
block_50:
    if ((int) (u32) sp28 <= 0) {
        goto block_53;
    }
    M2C_FIELD(temp_r21_2, u32 *, 0x164) = var_r5;
block_52:
    fn_801B0C68();
block_53:
    if ((u32) (sp1C + 0xFFF80000) != 0U) {
        goto block_56;
    }
    if (fn_801CDF30((s32) arg0) == 0) {
        goto block_56;
    }
    temp_r4_2 = M2C_FIELD(arg0, s32 **, 0x1F74);
    M2C_FIELD(temp_r4_2, s32 *, 0x20) = (s32) (M2C_FIELD(temp_r4_2, s32 *, 0x20) + 1);
    M2C_FIELD(arg3, M2C_UNK *, 0) = 4;
    M2C_FIELD(temp_r30, s32 *, 0x158) = 4;
    goto block_106;
block_56:
    if ((u32) (sp1C + 0xFFF80000) != 0U) {
        goto block_59;
    }
    if (fn_801CDED8((s32) arg0) == 0) {
        goto block_59;
    }
    M2C_FIELD(arg3, M2C_UNK *, 0) = 4;
    M2C_FIELD(temp_r30, s32 *, 0x158) = 4;
    goto block_106;
block_59:
    if (var_r24_2 != 0) {
        goto block_92;
    }
    var_r24_3 = arg1;
    M2C_FIELD(arg4, M2C_UNK *, 0) = 0;
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x28);
    if ((s32) var_r27 < (s32) (temp_r3 + 3)) {
        goto block_68;
    }
    var_r4_2 = arg1;
    var_ctr = temp_r3;
    if (temp_r3 <= 0) {
        goto block_65;
    }
loop_62:
    temp_r0 = M2C_FIELD(var_r4_2, M2C_UNK *, 0);
    var_r4_2 += 1;
    if ((s8) !temp_r0) {
        goto block_64;
    }
    var_r0_3 = 0;
    goto block_66;
block_64:
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_62;
    }
block_65:
    var_r0_3 = 1;
block_66:
    if (var_r0_3 == 0) {
        goto block_68;
    }
    M2C_FIELD(arg4, M2C_UNK *, 0) = temp_r3;
    goto block_85;
block_68:
    var_r21 = 0;
    goto loop_72;
block_69:
    if (!(fn_801B1F08((void *) var_r24_3) & 0xD0000)) {
        goto block_71;
    }
    M2C_FIELD(arg4, M2C_UNK *, 0) = var_r21;
    goto block_85;
block_71:
    var_r21 += 1;
    var_r24_3 += 1;
    var_r27 -= 1;
loop_72:
    if ((s32) var_r27 >= 4) {
        goto block_69;
    }
    if ((s32) var_r27 <= 0) {
        goto block_84;
    }
    if ((s32) var_r27 >= 4) {
        goto block_84;
    }
    temp_r5 = (void *) (arg0 + (M2C_FIELD(arg0, s32 *, 0x1F7C) * 0x74));
    if ((s32) M2C_FIELD(temp_r5, s32 *, 0x1318) != 0) {
        goto block_79;
    }
    if ((s32) M2C_FIELD(temp_r5, s32 *, 0x1328) != 0) {
        goto block_78;
    }
    if ((s32) M2C_FIELD(temp_r5, s32 *, 0x132C) == 0) {
        goto block_79;
    }
block_78:
    var_r0_4 = 0;
    goto block_82;
block_79:
    if ((u32) (var_r24_3 + var_r27) != (u32) (M2C_FIELD(temp_r5, s32 *, 0x1320) + M2C_FIELD(temp_r5, s32 *, 0x1324))) {
        goto block_81;
    }
    var_r0_4 = 1;
    goto block_82;
block_81:
    var_r0_4 = 0;
block_82:
    if (var_r0_4 == 0) {
        goto block_84;
    }
    var_r21 += var_r27;
block_84:
    M2C_FIELD(arg4, M2C_UNK *, 0) = var_r21;
block_85:
    M2C_FIELD(arg3, u8 ***, 0) = (unsigned char **) ((s32) M2C_FIELD(arg4, M2C_UNK *, 0));
    temp_r4_3 = M2C_FIELD(arg4, M2C_UNK *, 0);
    if (temp_r4_3 <= 0) {
        goto block_106;
    }
    temp_r3_2 = M2C_FIELD(temp_r30, s32 *, 0x158);
    if (temp_r3_2 < 0) {
        goto block_106;
    }
    temp_r5_2 = M2C_FIELD(arg0, s32 *, 0x28);
    if (temp_r3_2 < temp_r5_2) {
        goto block_89;
    }
    M2C_FIELD(temp_r30, s32 *, 0x158) = (s32) (temp_r4_3 + temp_r3_2);
    goto block_106;
block_89:
    temp_r0_2 = temp_r4_3 + temp_r3_2;
    if (temp_r0_2 <= temp_r5_2) {
        goto block_91;
    }
    M2C_FIELD(arg4, M2C_UNK *, 0) = (s32) (temp_r4_3 - (temp_r5_2 - temp_r3_2));
    M2C_FIELD(temp_r30, u8 ***, 0x158) = (unsigned char **) ((s32) (M2C_FIELD(arg0, u8 ***, 0x28) + M2C_FIELD(arg4, M2C_UNK *, 0)));
    goto block_106;
block_91:
    M2C_FIELD(temp_r30, s32 *, 0x158) = temp_r0_2;
    M2C_FIELD(arg4, M2C_UNK *, 0) = 0;
    goto block_106;
block_92:
    if (sp1C & 0x40000) {
        goto block_103;
    }
    if (fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F7C)) != 1) {
        goto block_95;
    }
    fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F84), 1);
    fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F80), 1);
    fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F88), 1);
    var_r3_2 = 1;
    goto block_96;
block_95:
    var_r3_2 = 0;
block_96:
    if (&spC == NULL) {
        goto block_98;
    }
    spC = var_r3_2;
block_98:
    if (spC != 0) {
        goto block_106;
    }
    if ((s32) var_r27 <= (s32) M2C_FIELD(arg0, s32 *, 0x28)) {
        goto block_106;
    }
    if (sp18 <= 0) {
        goto block_102;
    }
    M2C_FIELD(arg3, M2C_UNK *, 0) = sp18;
    M2C_FIELD(arg4, M2C_UNK *, 0) = sp18;
    goto block_106;
block_102:
    M2C_FIELD(arg3, M2C_UNK *, 0) = 1;
    M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
    goto block_106;
block_103:
    var_r31 = fn_801CFFC4(arg0, arg1 + sp18, var_r27 - sp18, (u32) &sp14, (u32) &sp10);
    if (sp10 != 1) {
        goto block_105;
    }
    M2C_FIELD(arg3, M2C_UNK *, 0) = (s32) (sp18 + sp14);
block_105:
    M2C_FIELD(temp_r30, s32 *, 0x158) = -1;
block_106:
    return var_r31;
}
