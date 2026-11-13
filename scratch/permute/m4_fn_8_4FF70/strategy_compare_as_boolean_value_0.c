#include "types.h"

extern M2C_UNK fn_8_261C();                     /* extern */
extern M2C_UNK fn_8_26A4();                     /* extern */
extern M2C_UNK fn_8_4E9A8();                /* extern */
extern s32 fn_8_50290();                             /* extern */
extern M2C_UNK fn_8_50298();                         /* extern */
extern M2C_UNK fn_8_502F4();                         /* extern */
extern u32 fn_8_50350();                                /* extern */
extern M2C_UNK fn_8_50358();                        /* extern */
extern s8 fn_8_50380();                              /* extern */
extern s32 fn_8_5038C();                             /* extern */
void *fn_8_50394(void *);                           /* extern */

void fn_8_4FF70(void *arg0, void *arg1) {
    s32 temp_r0;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r27;
    s32 temp_r3_2;
    s32 temp_r3_5;
    s32 temp_r3_7;
    u32 var_r25_2;
    u8 temp_r28;
    u8 temp_r30;
    void **temp_r3;
    void **temp_r3_10;
    void **temp_r3_11;
    void **temp_r3_3;
    void **temp_r3_4;
    void **temp_r3_6;
    void **temp_r3_8;
    void **temp_r3_9;
    void *var_r25;
    void *var_r25_3;
    void *var_r26;
    void *var_r26_2;
    void *var_r28;
    void *var_r28_2;
    u8 *var_r31;
    u32 b0;

    temp_r27 = M2C_FIELD(arg1, s32 *, 0);
    var_r31 = M2C_FIELD(arg0, void **, 0xA8);
    goto loop_46;
block_1:
    var_r26 = M2C_FIELD(var_r31, void **, 0xA8);
    goto loop_31;
block_2:
    var_r28 = M2C_FIELD(var_r26, void **, 0xA8);
    goto loop_18;
block_3:
    var_r25 = M2C_FIELD(var_r28, void **, 0xA8);
    goto loop_5;
block_4:
    fn_8_4FF70(var_r25, arg1);
    var_r25 = fn_8_50394(var_r25);
loop_5:
    if (var_r25 != NULL) {
        goto block_4;
    }
    temp_r3 = M2C_FIELD(var_r28, void ***, 0x110);
    if (temp_r3 == NULL) {
        goto block_8;
    }
    M2C_FIELD(*temp_r3, M2C_UNK (**)(void *), 0x14)(arg1);
block_8:
    temp_r3_2 = fn_8_5038C(arg1);
    if (temp_r3_2 == 6) {
        goto block_16;
    }
    if ((temp_r3_2 >= 6) != 0) {
        goto block_17;
    }
    if (temp_r3_2 >= 5) {
        goto block_12;
    }
    goto block_17;
block_12:
    var_r25_2 = M2C_FIELD(var_r28, u32 *, 0xB0);
    goto loop_14;
block_13:
    fn_8_50358(var_r25_2, fn_8_50380(arg1));
    var_r25_2 = fn_8_50350(var_r25_2);
loop_14:
    if (var_r25_2 != 0U) {
        goto block_13;
    }
    fn_8_502F4(var_r28);
    goto block_17;
block_16:
    fn_8_50298(var_r28);
block_17:
    var_r28 = M2C_FIELD(var_r28, void **, 0x18);
loop_18:
    if (var_r28 != NULL) {
        goto block_3;
    }
    temp_r3_3 = M2C_FIELD(var_r26, void ***, 0x110);
    if (temp_r3_3 == NULL) {
        goto block_21;
    }
    M2C_FIELD(*temp_r3_3, M2C_UNK (**)(void *), 0x14)(arg1);
block_21:
    if (temp_r27 == 6) {
        goto block_29;
    }
    if (temp_r27 >= 6) {
        goto block_30;
    }
    if (temp_r27 >= 5) {
        goto block_25;
    }
    goto block_30;
block_25:
    var_r28_2 = M2C_FIELD(var_r26, void **, 0xB0);
    goto loop_27;
block_26:
    fn_8_26A4(var_r28_2, (u8) fn_8_50380(arg1) | 0x1000);
    var_r28_2 = M2C_FIELD(var_r28_2, void **, 0x28);
loop_27:
    if (var_r28_2 != NULL) {
        goto block_26;
    }
    fn_8_4E9A8(var_r26, 3);
    goto block_30;
block_29:
    fn_8_4E9A8(var_r26, 4);
block_30:
    var_r26 = M2C_FIELD(var_r26, void **, 0x18);
loop_31:
    if (var_r26 != NULL) {
        goto block_2;
    }
    temp_r3_4 = M2C_FIELD(var_r31, void ***, 0x110);
    if (temp_r3_4 == NULL) {
        goto block_34;
    }
    M2C_FIELD(*temp_r3_4, M2C_UNK (**)(void *), 0x14)(arg1);
block_34:
    if (temp_r27 == 6) {
        goto block_43;
    }
    if (temp_r27 >= 6) {
        goto block_45;
    }
    if (temp_r27 >= 5) {
        goto block_38;
    }
    goto block_45;
block_38:
    temp_r28 = M2C_FIELD(arg1, u8 *, 4);
    var_r26_2 = M2C_FIELD(var_r31, void **, 0xB0);
    goto loop_40;
block_39:
    fn_8_26A4(var_r26_2, temp_r28 | 0x1000);
    var_r26_2 = M2C_FIELD(var_r26_2, void **, 0x28);
loop_40:
    if (var_r26_2 != NULL) {
        goto block_39;
    }
    temp_r3_5 = fn_8_50290(var_r31 + 0x108);
    if (temp_r3_5 == -1) {
        goto block_45;
    }
    temp_r3_6 = M2C_FIELD(var_r31, void ***, 0x10);
    M2C_FIELD(*temp_r3_6, M2C_UNK (**)(void **), 0x28)(temp_r3_6);
    fn_8_261C(temp_r3_5, var_r31);
    goto block_45;
block_43:
    temp_r3_7 = fn_8_50290(var_r31 + 0x10C);
    if (temp_r3_7 == -1) {
        goto block_45;
    }
    temp_r3_8 = M2C_FIELD(var_r31, void ***, 0x10);
    M2C_FIELD(*temp_r3_8, M2C_UNK (**)(void **), 0x28)(temp_r3_8);
    fn_8_261C(temp_r3_7, var_r31);
block_45:
    var_r31 = M2C_FIELD(var_r31, void **, 0x18);
loop_46:
    if (var_r31 != NULL) {
        goto block_1;
    }
    temp_r3_9 = M2C_FIELD(arg0, void ***, 0x110);
    if (temp_r3_9 == NULL) {
        goto block_49;
    }
    M2C_FIELD(*temp_r3_9, M2C_UNK (**)(void *), 0x14)(arg1);
block_49:
    temp_r0 = M2C_FIELD(arg1, s32 *, 0);
    if (temp_r0 == 6) {
        goto block_58;
    }
    if (temp_r0 >= 6) {
        goto block_60;
    }
    if (temp_r0 >= 5) {
        goto block_53;
    }
    return;
block_53:
    temp_r30 = M2C_FIELD(arg1, u8 *, 4);
    var_r25_3 = M2C_FIELD(arg0, void **, 0xB0);
    goto loop_55;
block_54:
    fn_8_26A4(var_r25_3, temp_r30 | 0x1000);
    var_r25_3 = M2C_FIELD(var_r25_3, void **, 0x28);
loop_55:
    if (var_r25_3 != NULL) {
        goto block_54;
    }
    temp_r25 = M2C_FIELD(arg0, s32 *, 0x108);
    if (temp_r25 == -1) {
        goto block_60;
    }
    temp_r3_10 = M2C_FIELD(arg0, void ***, 0x10);
    M2C_FIELD(temp_r3_10[0], M2C_UNK (**)(void **), 0x28)(temp_r3_10);
    fn_8_261C(temp_r25, arg0);
    return;
block_58:
    temp_r25_2 = M2C_FIELD(arg0, s32 *, 0x10C);
    if (temp_r25_2 == -1) {
        goto block_60;
    }
    temp_r3_11 = M2C_FIELD(arg0, void ***, 0x10);
    M2C_FIELD(*temp_r3_11, M2C_UNK (**)(void **), 0x28)(temp_r3_11);
    fn_8_261C(temp_r25_2, arg0);
block_60:
    return;
}
