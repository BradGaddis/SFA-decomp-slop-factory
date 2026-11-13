#pragma ppc_unroll_factor_limit 1
#include "types.h"


u32 fn_801D2324(u32 arg0, u32 arg1) {
    u32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 (*temp_r12)(u32, s32, u32, u32);
    s32 temp_r0;
    s32 temp_r29;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r25_2;
    s32 var_r27;
    s32 var_r3_2;
    u32 temp_r26;
    u32 var_r25;
    u32 var_r3;
    void *temp_r26_2;
    void *temp_r27;
    void *temp_r30;
    void *temp_r31;
    void *temp_r6;

    temp_r30 = M2C_FIELD(arg0, void **, 0x1FB8);
    if (fn_801D946C((void *) arg0, 0x2F) != 1) {
        goto block_2;
    }
    return 1U;
block_2:
    if (fn_801D946C((void *) arg0, 0x27) != 1) {
        goto block_4;
    }
    return 0U;
block_4:
    if ((s8) M2C_FIELD(temp_r30, u8 *, 0xE4) == 0) {
        goto block_6;
    }
    return M2C_FIELD(temp_r30, u32 *, 0x16C);
block_6:
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x34D0);
    temp_r6 = (void *) (arg0 + 0xDE8);
    temp_r29 = M2C_FIELD(temp_r30, s32 *, 0xA4);
    if (temp_r3 >= 0) {
        goto block_8;
    }
    var_r0 = 0;
    goto block_13;
block_8:
    if ((s32) M2C_FIELD(arg0, s32 *, 0xE40) == 0) {
        goto block_10;
    }
    var_r0 = 0;
    goto block_13;
block_10:
    if (fn_801DF474((u32) temp_r3, M2C_FIELD(arg0, u32 *, 0x34D4), M2C_FIELD(temp_r6, u32 *, 0x24), M2C_FIELD(temp_r6, u32 *, 0x28), ((s32)0)) == 0) {
        goto block_12;
    }
    var_r0 = 0;
    goto block_13;
block_12:
    var_r0 = 1;
block_13:
    if (var_r0 == 0) {
        goto block_15;
    }
    var_r27 = 1;
    goto block_75;
block_15:
    if (temp_r29 == 2) {
        goto block_22;
    }
    if (temp_r29 >= 2) {
        goto block_19;
    }
    if (temp_r29 >= 1) {
        goto block_21;
    }
    goto block_24;
block_19:
    if (temp_r29 >= 4) {
        goto block_24;
    }
    goto block_23;
block_21:
    var_r0_2 = M2C_FIELD(arg0, s32 *, 0xA0C);
    goto block_25;
block_22:
    var_r0_2 = M2C_FIELD(arg0, s32 *, 0xA10);
    goto block_25;
block_23:
    var_r0_2 = M2C_FIELD(arg0, s32 *, 0xA14);
    goto block_25;
block_24:
    var_r0_3 = 1;
    goto block_28;
block_25:
    if (var_r0_2 != 0) {
        goto block_27;
    }
    var_r0_3 = 1;
    goto block_28;
block_27:
    var_r0_3 = 0;
block_28:
    if (var_r0_3 == 0) {
        goto block_30;
    }
    var_r27 = 1;
    goto block_75;
block_30:
    if (fn_801D946C((void *) arg0, 7) == 0) {
        goto block_32;
    }
    var_r3 = 0;
    goto block_39;
block_32:
    if (temp_r29 != 3) {
        goto block_35;
    }
    var_r3 = fn_801B4CD8(M2C_FIELD(arg1, u32 *, 0), M2C_FIELD(arg1, u32 *, 4), M2C_FIELD(arg0, s32 *, 0x914) * M2C_FIELD(arg0, s32 *, 0x918), ((s32)0), ((s32)0), ((s32)0));
    if ((s32) var_r3 == 0) {
        goto block_39;
    }
    M2C_FIELD(arg0, s32 *, 0x960) = (s32) (M2C_FIELD(arg0, s32 *, 0x960) + 1);
    goto block_39;
block_35:
    if (temp_r29 != 2) {
        goto block_38;
    }
    var_r3 = fn_801B4958(M2C_FIELD(arg1, u32 *, 0), M2C_FIELD(arg1, u32 *, 4), M2C_FIELD(arg0, s32 *, 0x914) * M2C_FIELD(arg0, s32 *, 0x918), ((s32)0));
    if ((s32) var_r3 == 0) {
        goto block_39;
    }
    M2C_FIELD(arg0, s32 *, 0x964) = (s32) (M2C_FIELD(arg0, s32 *, 0x964) + 1);
    goto block_39;
block_38:
    var_r3 = 0;
block_39:
    if ((s32) var_r3 == 0) {
        goto block_41;
    }
    var_r27 = 1;
    goto block_75;
block_41:
    temp_r31 = M2C_FIELD(arg0, void **, 0x1FB8);
    var_r0_4 = 0;
    temp_r3_2 = M2C_FIELD(temp_r31, s32 *, 0x74);
    if (temp_r3_2 == 4) {
        goto block_52;
    }
    if (temp_r3_2 >= 4) {
        goto block_52;
    }
    if (temp_r3_2 == 2) {
        goto block_47;
    }
    if (temp_r3_2 >= 2) {
        goto block_50;
    }
    goto block_52;
block_47:
    if (temp_r29 == 2) {
        goto block_49;
    }
    if (temp_r29 != 3) {
        goto block_52;
    }
block_49:
    var_r0_4 = 1;
    goto block_52;
block_50:
    if (temp_r29 != 3) {
        goto block_52;
    }
    var_r0_4 = 1;
block_52:
    if (var_r0_4 == 0) {
        goto block_54;
    }
    var_r27 = 1;
    goto block_75;
block_54:
    temp_r27 = (void *) (arg0 + 0xD28);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xE40) != 0) {
        goto block_56;
    }
    var_r25 = 0;
    goto block_57;
block_56:
    var_r25 = M2C_FIELD(temp_r27, s32 *, 0x164) + (M2C_FIELD(temp_r27, s32 *, 0xE4) - M2C_FIELD(temp_r27, s32 *, 0x13C));
block_57:
    temp_r12 = M2C_FIELD(temp_r27, s32 (**)(u32, s32, u32, u32), 0x18);
    temp_r26 = M2C_FIELD(temp_r27, u32 *, 0xE8);
    if (temp_r12 == NULL) {
        goto block_59;
    }
    var_r3_2 = temp_r12(arg0, temp_r29, var_r25, temp_r26);
    goto block_72;
block_59:
    if (temp_r29 != 1) {
        goto block_61;
    }
    fn_801DACBC((u32) temp_r27, var_r25, ((s32)0));
block_61:
    if (temp_r29 == 1) {
        goto block_63;
    }
    if (temp_r29 != 2) {
        goto block_64;
    }
block_63:
    var_r25 = fn_801DAC84(temp_r27, (s32) var_r25);
block_64:
    if (fn_801D97E4((void *) arg0) > 0x3E8) {
        goto block_67;
    }
    if ((s32) M2C_FIELD(temp_r31, s32 *, 0x84) < (s32) M2C_FIELD(arg0, s32 *, 0xA9C)) {
        goto block_67;
    }
    var_r3_2 = 0;
    goto block_72;
block_67:
    fn_801DA724((void *) arg0, &sp10, &sp14);
    if (sp10 >= 0) {
        goto block_69;
    }
    var_r3_2 = 0;
    goto block_72;
block_69:
    if (fn_801DF474((u32) sp10, sp14, var_r25 - ((s32) (temp_r26 * M2C_FIELD(arg0, s32 *, 0xAAC)) / (s32) M2C_FIELD(arg0, s32 *, 0xAB0)), temp_r26, ((s32)0)) == 0) {
        goto block_71;
    }
    var_r3_2 = 0;
    goto block_72;
block_71:
    var_r3_2 = 1;
    M2C_FIELD(temp_r31, s32 *, 0x84) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x84) + 1);
block_72:
    if (var_r3_2 == 0) {
        goto block_74;
    }
    var_r27 = 1;
    goto block_75;
block_74:
    var_r27 = 0;
block_75:
    temp_r26_2 = M2C_FIELD(arg0, void **, 0x1FB8);
    var_r25_2 = M2C_FIELD(temp_r26_2, s32 *, 0x74);
    if ((s32) M2C_FIELD(temp_r26_2, s32 *, 0x110) == 0) {
        goto block_83;
    }
    fn_801B5330(M2C_FIELD(temp_r26_2, void **, 0), &sp8, &spC);
    if (sp8 != 1) {
        goto block_78;
    }
    var_r25_2 = 5;
    goto block_83;
block_78:
    if ((s32) M2C_FIELD(arg0, s32 *, 0xE40) != 0) {
        goto block_81;
    }
    if (fn_801D946C((void *) arg0, 0x49) != 1) {
        goto block_81;
    }
    spC = 1;
block_81:
    if (spC != 1) {
        goto block_83;
    }
    var_r25_2 = 2;
block_83:
    if (var_r27 != 1) {
        goto block_87;
    }
    temp_r0 = M2C_FIELD(temp_r30, s32 *, 0xA4);
    if (temp_r0 == 1) {
        goto block_86;
    }
    if (temp_r0 != 2) {
        goto block_91;
    }
block_86:
    var_r25_2 = 2;
    goto block_91;
block_87:
    if (var_r25_2 != 2) {
        goto block_89;
    }
    var_r25_2 = 3;
    goto block_91;
block_89:
    if (var_r25_2 != 3) {
        goto block_91;
    }
    var_r25_2 = 5;
block_91:
    M2C_FIELD(temp_r26_2, s32 *, 0x74) = var_r25_2;
    return (u32) var_r27;
}
