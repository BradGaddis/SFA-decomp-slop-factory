#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015FFD4(M2C_UNK);
extern "C" M2C_UNK fn_80160030(M2C_UNK);

extern "C" void fn_8003D47C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u32 sp8;
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r12;
    s32 temp_r7;
    s32 temp_r8_2;
    s32 temp_r9;
    s32 var_ctr_2;
    u32 var_r4;
    s32 var_r5;
    void *temp_r11_2;
    s8 var_r26;
    u32 *var_r27;
    u32 *var_r28;
    u32 temp_r30;
    u32 temp_r31;
    u32 temp_r8;
    u32 var_ctr;
    u32 var_r25;
    s32 var_r23;
    u32 var_r3;
    u32 var_r29;
    u32 var_r7;
    void *temp_r10_2;
    s32 var_r6;
    void *temp_r12_2;
    void *temp_r23;
    void *temp_r24;
    void *temp_r24_2;
    void *temp_r9_2;

    var_r27 = &sp8;
    var_r25 = arg1;
    var_r29 = arg0;
    var_r28 = var_r27;
    var_r26 = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
loop_1:
    temp_r31 = M2C_FIELD(var_r25, u32 *, 0);
    temp_r30 = M2C_FIELD(var_r25, u32 *, 4);
    if ((temp_r31 < 0x38U) || (temp_r30 <= 1U)) {
        var_r3 = 0;
    } else {
        /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_8015FFD4(((temp_r31 * temp_r30) + 0x1F) & 0xFFFFFFE0);
        if (var_r3 == 0) {
            var_r3 = 0;
        } else {
            M2C_FIELD(var_r29, u32 *, 0xC) = var_r3;
            var_r7 = var_r3;
            var_r4 = 0;
            M2C_FIELD(var_r29, u32 *, 0x10) = var_r7;
            if (temp_r30 > 0U) {
                temp_r8 = temp_r30 - 8;
                if (temp_r30 > 8U) {
                    var_r5 = 0;
                    var_ctr = (u32) (temp_r8 + 7) >> 3U;
                    if (temp_r8 > 0U) {
                        do {
                            temp_r24 = (void *) (var_r3 + var_r5);
                            M2C_FIELD(temp_r24, s32 *, 0) = -1;
                            temp_r11 = var_r4 + 4;
                            M2C_FIELD(temp_r24, s16 *, 0xA) = (s16) temp_r31;
                            temp_r10 = var_r4 + 5;
                            temp_r9 = var_r4 + 6;
                            M2C_FIELD(temp_r24, s8 *, 0xC) = var_r26;
                            temp_r23 = (void *) (var_r3 + ((var_r4 + 1) * temp_r31));
                            M2C_FIELD(temp_r24, void **, 0x18) = temp_r23;
                            temp_r7 = var_r4 + 7;
                            M2C_FIELD(temp_r23, s32 *, 0) = -1;
                            temp_r8_2 = var_r4 + 8;
                            var_r5 += temp_r31 * 8;
                            M2C_FIELD(temp_r23, s16 *, 0xA) = (s16) temp_r31;
                            M2C_FIELD(temp_r23, s8 *, 0xC) = var_r26;
                            temp_r24_2 = (void *) (var_r3 + ((var_r4 + 2) * temp_r31));
                            temp_r12 = (var_r4 + 3) * temp_r31;
                            var_r4 += 8;
                            M2C_FIELD(temp_r23, void **, 0x18) = temp_r24_2;
                            M2C_FIELD(temp_r24_2, s32 *, 0) = -1;
                            M2C_FIELD(temp_r24_2, s16 *, 0xA) = (s16) temp_r31;
                            temp_r12_2 = (void *) (var_r3 + temp_r12);
                            M2C_FIELD(temp_r24_2, s8 *, 0xC) = var_r26;
                            M2C_FIELD(temp_r24_2, void **, 0x18) = temp_r12_2;
                            M2C_FIELD(temp_r12_2, s32 *, 0) = -1;
                            temp_r11_2 = (void *) (var_r3 + (temp_r11 * temp_r31));
                            M2C_FIELD(temp_r12_2, s16 *, 0xA) = (s16) temp_r31;
                            M2C_FIELD(temp_r12_2, s8 *, 0xC) = var_r26;
                            temp_r10_2 = (void *) (var_r3 + (temp_r10 * temp_r31));
                            M2C_FIELD(temp_r12_2, void **, 0x18) = temp_r11_2;
                            M2C_FIELD(temp_r11_2, s32 *, 0) = -1;
                            M2C_FIELD(temp_r11_2, s16 *, 0xA) = (s16) temp_r31;
                            temp_r9_2 = (void *) (var_r3 + (temp_r9 * temp_r31));
                            M2C_FIELD(temp_r11_2, s8 *, 0xC) = var_r26;
                            M2C_FIELD(temp_r11_2, void **, 0x18) = temp_r10_2;
                            var_r7 = var_r3 + (temp_r7 * temp_r31);
                            M2C_FIELD(temp_r10_2, s32 *, 0) = -1;
                            M2C_FIELD(temp_r10_2, s16 *, 0xA) = (s16) temp_r31;
                            M2C_FIELD(temp_r10_2, s8 *, 0xC) = var_r26;
                            M2C_FIELD(temp_r10_2, void **, 0x18) = temp_r9_2;
                            M2C_FIELD(temp_r9_2, s32 *, 0) = -1;
                            M2C_FIELD(temp_r9_2, s16 *, 0xA) = (s16) temp_r31;
                            M2C_FIELD(temp_r9_2, s8 *, 0xC) = var_r26;
                            M2C_FIELD(temp_r9_2, u32 *, 0x18) = var_r7;
                            M2C_FIELD(var_r7, s32 *, 0) = -1;
                            M2C_FIELD(var_r7, s16 *, 0xA) = (s16) temp_r31;
                            M2C_FIELD(var_r7, s8 *, 0xC) = var_r26;
                            M2C_FIELD(var_r7, s32 *, 0x18) = (s32) (var_r3 + (temp_r8_2 * temp_r31));
                            var_ctr -= 1;
                        } while (var_ctr != 0);
                    }
                }
                var_r6 = var_r4 * temp_r31;
                var_ctr_2 = temp_r30 - var_r4;
                if (var_r4 < temp_r30) {
                    do {
                        var_r7 = var_r3 + var_r6;
                        M2C_FIELD(var_r7, s32 *, 0) = -1;
                        temp_r0 = (var_r4 + 1) * temp_r31;
                        var_r6 += temp_r31;
                        M2C_FIELD(var_r7, s16 *, 0xA) = (s16) temp_r31;
                        var_r4 += 1;
                        M2C_FIELD(var_r7, s8 *, 0xC) = var_r26;
                        M2C_FIELD(var_r7, s32 *, 0x18) = (s32) (var_r3 + temp_r0);
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
            }
            M2C_FIELD(var_r7, s32 *, 0x18) = 0;
            M2C_FIELD(var_r29, u32 *, 0x14) = var_r7;
            M2C_FIELD(var_r29, u32 *, 0x18) = temp_r31;
            M2C_FIELD(var_r29, s32 *, 0x1C) = (s32) (temp_r30 - 1);
            M2C_FIELD(var_r29, s32 *, 0x20) = 0;
            M2C_FIELD(var_r29, s32 *, 0x24) = 0;
        }
    }
    *var_r28 = var_r3;
    if ((u32) *var_r28 == 0) {
        var_r23 = 0;
loop_16:
        if (var_r23 < var_r26) {
            fn_80160030((s32) *var_r27);
            var_r27 += 4;
            var_r23 += 1;
            goto loop_16;
        }
        return;
    }
    var_r26 += 1;
    var_r29 += 0x1C;
    var_r28 += 4;
    var_r25 += 8;
    if (var_r26 >= 4) {
        return;
    }
    goto loop_1;
}
