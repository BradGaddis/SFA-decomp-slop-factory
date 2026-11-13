#include "types.h"

extern M2C_UNK memcpy();            /* extern */

s32 fn_21_D3C(u8 *arg1, M2C_UNK arg_sp0) {
    s32 temp_r0;
    s32 temp_r28;
    s32 temp_r4_2;
    s32 var_ctr_2;
    s32 var_r28;
    u32 temp_r11;
    u32 temp_r29;
    u32 temp_r4;
    u32 temp_r5;
    u32 var_ctr;
    u32 var_r29;
    u32 var_r3;
    u8 *var_r30_2;
    u8 var_r4;
    u8 *temp_r31;
    u8 *var_r30;

    if (!(M2C_FIELD(arg1, s32 *, 0x13F8) & 0x400)) {
        goto block_2;
    }
    return -1;
block_2:
    if ((u8) M2C_FIELD(arg1, u8 *, 0x1388) == 0) {
        goto block_4;
    }
    return -1;
block_4:
    var_r29 = 0U;
    var_r28 = 0;
    goto loop_7;
block_5:
    temp_r31 = M2C_FIELD(arg1, s32 *, 0x1404) + var_r28;
    if (memcmp(temp_r31 + 0xF, arg1 + 0x136E, 0xA) == 0) {
        goto block_9;
    }
    var_r28 += 0x10000;
    var_r29 += 1;
loop_7:
    if (var_r29 < (u8) M2C_FIELD(arg1, u8 *, 0x136A)) {
        goto block_5;
    }
    return -1;
block_9:
    var_r4 = M2C_FIELD(arg1, u8 *, 0xE);
    temp_r5 = temp_r31 + 0x10000;
    var_r30 = temp_r31 + 0x3E;
    goto loop_14;
block_10:
    if ((u8) M2C_FIELD(var_r30, u8 *, 0) != 3) {
        goto block_12;
    }
    if ((u8) M2C_FIELD(var_r30, u8 *, 0x12) == 4) {
        goto block_13;
    }
block_12:
    return -1;
block_13:
    var_r4 -= 1;
    var_r30 = ((M2C_FIELD(var_r30, u8 *, 0xD) & ~0xFF00) | ((M2C_FIELD(var_r30, u8 *, 0xE) << 8) & 0xFF00)) + var_r30 + 0x15;
loop_14:
    if (var_r4 == 0) {
        goto block_16;
    }
    if (var_r30 < temp_r5) {
        goto block_10;
    }
block_16:
    temp_r29 = (M2C_FIELD(arg1, u8 *, 0x1383) & ~0xFF00) | ((M2C_FIELD(arg1, u8 *, 0x1384) << 8) & 0xFF00);
    temp_r28 = (M2C_FIELD(arg1, u8 *, 0x1386) & ~0xFF00) | ((M2C_FIELD(arg1, u8 *, 0x1387) << 8) & 0xFF00);
    if ((void *) (temp_r29 + var_r30 + 0x15) < temp_r5) {
        goto block_18;
    }
    return -1;
block_18:
    M2C_FIELD(var_r30, u8 *, 0) = 3U;
    M2C_FIELD(var_r30, u8 *, 1) = (u8) M2C_FIELD(arg1, u8 *, 0xE);
    memcpy(var_r30 + 2, arg1 + 0x1378, 0xE);
    M2C_FIELD(var_r30, u8 *, 0x12) = 4U;
    var_r3 = 0U;
    var_r30_2 = var_r30 + 0x13;
    if (temp_r29 <= 0U) {
        goto block_24;
    }
    temp_r4 = temp_r29 - 8;
    if (temp_r29 <= 8U) {
        goto block_22;
    }
    var_ctr = (u32) (temp_r4 + 7) >> 3U;
    if (temp_r4 <= 0U) {
        goto block_22;
    }
loop_21:
    temp_r11 = temp_r28 + var_r3;
    M2C_FIELD(var_r30_2, u8 *, 0) = *(temp_r28 + (*(arg1 + (((temp_r11 >> 0xBU) & 0x1FFFFC) + 0x1280)) + var_r3));
    M2C_FIELD(var_r30_2, u8 *, 1) = (u8) *(temp_r28 + (*(arg1 + ((((u32) (temp_r11 + 1) >> 0xBU) & 0x1FFFFC) + 0x1280)) + var_r3 + 1));
    M2C_FIELD(var_r30_2, u8 *, 2) = (u8) *(temp_r28 + (*(arg1 + ((((u32) (temp_r11 + 2) >> 0xBU) & 0x1FFFFC) + 0x1280)) + var_r3 + 2));
    M2C_FIELD(var_r30_2, u8 *, 3) = (u8) *(temp_r28 + (*(arg1 + ((((u32) (temp_r11 + 3) >> 0xBU) & 0x1FFFFC) + 0x1280)) + var_r3 + 3));
    M2C_FIELD(var_r30_2, u8 *, 4) = (u8) *(temp_r28 + (*(arg1 + ((((u32) (temp_r11 + 4) >> 0xBU) & 0x1FFFFC) + 0x1280)) + var_r3 + 4));
    M2C_FIELD(var_r30_2, u8 *, 5) = (u8) *(temp_r28 + (*(arg1 + ((((u32) (temp_r11 + 5) >> 0xBU) & 0x1FFFFC) + 0x1280)) + var_r3 + 5));
    M2C_FIELD(var_r30_2, u8 *, 6) = (u8) *(temp_r28 + (*(arg1 + ((((u32) (temp_r11 + 6) >> 0xBU) & 0x1FFFFC) + 0x1280)) + var_r3 + 6));
    temp_r4_2 = *(arg1 + ((((u32) (temp_r11 + 7) >> 0xBU) & 0x1FFFFC) + 0x1280)) + var_r3;
    var_r3 += 8;
    M2C_FIELD(var_r30_2, u8 *, 7) = (u8) *(temp_r28 + (temp_r4_2 + 7));
    var_r30_2 += 8;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_21;
    }
block_22:
    var_ctr_2 = temp_r29 - var_r3;
    if (var_r3 >= temp_r29) {
        goto block_24;
    }
loop_23:
    temp_r0 = *(arg1 + ((((u32) (temp_r28 + var_r3) >> 0xBU) & 0x1FFFFC) + 0x1280)) + var_r3;
    var_r3 += 1;
    *var_r30_2 = *(temp_r28 + temp_r0);
    var_r30_2 += 1;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_23;
    }
block_24:
    M2C_FIELD(temp_r31, s8 *, 0x3B) = (s8) (M2C_FIELD(arg1, u8 *, 0xE) + 1);
    M2C_FIELD(arg1, s8 *, 0x12BD) = 1;
    return 0;
}