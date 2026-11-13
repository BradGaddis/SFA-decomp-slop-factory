#include "types.h"

extern M2C_UNK memset();           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80217310;
__declspec(section ".data") extern M2C_UNK lbl_8034AEB4;
__declspec(section ".data") extern s32 lbl_80350B20;

u32 fn_801A35D4(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK *var_r3;
    s32 temp_r0;
    s32 temp_r29;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r7;
    s32 var_ctr;
    s32 var_ctr_3;
    s32 var_r26;
    s32 var_r4;
    s32 var_r6;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 var_ctr_2;
    u8 *temp_r30;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *var_r28;
    u8 *var_r4_2;
    u8 *var_r5;

    temp_r29 = (arg1 + 0x3F) & 0xFFFFFFC0;
    if (arg0 < 0) {
        goto block_3;
    }
    if (arg1 == 0) {
        goto block_3;
    }
    if ((s32) arg2 >= 0) {
        goto block_4;
    }
block_3:
    fn_8019EA08((u32) ((u8 *)&lbl_80217310 + 0x6E0));
    return 0U;
block_4:
    var_r3 = &lbl_8034AEB4;
    var_r4 = 0;
    var_ctr = 2;
loop_5:
    if ((s8) M2C_FIELD(var_r3, u8 *, 0) == 0) {
        goto block_14;
    }
    var_r4 += 1;
    temp_r3 = (unsigned char *) (var_r3 + 0xC0);
    if ((s8) M2C_FIELD(var_r3, u8 *, 0xC0) == 0) {
        goto block_14;
    }
    var_r4 += 1;
    temp_r3_2 = temp_r3 + 0xC0;
    if ((s8) M2C_FIELD(temp_r3, u8 *, 0xC0) == 0) {
        goto block_14;
    }
    var_r4 += 1;
    temp_r3_3 = temp_r3_2 + 0xC0;
    if ((s8) M2C_FIELD(temp_r3_2, u8 *, 0xC0) == 0) {
        goto block_14;
    }
    var_r4 += 1;
    temp_r3_4 = temp_r3_3 + 0xC0;
    if ((s8) M2C_FIELD(temp_r3_3, u8 *, 0xC0) == 0) {
        goto block_14;
    }
    var_r4 += 1;
    temp_r3_5 = temp_r3_4 + 0xC0;
    if ((s8) M2C_FIELD(temp_r3_4, u8 *, 0xC0) == 0) {
        goto block_14;
    }
    var_r4 += 1;
    temp_r3_6 = temp_r3_5 + 0xC0;
    if ((s8) M2C_FIELD(temp_r3_5, u8 *, 0xC0) == 0) {
        goto block_14;
    }
    var_r4 += 1;
    if ((s8) M2C_FIELD(temp_r3_6, u8 *, 0xC0) == 0) {
        goto block_14;
    }
    var_r3 = (int *) (temp_r3_6 + 0xC0 + 0xC0);
    var_r4 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_5;
    }
block_14:
    if (var_r4 != 0x10) {
        goto block_16;
    }
    fn_8019EA08((u32) ((u8 *)&lbl_80217310 + 0x708));
    return 0U;
block_16:
    temp_r30 = (u8 *)&lbl_8034AEB4 + (var_r4 * 0xC0);
    memset(temp_r30, 0, 0xC0);
    M2C_FIELD(temp_r30, s8 *, 3) = (s8) arg0;
    temp_r7 = arg0 * 0x3060 * 2;
    M2C_FIELD(temp_r30, u32 *, 0x20) = (u32) (temp_r29 + temp_r7);
    M2C_FIELD(temp_r30, u32 *, 0x24) = (u32) (((s32) (((arg2 - (temp_r29 - arg1)) - temp_r7) - 0x124) / 2048) << 0xB);
    M2C_FIELD(temp_r30, u32 *, 0x28) = 0x24U;
    M2C_FIELD(temp_r30, s32 *, 0xAC) = (s32) (M2C_FIELD(temp_r30, u32 *, 0x24) + (M2C_FIELD(temp_r30, u32 *, 0x28) + M2C_FIELD(temp_r30, u32 *, 0x20)));
    M2C_FIELD(temp_r30, s32 *, 0x2C) = temp_r29;
    M2C_FIELD(temp_r30, s32 *, 0x30) = 0x2000;
    M2C_FIELD(temp_r30, s32 *, 0x34) = 0x2060;
    M2C_FIELD(temp_r30, s32 *, 0x14) = 0;
    M2C_FIELD(temp_r30, u32 *, 0x10) = fn_801AA304(M2C_FIELD(temp_r30, u32 *, 0x20), M2C_FIELD(temp_r30, u32 *, 0x24), M2C_FIELD(temp_r30, u32 *, 0x28));
    temp_r3_7 = M2C_FIELD(temp_r30, u32 *, 0x10);
    if (temp_r3_7 != 0) {
        goto block_18;
    }
    fn_801A3310(temp_r30);
    return 0U;
block_18:
    temp_r3_8 = fn_801A1D38((s32) temp_r3_7, 0);
    M2C_FIELD(temp_r30, u32 *, 8) = temp_r3_8;
    if (temp_r3_8 != 0) {
        goto block_20;
    }
    fn_801A3310(temp_r30);
    return 0U;
block_20:
    var_r28 = temp_r30;
    var_r26 = 0;
    goto loop_24;
block_21:
    temp_r0 = M2C_FIELD(temp_r30, s32 *, 0x34);
    temp_r4 = M2C_FIELD(temp_r30, s32 *, 0x30);
    M2C_FIELD(var_r28, u32 *, 0x18) = fn_801AA304(M2C_FIELD(temp_r30, s32 *, 0x2C) + (temp_r0 * var_r26 * 2), temp_r4 * 2, (temp_r0 - temp_r4) * 2);
    if ((u32) M2C_FIELD(var_r28, u32 *, 0x18) != 0) {
        goto block_23;
    }
    fn_801A3310(temp_r30);
    return 0U;
block_23:
    var_r28 += 4;
    var_r26 += 1;
loop_24:
    if (var_r26 < (s32) arg0) {
        goto block_21;
    }
    temp_r3_9 = fn_80198F1C(M2C_FIELD(temp_r30, u32 *, 0x10), arg0, (u32) (temp_r30 + 0x18));
    M2C_FIELD(temp_r30, u32 *, 4) = temp_r3_9;
    if (temp_r3_9 != 0) {
        goto block_27;
    }
    fn_801A3310(temp_r30);
    return 0U;
block_27:
    fn_801A5670((s32) (temp_r30 + 0x18), (s32) arg0, temp_r29 + (arg0 * 0x40C0), ((s32)0));
    M2C_FIELD(temp_r30, s32 *, 0xC) = (s32) ((s32)0);
    if ((u32) ((s32)0) != 0U) {
        goto block_29;
    }
    fn_801A3310(temp_r30);
    return 0U;
block_29:
    /* add `extern f32 fn_801A871C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_10 = fn_801A871C(M2C_FIELD(temp_r30, u32 *, 0x10));
    M2C_FIELD(temp_r30, u32 *, 0x94) = temp_r3_10;
    if (temp_r3_10 != 0) {
        goto block_31;
    }
    fn_801A3310(temp_r30);
    return 0U;
block_31:
    fn_801A863C((void *) M2C_FIELD(temp_r30, u32 *, 0x94), (s32) M2C_FIELD(temp_r30, u32 *, 8));
    fn_8019DBD0();
    var_r6 = 0;
    M2C_FIELD(temp_r30, s32 *, 0x38) = (s32) lbl_80350B20;
    M2C_FIELD(temp_r30, s16 *, 0x3C) = (s16) ((s32) M2C_FIELD(temp_r30, u32 *, 0x24) / 2048);
    M2C_FIELD(temp_r30, s16 *, 0x3E) = (s16) (M2C_FIELD(&lbl_80217310, f32 *, 0x410) * (f32) M2C_FIELD(temp_r30, s16 *, 0x3C));
    M2C_FIELD(temp_r30, s16 *, 0x40) = 0;
    if ((s32) arg0 <= 0) {
        goto block_37;
    }
    temp_r4_2 = arg0 - 8;
    if ((s32) arg0 <= 8) {
        goto block_35;
    }
    var_r5 = temp_r30;
    var_ctr_2 = (u32) (temp_r4_2 + 7) >> 3U;
    if (temp_r4_2 <= 0) {
        goto block_35;
    }
loop_34:
    M2C_FIELD(var_r5, s16 *, 0x42) = -0x80;
    var_r6 += 8;
    M2C_FIELD(var_r5, s16 *, 0x44) = -0x80;
    M2C_FIELD(var_r5, s16 *, 0x46) = -0x80;
    M2C_FIELD(var_r5, s16 *, 0x48) = -0x80;
    M2C_FIELD(var_r5, s16 *, 0x4A) = -0x80;
    M2C_FIELD(var_r5, s16 *, 0x4C) = -0x80;
    M2C_FIELD(var_r5, s16 *, 0x4E) = -0x80;
    M2C_FIELD(var_r5, s16 *, 0x50) = -0x80;
    var_r5 += 0x10;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_34;
    }
block_35:
    var_r4_2 = temp_r30 + (var_r6 * 2);
    var_ctr_3 = arg0 - var_r6;
    if (var_r6 >= (s32) arg0) {
        goto block_37;
    }
loop_36:
    M2C_FIELD(var_r4_2, s16 *, 0x42) = -0x80;
    var_r4_2 += 2;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_36;
    }
block_37:
    M2C_FIELD(temp_r30, s16 *, 0x46) = 0;
    M2C_FIELD(temp_r30, s8 *, 0x6C) = 1;
    M2C_FIELD(temp_r30, s32 *, 0x54) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x58) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x5C) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x60) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x64) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x68) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x6A) = 0;
    M2C_FIELD(temp_r30, s8 *, 0x6D) = 1;
    M2C_FIELD(temp_r30, s8 *, 0x72) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x88) = 0;
    M2C_FIELD(temp_r30, s8 *, 0x98) = 0;
    temp_r3_11 = M2C_FIELD(temp_r30, u32 *, 4);
    if (temp_r3_11 == 0) {
        goto block_39;
    }
    fn_801981EC((void *) temp_r3_11, 0);
block_39:
    M2C_FIELD(temp_r30, s8 *, 0) = 1;
    fn_8019DBB0();
    return (u32) temp_r30;
}
