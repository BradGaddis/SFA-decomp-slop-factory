#include "types.h"

extern M2C_UNK fn_801B48A8();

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
extern u8 temp_r4_2[];
    s32 var_r25;
    s32 var_r29;
    s32 var_r3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r4_3;
    u32 temp_r8;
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
    temp_r6_19 * void;
    void *temp_r6_20;
    temp_r6_21 * void;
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

    u32 sp5C;
    u32 sp34;
    u32 sp2C;
    u32 sp54;
    u32 sp1C;
    if (fn_801B73DC((s32) arg0) != 0) {
        return fn_801B4FC4(0, -0xFCFDF4);
    }
    M2C_FIELD(arg0, s32 *, 0x1370) = 0;
    temp_r7 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r7, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, &sp58, temp_r7);
    temp_r6 = M2C_FIELD(arg1, M2C_UNK *, 0);
    M2C_FIELD(temp_r6, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp58, temp_r6);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x358) != 0) {

    } else {
        temp_r3 = fn_801B46BC(sp58, sp5C, 0x40U);
        if (temp_r3 == 0) {

        } else {
            temp_r3_2 = temp_r3 + 4;
            if (fn_801B46BC(temp_r3_2, sp5C - (temp_r3_2 - sp58), -1U) == 0) {

            } else {
                temp_r3_3 = fn_801B48A8();
                if (temp_r3_3 & 0x10) {
                    M2C_FIELD(arg0, s32 *, 0x358) = 2;
                } else if (temp_r3_3 != 0) {
                    M2C_FIELD(arg0, s32 *, 0x358) = 1;
                }
            }
        }
    }
    if (M2C_FIELD(arg0, s32 *, 0x358) == 2) {
        return fn_801BE2DC();
    }
loop_16:
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x194);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1300) != 0) {
        M2C_FIELD(arg0, s32 *, 0x1300) = 0;
        M2C_FIELD(arg0, s32 *, 0x1304) = (s32) (M2C_FIELD(arg0, s32 *, 0x1304) + 1);
        M2C_FIELD(arg0, s32 *, 0x25C) = (s32) (M2C_FIELD(arg0, s32 *, 0x25C) + 1);
        if (temp_r4 == 0) {
            var_r29 = -2;
        } else {
            M2C_FIELD(arg0, s32 *, 0x260) = (s32) (M2C_FIELD(arg0, s32 *, 0x260) + 1);
            goto block_20;
        }
    } else {
block_20:
        if (temp_r4 == 0) {
            var_r29 = -2;
        } else {
            var_r29 = -3;
        }
loop_24:
        M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, &sp30);
        if (sp34 < 4) {
            temp_r6_2 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
            M2C_FIELD(temp_r6_2, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp30, temp_r6_2);
            var_r25 = 0;
        } else {
            temp_r3_4 = fn_801B46BC(sp30, (u32) sp34, -1U);
            if (temp_r3_4 == 0) {
                fn_801AA83C((u32) &sp30, (u8 *) sp34 - 3);
                temp_r6_3 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
                M2C_FIELD(temp_r6_3, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp30, temp_r6_3);
                temp_r6_4 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
                M2C_FIELD(temp_r6_4, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp38, temp_r6_4);
                goto loop_24;
            }
            var_r25 = fn_801B48A8();
            fn_801AA83C((u32) &sp30, (u8 *) temp_r3_4 - sp30);
            temp_r6_5 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
            M2C_FIELD(temp_r6_5, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp30, temp_r6_5);
            temp_r6_6 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
            M2C_FIELD(temp_r6_6, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp38, temp_r6_6);
        }
        if (var_r25 != 0) {
            if (var_r25 != 0) {
                var_r29 = 0;
            } else {
                M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 4, &sp28);
                temp_r6_7 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
                M2C_FIELD(temp_r6_7, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp28, temp_r6_7);
                if (sp2C == 4) {
                    goto loop_24;
                }
            }
        }
    }
    if (var_r29 != 0) {
        return fn_801B4FC4((s32) arg0, var_r29);
    }
    M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, &sp50);
    temp_r6_8 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_8, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp50, temp_r6_8);
    if (sp54 < 4) {
        var_r3 = 0;
    } else {
        var_r3 = fn_801B48A8(sp50);
    }
    if ((var_r3 != 0) && !(var_r3 & 3)) {
        switch (var_r3) {                           /* irregular */
        case 0x40:
            fn_801B64DC(arg0, arg1, M2C_ERROR(/* Read from unset register $r5 */));
            break;
        case 0x8:
            fn_801B6330(arg0, arg1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
            break;
        case 0x4:
            fn_801B5EF0(arg0, arg1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
            break;
        case 0x10:
            M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308);
            temp_r8 = (unsigned int) ((void *) M2C_FIELD(arg0, u32 *, 0x1308));
            temp_r4_2 = temp_r8 & 0xFFFFFFFC;
            fn_801AA83C(arg0 + 0x1308, (temp_r4_2 + ((s32) (((temp_r8 - temp_r4_2) * 8) + 7) >> 3) + 4) - temp_r8);
            temp_r6_9 = (unsigned int *) ((unsigned int *) (M2C_FIELD(arg1, M2C_UNK *, 0)));
            M2C_FIELD(temp_r6_9, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6_9);
            temp_r6_10 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
            M2C_FIELD(temp_r6_10, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp48, temp_r6_10);
loop_54:
            M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, &sp18);
            if (sp1C < 4) {
                temp_r6_11 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
                M2C_FIELD(temp_r6_11, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp18, temp_r6_11);
            } else {
                temp_r3_5 = fn_801B46BC(sp18, (u32) sp1C, -1U);
                if (temp_r3_5 == 0) {
                    fn_801AA83C((u32) &sp18, sp1C - 3);
                    temp_r6_12 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
                    M2C_FIELD(temp_r6_12, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp18, temp_r6_12);
                    temp_r6_13 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
                    M2C_FIELD(temp_r6_13, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp20, temp_r6_13);
                    goto loop_54;
                }
                fn_801B48A8();
                fn_801AA83C((u32) &sp18, temp_r3_5 - sp18);
                temp_r6_14 = *arg1;
                M2C_FIELD(temp_r6_14, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp18, temp_r6_14);
                temp_r6_15 = *arg1;
                M2C_FIELD(temp_r6_15, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp20, temp_r6_15);
            }
            break;
        case 0x20:
            M2C_FIELD(*arg1, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308);
            temp_r4_3 = M2C_FIELD(arg0, u32 *, 0x1308);
            temp_r26 = temp_r4_3 & 0xFFFFFFFC;
            fn_801B5D38(arg0, temp_r4_3, M2C_FIELD(arg0, u32 *, 0x130C));
            fn_801AA83C(arg0 + 0x1308, (temp_r26 + ((s32) (((temp_r4_3 - temp_r26) * 8) + 7) >> 3) + 4) - M2C_FIELD(arg0, u32 *, 0x1308));
            temp_r6_16 = *arg1;
            M2C_FIELD(temp_r6_16, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6_16);
            temp_r6_17 = *arg1;
            M2C_FIELD(temp_r6_17, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp40, temp_r6_17);
loop_60:
            M2C_FIELD(*arg1, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *, void *), 0x18)(arg1, 1, 0x7FFFFFFF, &sp8);
            if (spC < 4) {
                temp_r6_18 = *arg1;
                M2C_FIELD(temp_r6_18, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp8, temp_r6_18);
            } else {
                temp_r3_6 = fn_801B46BC(sp8, (u32) spC, -1U);
                if (temp_r3_6 == 0) {
                    fn_801AA83C((u32) &sp8, spC - 3);
                    temp_r6_19 = *arg1;
                    M2C_FIELD(temp_r6_19, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp8, temp_r6_19);
                    temp_r6_20 = *arg1;
                    M2C_FIELD(temp_r6_20, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp10, temp_r6_20);
                    goto loop_60;
                }
                fn_801B48A8();
                fn_801AA83C((u32) &sp8, temp_r3_6 - sp8);
                temp_r6_21 = *arg1;
                M2C_FIELD(temp_r6_21, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp8, temp_r6_21);
                temp_r6_22 = *arg1;
                M2C_FIELD(temp_r6_22, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp10, temp_r6_22);
            }
            break;
        }
        goto loop_16;
    }
    return (u32) var_r29;
}
