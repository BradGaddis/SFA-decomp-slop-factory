#include "types.h"

extern M2C_UNK memset();                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80216390;
__declspec(section ".data") extern M2C_UNK lbl_80328460;
__declspec(section ".data") extern M2C_UNK lbl_8032A5C0;

    extern M2C_UNK fn_8018E7F0;
    extern M2C_UNK fn_8018E8D0;
    extern M2C_UNK fn_8018E810;
s32 fn_8018FEC8(u32 *arg0) {
    s32 temp_r21;
    s32 temp_r22;
    s32 temp_r23;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_7;
    s32 temp_r3_9;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 var_r21;
    s32 var_r22;
    s32 var_r26;
    u16 temp_r3_6;
    u16 temp_r3_8;
    u16 temp_r9_3;
    u16 temp_r9_4;
    u32 temp_r31;
    u32 temp_r4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r23;
    u32 var_r24;
    u32 var_r25;
    u32 var_r3;
    u32 var_r3_2;
    void (*var_r5)(s32);
    u8 *temp_r30;
    void *temp_r5;

    temp_r31 = *arg0;
    var_r5 = (void (*)(int)) (fn_8018E810);
    temp_r27 = temp_r31 * 0x10;
    if ((s32) M2C_FIELD(((u8 *)&lbl_8032A5C0 + temp_r27), s32 *, 8) != 2) {
        goto block_2;
    }
    var_r5 = (void (*)(int)) (fn_8018E8D0);
block_2:
    temp_r4 = temp_r31 * 0x114;
    temp_r30 = (u8 *)&lbl_80328460 + temp_r4;
    M2C_FIELD(temp_r30, s32 *, 0xB0) = -1;
    temp_r3 = M2C_FIELD(temp_r30, s32 *, 0x94);
    if (temp_r3 == -1) {
        goto block_4;
    }
    fn_80194930((u32) temp_r3, temp_r4, (u32) var_r5);
    M2C_FIELD(temp_r30, s32 *, 0x94) = -1;
block_4:
    temp_r5 = (u8 *)&lbl_8032A5C0 + temp_r27;
    temp_ret = fn_8018F87C(temp_r31, M2C_FIELD(temp_r5, u32 *, 0xC), M2C_FIELD(temp_r5, u32 *, 4), ((s32)0));
    if (temp_ret >= 0) {
        goto block_6;
    }
    fn_8018CEDC((u8 *)&lbl_80216390 + 0x1DC, (s32) (u32) (u64) temp_ret);
    return 0;
block_6:
    temp_r3_2 = M2C_FIELD(temp_r30, s32 *, 0x20);
    if (temp_r3_2 == 0) {
        goto loop_8;
    }
    temp_r4_2 = M2C_FIELD(temp_r30, u16 *, 0x32) * 2;
    M2C_FIELD(temp_r30, s32 *, 0x20) = (s32) (temp_r4_2 * (temp_r3_2 / temp_r4_2));
loop_8:
    temp_ret_2 = fn_80194BD4((u32) M2C_FIELD(temp_r30, s32 *, 0x94), (u32) M2C_FIELD(temp_r30, s32 *, 0x20), 1U);
    if (temp_ret_2 < 0) {
        goto loop_8;
    }
    if ((s32) M2C_FIELD(temp_r30, u8 *, 0x47) != 1) {
        goto block_33;
    }
    M2C_FIELD(temp_r30, s32 *, 0xB4) = 0;
    temp_r23 = (s32) M2C_FIELD(temp_r30, s32 *, 0x9C) / (s32) M2C_FIELD(temp_r30, s32 *, 0x98);
    if (temp_r23 != 0) {
        goto block_12;
    }
    fn_8018CEDC((u8 *)&lbl_80216390 + 0x200, (s32) (u32) (u64) temp_ret_2);
    return 0;
block_12:
    temp_r21 = temp_r23 - 1;
    var_r22 = 0;
    goto loop_25;
block_13:
    if ((u32) (M2C_FIELD(temp_r30, s32 *, 0x20) + M2C_FIELD(temp_r30, s32 *, 0x98)) < (u32) M2C_FIELD(temp_r30, u32 *, 0)) {
        goto loop_16;
    }
loop_14:
    temp_r3_3 = fn_801949DC((u32) M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0xA0), M2C_FIELD(temp_r30, u32 *, 0) - M2C_FIELD(temp_r30, s32 *, 0x20), ((s32)0), ((s32)0));
    if (temp_r3_3 < 0) {
        goto loop_14;
    }
    M2C_FIELD(temp_r30, s32 *, 0x20) = -1;
    fn_80145DD8((u32) (temp_r30 + 0x54), temp_r31, 0U, 1U, M2C_FIELD(temp_r30, u32 *, 0xA0), M2C_FIELD(temp_r30, u32 *, 0xA4) + (M2C_FIELD(temp_r30, s32 *, 0x98) * var_r22), (u32) temp_r3_3, (u32) var_r5);
    goto block_26;
loop_16:
    temp_r3_4 = fn_801949DC((u32) M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0xA0), (u32) M2C_FIELD(temp_r30, s32 *, 0x98), ((s32)0), ((s32)0));
    if (temp_r3_4 < 0) {
        goto loop_16;
    }
    M2C_FIELD(temp_r30, s32 *, 0x20) = (s32) (M2C_FIELD(temp_r30, s32 *, 0x20) + temp_r3_4);
    if (var_r22 >= temp_r21) {
        goto block_22;
    }
    M2C_FIELD(temp_r30, u32 *, 0x110) = 1U;
    temp_r9 = M2C_FIELD(temp_r30, s32 *, 0x98);
    var_r3 = fn_80145DD8((u32) (temp_r30 + 0x54), temp_r31, 0U, 1U, M2C_FIELD(temp_r30, u32 *, 0xA0), M2C_FIELD(temp_r30, u32 *, 0xA4) + (temp_r9 * var_r22), (u32) temp_r9, (u32) fn_8018E7F0);
    goto loop_20;
block_19:
    var_r3 = fn_80136388(var_r3);
loop_20:
    if ((u32) M2C_FIELD(temp_r30, u32 *, 0x110) != 0U) {
        goto block_19;
    }
    goto block_24;
block_22:
    if (var_r22 != temp_r21) {
        goto block_24;
    }
    temp_r9_2 = M2C_FIELD(temp_r30, s32 *, 0x98);
    fn_80145DD8((u32) (temp_r30 + 0x54), temp_r31, 0U, 1U, M2C_FIELD(temp_r30, u32 *, 0xA0), M2C_FIELD(temp_r30, u32 *, 0xA4) + (temp_r9_2 * var_r22), (u32) temp_r9_2, (u32) var_r5);
block_24:
    var_r22 += 1;
loop_25:
    if (var_r22 < temp_r23) {
        goto block_13;
    }
block_26:
    temp_r4_3 = M2C_FIELD(temp_r30, s32 *, 0x20);
    if (temp_r4_3 == -1) {
        goto block_65;
    }
    temp_r5_2 = M2C_FIELD(temp_r30, s32 *, 0x98);
    if ((u32) (temp_r4_3 + ((s32) (((u32) temp_r5_2 >> 0x1FU) + temp_r5_2) >> 1)) < (u32) M2C_FIELD(temp_r30, u32 *, 0)) {
        goto loop_31;
    }
    memset(M2C_FIELD(temp_r30, u32 *, 0xA0), 0, (u32) temp_r5_2 >> 1U);
loop_29:
    if (fn_801949DC((u32) M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0xA0), M2C_FIELD(temp_r30, u32 *, 0) - M2C_FIELD(temp_r30, s32 *, 0x20), ((s32)0), ((s32)0)) < 0) {
        goto loop_29;
    }
    M2C_FIELD(temp_r30, s32 *, 0x20) = -1;
    goto block_65;
loop_31:
    temp_r3_5 = fn_801949DC((u32) M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0xA0), (u32) M2C_FIELD(temp_r30, s32 *, 0x98) >> 1U, ((s32)0), ((s32)0));
    if (temp_r3_5 < 0) {
        goto loop_31;
    }
    M2C_FIELD(temp_r30, s32 *, 0x20) = (s32) (M2C_FIELD(temp_r30, s32 *, 0x20) + temp_r3_5);
    goto block_65;
block_33:
    temp_r3_6 = M2C_FIELD(temp_r30, u16 *, 0x32);
    temp_r4_4 = M2C_FIELD(temp_r30, s32 *, 0x98);
    if (temp_r4_4 >= (s32) (temp_r3_6 * 4)) {
        goto block_35;
    }
    fn_8018CEDC((u8 *)&lbl_80216390 + 0x218, temp_r4_4);
    return 0;
block_35:
    temp_r5_3 = M2C_FIELD(temp_r30, s32 *, 0x9C);
    if (temp_r5_3 >= temp_r4_4) {
        goto block_37;
    }
    fn_8018CEDC((u8 *)&lbl_80216390 + 0x244, temp_r4_4);
    return 0;
block_37:
    temp_r27_2 = temp_r5_3 / temp_r4_4;
    var_r26 = 0;
    M2C_FIELD(temp_r30, s32 *, 0xB8) = (s32) M2C_FIELD(temp_r30, s32 *, 0x20);
    var_r25 = M2C_FIELD(temp_r30, u32 *, 0xA4);
    var_r24 = M2C_FIELD(temp_r30, u32 *, 0xA8);
    temp_r22 = temp_r4_4 / (s32) (temp_r3_6 * 2);
    goto loop_56;
block_38:
    temp_r4_5 = M2C_FIELD(temp_r30, s32 *, 0x20);
    var_r23 = M2C_FIELD(temp_r30, u32 *, 0xA0);
    if (temp_r4_5 == -1) {
        goto block_55;
    }
    if ((u32) (temp_r4_5 + M2C_FIELD(temp_r30, s32 *, 0x98)) < (u32) M2C_FIELD(temp_r30, u32 *, 0)) {
        goto loop_43;
    }
    memset(0U);
    DCFlushRange((void *) M2C_FIELD(temp_r30, u32 *, 0xA0), M2C_FIELD(temp_r30, s32 *, 0x98));
loop_41:
    if (fn_801949DC((u32) M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0xA0), M2C_FIELD(temp_r30, u32 *, 0) - M2C_FIELD(temp_r30, s32 *, 0x20), ((s32)0), ((s32)0)) < 0) {
        goto loop_41;
    }
    M2C_FIELD(temp_r30, s32 *, 0x20) = -1;
    goto block_45;
loop_43:
    temp_r3_7 = fn_801949DC((u32) M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0xA0), (u32) M2C_FIELD(temp_r30, s32 *, 0x98), ((s32)0), ((s32)0));
    if (temp_r3_7 < 0) {
        goto loop_43;
    }
    M2C_FIELD(temp_r30, s32 *, 0x20) = (s32) (M2C_FIELD(temp_r30, s32 *, 0x20) + temp_r3_7);
block_45:
    var_r21 = 0;
    goto loop_54;
block_46:
    M2C_FIELD(temp_r30, u32 *, 0x110) = 1U;
    fn_80145DD8((u32) (temp_r30 + 0x54), temp_r31, 0U, 1U, var_r23, var_r25, (u32) M2C_FIELD(temp_r30, u16 *, 0x32), 0U);
    if (var_r21 != (s32) (temp_r22 - 1)) {
        goto block_50;
    }
    if (var_r26 == (s32) (temp_r27_2 - 1)) {
        goto block_49;
    }
    if ((s32) M2C_FIELD(temp_r30, s32 *, 0x20) != -1) {
        goto block_50;
    }
block_49:
    temp_r9_3 = M2C_FIELD(temp_r30, u16 *, 0x32);
    fn_80145DD8((u32) (temp_r30 + 0x74), temp_r31, 0U, 1U, var_r23 + temp_r9_3, var_r24, (u32) temp_r9_3, (u32) var_r5);
    goto block_53;
block_50:
    temp_r9_4 = M2C_FIELD(temp_r30, u16 *, 0x32);
    var_r3_2 = fn_80145DD8((u32) (temp_r30 + 0x74), temp_r31, 0U, 1U, var_r23 + temp_r9_4, var_r24, (u32) temp_r9_4, (u32) fn_8018E7F0);
    goto loop_52;
block_51:
    var_r3_2 = fn_80136388(var_r3_2);
loop_52:
    if ((u32) M2C_FIELD(temp_r30, u32 *, 0x110) != 0U) {
        goto block_51;
    }
block_53:
    temp_r3_8 = M2C_FIELD(temp_r30, u16 *, 0x32);
    var_r21 += 1;
    var_r25 += temp_r3_8;
    var_r23 += (temp_r3_8 * 2) & 0x1FFFE;
    var_r24 += temp_r3_8;
loop_54:
    if (var_r21 < temp_r22) {
        goto block_46;
    }
block_55:
    var_r26 += 1;
loop_56:
    if (var_r26 < temp_r27_2) {
        goto block_38;
    }
    temp_r4_6 = M2C_FIELD(temp_r30, s32 *, 0x20);
    if (temp_r4_6 == -1) {
        goto block_64;
    }
    temp_r5_4 = M2C_FIELD(temp_r30, s32 *, 0x98);
    if ((u32) (temp_r4_6 + ((s32) (((u32) temp_r5_4 >> 0x1FU) + temp_r5_4) >> 1)) < (u32) M2C_FIELD(temp_r30, u32 *, 0)) {
        goto loop_62;
    }
    memset(M2C_FIELD(temp_r30, u32 *, 0xA0), 0, (u32) temp_r5_4 >> 1U);
loop_60:
    if (fn_801949DC((u32) M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0xA0), M2C_FIELD(temp_r30, u32 *, 0) - M2C_FIELD(temp_r30, s32 *, 0x20), ((s32)0), ((s32)0)) < 0) {
        goto loop_60;
    }
    M2C_FIELD(temp_r30, s32 *, 0x20) = -1;
    goto block_64;
loop_62:
    /* add `extern f32 fn_801949DC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_9 = fn_801949DC((u32) M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0xA0), (u32) M2C_FIELD(temp_r30, s32 *, 0x98) >> 1U, ((s32)0), ((s32)0));
    if (temp_r3_9 < 0) {
        goto loop_62;
    }
    M2C_FIELD(temp_r30, s32 *, 0x20) = (s32) (M2C_FIELD(temp_r30, s32 *, 0x20) + temp_r3_9);
block_64:
    M2C_FIELD(temp_r30, s32 *, 0xB4) = 0;
    M2C_FIELD(temp_r30, u32 *, 0xF0) = (u32) M2C_FIELD(temp_r30, u32 *, 0xA0);
block_65:
    return 0;
}
