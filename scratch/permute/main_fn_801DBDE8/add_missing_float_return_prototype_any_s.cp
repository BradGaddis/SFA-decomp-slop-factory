#include "types.h"



extern "C" M2C_UNK __div2i(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801DF5FC(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801F7320(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801FA8E4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

M2C_UNK memset(s32, M2C_UNK, M2C_UNK, s32);         /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021A8D4;
__declspec(section ".data") extern s32 lbl_8036C1A8;
__declspec(section ".data") extern M2C_UNK lbl_8037EEF0;

extern "C" u32 fn_801DBDE8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK sp58;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r21_2;
    s32 temp_r22;
    s32 temp_r22_2;
    s32 temp_r23_2;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r4;
    s32 temp_r4_10;
    s32 temp_r4_11;
    s32 temp_r4_12;
    s32 temp_r4_13;
    s32 temp_r4_14;
    s32 temp_r4_15;
    s32 temp_r4_16;
    s32 temp_r4_17;
    s32 temp_r4_18;
    s32 temp_r4_19;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s32 temp_r4_8;
    s32 temp_r4_9;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r6_4;
    s32 temp_r6_5;
    s32 temp_r7;
    s32 temp_r7_4;
    s32 temp_r7_7;
    s32 temp_r8_6;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r24;
    s32 var_r27;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_4;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r5_4;
    s32 var_r5_5;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_4;
    s32 var_r8_2;
    u32 temp_r21;
    u32 temp_r21_3;
    u32 temp_r23;
    u32 temp_r3;
    u32 temp_r4_20;
    u32 temp_r5_4;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_5;
    u32 temp_r7_6;
    u32 temp_r7_8;
    u32 temp_r7_9;
    u32 temp_r8;
    u32 temp_r8_2;
    u32 temp_r8_3;
    u32 temp_r8_4;
    u32 temp_r8_5;
    u32 temp_r8_7;
    u32 temp_r9;
    u32 temp_r9_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_r6_3;
    u32 var_r6_5;
    u32 var_r7;
    u32 var_r7_2;
    u32 var_r8;
    u8 *var_r3_3;
    u8 *var_r5_3;

    temp_r3 = M2C_FIELD(arg2, u32 *, 0xC) ^ 1;
    if (((temp_r3 | (M2C_FIELD(arg2, u32 *, 8) ^ 0)) == 0) || ((s32) M2C_FIELD(arg0, s32 *, 0) == 0)) {
        M2C_FIELD(arg3, s32 *, 0) = M2C_BITWISE(f64, M2C_FIELD(arg1, s32 *, 0));
        M2C_FIELD(arg3, u32 *, 8) = M2C_BITWISE(f64, M2C_FIELD(arg1, u32 *, 8));
        return temp_r3;
    }
    var_r5 = M2C_FIELD(arg0, s32 *, 0x188);
    temp_r7 = M2C_FIELD(arg1, s32 *, 0);
    var_r6 = M2C_FIELD(arg0, s32 *, 0x18C);
    temp_r4 = temp_r7 ^ 0x80000000;
    if (-((temp_r4 - temp_r4) - !M2C_CARRY) != 0) {

    } else {
        var_r6 = M2C_FIELD(arg1, s32 *, 4);
        var_r5 = temp_r7;
    }
    M2C_FIELD(arg1, s32 *, 4) = var_r6;
    M2C_FIELD(arg1, s32 *, 0) = var_r5;
    if ((s32) M2C_FIELD(arg0, s32 *, 4) == 1) {
        M2C_FIELD(arg0, s32 *, 8) = 0;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 8) == 0) {
        temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x188) ^ 0x80000000;
        if (-((temp_r4_2 - temp_r4_2) - !M2C_CARRY) != 0) {
            M2C_FIELD(arg0, s32 *, 8) = 1;
            if (((M2C_FIELD(arg0, s32 *, 0x17C) ^ -1) | (M2C_FIELD(arg0, s32 *, 0x178) ^ -1)) == 0) {
                temp_r8 = M2C_FIELD(arg1, u32 *, 0xC);
                temp_r4_3 = M2C_FIELD(arg0, s32 *, 0x15C);
                temp_r7_2 = M2C_FIELD(arg0, u32 *, 0x158);
                temp_ret = __div2i(MULTU_HI(temp_r8, temp_r4_3) + (M2C_FIELD(arg1, u32 *, 8) * temp_r4_3) + (temp_r8 * temp_r7_2), temp_r8 * temp_r4_3, M2C_FIELD(arg0, u32 *, 0x160), M2C_FIELD(arg0, u32 *, 0x164), temp_r7_2, temp_r8, (u32) &lbl_8037EEF0, ((s32)0));
                var_r8 = (u32) (u64) temp_ret;
                var_r7 = temp_ret;
            } else {
                temp_r8_2 = M2C_FIELD(arg1, u32 *, 0xC);
                temp_r4_4 = M2C_FIELD(arg0, s32 *, 0x16C);
                temp_r7_3 = M2C_FIELD(arg0, u32 *, 0x168);
                temp_ret_2 = __div2i(MULTU_HI(temp_r8_2, temp_r4_4) + (M2C_FIELD(arg1, u32 *, 8) * temp_r4_4) + (temp_r8_2 * temp_r7_3), temp_r8_2 * temp_r4_4, M2C_FIELD(arg0, u32 *, 0x170), M2C_FIELD(arg0, u32 *, 0x174), temp_r7_3, temp_r8_2, (u32) &lbl_8037EEF0, ((s32)0));
                var_r8 = (u32) (u64) temp_ret_2;
                var_r7 = temp_ret_2;
            }
            M2C_FIELD(arg0, s32 *, 0x17C) = (s32) M2C_FIELD(arg2, s32 *, 4);
            M2C_FIELD(arg0, s32 *, 0x178) = (s32) M2C_FIELD(arg2, s32 *, 0);
            temp_r6 = M2C_FIELD(arg1, s32 *, 0);
            M2C_FIELD(arg0, s32 *, 0x184) = (s32) (M2C_FIELD(arg1, s32 *, 4) + var_r8);
            M2C_FIELD(arg0, s32 *, 0x180) = (s32) (temp_r6 + var_r7 + M2C_CARRY);
            memset(arg0 + 0x18, 0, 0xF0, temp_r6);
            M2C_FIELD(arg0, s32 *, 0x14) = 0;
            M2C_FIELD(arg0, s32 *, 0x19C) = (s32) (M2C_FIELD(arg0, s32 *, 0x19C) + 1);
        } else if ((s32) M2C_FIELD(arg0, s32 *, 0xC) == 0) {
            M2C_FIELD(arg0, s32 *, 8) = 1;
        }
    }
    var_r5_2 = M2C_FIELD(arg0, s32 *, 0x188);
    temp_r7_4 = M2C_FIELD(arg1, s32 *, 0);
    var_r6_2 = M2C_FIELD(arg0, s32 *, 0x18C);
    temp_r4_5 = temp_r7_4 ^ 0x80000000;
    if (-((temp_r4_5 - temp_r4_5) - !M2C_CARRY) != 0) {

    } else {
        var_r6_2 = M2C_FIELD(arg1, s32 *, 4);
        var_r5_2 = temp_r7_4;
    }
    M2C_FIELD(arg0, s32 *, 0x18C) = var_r6_2;
    M2C_FIELD(arg0, s32 *, 0x188) = var_r5_2;
    temp_r6_2 = M2C_FIELD(arg0, s32 *, 0x178);
    temp_r4_6 = M2C_FIELD(arg0, s32 *, 0x17C);
    if (((temp_r4_6 ^ -1) | (temp_r6_2 ^ -1)) == 0) {
        var_r27 = 0;
        var_r24 = 0;
    } else {
        temp_r9 = M2C_FIELD(arg1, u32 *, 0xC);
        temp_r4_7 = M2C_FIELD(arg2, s32 *, 4) - temp_r4_6;
        temp_r8_3 = M2C_FIELD(arg1, u32 *, 8);
        temp_r7_5 = (M2C_FIELD(arg2, s32 *, 0) - temp_r6_2) - !M2C_CARRY;
        temp_ret_3 = __div2i(MULTU_HI(temp_r9, temp_r4_7) + (temp_r8_3 * temp_r4_7) + (temp_r9 * temp_r7_5), temp_r9 * temp_r4_7, M2C_FIELD(arg2, u32 *, 8), M2C_FIELD(arg2, u32 *, 0xC), temp_r7_5, temp_r8_3, temp_r9, ((s32)0));
        var_r27 = M2C_FIELD(arg0, s32 *, 0x184) + (u32) (u64) temp_ret_3;
        var_r24 = M2C_FIELD(arg0, s32 *, 0x180) + temp_ret_3 + M2C_CARRY;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 8) == 0) {
        temp_r4_8 = M2C_FIELD(arg0, s32 *, 0x188) ^ 0x80000000;
        if (-((temp_r4_8 - temp_r4_8) - !M2C_CARRY) != 0) {
            if ((s32) M2C_FIELD(arg0, s32 *, 0xC) != 0) {
                M2C_FIELD(arg0, s32 *, 0x17C) = (s32) M2C_FIELD(arg2, s32 *, 4);
                M2C_FIELD(arg0, s32 *, 0x178) = (s32) M2C_FIELD(arg2, s32 *, 0);
                M2C_FIELD(arg0, s32 *, 0x184) = (s32) M2C_FIELD(arg0, s32 *, 0x18C);
                M2C_FIELD(arg0, s32 *, 0x180) = (s32) M2C_FIELD(arg0, s32 *, 0x188);
            } else {
                M2C_FIELD(arg0, s32 *, 0x17C) = (s32) M2C_FIELD(arg2, s32 *, 4);
                M2C_FIELD(arg0, s32 *, 0x178) = (s32) M2C_FIELD(arg2, s32 *, 0);
                M2C_FIELD(arg0, s32 *, 0x184) = (s32) M2C_FIELD(arg0, s32 *, 0x12C);
                M2C_FIELD(arg0, s32 *, 0x180) = (s32) M2C_FIELD(arg0, s32 *, 0x128);
            }
            M2C_FIELD(arg0, s32 *, 0x190) = (s32) (M2C_FIELD(arg0, s32 *, 0x190) + 1);
        }
    } else if ((s32) M2C_FIELD(arg0, s32 *, 0xC) == 1) {
        temp_r25 = M2C_FIELD(arg1, s32 *, 4) - var_r27;
        temp_r4_9 = ((M2C_FIELD(arg1, s32 *, 0) - var_r24) - !M2C_CARRY) ^ 0x80000000;
        if (-((temp_r4_9 - temp_r4_9) - !M2C_CARRY) != 0) {

        }
        temp_r8_4 = M2C_FIELD(arg1, u32 *, 0xC);
        temp_r4_10 = M2C_FIELD(arg0, s32 *, 0x14C);
        temp_r7_6 = M2C_FIELD(arg0, u32 *, 0x148);
        temp_r5 = __div2i(MULTU_HI(temp_r8_4, temp_r4_10) + (M2C_FIELD(arg1, u32 *, 8) * temp_r4_10) + (temp_r8_4 * temp_r7_6), temp_r8_4 * temp_r4_10, M2C_FIELD(arg0, u32 *, 0x150), M2C_FIELD(arg0, u32 *, 0x154), temp_r7_6, temp_r8_4, ((s32)0), ((s32)0)) ^ 0x80000000;
        if (-((temp_r5 - temp_r5) - !M2C_CARRY) != 0) {
            M2C_FIELD(arg0, s32 *, 0x17C) = (s32) M2C_FIELD(arg2, s32 *, 4);
            M2C_FIELD(arg0, s32 *, 0x178) = (s32) M2C_FIELD(arg2, s32 *, 0);
            temp_r6_3 = M2C_FIELD(arg1, s32 *, 4);
            M2C_FIELD(arg0, s32 *, 0x184) = temp_r6_3;
            M2C_FIELD(arg0, s32 *, 0x180) = (s32) M2C_FIELD(arg1, s32 *, 0);
            memset(arg0 + 0x18, 0, 0xF0, temp_r6_3);
            M2C_FIELD(arg0, s32 *, 0x14) = 0;
            M2C_FIELD(arg0, s32 *, 0x19C) = (s32) (M2C_FIELD(arg0, s32 *, 0x19C) + 1);
            M2C_FIELD(arg0, s32 *, 0x1A0) = (s32) (M2C_FIELD(arg0, s32 *, 0x1A0) + 1);
        } else {
            var_r0 = 0;
            var_r3_2 = 0;
            M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + 1);
            M2C_FIELD((arg0 + ((M2C_FIELD(arg0, s32 *, 0x14) % M2C_FIELD(arg0, s32 *, 0x10)) * 4)), s32 *, 0x18) = temp_r25;
            temp_r7_7 = M2C_FIELD(arg0, s32 *, 0x10);
            if (temp_r7_7 > 0) {
                temp_r5_2 = temp_r7_7 - 8;
                if (temp_r7_7 > 8) {
                    var_r6_3 = arg0;
                    var_ctr = (u32) (temp_r5_2 + 7) >> 3U;
                    if (temp_r5_2 > 0) {
                        do {
                            var_r3_2 += 8;
                            temp_r4_11 = M2C_FIELD(var_r6_3, s32 *, 0x34);
                            temp_r0 = var_r0 + M2C_FIELD(var_r6_3, s32 *, 0x18) + M2C_FIELD(var_r6_3, s32 *, 0x1C) + M2C_FIELD(var_r6_3, s32 *, 0x20) + M2C_FIELD(var_r6_3, s32 *, 0x24) + M2C_FIELD(var_r6_3, s32 *, 0x28) + M2C_FIELD(var_r6_3, s32 *, 0x2C) + M2C_FIELD(var_r6_3, s32 *, 0x30);
                            var_r6_3 += 0x20;
                            var_r0 = temp_r0 + temp_r4_11;
                            var_ctr -= 1;
                        } while (var_ctr != 0);
                    }
                }
                var_r5_3 = (unsigned char *) (arg0 + (var_r3_2 * 4));
                var_ctr_2 = temp_r7_7 - var_r3_2;
                if (var_r3_2 < temp_r7_7) {
                    do {
                        temp_r3_2 = M2C_FIELD(var_r5_3, s32 *, 0x18);
                        var_r5_3 += 4;
                        var_r0 += temp_r3_2;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
            }
            temp_r0_2 = var_r0 / temp_r7_7;
            M2C_FIELD(arg0, s32 *, 0x1A4) = temp_r0_2;
            temp_r22 = temp_r0_2 >> 0x1F;
            M2C_FIELD(arg0, s32 *, 0x1A8) = temp_r0_2;
            temp_r8_5 = M2C_FIELD(arg1, u32 *, 0xC);
            temp_r4_12 = M2C_FIELD(arg0, s32 *, 0x13C);
            temp_r7_8 = M2C_FIELD(arg0, u32 *, 0x138);
            temp_ret_4 = __div2i(MULTU_HI(temp_r8_5, temp_r4_12) + (M2C_FIELD(arg1, u32 *, 8) * temp_r4_12) + (temp_r8_5 * temp_r7_8), temp_r8_5 * temp_r4_12, M2C_FIELD(arg0, u32 *, 0x140), M2C_FIELD(arg0, u32 *, 0x144), temp_r7_8, temp_r8_5, ((s32)0), ((s32)0));
            temp_r6_4 = temp_r22 ^ 0x80000000;
            temp_r21 = (u32) (u64) temp_ret_4;
            temp_r23 = temp_ret_4;
            if (-((temp_r6_4 - temp_r6_4) - (M2C_CARRY == 0)) != 0) {

            }
            temp_r4_13 = temp_r23 ^ 0x80000000;
            if (-((temp_r4_13 - temp_r4_13) - !M2C_CARRY) != 0) {
                if (-((temp_r4_13 - temp_r4_13) - !M2C_CARRY) != 0) {
                    temp_ret_5 = __div2i(((temp_r22 * 2) & ~1) | ((u32) temp_r0_2 >> 0x1FU), temp_r0_2 * 2, temp_r23, temp_r21, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    temp_r4_14 = (u32) (u64) temp_ret_5 - 1;
                    M2C_FIELD(arg0, s32 *, 0x194) = (s32) (M2C_FIELD(arg0, s32 *, 0x194) + temp_r4_14);
                    var_r8_2 = temp_r4_14;
                    var_r5_4 = temp_ret_5 - 1 + M2C_CARRY;
                } else {
                    temp_ret_6 = __div2i(((temp_r22 * 2) & ~1) | ((u32) temp_r0_2 >> 0x1FU), temp_r0_2 * 2, temp_r23, temp_r21, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    temp_r5_3 = (u32) (u64) temp_ret_6 + 1;
                    var_r8_2 = temp_r5_3;
                    var_r5_4 = temp_ret_6 + M2C_CARRY;
                    M2C_FIELD(arg0, s32 *, 0x198) = (s32) (M2C_FIELD(arg0, s32 *, 0x198) + (0 - temp_r5_3));
                }
                var_r7_2 = arg0;
                var_r6_4 = 0;
                M2C_FIELD(arg0, s32 *, 0x17C) = (s32) M2C_FIELD(arg2, s32 *, 4);
                M2C_FIELD(arg0, s32 *, 0x178) = (s32) M2C_FIELD(arg2, s32 *, 0);
                temp_r5_4 = var_r8_2 * temp_r21;
                temp_r3_3 = MULTU_HI(var_r8_2, temp_r21) + (var_r5_4 * temp_r21) + (var_r8_2 * temp_r23);
                temp_r4_15 = ((((temp_r5_4 << 0x1F) | (temp_r5_4 >> 1U)) & ~0x80000000) | (temp_r3_3 << 0x1F)) + M2C_CARRY;
                M2C_FIELD(arg0, s32 *, 0x184) = (s32) (var_r27 + temp_r4_15);
                M2C_FIELD(arg0, s32 *, 0x180) = (s32) (var_r24 + ((s32) ((temp_r3_3 & ~1) | (temp_r5_4 & 1)) / 2) + M2C_CARRY);
loop_49:
                temp_r8_6 = M2C_FIELD(arg0, s32 *, 0x10);
                if (var_r6_4 < temp_r8_6) {
                    var_r6_4 += 1;
                    M2C_FIELD(var_r7_2, s32 *, 0x18) = (s32) (M2C_FIELD(var_r7_2, s32 *, 0x18) - temp_r4_15);
                    var_r7_2 += 4;
                    goto loop_49;
                }
                var_r4 = 0;
                var_r5_5 = 0;
                if (temp_r8_6 > 0) {
                    temp_r3_4 = temp_r8_6 - 8;
                    if (temp_r8_6 > 8) {
                        var_r6_5 = arg0;
                        var_ctr_3 = (u32) (temp_r3_4 + 7) >> 3U;
                        if (temp_r3_4 > 0) {
                            do {
                                var_r5_5 += 8;
                                temp_r0_3 = M2C_FIELD(var_r6_5, s32 *, 0x34);
                                temp_r4_16 = var_r4 + M2C_FIELD(var_r6_5, s32 *, 0x18) + M2C_FIELD(var_r6_5, s32 *, 0x1C) + M2C_FIELD(var_r6_5, s32 *, 0x20) + M2C_FIELD(var_r6_5, s32 *, 0x24) + M2C_FIELD(var_r6_5, s32 *, 0x28) + M2C_FIELD(var_r6_5, s32 *, 0x2C) + M2C_FIELD(var_r6_5, s32 *, 0x30);
                                var_r6_5 += 0x20;
                                var_r4 = temp_r4_16 + temp_r0_3;
                                var_ctr_3 -= 1;
                            } while (var_ctr_3 != 0);
                        }
                    }
                    var_r3_3 = (unsigned char *) (arg0 + (var_r5_5 * 4));
                    var_ctr_4 = temp_r8_6 - var_r5_5;
                    if (var_r5_5 < temp_r8_6) {
                        do {
                            temp_r0_4 = M2C_FIELD(var_r3_3, s32 *, 0x18);
                            var_r3_3 += 4;
                            var_r4 += temp_r0_4;
                            var_ctr_4 -= 1;
                        } while (var_ctr_4 != 0);
                    }
                }
                M2C_FIELD(arg0, s32 *, 0x1A8) = (s32) (var_r4 / temp_r8_6);
            }
        }
    }
    temp_r6_5 = M2C_FIELD(arg0, s32 *, 0x178);
    temp_r4_17 = M2C_FIELD(arg0, s32 *, 0x17C);
    if (((temp_r4_17 ^ -1) | (temp_r6_5 ^ -1)) == 0) {
        var_r4_2 = 0;
        var_r0_2 = 0;
    } else {
        temp_r9_2 = M2C_FIELD(arg1, u32 *, 0xC);
        temp_r4_18 = M2C_FIELD(arg2, s32 *, 4) - temp_r4_17;
        temp_r8_7 = M2C_FIELD(arg1, u32 *, 8);
        temp_r7_9 = (M2C_FIELD(arg2, s32 *, 0) - temp_r6_5) - !M2C_CARRY;
        temp_ret_7 = __div2i(MULTU_HI(temp_r9_2, temp_r4_18) + (temp_r8_7 * temp_r4_18) + (temp_r9_2 * temp_r7_9), temp_r9_2 * temp_r4_18, M2C_FIELD(arg2, u32 *, 8), M2C_FIELD(arg2, u32 *, 0xC), temp_r7_9, temp_r8_7, temp_r9_2, ((s32)0));
        var_r4_2 = M2C_FIELD(arg0, s32 *, 0x184) + (u32) (u64) temp_ret_7;
        var_r0_2 = M2C_FIELD(arg0, s32 *, 0x180) + temp_ret_7 + M2C_CARRY;
    }
    M2C_FIELD(arg3, s32 *, 4) = var_r4_2;
    M2C_FIELD(arg3, s32 *, 0) = var_r0_2;
    M2C_FIELD(arg3, u32 *, 0xC) = (u32) M2C_FIELD(arg1, u32 *, 0xC);
    M2C_FIELD(arg3, u32 *, 8) = (u32) M2C_FIELD(arg1, u32 *, 8);
    temp_r4_19 = M2C_FIELD(arg3, s32 *, 0) ^ 0x80000000;
    if (-((temp_r4_19 - temp_r4_19) - !M2C_CARRY) != 0) {
        M2C_FIELD(arg3, s32 *, 0) = M2C_BITWISE(f64, M2C_FIELD(arg0, s32 *, 0x128));
        M2C_FIELD(arg3, u32 *, 8) = (f64) M2C_FIELD(arg0, f64 *, 0x130);
    }
    M2C_FIELD(arg0, f64 *, 0x108) = M2C_BITWISE(f64, M2C_FIELD(arg1, s32 *, 0));
    M2C_FIELD(arg0, f64 *, 0x110) = M2C_BITWISE(f64, M2C_FIELD(arg1, u32 *, 8));
    M2C_FIELD(arg0, f64 *, 0x118) = M2C_BITWISE(f64, M2C_FIELD(arg2, s32 *, 0));
    M2C_FIELD(arg0, f64 *, 0x120) = M2C_BITWISE(f64, M2C_FIELD(arg2, u32 *, 8));
    M2C_FIELD(arg0, s32 *, 0x128) = M2C_BITWISE(f64, M2C_FIELD(arg3, s32 *, 0));
    M2C_FIELD(arg0, f64 *, 0x130) = M2C_BITWISE(f64, M2C_FIELD(arg3, u32 *, 8));
    var_r3_4 = M2C_FIELD(arg1, s32 *, 4) - M2C_FIELD(arg3, s32 *, 4);
    temp_r5_5 = var_r3_4;
    if ((s32) M2C_FIELD(arg0, s32 *, 8) == 0) {
        temp_r0_5 = M2C_FIELD(arg0, s32 *, 0x1AC);
        if (temp_r0_5 > var_r3_4) {
            var_r3_4 = temp_r0_5;
        }
        M2C_FIELD(arg0, s32 *, 0x1AC) = var_r3_4;
        var_r0_3 = temp_r5_5;
        var_r3 = M2C_FIELD(arg0, s32 *, 0x1B0);
        if (var_r3 < temp_r5_5) {
            var_r0_3 = var_r3;
        }
        M2C_FIELD(arg0, s32 *, 0x1B0) = var_r0_3;
    } else {
        temp_r0_6 = M2C_FIELD(arg0, s32 *, 0x1B4);
        if (temp_r0_6 > var_r3_4) {
            var_r3_4 = temp_r0_6;
        }
        M2C_FIELD(arg0, s32 *, 0x1B4) = var_r3_4;
        var_r0_4 = temp_r5_5;
        var_r3 = M2C_FIELD(arg0, s32 *, 0x1B8);
        if (var_r3 < temp_r5_5) {
            var_r0_4 = var_r3;
        }
        M2C_FIELD(arg0, s32 *, 0x1B8) = var_r0_4;
    }
    M2C_FIELD(&lbl_8037EEF0, u32 *, 0x10) = arg0;
    if ((u32) M2C_FIELD(&lbl_8037EEF0, u32 *, 4) != 0U) {
        temp_r22_2 = M2C_FIELD(arg0, s32 *, 0x128);
        temp_r23_2 = M2C_FIELD(arg0, s32 *, 0x12C);
        temp_r21_2 = M2C_BITWISE(s32, M2C_FIELD(arg0, f64 *, 0x108));
        temp_r25_2 = M2C_FIELD(arg0, s32 *, 0x10C);
        temp_r28 = M2C_FIELD(arg0, s32 *, 0x18C);
        temp_r29 = M2C_BITWISE(s32, M2C_FIELD(arg0, f64 *, 0x118));
        temp_r24 = fn_801DF5FC(0x3E8, M2C_FIELD(arg0, s32 *, 0x11C), M2C_FIELD(arg0, s32 *, 0x124));
        temp_ret_8 = __div2i(M2C_BITWISE(u32, M2C_FIELD(arg0, f64 *, 0x118)), (u32) M2C_FIELD(arg0, s32 *, 0x11C), M2C_BITWISE(u32, M2C_FIELD(arg0, f64 *, 0x120)), (u32) M2C_FIELD(arg0, s32 *, 0x124), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_f1 = M2C_BITWISE(f32, temp_ret_8);
        temp_r4_20 = (u32) (u64) temp_ret_8;
        sp8 = temp_r28;
        spC = temp_r25_2;
        sp10 = temp_r23_2;
        sp14 = temp_r25_2 - temp_r23_2;
        sp18 = temp_r28 - temp_r23_2;
        sp1C = M2C_FIELD(arg0, s32 *, 0x1AC);
        sp20 = M2C_FIELD(arg0, s32 *, 0x1B0);
        sp24 = M2C_FIELD(arg0, s32 *, 0x1B4);
        sp28 = M2C_FIELD(arg0, s32 *, 0x1B8);
        sp2C = M2C_FIELD(arg0, s32 *, 4);
        sp30 = M2C_FIELD(arg0, s32 *, 8);
        sp34 = M2C_FIELD(arg0, s32 *, 0x19C);
        sp38 = M2C_FIELD(arg0, s32 *, 0x1A0);
        sp3C = M2C_FIELD(arg0, s32 *, 0x190);
        sp40 = M2C_FIELD(arg0, s32 *, 0x194);
        sp44 = M2C_FIELD(arg0, s32 *, 0x198);
        sp48 = M2C_FIELD(arg0, s32 *, 0x1A4);
        sp4C = M2C_FIELD(arg0, s32 *, 0x1A8);
        sp50 = lbl_8036C1A8;
        /* add `extern f32 fn_801F7320(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r21_3 = fn_801F7320((u32) &sp58, (u32) &lbl_8021A8D4, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_801FA8E4(M2C_FIELD(&lbl_8037EEF0, u32 *, 0xC), (u32) &sp58, ((s32)0), ((s32)0));
        var_r3 = M2C_FIELD(&lbl_8037EEF0, u32 *, 0xC) + temp_r21_3;
        M2C_FIELD(&lbl_8037EEF0, u32 *, 0xC) = (u32) var_r3;
        if ((u32) var_r3 >= (u32) (M2C_FIELD(&lbl_8037EEF0, u32 *, 4) + (M2C_FIELD(&lbl_8037EEF0, s32 *, 0) - 0x400))) {
            M2C_FIELD(&lbl_8037EEF0, u32 *, 0xC) = (u32) M2C_FIELD(&lbl_8037EEF0, u32 *, 8);
        }
    }
    return (u32) var_r3;
}
