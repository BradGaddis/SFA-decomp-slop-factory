#include "types.h"

__declspec(section ".data") extern u8 lbl_8036C140[];
__declspec(section ".data") extern u8 lbl_8036C144[];

s32 fn_801B3AB0(void *arg0, void *arg1, s32 *arg2, s32 *arg3) {
    s16 var_r30;
    s32 temp_r11;
    s32 temp_r11_2;
    s32 temp_r12;
    s32 temp_r29;
    s32 temp_r30;
    s32 var_r10;
    s32 var_r7;
    s8 var_r29_2;
    u32 *var_r9;
    u32 var_r0;
    u32 var_r29;
    u32 var_r30_2;
    u32 var_r8;
    u8 temp_r31;

    var_r10 = 0;
    var_r7 = M2C_FIELD(arg0, s32 *, 8);
    var_r0 = M2C_FIELD(arg0, u32 *, 0);
    var_r8 = M2C_FIELD(arg0, u32 *, 4);
    var_r9 = M2C_FIELD(arg0, u32 **, 0xC);
    var_r29 = var_r0 >> 0x15U;
    temp_r11 = M2C_FIELD(arg1, s32 *, 4);
    temp_r12 = M2C_FIELD(arg1, s32 *, 8);
    if (var_r7 > 0x15) {
        var_r29 |= var_r8 >> (0x35 - var_r7);
    }
    if ((var_r29 >> 7U) == 0) {
        var_r30 = M2C_FIELD(lbl_8036C144 + (var_r29 * 2), M2C_UNK *, 0);
    } else {
        var_r30 = M2C_FIELD(lbl_8036C140 + ((var_r29 >> 5U) & 0x07FFFFFE), M2C_UNK *, 0);
    }
    var_r29_2 = (s8) var_r30;
    if ((s8) var_r30 == 0x7F) {
        var_r10 = -1;
    } else {
        temp_r31 = (u8) ((u32) var_r30 >> 8U);
        var_r7 += temp_r31;
        if (var_r7 >= 0x20) {
            var_r7 -= 0x20;
            var_r0 = var_r8 << var_r7;
            var_r8 = *var_r9;
            var_r9 += 4;
        } else {
            var_r0 <<= temp_r31;
        }
        if (var_r29_2 == 0) {
            *arg2 = *arg3;
        } else {
            if (temp_r11 != 0) {
                temp_r30 = 0x20 - temp_r11;
                if (var_r7 >= temp_r30) {
                    var_r7 -= temp_r30;
                    if (var_r7 != 0) {
                        var_r30_2 = (u32) (var_r0 | (var_r8 >> (temp_r11 - var_r7))) >> temp_r30;
                        var_r0 = var_r8 << var_r7;
                    } else {
                        var_r30_2 = var_r0 >> temp_r30;
                        var_r0 = var_r8;
                    }
                    var_r8 = *var_r9;
                    var_r9 += 4;
                } else {
                    var_r30_2 = var_r0 >> temp_r30;
                    var_r7 += temp_r11;
                    var_r0 <<= temp_r11;
                }
                temp_r29 = var_r29_2 << temp_r11;
                temp_r11_2 = (M2C_FIELD(arg1, s32 *, 0xC) - 1) - var_r30_2;
                if (temp_r29 > 0) {
                    var_r29_2 = temp_r29 - temp_r11_2;
                } else {
                    var_r29_2 = temp_r29 + temp_r11_2;
                }
            }
            *arg2 = (s32) ((var_r29_2 + *arg3) << temp_r12) >> temp_r12;
            *arg3 = *arg2;
        }
        if ((s32) M2C_FIELD(arg1, s32 *, 0) != 0) {
            *arg2 *= 2;
        }
    }
    M2C_FIELD(arg0, u32 *, 0) = var_r0;
    M2C_FIELD(arg0, u32 *, 4) = var_r8;
    M2C_FIELD(arg0, s32 *, 8) = var_r7;
    M2C_FIELD(arg0, u32 **, 0xC) = var_r9;
    return var_r10;
}
