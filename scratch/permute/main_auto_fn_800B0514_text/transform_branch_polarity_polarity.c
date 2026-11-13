#include "types.h"

extern u8 *lbl_80386070;
extern const f32 lbl_80388F78;

u32 fn_800B0514(u32 arg0, u32 arg1, u32 arg2) {
    f32 sp24;
    void *sp8;
    s32 temp_r0_6;
    s32 temp_r0_8;
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_12;
    u32 temp_r0_13;
    u32 temp_r0_15;
    u32 temp_r0_17;
    u32 temp_r0_18;
    u32 temp_r0_20;
    u32 temp_r0_22;
    u32 temp_r0_23;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_7;
    u32 temp_r0_9;
    u32 temp_r3;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_12;
    u32 temp_r3_13;
    u32 temp_r3_14;
    u32 temp_r3_15;
    u32 temp_r3_16;
    u32 temp_r3_17;
    u32 temp_r3_18;
    u32 temp_r3_19;
    u32 temp_r3_20;
    u32 temp_r3_21;
    u32 temp_r3_24;
    u32 temp_r3_25;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 var_ctr;
    u32 var_r22_2;
    u32 var_r26;
    u32 var_r26_2;
    u32 var_r26_3;
    u32 var_r26_4;
    u32 var_r27;
    u32 var_r27_3;
    u32 var_r27_4;
    u32 var_r27_5;
    u32 var_r27_6;
    u32 var_r28;
    u32 var_r29;
    u32 var_r30;
    u32 var_r30_2;
    u8 temp_r0_14;
    u8 temp_r0_16;
    u8 temp_r0_19;
    u8 temp_r0_21;
    u8 temp_r0_2;
    u8 temp_r0_3;
    void *temp_r22;
    void *temp_r24;
    void *temp_r24_2;
    void *temp_r24_3;
    void *temp_r24_4;
    void *temp_r26;
    void *temp_r26_2;
    void *temp_r26_3;
    void *temp_r3_22;
    void *temp_r3_23;
    void *temp_r3_2;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r5;
    u8 *var_r22;
    u8 *var_r23;
    u8 *var_r23_2;
    u8 *var_r23_3;
    u8 *var_r23_4;
    u8 *var_r23_5;
    u8 *var_r25;
    u8 *var_r25_2;
    u8 *var_r25_3;
    u8 *var_r25_4;
    u8 *var_r27_2;
    u8 *var_r3;
    u8 *var_r4;


    if ((void *) lbl_80386070 != NULL) {
        goto block_2;
    }
    return 0U;
block_2:
    *((s32 *) &var_r28) = arg1;
    var_r29 = 0;
    M2C_FIELD(arg0, u8 **, 0x20) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x20) + arg0);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x18) == 0U) {
        goto block_20;
    }
    M2C_FIELD(arg0, u8 **, 0x1C) = (u8 *) (M2C_FIELD(arg0, u8 **, 0x1C) + arg0);
    temp_r26 = M2C_FIELD(lbl_80386070, void **, 0x1CC);
    if (!(temp_r26 == NULL)) {
        return 1U;
    }
        goto block_5;
        }
        var_r27 = M2C_FIELD(lbl_80386070, u32 *, 0x1C8);
        block_5:
        var_r30 = 0U;
        M2C_FIELD(lbl_80386070, u32 *, 0x1C8) = (u32) M2C_FIELD(arg0, u32 *, 0x18);
        M2C_FIELD(lbl_80386070, void **, 0x1CC) = (void *) M2C_FIELD(arg0, void **, 0x1C);
        var_r22 = M2C_FIELD(lbl_80386070, void **, 0x1CC);
        goto loop_12;
        block_6:
        temp_r0 = M2C_FIELD(var_r22, u32 *, 4);
        if (temp_r0 == 0U) {
        goto block_11;
        }
        M2C_FIELD(var_r22, u32 *, 4) = (u32) (temp_r0 + arg0);
        temp_r0_2 = M2C_FIELD(var_r22, u8 *, 0);
        if ((s32) temp_r0_2 == 0) {
        goto block_10;
        }
        if ((s32) temp_r0_2 < 0) {
        goto block_11;
        }
        goto block_11;
        block_10:
        fn_801776B8();
        fn_80160A74((s32) M2C_FIELD(var_r22, u32 *, 4), arg1 + (var_r30 + 1));
        block_11:
        var_r30 += 1;
        var_r22 += 8;
        loop_12:
        if (var_r30 < (u32) M2C_FIELD(arg0, u32 *, 0x18)) {
        goto block_6;
        }
        if (temp_r26 == NULL) {
        goto block_20;
        }
        var_r4 = temp_r26;
        var_r3 = M2C_FIELD(lbl_80386070, void **, 0x1CC);
        var_ctr = var_r27;
        if ((s32) var_r27 <= 0) {
        goto block_20;
        }
        loop_15:
        if ((u32) M2C_FIELD(var_r4, u32 *, 4) == 0U) {
        goto block_17;
        }
        M2C_FIELD(var_r3, u8 *, 0) = (u8) M2C_FIELD(var_r4, u8 *, 0);
        M2C_FIELD(var_r3, u8 *, 1) = (u8) M2C_FIELD(var_r4, u8 *, 1);
        M2C_FIELD(var_r3, u8 *, 2) = (u8) M2C_FIELD(var_r4, u8 *, 2);
        M2C_FIELD(var_r3, u8 *, 3) = (u8) M2C_FIELD(var_r4, u8 *, 3);
        M2C_FIELD(var_r3, u32 *, 4) = (u32) M2C_FIELD(var_r4, u32 *, 4);
        block_17:
        if ((u32) M2C_FIELD(var_r3, u32 *, 4) != 0U) {
        goto block_19;
        }
        loop_18:
        goto loop_18;
        block_19:
        var_r3 += 8;
        var_r4 += 8;
        var_ctr -= 1;
        if (var_ctr != 0U) {
        goto loop_15;
        }
        block_20:
        var_r27_2 = M2C_FIELD(arg0, void **, 0x20);
        var_r30_2 = 0U;
        goto loop_164;
        block_21:
        M2C_FIELD(var_r27_2, u8 **, 4) = (u8 *) (M2C_FIELD(var_r27_2, u8 **, 4) + arg0);
        temp_r0_3 = M2C_FIELD(var_r27_2, u8 *, 0);
        if (temp_r0_3 > 0x14U) {
        goto block_163;
        }
        switch (temp_r0_3) {  /* jump table: jumptable_80249658 */
        case 8:
        temp_r26_2 = M2C_FIELD(var_r27_2, void **, 4);
        temp_r0_4 = M2C_FIELD(temp_r26_2, u32 *, 0xC);
        if (temp_r0_4 == 0U) {
        goto block_25;
        }
        M2C_FIELD(temp_r26_2, u32 *, 0xC) = (u32) (temp_r0_4 + arg0);
        block_25:
        if ((u32) M2C_FIELD(arg0, u32 *, 0x18) == 0U) {
        goto block_27;
        }
        M2C_FIELD(temp_r26_2, u32 *, 0) = (u32) (M2C_FIELD(temp_r26_2, u32 *, 0) + arg1);
        fn_80177F4C(&sp8, *(M2C_FIELD(lbl_80386070, u8 **, 0x1CC) + ((M2C_FIELD(temp_r26_2, u32 *, 4) * 8) - 4)));
        goto block_28;
        block_27:
        M2C_FIELD(temp_r26_2, u32 *, 4) = (u32) (M2C_FIELD(temp_r26_2, u32 *, 4) + arg0);
        M2C_FIELD(temp_r26_2, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r26_2, s32 *, 0x10) + arg0);
        M2C_FIELD(temp_r26_2, u32 *, 8) = (u32) (M2C_FIELD(temp_r26_2, u32 *, 8) + arg0);
        temp_r0_5 = M2C_FIELD(temp_r26_2, u32 *, 0);
        M2C_FIELD(temp_r26_2, u32 *, 0) = var_r28;
        var_r28 += 1;
        fn_80160A74(temp_r0_5 + arg0, (s32) M2C_FIELD(temp_r26_2, u32 *, 0));
        fn_80177F4C(&sp8, (void *) M2C_FIELD(temp_r26_2, u32 *, 4));
        block_28:
        sp24 = lbl_80388F78;
        temp_r0_6 = (s32) M2C_FIELD(sp8, u16 *, 2) >> 1;
        if ((u32) temp_r0_6 <= var_r29) {
        goto block_163;
        }
        var_r29 = (u32) temp_r0_6;
        goto block_163;
        case 15:
        case 16:
        temp_r5 = M2C_FIELD(var_r27_2, void **, 4);
        if ((u32) M2C_FIELD(arg0, u32 *, 0x18) != 0U) {
        goto block_32;
        }
        M2C_FIELD(temp_r5, u32 *, 8) = (u32) (M2C_FIELD(temp_r5, u32 *, 8) + arg0);
        block_32:
        temp_r0_7 = M2C_FIELD(temp_r5, u32 *, 0xC);
        if (temp_r0_7 == 0U) {
        goto block_34;
        }
        M2C_FIELD(temp_r5, u32 *, 0xC) = (u32) (temp_r0_7 + arg0);
        block_34:
        if ((u8) M2C_FIELD(var_r27_2, u8 *, 0) != 0xF) {
        goto block_163;
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x18) == 0U) {
        goto block_37;
        }
        fn_80177F4C(&sp8, *(M2C_FIELD(lbl_80386070, u8 **, 0x1CC) + ((M2C_FIELD(temp_r5, u32 *, 4) * 8) - 4)));
        goto block_38;
        block_37:
        M2C_FIELD(temp_r5, u32 *, 4) = (u32) (M2C_FIELD(temp_r5, u32 *, 4) + arg0);
        M2C_FIELD(temp_r5, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r5, s32 *, 0x10) + arg0);
        fn_80177F4C(&sp8, (void *) M2C_FIELD(temp_r5, u32 *, 4));
        block_38:
        sp24 = lbl_80388F78;
        temp_r0_8 = (s32) M2C_FIELD(sp8, u16 *, 2) >> 1;
        if ((u32) temp_r0_8 <= var_r29) {
        goto block_163;
        }
        var_r29 = (u32) temp_r0_8;
        goto block_163;
        case 9:
        case 18:
        temp_r4 = M2C_FIELD(var_r27_2, void **, 4);
        temp_r0_9 = M2C_FIELD(temp_r4, u32 *, 4);
        if (temp_r0_9 == 0) {
        goto block_42;
        }
        M2C_FIELD(temp_r4, u32 *, 4) = (u32) (temp_r0_9 + arg0);
        block_42:
        temp_r3 = M2C_FIELD(temp_r4, u32 *, 0);
        if (temp_r3 == 0) {
        goto block_163;
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x18) == 0U) {
        goto block_45;
        }
        M2C_FIELD(temp_r4, u32 *, 0) = (u32) (temp_r3 + arg1);
        goto block_163;
        block_45:
        M2C_FIELD(temp_r4, u32 *, 0) = var_r28;
        var_r28 += 1;
        fn_80160A74(temp_r3 + arg0, (s32) M2C_FIELD(temp_r4, u32 *, 0));
        goto block_163;
        case 14:
        temp_r3_2 = M2C_FIELD(var_r27_2, void **, 4);
        temp_r0_10 = M2C_FIELD(temp_r3_2, u32 *, 4);
        if (temp_r0_10 == 0) {
        goto block_163;
        }
        M2C_FIELD(temp_r3_2, u32 *, 4) = (u32) (temp_r0_10 + arg0);
        goto block_163;
        case 10:
        temp_r4_2 = M2C_FIELD(var_r27_2, void **, 4);
        temp_r3_3 = M2C_FIELD(temp_r4_2, u32 *, 0);
        if (temp_r3_3 == 0) {
        goto block_163;
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x18) == 0U) {
        goto block_51;
        }
        M2C_FIELD(temp_r4_2, u32 *, 0) = (u32) (temp_r3_3 + arg1);
        goto block_163;
        block_51:
        M2C_FIELD(temp_r4_2, u32 *, 0) = var_r28;
        var_r28 += 1;
        fn_80160A74(temp_r3_3 + arg0, (s32) M2C_FIELD(temp_r4_2, u32 *, 0));
        goto block_163;
        case 11:
        temp_r26_3 = M2C_FIELD(var_r27_2, void **, 4);
        temp_r0_11 = M2C_FIELD(temp_r26_3, u32 *, 4);
        if (temp_r0_11 == 0) {
        goto block_54;
        }
        M2C_FIELD(temp_r26_3, u32 *, 4) = (u32) (temp_r0_11 + arg0);
        block_54:
        temp_r3_4 = M2C_FIELD(temp_r26_3, u32 *, 0);
        if (temp_r3_4 == 0) {
        goto block_163;
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x18) == 0U) {
        goto block_57;
        }
        M2C_FIELD(temp_r26_3, u32 *, 0) = (u32) (temp_r3_4 + arg1);
        goto block_58;
        block_57:
        M2C_FIELD(temp_r26_3, u32 *, 0) = var_r28;
        var_r28 += 1;
        fn_80160A74(temp_r3_4 + arg0, (s32) M2C_FIELD(temp_r26_3, u32 *, 0));
        block_58:
        var_r23 = temp_r26_3;
        var_r22_2 = 0U;
        goto loop_63;
        block_59:
        if ((u32) M2C_FIELD(arg0, u32 *, 0x18) == 0U) {
        goto block_61;
        }
        M2C_FIELD(var_r23, u32 *, 0x10) = (u32) (M2C_FIELD(var_r23, u32 *, 0x10) + arg1);
        goto block_62;
        block_61:
        temp_r0_12 = M2C_FIELD(var_r23, u32 *, 0x10);
        M2C_FIELD(var_r23, u32 *, 0x10) = var_r28;
        var_r28 += 1;
        fn_80160A74(temp_r0_12 + arg0, (s32) M2C_FIELD(var_r23, u32 *, 0x10));
        block_62:
        var_r23 += 4;
        var_r22_2 += 1;
        loop_63:
        if (var_r22_2 < (u32) M2C_FIELD(temp_r26_3, u32 *, 0xC)) {
        goto block_59;
        }
        fn_80160F48((s32) M2C_FIELD(temp_r26_3, u32 *, 0), -1, lbl_80386070 + 0x40, lbl_80386070 + 0x44);
        temp_r0_13 = M2C_FIELD(lbl_80386070, u32 *, 0x40);
        if (temp_r0_13 == 0) {
        goto block_87;
        }
        temp_r3_5 = fn_8015FFD4(temp_r0_13 * 0xC);
        M2C_FIELD(temp_r26_3, u32 *, 0x54) = temp_r3_5;
        if (temp_r3_5 != 0) {
        goto block_87;
        }
        if ((void *) lbl_80386070 == NULL) {
        goto block_86;
        }
        var_r25 = M2C_FIELD(arg0, void **, 0x20);
        var_r26 = 0U;
        goto loop_85;
        block_68:
        temp_r0_14 = M2C_FIELD(var_r25, u8 *, 0);
        temp_r24 = M2C_FIELD(var_r25, void **, 4);
        if ((s32) temp_r0_14 == 0xB) {
        goto block_74;
        }
        if ((s32) temp_r0_14 >= 0xB) {
        goto block_72;
        }
        if ((s32) temp_r0_14 >= 8) {
        goto block_83;
        }
        goto block_84;
        block_72:
        if ((s32) temp_r0_14 == 0x12) {
        goto block_83;
        }
        goto block_84;
        block_74:
        temp_r3_6 = M2C_FIELD(temp_r24, u32 *, 0x54);
        if (temp_r3_6 == 0U) {
        goto block_76;
        }
        fn_80160030((s32) temp_r3_6);
        block_76:
        temp_r3_7 = M2C_FIELD(temp_r24, u32 *, 0x58);
        if (temp_r3_7 == 0U) {
        goto block_78;
        }
        fn_80160030((s32) temp_r3_7);
        block_78:
        var_r23_2 = temp_r24;
        var_r27_3 = 0U;
        goto loop_82;
        block_79:
        temp_r3_8 = M2C_FIELD(var_r23_2, u32 *, 0x10);
        if (temp_r3_8 == 0) {
        goto block_81;
        }
        fn_80160B24(temp_r3_8);
        block_81:
        var_r23_2 += 4;
        var_r27_3 += 1;
        loop_82:
        if (var_r27_3 < (u32) M2C_FIELD(temp_r24, u32 *, 0xC)) {
        goto block_79;
        }
        block_83:
        fn_80160B24(M2C_FIELD(temp_r24, u32 *, 0));
        block_84:
        var_r26 += 1;
        var_r25 += 0x30;
        loop_85:
        if (var_r26 < (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
        goto block_68;
        }
        block_86:
        return 3U;
        block_87:
        temp_r0_15 = M2C_FIELD(lbl_80386070, u32 *, 0x44);
        if (temp_r0_15 == 0) {
        goto block_163;
        }
        temp_r3_9 = fn_8015FFD4(temp_r0_15 * 0xC);
        M2C_FIELD(temp_r26_3, u32 *, 0x58) = temp_r3_9;
        if (temp_r3_9 != 0) {
        goto block_163;
        }
        if ((void *) lbl_80386070 == NULL) {
        goto block_109;
        }
        var_r25_2 = M2C_FIELD(arg0, void **, 0x20);
        var_r26_2 = 0U;
        goto loop_108;
        block_91:
        temp_r0_16 = M2C_FIELD(var_r25_2, u8 *, 0);
        temp_r24_2 = M2C_FIELD(var_r25_2, void **, 4);
        if ((s32) temp_r0_16 == 0xB) {
        goto block_97;
        }
        if ((s32) temp_r0_16 >= 0xB) {
        goto block_95;
        }
        if ((s32) temp_r0_16 >= 8) {
        goto block_106;
        }
        goto block_107;
        block_95:
        if ((s32) temp_r0_16 == 0x12) {
        goto block_106;
        }
        goto block_107;
        block_97:
        temp_r3_10 = M2C_FIELD(temp_r24_2, u32 *, 0x54);
        if (temp_r3_10 == 0U) {
        goto block_99;
        }
        fn_80160030((s32) temp_r3_10);
        block_99:
        temp_r3_11 = M2C_FIELD(temp_r24_2, u32 *, 0x58);
        if (temp_r3_11 == 0U) {
        goto block_101;
        }
        fn_80160030((s32) temp_r3_11);
        block_101:
        var_r23_3 = temp_r24_2;
        var_r27_4 = 0U;
        goto loop_105;
        block_102:
        temp_r3_12 = M2C_FIELD(var_r23_3, u32 *, 0x10);
        if (temp_r3_12 == 0) {
        goto block_104;
        }
        fn_80160B24(temp_r3_12);
        block_104:
        var_r23_3 += 4;
        var_r27_4 += 1;
        loop_105:
        if (var_r27_4 < (u32) M2C_FIELD(temp_r24_2, u32 *, 0xC)) {
        goto block_102;
        }
        block_106:
        fn_80160B24(M2C_FIELD(temp_r24_2, u32 *, 0));
        block_107:
        var_r26_2 += 1;
        var_r25_2 += 0x30;
        loop_108:
        if (var_r26_2 < (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
        goto block_91;
        }
        block_109:
        return 4U;
        case 20:
        temp_r0_17 = M2C_FIELD(temp_r22, u32 *, 4);
        temp_r22 = M2C_FIELD(var_r27_2, void **, 4);
        if (temp_r0_17 == 0) {
        goto block_112;
        }
        M2C_FIELD(temp_r22, u32 *, 4) = (u32) (temp_r0_17 + arg0);
        block_112:
        temp_r3_13 = M2C_FIELD(temp_r22, u32 *, 0);
        if (temp_r3_13 == 0) {
        goto block_163;
        }
        fn_80160F48((s32) temp_r3_13, -1, lbl_80386070 + 0x40, lbl_80386070 + 0x44);
        temp_r0_18 = M2C_FIELD(lbl_80386070, u32 *, 0x40);
        if (temp_r0_18 == 0) {
        goto block_136;
        }
        temp_r3_14 = fn_8015FFD4(temp_r0_18 * 0xC);
        M2C_FIELD(temp_r22, u32 *, 0x54) = temp_r3_14;
        if (temp_r3_14 != 0) {
        goto block_136;
        }
        if ((void *) lbl_80386070 == NULL) {
        goto block_135;
        }
        var_r25_3 = M2C_FIELD(arg0, void **, 0x20);
        var_r26_3 = 0U;
        goto loop_134;
        block_117:
        temp_r0_19 = M2C_FIELD(var_r25_3, u8 *, 0);
        temp_r24_3 = M2C_FIELD(var_r25_3, void **, 4);
        if ((s32) temp_r0_19 == 0xB) {
        goto block_123;
        }
        if ((s32) temp_r0_19 >= 0xB) {
        goto block_121;
        }
        if ((s32) temp_r0_19 >= 8) {
        goto block_132;
        }
        goto block_133;
        block_121:
        if ((s32) temp_r0_19 == 0x12) {
        goto block_132;
        }
        goto block_133;
        block_123:
        temp_r3_15 = M2C_FIELD(temp_r24_3, u32 *, 0x54);
        if (temp_r3_15 == 0U) {
        goto block_125;
        }
        fn_80160030((s32) temp_r3_15);
        block_125:
        temp_r3_16 = M2C_FIELD(temp_r24_3, u32 *, 0x58);
        if (temp_r3_16 == 0U) {
        goto block_127;
        }
        fn_80160030((s32) temp_r3_16);
        block_127:
        var_r23_4 = temp_r24_3;
        var_r27_5 = 0U;
        goto loop_131;
        block_128:
        temp_r3_17 = M2C_FIELD(var_r23_4, u32 *, 0x10);
        if (temp_r3_17 == 0) {
        goto block_130;
        }
        fn_80160B24(temp_r3_17);
        block_130:
        var_r23_4 += 4;
        var_r27_5 += 1;
        loop_131:
        if (var_r27_5 < (u32) M2C_FIELD(temp_r24_3, u32 *, 0xC)) {
        goto block_128;
        }
        block_132:
        fn_80160B24(M2C_FIELD(temp_r24_3, u32 *, 0));
        block_133:
        var_r26_3 += 1;
        var_r25_3 += 0x30;
        loop_134:
        if (var_r26_3 < (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
        goto block_117;
        }
        block_135:
        return 3U;
        block_136:
        temp_r0_20 = M2C_FIELD(lbl_80386070, u32 *, 0x44);
        if (temp_r0_20 == 0) {
        goto block_163;
        }
        temp_r3_18 = fn_8015FFD4(temp_r0_20 * 0xC);
        M2C_FIELD(temp_r22, u32 *, 0x58) = temp_r3_18;
        if (temp_r3_18 != 0) {
        goto block_163;
        }
        if ((void *) lbl_80386070 == NULL) {
        goto block_158;
        }
        var_r25_4 = M2C_FIELD(arg0, void **, 0x20);
        var_r26_4 = 0U;
        goto loop_157;
        block_140:
        temp_r0_21 = M2C_FIELD(var_r25_4, u8 *, 0);
        temp_r24_4 = M2C_FIELD(var_r25_4, void **, 4);
        if ((s32) temp_r0_21 == 0xB) {
        goto block_146;
        }
        if ((s32) temp_r0_21 >= 0xB) {
        goto block_144;
        }
        if ((s32) temp_r0_21 >= 8) {
        goto block_155;
        }
        goto block_156;
        block_144:
        if ((s32) temp_r0_21 == 0x12) {
        goto block_155;
        }
        goto block_156;
        block_146:
        temp_r3_19 = M2C_FIELD(temp_r24_4, u32 *, 0x54);
        if (temp_r3_19 == 0U) {
        goto block_148;
        }
        fn_80160030((s32) temp_r3_19);
        block_148:
        temp_r3_20 = M2C_FIELD(temp_r24_4, u32 *, 0x58);
        if (temp_r3_20 == 0U) {
        goto block_150;
        }
        fn_80160030((s32) temp_r3_20);
        block_150:
        var_r23_5 = temp_r24_4;
        var_r27_6 = 0U;
        goto loop_154;
        block_151:
        temp_r3_21 = M2C_FIELD(var_r23_5, u32 *, 0x10);
        if (temp_r3_21 == 0) {
        goto block_153;
        }
        fn_80160B24(temp_r3_21);
        block_153:
        var_r23_5 += 4;
        var_r27_6 += 1;
        loop_154:
        if (var_r27_6 < (u32) M2C_FIELD(temp_r24_4, u32 *, 0xC)) {
        goto block_151;
        }
        block_155:
        fn_80160B24(M2C_FIELD(temp_r24_4, u32 *, 0));
        block_156:
        var_r26_4 += 1;
        var_r25_4 += 0x30;
        loop_157:
        if (var_r26_4 < (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
        goto block_140;
        }
        block_158:
        return 4U;
        case 17:
        temp_r3_22 = M2C_FIELD(var_r27_2, void **, 4);
        temp_r0_22 = M2C_FIELD(temp_r3_22, u32 *, 0x14);
        if (temp_r0_22 == 0U) {
        goto block_163;
        }
        M2C_FIELD(temp_r3_22, u32 *, 0x14) = (u32) (temp_r0_22 + arg0);
        goto block_163;
        case 2:
        temp_r3_23 = M2C_FIELD(var_r27_2, void **, 4);
        temp_r0_23 = M2C_FIELD(temp_r3_23, u32 *, 8);
        if (temp_r0_23 == 0U) {
        goto block_163;
        }
        M2C_FIELD(temp_r3_23, u32 *, 8) = (u32) (temp_r0_23 + arg0);
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 12:
        case 13:
        case 19:
        block_163:
        var_r30_2 += 1;
        var_r27_2 += 0x30;
        loop_164:
        if (var_r30_2 < (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
        goto block_21;
        }
        if (arg2 == 0) {
        goto block_167;
        }
        M2C_FIELD(arg2, M2C_UNK *, 0) = var_r29;
        goto block_173;
        block_167:
        if (var_r29 == 0) {
        goto block_173;
        }
        temp_r3_24 = fn_8015FFD4(var_r29 << 7);
        M2C_FIELD(arg0, u32 *, 8) = temp_r3_24;
        if (temp_r3_24 != 0) {
        goto block_170;
block_170:
    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_25 = fn_8015FFD4((var_r29 * 2) << 5);
    M2C_FIELD(arg0, u32 *, 0xC) = temp_r3_25;
    if (temp_r3_25 != 0) {
        goto block_172;
    }
    fn_80160030(M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), s32 *, 8));
    return 2U;
block_172:
    fn_800B0074(arg0);
block_173:
    return 0U;
    }
}
