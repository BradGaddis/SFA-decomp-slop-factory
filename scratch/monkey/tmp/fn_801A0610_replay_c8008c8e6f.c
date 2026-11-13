#include "types.h"


void fn_801A0610(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s16 *var_r5;
    s16 *var_r6;
    s16 *var_r7;
    s16 temp_r27;
    s16 temp_r27_2;
    s16 var_r29;
    s16 var_r29_2;
    s16 var_r29_4;
    s16 var_r30;
    s16 var_r30_2;
    s32 temp_r10;
    s32 temp_r27_3;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r7;
    s32 var_r8;
    s32 var_r9;
    u32 var_r27;
    u32 var_r28;
    u32 var_r29_3;
    u8 *var_r12;
    void *temp_r11;
    u8 *var_r4;

    temp_r7 = arg0 + (arg1 << 6);
    var_r9 = 0;
    temp_r10 = 8 / (s32) M2C_FIELD(arg0, s32 *, 0x54);
    temp_r11 = M2C_FIELD((arg0 + (arg1 * 4)), void **, 0x80);
    var_r6 = (short *) (temp_r7 + 0x190);
    var_r5 = (short *) (temp_r7 + 0x110);
    var_r4 = temp_r11;
    var_r12 = (unsigned char *) ((arg0 + ((arg1 * 0x10) + 0x2A8)) - 1);
    var_r7 = (short *) (temp_r7 + 0x210);
    var_r8 = 0;
loop_28:
    if (var_r8 < (s32) M2C_FIELD(arg0, s32 *, 0x44)) {
        if (temp_r11 == NULL) {
            var_r29 = 0;
        } else {
            var_r29 = M2C_FIELD(var_r4, s16 *, 0x18);
        }
        *var_r5 = var_r29;
        var_r29_2 = -0x8000;
        temp_r27 = (s16) (M2C_FIELD(temp_r11, f64 *, 0x80) * (f64) *var_r5);
        if (temp_r27 >= -0x8000) {
            var_r29_2 = temp_r27;
        }
        if (var_r29_2 > 0x7FFF) {
            var_r30 = 0x7FFF;
        } else {
            var_r30 = -0x8000;
            if (temp_r27 >= -0x8000) {
                var_r30 = temp_r27;
            }
        }
        *var_r6 = var_r30;
        if ((s16) *var_r6 < 0) {
            var_r27 = (var_r30 - 0x924) / 4681;
        } else {
            var_r27 = (var_r30 + 0x924) / 4681;
        }
        var_r29_3 = -8U;
        if ((s32) var_r27 >= -8) {
            var_r29_3 = var_r27;
        }
        if ((s32) var_r29_3 < 7) {
            var_r28 = -8U;
            if ((s32) var_r27 >= -8) {
                var_r28 = var_r27;
            }
        } else {
            var_r28 = 7;
        }
        var_r29_4 = -0x8000;
        temp_r27_2 = (s16) (M2C_FIELD(temp_r11, f64 *, 0x80) * (f64) (var_r28 * M2C_FIELD(temp_r11, s16 *, 0x7C)));
        if (temp_r27_2 >= -0x8000) {
            var_r29_4 = temp_r27_2;
        }
        if (var_r29_4 > 0x7FFF) {
            var_r30_2 = 0x7FFF;
        } else {
            var_r30_2 = -0x8000;
            if (temp_r27_2 >= -0x8000) {
                var_r30_2 = temp_r27_2;
            }
        }
        *var_r7 = var_r30_2;
        if ((var_r8 % temp_r10) == 0) {
            var_r9 = 1;
            var_r12 += 1;
            M2C_FIELD(var_r12, s8 *, 1) = 0;
        }
        temp_r30 = M2C_FIELD(arg0, s32 *, 0x54);
        temp_r31 = temp_r10 - var_r9;
        var_r9 += 1;
        temp_r27_3 = 8 - temp_r30;
        var_r4 += 2;
        var_r5 += 2;
        var_r6 += 2;
        var_r7 += 2;
        var_r8 += 1;
        *var_r12 |= (s8) (((s32) (u8) (var_r28 << temp_r27_3) >> temp_r27_3) << (temp_r30 * temp_r31));
        goto loop_28;
    }
}
