#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801CEB3C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801D6428(M2C_UNK);
extern "C" M2C_UNK fn_801DAD58(void *, M2C_UNK);
extern "C" M2C_UNK fn_801DF584(void *, M2C_UNK, M2C_UNK);

extern "C" u32 fn_801D2754(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s16 temp_r7;
    s16 temp_r8_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r12;
    s32 temp_r23;
    s32 temp_r23_2;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r28;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s32 temp_r4_8;
    s32 temp_r4_9;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r8;
    s32 temp_r9;
    s32 var_ctr;
    s32 var_ctr_3;
    s32 var_r0;
    s32 var_r11;
    s32 var_r12;
    s32 var_r23;
    s32 var_r23_2;
    s32 var_r23_3;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r4;
    s32 var_r4_3;
    u32 temp_r5_2;
    u32 var_ctr_2;
    u8 *temp_r30;
    u8 *temp_r31;
    u8 *var_r24;
    u8 *var_r24_2;
    u8 *var_r24_3;
    u8 *var_r25;
    u8 *var_r25_2;
    u8 *var_r25_3;
    u8 *var_r3;
    u8 *var_r4_2;

    temp_r31 = (unsigned char *) (M2C_FIELD(arg0, void **, 0x1FB8));
    temp_r0 = M2C_FIELD(arg1, s32 *, 0) + 0xF;
    temp_r11 = M2C_FIELD(temp_r31, s32 *, 0x20);
    temp_r0_2 = M2C_FIELD(arg1, s32 *, 4) + 0xF;
    temp_r8 = (temp_r0 / 16) * 0x10;
    temp_r6 = M2C_FIELD(temp_r31, s32 *, 0xC) + 0xF;
    temp_r5 = (temp_r0_2 / 16) * 0x10;
    temp_r4 = M2C_FIELD(temp_r31, s32 *, 0x10) + 0xF;
    temp_r7 = ((s32) (temp_r8 + 0x1F) / 32) << 5;
    temp_r30 = temp_r31 + 0x180;
    temp_r8_2 = ((s32) (((s32) (((temp_r0 / 2147483648) & 1) + temp_r8) >> 1) + 0x1F) / 32) << 5;
    temp_r12 = (temp_r6 / 16) * 0x10;
    temp_r4_2 = (temp_r4 / 16) * 0x10;
    temp_r10 = ((s32) (((temp_r0_2 / 2147483648) & 1) + temp_r5) >> 1) * temp_r8_2;
    temp_r9 = temp_r5 * temp_r7;
    temp_r6_2 = temp_r9 + ((temp_r10 * 2) + 0x20);
    temp_r23 = (temp_r4_2 * (((s32) (temp_r12 + 0x1F) / 32) << 5)) + ((((s32) (((temp_r4 / 2147483648) & 1) + temp_r4_2) >> 1) * (((s32) (((s32) (((temp_r6 / 2147483648) & 1) + temp_r12) >> 1) + 0x1F) / 32) << 5) * 2) + 0x20);
    if ((s32) (temp_r6_2 * 2) <= (s32) (temp_r23 * 2)) {
        goto block_2;
    }
    return fn_801CEB3C((s32) arg0, -0xFFF0E9);
block_2:
    temp_r5_2 = M2C_FIELD(temp_r31, u32 *, 0x24);
    if (temp_r5_2 != 0U) {
        goto block_4;
    }
    var_r12 = temp_r11;
    goto block_30;
block_4:
    temp_r3 = temp_r11 * temp_r23;
    var_r4 = temp_r6_2;
    var_r12 = 1;
    var_ctr = 2;
loop_5:
    if (var_r4 <= temp_r3) {
        goto block_7;
    }
    var_r12 -= 1;
    goto block_22;
block_7:
    temp_r4_3 = var_r4 + temp_r6_2;
    if (temp_r4_3 <= temp_r3) {
        goto block_9;
    }
    goto block_22;
block_9:
    temp_r4_4 = temp_r4_3 + temp_r6_2;
    if (temp_r4_4 <= temp_r3) {
        goto block_11;
    }
    var_r12 += 1;
    goto block_22;
block_11:
    temp_r4_5 = temp_r4_4 + temp_r6_2;
    if (temp_r4_5 <= temp_r3) {
        goto block_13;
    }
    var_r12 += 2;
    goto block_22;
block_13:
    temp_r4_6 = temp_r4_5 + temp_r6_2;
    if (temp_r4_6 <= temp_r3) {
        goto block_15;
    }
    var_r12 += 3;
    goto block_22;
block_15:
    temp_r4_7 = temp_r4_6 + temp_r6_2;
    if (temp_r4_7 <= temp_r3) {
        goto block_17;
    }
    var_r12 += 4;
    goto block_22;
block_17:
    temp_r4_8 = temp_r4_7 + temp_r6_2;
    if (temp_r4_8 <= temp_r3) {
        goto block_19;
    }
    var_r12 += 5;
    goto block_22;
block_19:
    temp_r4_9 = temp_r4_8 + temp_r6_2;
    if (temp_r4_9 <= temp_r3) {
        goto block_21;
    }
    var_r12 += 6;
    goto block_22;
block_21:
    var_r4 = temp_r4_9 + temp_r6_2;
    var_r12 += 8;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_5;
    }
block_22:
    if (var_r12 >= temp_r11) {
        goto block_24;
    }
    return fn_801CEB3C((s32) arg0, -0xFFF0E9);
block_24:
    temp_r0_3 = M2C_FIELD(temp_r31, s32 *, 0x14);
    var_r11 = 0;
    M2C_FIELD(temp_r31, s32 *, 0x28) = temp_r0_3;
    M2C_FIELD(temp_r31, s32 *, 0x2C) = (s32) (temp_r0_3 + temp_r6_2);
    if (var_r12 <= 0) {
        goto block_30;
    }
    temp_r23_2 = var_r12 - 8;
    if (var_r12 <= 8) {
        goto block_28;
    }
    var_r4_2 = temp_r31;
    var_r0 = 0;
    var_ctr_2 = (u32) (temp_r23_2 + 7) >> 3U;
    if (temp_r23_2 <= 0) {
        goto block_28;
    }
loop_27:
    M2C_FIELD(var_r4_2, s32 *, 0x30) = (s32) (temp_r5_2 + var_r0);
    temp_r25 = var_r11 + 4;
    temp_r26 = var_r11 + 5;
    M2C_FIELD(var_r4_2, s32 *, 0x34) = (s32) (temp_r5_2 + ((var_r11 + 1) * temp_r6_2));
    temp_r28 = var_r11 + 7;
    temp_r27 = var_r11 + 6;
    var_r0 += temp_r6_2 * 8;
    temp_r24 = (var_r11 + 3) * temp_r6_2;
    M2C_FIELD(var_r4_2, s32 *, 0x38) = (s32) (temp_r5_2 + ((var_r11 + 2) * temp_r6_2));
    var_r11 += 8;
    M2C_FIELD(var_r4_2, s32 *, 0x3C) = (s32) (temp_r5_2 + temp_r24);
    M2C_FIELD(var_r4_2, s32 *, 0x40) = (s32) (temp_r5_2 + (temp_r25 * temp_r6_2));
    M2C_FIELD(var_r4_2, s32 *, 0x44) = (s32) (temp_r5_2 + (temp_r26 * temp_r6_2));
    M2C_FIELD(var_r4_2, s32 *, 0x48) = (s32) (temp_r5_2 + (temp_r27 * temp_r6_2));
    M2C_FIELD(var_r4_2, s32 *, 0x4C) = (s32) (temp_r5_2 + (temp_r28 * temp_r6_2));
    var_r4_2 += 0x20;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_27;
    }
block_28:
    var_r4_3 = var_r11 * temp_r6_2;
    var_r3 = temp_r31 + (var_r11 * 4);
    var_ctr_3 = var_r12 - var_r11;
    keep the source, add -opt nocse so var_r12 is reloaded per chain {
        goto block_30;
    }
loop_29:
    temp_r0_4 = temp_r5_2 + var_r4_3;
    var_r4_3 += temp_r6_2;
    M2C_FIELD(var_r3, s32 *, 0x30) = temp_r0_4;
    var_r3 += 4;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_29;
    }
block_30:
    M2C_FIELD(temp_r31, s16 *, 0x14E) = temp_r7;
    M2C_FIELD(temp_r31, s16 *, 0x14C) = temp_r8_2;
    M2C_FIELD(temp_r31, s32 *, 0x148) = (s32) M2C_FIELD(temp_r31, s32 *, 0x28);
    M2C_FIELD(temp_r31, s32 *, 0x140) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x148) + temp_r9);
    M2C_FIELD(temp_r31, s32 *, 0x144) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x140) + temp_r10);
    M2C_FIELD(temp_r31, s16 *, 0x15E) = temp_r7;
    M2C_FIELD(temp_r31, s16 *, 0x15C) = temp_r8_2;
    M2C_FIELD(temp_r31, s32 *, 0x158) = (s32) M2C_FIELD(temp_r31, s32 *, 0x2C);
    M2C_FIELD(temp_r31, s32 *, 0x150) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x158) + temp_r9);
    M2C_FIELD(temp_r31, s32 *, 0x154) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x150) + temp_r10);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x38) != 3) {
        goto block_39;
    }
    var_r28 = 0xE;
    if (var_r12 >= 0xE) {
        goto block_33;
    }
    var_r28 = var_r12;
block_33:
    var_r24 = temp_r30;
    M2C_FIELD(temp_r31, s32 *, 0x178) = (s32) (var_r28 + 2);
    var_r25 = temp_r31;
    var_r23 = 0;
loop_34:
    M2C_FIELD(var_r24, s32 *, 0) = 0;
    M2C_FIELD(var_r24, s32 *, 4) = 0;
    fn_801DAD58( (void *)(M2C_UNK)(var_r24 + 0xC) , 0);
    M2C_FIELD(var_r24, s32 *, 8) = (s32) M2C_FIELD(var_r25, s32 *, 0x28);
    M2C_FIELD(var_r24, s32 *, 0x38) = 0;
    M2C_FIELD(var_r24, s32 *, 0x3C) = 1;
    M2C_FIELD(var_r24, s32 *, 0x40) = 0;
    M2C_FIELD(var_r24, s32 *, 0x44) = 0;
    M2C_FIELD(var_r24, s32 *, 0x48) = 0;
    M2C_FIELD(var_r24, s32 *, 0x4C) = 0;
    M2C_FIELD(var_r24, s32 *, 0x50) = 0;
    fn_801DF584( (void *)(M2C_UNK)(var_r24 + 0x58) , -1, 0x20);
    var_r23 += 1;
    var_r24 += 0xE0;
    var_r25 += 4;
    if (var_r23 < 2) {
        goto loop_34;
    }
    var_r25_2 = temp_r31;
    var_r24_2 = temp_r30 + 0x1C0;
    var_r23_2 = 0;
    goto loop_37;
block_36:
    M2C_FIELD(var_r24_2, s32 *, 0) = 0;
    M2C_FIELD(var_r24_2, s32 *, 4) = 0;
    fn_801DAD58( (void *)(M2C_UNK)(var_r24_2 + 0xC) , 0);
    M2C_FIELD(var_r24_2, s32 *, 8) = (s32) M2C_FIELD(var_r25_2, s32 *, 0x30);
    M2C_FIELD(var_r24_2, s32 *, 0x38) = 0;
    M2C_FIELD(var_r24_2, s32 *, 0x3C) = 1;
    M2C_FIELD(var_r24_2, s32 *, 0x40) = 0;
    M2C_FIELD(var_r24_2, s32 *, 0x44) = 0;
    M2C_FIELD(var_r24_2, s32 *, 0x48) = 0;
    M2C_FIELD(var_r24_2, s32 *, 0x4C) = 0;
    M2C_FIELD(var_r24_2, s32 *, 0x50) = 0;
    fn_801DF584( (void *)(M2C_UNK)(var_r24_2 + 0x58) , -1, 0x20);
    var_r25_2 += 4;
    var_r23_2 += 1;
    var_r24_2 += 0xE0;
loop_37:
    if (var_r23_2 < var_r28) {
        goto block_36;
    }
    M2C_FIELD(temp_r31, u32 *, 0x160) = fn_801D6428((s32) arg0);
    M2C_FIELD(temp_r31, u32 *, 0x164) = fn_801D6428((s32) arg0);
    goto block_44;
block_39:
    var_r28_2 = 0x10;
    if (var_r12 >= 0x10) {
        goto block_41;
    }
    var_r28_2 = var_r12;
block_41:
    M2C_FIELD(temp_r31, s32 *, 0x178) = var_r28_2;
    var_r24_3 = temp_r30;
    var_r25_3 = temp_r31;
    var_r23_3 = 0;
    goto loop_43;
block_42:
    M2C_FIELD(var_r24_3, s32 *, 0) = 0;
    M2C_FIELD(var_r24_3, s32 *, 4) = 0;
    fn_801DAD58( (void *)(M2C_UNK)(var_r24_3 + 0xC) , 0);
    M2C_FIELD(var_r24_3, s32 *, 8) = (s32) M2C_FIELD(var_r25_3, s32 *, 0x30);
    M2C_FIELD(var_r24_3, s32 *, 0x38) = 0;
    M2C_FIELD(var_r24_3, s32 *, 0x3C) = 1;
    M2C_FIELD(var_r24_3, s32 *, 0x40) = 0;
    M2C_FIELD(var_r24_3, s32 *, 0x44) = 0;
    M2C_FIELD(var_r24_3, s32 *, 0x48) = 0;
    M2C_FIELD(var_r24_3, s32 *, 0x4C) = 0;
    M2C_FIELD(var_r24_3, s32 *, 0x50) = 0;
    fn_801DF584( (void *)(M2C_UNK)(var_r24_3 + 0x58) , -1, 0x20);
    var_r25_3 += 4;
    var_r23_3 += 1;
    var_r24_3 += 0xE0;
loop_43:
    if (var_r23_3 < var_r28_2) {
        goto block_42;
    }
block_44:
    return 0U;
}
