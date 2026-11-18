#include "types.h"

__declspec(section ".data") extern f64 lbl_802172D8;
__declspec(section ".data") extern s32 lbl_802971A0;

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

void fn_801A0844(u32 arg0, u32 arg1) {
    s16 *var_r4;
    s16 *var_r7;
    s16 temp_r0;
    s16 temp_r11;
    s16 temp_r12;
    s16 temp_r30;
    s16 temp_r6_2;
    s16 temp_r8_2;
    s16 temp_r8_3;
    s16 temp_r8_4;
    s16 var_r11;
    s16 var_r11_2;
    s16 var_r11_4;
    s16 var_r12;
    s16 var_r12_3;
    s16 var_r29_2;
    s16 var_r6;
    s16 var_r6_2;
    s16 var_r6_3;
    s16 var_r6_5;
    s16 var_r6_6;
    s16 var_r6_7;
    s16 var_r6_8;
    s16 var_r8_2;
    s16 var_r8_3;
    s32 temp_r0_2;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r11_3;
    s32 var_r12_2;
    s32 var_r29;
    s32 var_r5_2;
    s32 var_r8;
    u8 var_r11_5;
    u8 var_r6_4;
    u8 var_r8_4;
    u8 *temp_r10;
    void *temp_r29;
    void *temp_r6;
    void *temp_r8;
    u8 *temp_r9;
    u8 *var_r29_3;
    u8 *var_r30;
    u8 *var_r4_2;
    u8 *var_r5;

    var_r7 = (short *) (arg0 + ((arg1 << 6) + 0x90));
    temp_r6 = (void *) (arg0 + (arg1 * 2));
    var_r4 = var_r7;
    var_r8 = 0;
    temp_r9 = M2C_FIELD((arg0 + (arg1 * 4)), void **, 0x80);
    temp_r10 = M2C_FIELD(temp_r9, void **, 0x88);
    var_r5 = temp_r9;
    M2C_FIELD(temp_r9, s16 *, 8) = (s16) M2C_FIELD(temp_r6, s16 *, 0x88);
    M2C_FIELD(temp_r9, s16 *, 0xA) = (s16) M2C_FIELD(temp_r6, s16 *, 0x8C);
loop_21:
    if (var_r8 < (s32) M2C_FIELD(arg0, s32 *, 0x44)) {
        temp_r0 = *var_r4;
        if (var_r8 == 0) {
            var_r29 = 0;
            var_r30 = temp_r9;
loop_4:
            if (var_r29 < (s32) M2C_FIELD(temp_r9, s32 *, 0x14)) {
                M2C_FIELD(var_r30, s16 *, 0x18) = 0;
                var_r30 += 2;
                var_r29 += 1;
                goto loop_4;
            }
            M2C_FIELD(temp_r9, s32 *, 0x78) = 0;
        }
        if (temp_r9 != NULL) {
            var_r11 = -0x8000;
            temp_r12 = (temp_r0 - ((s32) (M2C_FIELD(temp_r9, s16 *, 4) * M2C_FIELD(temp_r9, s16 *, 8)) >> 0xC)) - ((s32) (M2C_FIELD(temp_r9, s16 *, 6) * M2C_FIELD(temp_r9, s16 *, 0xA)) >> 0xC);
            if (temp_r12 >= -0x8000) {
                var_r11 = temp_r12;
            }
            if (var_r11 > 0x7FFF) {
                var_r11_2 = 0x7FFF;
            } else {
                var_r11_2 = -0x8000;
                if (temp_r12 >= -0x8000) {
                    var_r11_2 = temp_r12;
                }
            }
            var_r29_2 = var_r11_2;
            M2C_FIELD(var_r5, s16 *, 0x18) = var_r11_2;
            var_r12 = var_r29_2;
            if (var_r29_2 < 0) {
                var_r12 = -var_r29_2;
            }
            if (var_r12 > (s32) M2C_FIELD(temp_r9, s32 *, 0x78)) {
                if (var_r29_2 < 0) {
                    var_r29_2 = -var_r29_2;
                }
                M2C_FIELD(temp_r9, s32 *, 0x78) = (s32) var_r29_2;
            }
            M2C_FIELD(temp_r9, s16 *, 0xA) = (s16) M2C_FIELD(temp_r9, s16 *, 8);
            if (M2C_FIELD(temp_r9, s16 *, 0xA)) M2C_FIELD(temp_r9, s16 *, 8) = temp_r0;
        }
        var_r4 += 2;
        var_r5 += 2;
        var_r8 += 1;
        goto loop_21;
    }
    var_r11_3 = lbl_802971A0;
    var_r0 = var_r11_3;
    temp_r4 = ((M2C_FIELD(temp_r9, s32 *, 0x78) - 1) / 7) + 1;
    if (temp_r4 < var_r11_3) {
        var_r0 = temp_r4;
    }
    if (var_r0 > 1) {
        if (temp_r4 < var_r11_3) {
            var_r11_3 = temp_r4;
        }
    } else {
        var_r11_3 = 1;
    }
    M2C_FIELD(temp_r9, s16 *, 0x7C) = (s16) var_r11_3;
    temp_r0_2 = M2C_FIELD(temp_r9, s32 *, 0x78);
    if (temp_r0_2 == 0) {
        M2C_FIELD(temp_r9, f64 *, 0x80) = (f64) lbl_802172D8;
    } else {
        M2C_FIELD(temp_r9, f64 *, 0x80) = (f64) (lbl_802172D8 / (f64) temp_r0_2);
    }
    temp_r8 = M2C_FIELD(temp_r9, void **, 0x88);
    var_r5_2 = 0;
    var_r4_2 = temp_r9;
    M2C_FIELD(temp_r8, s16 *, 8) = (s16) M2C_FIELD(temp_r6, s16 *, 0x88);
    M2C_FIELD(temp_r8, s16 *, 0xA) = (s16) M2C_FIELD(temp_r6, s16 *, 0x8C);
loop_84:
    if (var_r5_2 < (s32) M2C_FIELD(arg0, s32 *, 0x44)) {
        temp_r6_2 = *var_r7;
        M2C_FIELD(temp_r9, s16 *, 8) = (s16) M2C_FIELD(temp_r10, s16 *, 8);
        M2C_FIELD(temp_r9, s16 *, 0xA) = (s16) M2C_FIELD(temp_r10, s16 *, 0xA);
        if (var_r5_2 == 0) {
            var_r12_2 = 0;
            var_r29_3 = temp_r9;
loop_35:
            if (var_r12_2 < (s32) M2C_FIELD(temp_r9, s32 *, 0x14)) {
                M2C_FIELD(var_r29_3, s16 *, 0x18) = 0;
                var_r29_3 += 2;
                var_r12_2 += 1;
                goto loop_35;
            }
            M2C_FIELD(temp_r9, s32 *, 0x78) = 0;
        }
        if (temp_r9 != NULL) {
            var_r8_2 = -0x8000;
            temp_r11 = (temp_r6_2 - ((s32) (M2C_FIELD(temp_r9, s16 *, 4) * M2C_FIELD(temp_r9, s16 *, 8)) >> 0xC)) - ((s32) (M2C_FIELD(temp_r9, s16 *, 6) * M2C_FIELD(temp_r9, s16 *, 0xA)) >> 0xC);
            if (temp_r11 >= -0x8000) {
                var_r8_2 = temp_r11;
            }
            if (var_r8_2 > 0x7FFF) {
                var_r8_3 = 0x7FFF;
            } else {
                var_r8_3 = -0x8000;
                if (temp_r11 >= -0x8000) {
                    var_r8_3 = temp_r11;
                }
            }
            var_r12_3 = var_r8_3;
            M2C_FIELD(var_r4_2, s16 *, 0x18) = var_r8_3;
            var_r11_4 = var_r12_3;
            if (var_r12_3 < 0) {
                var_r11_4 = -var_r12_3;
            }
            if (var_r11_4 > (s32) M2C_FIELD(temp_r9, s32 *, 0x78)) {
                if (var_r12_3 < 0) {
                    var_r12_3 = -var_r12_3;
                }
                M2C_FIELD(temp_r9, s32 *, 0x78) = (s32) var_r12_3;
            }
            M2C_FIELD(temp_r9, s16 *, 0xA) = (s16) M2C_FIELD(temp_r9, s16 *, 8);
            M2C_FIELD(temp_r9, s16 *, 8) = temp_r6_2;
        }
        if (temp_r9 == NULL) {
            var_r6 = 0;
        } else {
            var_r6 = M2C_FIELD(var_r4_2, s16 *, 0x18);
        }
        var_r6_2 = -0x8000;
        temp_r8_2 = (s16) ((f64) var_r6 * M2C_FIELD(temp_r9, f64 *, 0x80));
        if (temp_r8_2 >= -0x8000) {
            var_r6_2 = temp_r8_2;
        }
        if (var_r6_2 > 0x7FFF) {
            var_r6_3 = 0x7FFF;
        } else {
            var_r6_3 = -0x8000;
            if (temp_r8_2 >= -0x8000) {
                var_r6_3 = temp_r8_2;
            }
        }
        if (var_r6_3 < 0) {
            var_r8_4 = (var_r6_3 - 0x924) / 4681;
        } else {
            var_r8_4 = (var_r6_3 + 0x924) / 4681;
        }
        var_r6_4 = -8U;
        if ((s32) var_r8_4 >= -8) {
            var_r6_4 = var_r8_4;
        }
        if ((s32) var_r6_4 < 7) {
            var_r11_5 = -8U;
            if ((s32) var_r8_4 >= -8) {
                var_r11_5 = var_r8_4;
            }
        } else {
            var_r11_5 = 7;
        }
        *(temp_r9 + (var_r5_2 + 0x58)) = var_r11_5;
        var_r6_5 = -0x8000;
        temp_r8_3 = var_r11_5 * M2C_FIELD(temp_r9, s16 *, 0x7C);
        if (temp_r8_3 >= -0x8000) {
            var_r6_5 = temp_r8_3;
        }
        if (var_r6_5 > 0x7FFF) {
            var_r6_6 = 0x7FFF;
        } else {
            var_r6_6 = -0x8000;
            if (temp_r8_3 >= -0x8000) {
                var_r6_6 = temp_r8_3;
            }
        }
        temp_r29 = M2C_FIELD(temp_r9, void **, 0x88);
        if (temp_r29 != NULL) {
            var_r6_7 = -0x8000;
            temp_r30 = M2C_FIELD(temp_r29, s16 *, 8);
            temp_r8_4 = var_r6_6 + ((s32) ((M2C_FIELD(temp_r29, s16 *, 4) * temp_r30) + (M2C_FIELD(temp_r29, s16 *, 6) * M2C_FIELD(temp_r29, s16 *, 0xA))) >> 0xC);
            if (temp_r8_4 > -0x8000) {
                var_r6_7 = temp_r8_4;
            }
            if (var_r6_7 < 0x7FFF) {
                var_r6_8 = -0x8000;
                if (temp_r8_4 > -0x8000) {
                    var_r6_8 = temp_r8_4;
                }
            } else {
                var_r6_8 = 0x7FFF;
            }
            M2C_FIELD(temp_r29, s16 *, 0xA) = temp_r30;
            M2C_FIELD(temp_r29, s16 *, 8) = var_r6_8;
        }
        var_r7 += 2;
        var_r4_2 += 2;
        var_r5_2 += 1;
        goto loop_84;
    }
}
