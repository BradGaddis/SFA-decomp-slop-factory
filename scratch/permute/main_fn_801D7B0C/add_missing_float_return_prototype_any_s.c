#include "types.h"


u32 fn_801D7B0C(u32 arg0) {
    u8 sp20[16];
    u32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r0;
    s32 temp_r28_4;
    s32 temp_r29_2;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_5;
    s32 var_r0_6;
    s32 var_r28;
    s32 var_r3;
    s32 var_r3_2;
    u32 temp_r28;
    u32 temp_r29;
    u32 temp_r31_2;
    u32 var_r29;
    u32 var_r31;
    void **temp_r3_2;
    void **temp_r3_4;
    void *temp_r28_2;
    void *temp_r28_3;
    void *temp_r5;
    void *temp_r5_2;

    temp_r31 = M2C_FIELD(arg0, s32 *, 0xA54);
    temp_r29 = M2C_FIELD(arg0, u32 *, 0xA58);
    if (temp_r31 != -4) {
        goto block_2;
    }
    var_r0 = 0;
    goto block_7;
block_2:
    fn_801DA724((void *) arg0, &sp18, &sp1C);
    if (sp18 >= 0) {
        goto block_4;
    }
    var_r0 = 0;
    goto block_7;
block_4:
    if (fn_801DF474((u32) sp18, sp1C, (u32) temp_r31, temp_r29) == 0) {
        goto block_6;
    }
    var_r0 = 0;
    goto block_7;
block_6:
    var_r0 = 1;
block_7:
    if (var_r0 != 0) {
        goto block_43;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA1C) != 0) {
        goto block_11;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA18) != 0) {
        goto block_11;
    }
    var_r29 = 1;
    goto block_22;
block_11:
    var_r29 = 0;
    temp_r28 = fn_801DB158((void *) arg0, 6);
    /* add `extern f32 fn_801DB158(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r31_2 = fn_801DB158((void *) arg0, 7);
    temp_r3 = fn_801D946C((void *) arg0, 0x19);
    if (temp_r3 == 2) {
        goto block_19;
    }
    if ((temp_r3 >= 2) != 0) {
        goto block_16;
    }
    if (temp_r3 == 0) {
        goto block_21;
    }
    if ((temp_r3 >= 0) != 0) {
        goto block_18;
    }
    goto block_22;
block_16:
    if ((temp_r3 >= 4) != 0) {
        goto block_22;
    }
    goto block_20;
block_18:
    var_r29 = temp_r31_2;
    goto block_22;
block_19:
    var_r29 = temp_r28;
    goto block_22;
block_20:
    var_r29 = temp_r31_2 | temp_r28;
    goto block_22;
block_21:
    var_r29 = temp_r31_2 & temp_r28;
block_22:
    if ((s32) var_r29 != 0) {
        goto block_43;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x48) != 4) {
        goto block_26;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x50) == 1) {
        goto block_26;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x96C) != 1) {
        goto block_27;
    }
block_26:
    var_r0_2 = 0;
    goto block_30;
block_27:
    if (fn_801DA9D4(arg0) == 0) {
        goto block_29;
    }
    var_r0_2 = 1;
    goto block_30;
block_29:
    var_r0_2 = 0;
block_30:
    if (var_r0_2 != 0) {
        goto block_43;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x48) != 4) {
        goto block_34;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x50) == 1) {
        goto block_34;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x96C) != 1) {
        goto block_35;
    }
block_34:
    var_r0_3 = 0;
    goto block_42;
block_35:
    if (fn_801DA73C((void *) arg0, &sp10, &sp14) == 0) {
        goto block_37;
    }
    var_r0_3 = 0;
    goto block_42;
block_37:
    if (sp10 >= 0) {
        goto block_39;
    }
    var_r0_3 = 0;
    goto block_42;
block_39:
    if (fn_801DA3D0(fn_801D946C((void *) arg0, 0x36), 0x3E8, sp10, sp14) == 0) {
        goto block_41;
    }
    var_r0_3 = 1;
    goto block_42;
block_41:
    var_r0_3 = 0;
block_42:
    if (var_r0_3 == 0) {
        goto block_50;
    }
block_43:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x48) != 4) {
        goto block_46;
    }
    var_r3_2 = fn_801DB198((void *) arg0, 7, 7, 0, 0);
    if (var_r3_2 == 0) {
        goto block_46;
    }
    goto block_47;
block_46:
    var_r3_2 = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 1;
    M2C_FIELD(arg0, s32 *, 0x4C) = 1;
block_47:
    if (var_r3_2 == 0) {
        goto block_49;
    }
    goto block_51;
block_49:
    var_r3_2 = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 6;
    goto block_51;
block_50:
    var_r3_2 = 0;
block_51:
    if (var_r3_2 == 0) {
        goto block_53;
    }
    return (u32) M2C_FIELD(arg0, s32 *, 0x48);
block_53:
    fn_801CEA24(&sp20);
    var_r31 = 0;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x96C) != 0) {
        goto block_56;
    }
    if (fn_801D7850((s32) arg0) == 0) {
        goto block_84;
    }
    M2C_FIELD(arg0, s32 *, 0x96C) = 1;
    M2C_FIELD(arg0, s32 *, 0x970) = (s32) (M2C_FIELD(arg0, s32 *, 0x970) + 1);
    var_r31 = fn_801D66D8(arg0, 1U);
    goto block_84;
block_56:
    if (fn_801D946C((void *) arg0, 5) == 0) {
        goto block_59;
    }
    if (fn_801DB158((void *) arg0, 6) == 0) {
        goto block_59;
    }
    var_r0_4 = 1;
    goto block_67;
block_59:
    if (fn_801D946C((void *) arg0, 6) == 0) {
        goto block_62;
    }
    if (fn_801DB158((void *) arg0, 7) == 0) {
        goto block_62;
    }
    var_r0_4 = 1;
    goto block_67;
block_62:
    var_r28 = 0;
loop_63:
    if (fn_801CC9E8((void *) arg0, var_r28) == 0) {
        goto block_65;
    }
    var_r0_4 = 1;
    goto block_67;
block_65:
    var_r28 += 1;
    if (var_r28 < 8) {
        goto loop_63;
    }
    var_r0_4 = 0;
block_67:
    if (var_r0_4 == 0) {
        goto block_69;
    }
    var_r0_5 = 1;
    goto block_82;
block_69:
    if (fn_801D946C((void *) arg0, 5) != 1) {
        goto block_76;
    }
    temp_r28_2 = (void *) ((u8 *) arg0 + (M2C_FIELD(arg0, s32 *, 0x1FC0) * 0x74) + 0x1318);
    temp_r3_2 = M2C_FIELD(temp_r28_2, void ***, 4);
    temp_r5 = *temp_r3_2;
    temp_r3_3 = M2C_FIELD(temp_r5, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r3_2, 1, temp_r5);
    if (temp_r3_3 >= (s32) ((M2C_FIELD(temp_r28_2, s32 *, 0xC) * 0x50) / 100)) {
        goto block_72;
    }
    if (temp_r3_3 < fn_801D946C((void *) arg0, 0x46)) {
        goto block_73;
    }
block_72:
    var_r0_6 = 1;
    goto block_74;
block_73:
    var_r0_6 = 0;
block_74:
    if (var_r0_6 == 0) {
        goto block_76;
    }
    var_r0_5 = 1;
    goto block_82;
block_76:
    if (fn_801D946C((void *) arg0, 6) != 1) {
        goto block_79;
    }
    temp_r28_3 = (void *) ((u8 *) arg0 + (M2C_FIELD(arg0, s32 *, 0x2004) * 0x74) + 0x1318);
    temp_r3_4 = M2C_FIELD(temp_r28_3, void ***, 4);
    temp_r5_2 = *temp_r3_4;
    if (M2C_FIELD(temp_r5_2, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r3_4, 1, temp_r5_2) < (s32) ((M2C_FIELD(temp_r28_3, s32 *, 0xC) * 0x50) / 100)) {
        goto block_79;
    }
    var_r0_5 = 1;
    goto block_82;
block_79:
    fn_801DA724((void *) arg0, &sp8, &spC);
    temp_r29_2 = M2C_FIELD(arg0, s32 *, 0xFAC);
    temp_r28_4 = M2C_FIELD(arg0, s32 *, 0xFB0);
    temp_r29_2 = temp_r29_2 - fn_801DF5FC(fn_801D946C((void *) arg0, 0x45), temp_r28_4, 0xF4240);
    if (fn_801DA3D0(sp8, spC, temp_r29_2, temp_r28_4) == 0) {
        goto block_81;
    }
    var_r0_5 = 1;
    goto block_82;
block_81:
    var_r0_5 = 0;
block_82:
    if (var_r0_5 == 0) {
        goto block_84;
    }
    M2C_FIELD(arg0, s32 *, 0x96C) = 0;
    var_r31 = fn_801D66D8(arg0, 0U);
block_84:
    fn_801CEA04(&sp20);
    if ((s32) var_r31 == 0) {
        goto block_86;
    }
    return (u32) M2C_FIELD(arg0, s32 *, 0x48);
block_86:
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x4C);
    var_r3 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_r0 == 5) {
        goto block_91;
    }
    if (temp_r0 >= 5) {
        goto block_89;
    }
    return (u32) var_r3;
block_89:
    if (temp_r0 >= 7) {
        goto block_91;
    }
    var_r3 = 6;
block_91:
    return (u32) var_r3;
}
