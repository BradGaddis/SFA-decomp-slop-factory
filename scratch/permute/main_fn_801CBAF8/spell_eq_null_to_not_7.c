#include "types.h"

__declspec(section ".data") extern u32 lbl_8036C1AC;

u32 fn_801CBAF8(u32 arg0) {
    s32 sp18;
    u32 sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    s32 temp_r28_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 temp_ret_3;
    s32 temp_ret_4;
    s32 var_r0;
    s32 var_r30;
    s32 var_r31;
    u32 temp_r24_5;
    u32 temp_r27;
    u32 temp_r28_3;
    u32 temp_r3_3;
    u32 temp_r5;
    u32 var_r26;
    void *temp_r24;
    void *temp_r24_2;
    void *temp_r24_3;
    void *temp_r24_4;
    void *temp_r25;
    void *temp_r25_2;
    void *temp_r25_3;
    void *temp_r28;
    void *temp_r4;
    void *var_r25;

    u8 *sp1C;
    if (fn_801D946C((void *) arg0, 6) != 0) {
        goto block_2;
    }
    return 0U;
block_2:
    if (fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x2008)) != 1) {
        goto block_4;
    }
    return 0U;
block_4:
    temp_r28 = M2C_FIELD(arg0, void **, 0x1FFC);
    var_r30 = 0;
    temp_r3 = fn_801CD020(arg0, M2C_FIELD(arg0, u32 *, 0x2004), (u32) &sp18);
    if (temp_r3 == 0) {
        goto block_6;
    }
    var_r31 = temp_r3;
    goto block_11;
block_6:
    var_r30 = (int) (sp1C);
    M2C_FIELD(temp_r28, M2C_UNK (**)(u32, s32, u32 *), 0x3C)(arg0, sp18, &sp14);
    temp_r3_2 = fn_801CCCC0(arg0, M2C_FIELD(arg0, u32 *, 0x2004), sp14);
    var_r31 = 0;
    if (temp_r3_2 == 0) {
        goto block_8;
    }
    var_r31 = temp_r3_2;
block_8:
    if (var_r31 == 0) {
        goto block_10;
    }
    goto block_11;
block_10:
    temp_r24 = M2C_FIELD(arg0, void **, 0x1FFC);
    fn_801CCAF8((void *) arg0, (s32) M2C_FIELD(arg0, u32 *, 0x2004), &sp8);
    fn_801CC770(sp8, (u32) &spC, (u32) &sp10);
    temp_ret = fn_801CC744();
    M2C_FIELD(arg0, u32 *, 0x9B4) = (u32) (u64) temp_ret;
    M2C_FIELD(arg0, s32 *, 0x9B0) = temp_ret;
    temp_ret_2 = fn_801CC744();
    M2C_FIELD(arg0, u32 *, 0x9BC) = (u32) (u64) temp_ret_2;
    M2C_FIELD(arg0, s32 *, 0x9B8) = temp_ret_2;
    fn_801CC770(M2C_FIELD(temp_r24, u32 *, 4), (u32) &spC, (u32) &sp10);
    temp_ret_3 = fn_801CC744();
    M2C_FIELD(arg0, u32 *, 0x9CC) = (u32) (u64) temp_ret_3;
    M2C_FIELD(arg0, s32 *, 0x9C8) = temp_ret_3;
    temp_ret_4 = fn_801CC744();
    M2C_FIELD(arg0, u32 *, 0x9D4) = (u32) (u64) temp_ret_4;
    M2C_FIELD(arg0, s32 *, 0x9D0) = temp_ret_4;
block_11:
    temp_r28_2 = M2C_FIELD(arg0, s32 *, 0x2008);
    temp_r27 = M2C_FIELD(arg0, u32 *, 0x2004);
    if (fn_801CCA08((void *) arg0, temp_r28_2) == 1) {
        goto block_15;
    }
    if (fn_801CCA08((void *) arg0, (s32) temp_r27) != 1) {
        goto block_15;
    }
    if (fn_801A2E28(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1FFC), void **, 0)) != 3) {
        goto block_15;
    }
    fn_801CCA18((void *) arg0, temp_r28_2, 1);
block_15:
    temp_r24_2 = M2C_FIELD(arg0, void **, 0x1FFC);
    temp_r25 = M2C_FIELD(temp_r24_2, void **, 0);
    temp_r28_3 = fn_801A2E28(temp_r25);
    var_r26 = fn_801A2558((s32) temp_r25);
    if (var_r26 == 0) {
        goto block_17;
    }
    lbl_8036C1AC = var_r26;
block_17:
    if (fn_801D946C((void *) arg0, 0x1A) != 0) {
        goto block_19;
    }
    var_r26 = 0;
block_19:
    if ((s32) var_r26 == -1) {
        goto block_25;
    }
    if ((s32) var_r26 >= -1) {
        goto block_23;
    }
    if ((s32) var_r26 >= -2) {
        goto block_26;
    }
    goto block_27;
block_23:
    if ((s32) var_r26 >= 1) {
        goto block_27;
    }
    goto block_28;
block_25:
    fn_801CEB3C((s32) arg0, -0xFFF3F8);
    goto block_28;
block_26:
    fn_801CEB3C((s32) arg0, -0xFFF3F7);
    goto block_28;
block_27:
    fn_801CEB3C((s32) arg0, -0xFFF3F9);
block_28:
    if ((s32) temp_r28_3 == 4) {
        goto block_30;
    }
    if ((s32) temp_r28_3 != 5) {
        goto block_31;
    }
block_30:
    fn_801DC8B8(arg0 + 0x1018, 0);
block_31:
    if ((s32) temp_r28_3 == 5) {
        goto block_33;
    }
    if ((s32) var_r26 == 0) {
        goto block_34;
    }
block_33:
    fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x2008), 1);
block_34:
    if (fn_801CC9E8((void *) arg0, (s32) M2C_FIELD(arg0, u32 *, 0x2004)) != 1) {
        goto block_38;
    }
    if (var_r30 != 0) {
        goto block_38;
    }
    fn_801A23DC(temp_r25);
    if ((s32) M2C_FIELD(temp_r24_2, s32 *, 0x48) != 0) {
        goto block_38;
    }
    fn_801CC9F8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x2008), 1);
block_38:
    temp_r3_3 = M2C_FIELD(arg0, u32 *, 0x34C8);
    temp_r4 = M2C_FIELD(arg0, void **, 0x1FFC);
    if (temp_r3_3 != 0U) {
        goto block_40;
    }
    var_r25 = NULL;
    goto block_43;
block_40:
    if ((s32) M2C_FIELD(temp_r4, s32 *, 0x40) <= 0) {
        goto block_42;
    }
    var_r25 = NULL;
    goto block_43;
block_42:
    var_r25 = (void *) (temp_r3_3 + 0xD0C);
block_43:
    if (var_r25 == NULL) {
        goto block_51;
    }
    if ((s32) M2C_FIELD(var_r25, s32 *, 0) != 0) {
        goto block_51;
    }
    temp_r24_3 = M2C_FIELD(temp_r4, void **, 0);
    temp_r3_4 = fn_801A2E28(temp_r24_3);
    if (temp_r3_4 == 0) {
        goto block_47;
    }
    if (temp_r3_4 != 1) {
        goto block_48;
    }
block_47:
    var_r0 = 0;
    goto block_49;
block_48:
    var_r0 = 1;
block_49:
    if (!var_r0) {
        goto block_51;
    }
    M2C_FIELD(var_r25, u32 *, 0x10) = fn_801A2884((s32) temp_r24_3);
    M2C_FIELD(var_r25, u32 *, 0x14) = fn_801A28DC((s32) temp_r24_3);
    M2C_FIELD(var_r25, u32 *, 0xC) = fn_801A282C((s32) temp_r24_3);
    M2C_FIELD(var_r25, s32 *, 4) = (s32) ((s32) (M2C_FIELD(var_r25, u32 *, 0x10) * M2C_FIELD(var_r25, u32 *, 0xC) * 9) / 16);
    M2C_FIELD(var_r25, s32 *, 8) = 1;
    M2C_FIELD(var_r25, s32 *, 0) = 1;
block_51:
    temp_r25_2 = M2C_FIELD(arg0, void **, 0x1FFC);
    temp_r24_4 = M2C_FIELD(temp_r25_2, void **, 0);
    temp_r3_5 = fn_801D946C((void *) arg0, 0x1B);
    if ((s32) M2C_FIELD(temp_r25_2, s32 *, 0x44) == temp_r3_5) {
        goto block_53;
    }
    M2C_FIELD(temp_r25_2, s32 *, 0x44) = temp_r3_5;
    fn_801A264C((s32) temp_r24_4, temp_r3_5);
block_53:
    temp_r25_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1FFC), void **, 0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xF1C) != (s32) M2C_FIELD(arg0, s32 *, 0xF20)) {
        goto block_57;
    }
    temp_r24_5 = fn_801A28DC((s32) temp_r25_3);
    temp_r5 = fn_801A2884((s32) temp_r25_3);
    if ((s32) temp_r24_5 <= 0) {
        goto block_57;
    }
    if ((s32) temp_r5 <= 0) {
        goto block_57;
    }
    fn_801CDD58(arg0, temp_r24_5, temp_r5);
block_57:
    return (u32) var_r31;
}
