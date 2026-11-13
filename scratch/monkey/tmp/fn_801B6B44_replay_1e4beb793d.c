#include "types.h"

extern s32 fn_801B48A8();                               /* extern */

u32 fn_801B6B44(u32 arg0, u32 arg1, u32 arg2) {
    u32 sp58;
    u32 sp50;
    u32 sp48;
    u32 sp40;
    u32 sp38;
    u32 sp30;
    u32 sp28;
    u32 sp20;
    u32 sp18;
    u32 sp10;
    u32 sp8;
    s32 temp_r26;
    s32 temp_r3_3;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_r25;
    s32 var_r29;
    s32 var_r3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_4;
    u32 temp_r3_6;
    u32 temp_r3_8;
    u32 temp_r4_3;
    u32 temp_r8;
    void *temp_r3_5;
    void *temp_r3_7;
    void *temp_r6;
    void *temp_r6_10;
    void *temp_r6_11;
    void *temp_r6_12;
    void *temp_r6_13;
    void *temp_r6_14;
    void *temp_r6_15;
    void *temp_r6_16;
    void *temp_r6_17;
    void *temp_r6_18;
    void *temp_r6_19;
    void *temp_r6_20;
    void *temp_r6_21;
    void *temp_r6_22;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;
    void *temp_r6_5;
    void *temp_r6_6;
    void *temp_r6_7;
    void *temp_r6_8;
    void *temp_r6_9;
    void *temp_r7;

    if (fn_801B73DC((s32) arg0) == 0) {
        goto block_2;
    }
    return fn_801B4FC4(0, -0xFCFDF4);
block_2:
    M2C_FIELD(arg0, s32 *, 0x1370) = 0;
    temp_r7 = *arg1;
    M2C_FIELD(temp_r7, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, &sp58, temp_r7);
    temp_r6 = *arg1;
    M2C_FIELD(temp_r6, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp58, temp_r6);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x358) == 0) {
        goto block_4;
    }
    goto block_13;
block_4:
    temp_r3 = fn_801B46BC(sp58, sp5C, 0x40U);
    if (temp_r3 != 0) {
        goto block_6;
    }
    goto block_13;
block_6:
    temp_r3_2 = temp_r3 + 4;
    if (fn_801B46BC(temp_r3_2, sp5C - (temp_r3_2 - sp58), -1U) != 0) {
        goto block_8;
    }
    goto block_13;
block_8:
    temp_r3_3 = fn_801B48A8();
    if (!(temp_r3_3 & 0x10)) {
        goto block_10;
    }
    M2C_FIELD(arg0, s32 *, 0x358) = 2;
    goto block_12;
block_10:
    if (temp_r3_3 == 0) {
        goto block_12;
    }
    M2C_FIELD(arg0, s32 *, 0x358) = 1;
block_12:
block_13:
    if (M2C_FIELD(arg0, s32 *, 0x358) != 2) {
        goto block_15;
    }
    return fn_801BE2DC();
block_15:
loop_16:
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x194);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1300) == 0) {
        goto block_20;
    }
    M2C_FIELD(arg0, s32 *, 0x1300) = 0;
    M2C_FIELD(arg0, s32 *, 0x1304) = (s32) (M2C_FIELD(arg0, s32 *, 0x1304) + 1);
    M2C_FIELD(arg0, s32 *, 0x25C) = (s32) (M2C_FIELD(arg0, s32 *, 0x25C) + 1);
    if (temp_r4 != 0) {
        goto block_19;
    }
    var_r29 = -2;
    goto block_33;
block_19:
    M2C_FIELD(arg0, s32 *, 0x260) = (s32) (M2C_FIELD(arg0, s32 *, 0x260) + 1);
block_20:
    if (temp_r4 != 0) {
        goto block_22;
    }
    var_r29 = -2;
    goto block_23;
block_22:
    var_r29 = -3;
block_23:
loop_24:
    M2C_FIELD(*arg1, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, &sp30);
    if (sp34 >= 4) {
        goto block_26;
    }
    temp_r6_2 = *arg1;
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp30, temp_r6_2);
    var_r25 = 0;
    goto block_29;
block_26:
    temp_r3_4 = fn_801B46BC(sp30, (u32) sp34, -1U);
    if (temp_r3_4 != 0) {
        goto block_28;
    }
    fn_801AA83C(&sp30, sp34 - 3, &sp30, &sp38);
    temp_r6_3 = *arg1;
    M2C_FIELD(temp_r6_3, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp30, temp_r6_3);
    temp_r6_4 = *arg1;
    M2C_FIELD(temp_r6_4, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp38, temp_r6_4);
    goto loop_24;
block_28:
    var_r25 = fn_801B48A8();
    fn_801AA83C(&sp30, temp_r3_4 - sp30, &sp30, &sp38);
    temp_r6_5 = *arg1;
    M2C_FIELD(temp_r6_5, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp30, temp_r6_5);
    temp_r6_6 = *arg1;
    M2C_FIELD(temp_r6_6, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp38, temp_r6_6);
block_29:
    if (var_r25 == 0) {
        goto block_33;
    }
    if (var_r25 == 0) {
        goto block_32;
    }
    var_r29 = 0;
    goto block_33;
block_32:
    M2C_FIELD(*arg1, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 4, &sp28);
    temp_r6_7 = *arg1;
    M2C_FIELD(temp_r6_7, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp28, temp_r6_7);
    if (sp2C == 4) {
        goto loop_24;
    }
block_33:
    if (var_r29 == 0) {
        goto block_35;
    }
    return fn_801B4FC4((s32) arg0, var_r29);
block_35:
    M2C_FIELD(*arg1, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, &sp50);
    temp_r6_8 = *arg1;
    M2C_FIELD(temp_r6_8, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp50, temp_r6_8);
    if (sp54 >= 4) {
        goto block_37;
    }
    var_r3 = 0;
    goto block_38;
block_37:
    var_r3 = fn_801B48A8(sp50);
block_38:
    if (var_r3 == 0) {
        goto block_65;
    }
    if (var_r3 & 3) {
        goto block_65;
    }
    if (var_r3 == 0x10) {
        goto block_53;
    }
    if (var_r3 >= 0x10) {
        goto block_46;
    }
    if (var_r3 == 8) {
        goto block_51;
    }
    if (var_r3 >= 8) {
        goto loop_16;
    }
    if (var_r3 == 4) {
        goto block_52;
    }
    goto loop_16;
block_46:
    if (var_r3 == 0x40) {
        goto block_50;
    }
    if (var_r3 >= 0x40) {
        goto loop_16;
    }
    if (var_r3 == 0x20) {
        goto block_59;
    }
    goto loop_16;
block_50:
    fn_801B64DC(arg0, arg1, M2C_ERROR(/* Read from unset register $r5 */));
    goto loop_16;
block_51:
    fn_801B6330(arg0, arg1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    goto loop_16;
block_52:
    fn_801B5EF0(arg0, arg1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    goto loop_16;
block_53:
    M2C_FIELD(*arg1, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308);
    temp_r8 = M2C_FIELD(arg0, u32 *, 0x1308);
    temp_r3_5 = arg0 + 0x1308;
    temp_r4_2 = temp_r8 & 0xFFFFFFFC;
    fn_801AA83C(temp_r3_5, (temp_r4_2 + ((s32) (((temp_r8 - temp_r4_2) * 8) + 7) >> 3) + 4) - temp_r8, temp_r3_5, &sp48);
    temp_r6_9 = *arg1;
    M2C_FIELD(temp_r6_9, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6_9);
    temp_r6_10 = *arg1;
    M2C_FIELD(temp_r6_10, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp48, temp_r6_10);
loop_54:
    M2C_FIELD(*arg1, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, &sp18);
    if (sp1C >= 4) {
        goto block_56;
    }
    temp_r6_11 = *arg1;
    M2C_FIELD(temp_r6_11, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp18, temp_r6_11);
    goto loop_16;
block_56:
    temp_r3_6 = fn_801B46BC(sp18, (u32) sp1C, -1U);
    if (temp_r3_6 != 0) {
        goto block_58;
    }
    fn_801AA83C(&sp18, sp1C - 3, &sp18, &sp20);
    temp_r6_12 = *arg1;
    M2C_FIELD(temp_r6_12, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp18, temp_r6_12);
    temp_r6_13 = *arg1;
    M2C_FIELD(temp_r6_13, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp20, temp_r6_13);
    goto loop_54;
block_58:
    fn_801B48A8();
    fn_801AA83C(&sp18, temp_r3_6 - sp18, &sp18, &sp20);
    temp_r6_14 = *arg1;
    M2C_FIELD(temp_r6_14, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp18, temp_r6_14);
    temp_r6_15 = *arg1;
    M2C_FIELD(temp_r6_15, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp20, temp_r6_15);
    goto loop_16;
block_59:
    M2C_FIELD(*arg1, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308);
    temp_r4_3 = M2C_FIELD(arg0, u32 *, 0x1308);
    temp_r26 = temp_r4_3 & 0xFFFFFFFC;
    fn_801B5D38(arg0, temp_r4_3, M2C_FIELD(arg0, u32 *, 0x130C));
    temp_r3_7 = arg0 + 0x1308;
    fn_801AA83C(temp_r3_7, (temp_r26 + ((s32) (((temp_r4_3 - temp_r26) * 8) + 7) >> 3) + 4) - M2C_FIELD(arg0, u32 *, 0x1308), temp_r3_7, &sp40);
    temp_r6_16 = *arg1;
    M2C_FIELD(temp_r6_16, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6_16);
    temp_r6_17 = *arg1;
    M2C_FIELD(temp_r6_17, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp40, temp_r6_17);
loop_60:
    M2C_FIELD(*arg1, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, &sp8);
    if (spC >= 4) {
        goto block_62;
    }
    temp_r6_18 = *arg1;
    M2C_FIELD(temp_r6_18, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp8, temp_r6_18);
    goto loop_16;
block_62:
    temp_r3_8 = fn_801B46BC(sp8, (u32) spC, -1U);
    if (temp_r3_8 != 0) {
        goto block_64;
    }
    fn_801AA83C(&sp8, spC - 3, &sp8, &sp10);
    temp_r6_19 = *arg1;
    M2C_FIELD(temp_r6_19, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp8, temp_r6_19);
    temp_r6_20 = *arg1;
    M2C_FIELD(temp_r6_20, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp10, temp_r6_20);
    goto loop_60;
block_64:
    fn_801B48A8();
    fn_801AA83C(&sp8, temp_r3_8 - sp8, &sp8, &sp10);
    temp_r6_21 = *arg1;
    M2C_FIELD(temp_r6_21, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp8, temp_r6_21);
    temp_r6_22 = *arg1;
    M2C_FIELD(temp_r6_22, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp10, temp_r6_22);
    goto loop_16;
block_65:
    return (u32) var_r29;
}