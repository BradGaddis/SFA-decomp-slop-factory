#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80142CA4(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801815DC(M2C_UNK);
extern "C" M2C_UNK fn_801F6038(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8029A650;
extern "C" s32 lbl_80385AFC;
extern "C" s16 lbl_80385BD0;

extern "C" void fn_800168CC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 *var_r29;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r0_7;
    s16 temp_r0_8;
    s16 var_r24_2;
    s32 *var_r30;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r6;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r9;
    s32 var_ctr;
    s32 var_r11;
    s32 var_r23;
    s32 var_r24;
    s32 var_r28;
    s32 var_r8;
    u32 temp_r4_2;
    void **var_r31;
    void *temp_r3;
    u8 *temp_r7;
    u8 *temp_r7_2;
    u8 *temp_r7_3;
    u8 *var_r25;
    u8 *var_r26;
    u8 *var_r7;
    u8 *var_r27;

    var_r28 = 0;
    var_r29 = &lbl_80385BD0;
    var_r27 = (u8 *)&lbl_8029A650 + 0x260;
    var_r31 = (void **)((u8 *)&lbl_8029A650 + 0x4C0);
    var_r30 = (int *)((u8 *)&lbl_8029A650 + 0x4D0);
    do {
        temp_r3 = (void *)(fn_801815DC(var_r28));
        *var_r31 = temp_r3;
        temp_r4 = M2C_FIELD(var_r27, s32 *, 0xC);
        temp_r0 = M2C_FIELD(temp_r3, s16 *, 0x1C);
        var_r11 = M2C_FIELD(temp_r3, s32 *, 0x10);
        if (temp_r0 >= 0xC0) {
            var_r11 |= 0x20000;
        } else if ((temp_r0 <= -0xC0) != 0) {
            var_r11 |= 0x10000;
        }
        temp_r0_2 = M2C_FIELD(temp_r3, s16 *, 0x1E);
        if (temp_r0_2 >= 0xC0) {
            var_r11 |= 0x80000;
        } else if (temp_r0_2 <= -0xC0) {
            var_r11 |= 0x40000;
        }
        temp_r0_3 = M2C_FIELD(temp_r3, s16 *, 0x18);
        if (temp_r0_3 >= 0xC0) {
            var_r11 |= 0x200000;
        } else if (temp_r0_3 <= -0xC0) {
            var_r11 |= 0x100000;
        }
        temp_r0_4 = M2C_FIELD(temp_r3, s16 *, 0x1A);
        keep the source, add -opt nocse so 0xC0 is reloaded per chain {
            var_r11 |= 0x800000;
        } else if (temp_r0_4 <= -0xC0) {
            var_r11 |= 0x400000;
        }
        if ((s16) M2C_FIELD(temp_r3, s16 *, 0x30) >= 0x80) {
            var_r11 |= 0x01000000;
        }
        if ((s16) M2C_FIELD(temp_r3, s16 *, 0x32) >= 0x80) {
            var_r11 |= 0x02000000;
        }
        M2C_FIELD(var_r27, s32 *, 8) = var_r11;
        temp_r9 = var_r11 & temp_r4;
        temp_r6 = ~(var_r11 | temp_r4);
        M2C_FIELD(var_r27, s32 *, 0xC) = (s32) ~(var_r11 | var_r11);
        var_r7 = var_r27;
        M2C_FIELD(var_r27, s32 *, 0x10) = temp_r9;
        var_r8 = 1;
        M2C_FIELD(var_r27, s32 *, 0x18) = temp_r9;
        M2C_FIELD(var_r27, s32 *, 0x14) = temp_r6;
        var_ctr = 7;
loop_22:
        if (var_r11 & var_r8) {
            temp_r0_5 = M2C_FIELD(var_r7, s16 *, 0x1C);
            if (temp_r0_5 < 0x3200) {
                M2C_FIELD(var_r7, s16 *, 0x1C) = (s16) (temp_r0_5 + lbl_80385AFC);
            } else {
                M2C_FIELD(var_r27, s32 *, 0x18) = (s32) (M2C_FIELD(var_r27, s32 *, 0x18) | var_r8);
            }
        } else {
            M2C_FIELD(var_r7, s16 *, 0x1C) = 0;
        }
        temp_r8 = var_r8 * 2;
        temp_r7 = var_r7 + 2;
        if (var_r11 & temp_r8) {
            temp_r0_6 = M2C_FIELD(temp_r7, s16 *, 0x1C);
            if (temp_r0_6 < 0x3200) {
                M2C_FIELD(temp_r7, s16 *, 0x1C) = (s16) (temp_r0_6 + lbl_80385AFC);
            } else {
                M2C_FIELD(var_r27, s32 *, 0x18) = (s32) (M2C_FIELD(var_r27, s32 *, 0x18) | temp_r8);
            }
        } else {
            M2C_FIELD(temp_r7, s16 *, 0x1C) = 0;
        }
        temp_r8_2 = temp_r8 * 2;
        temp_r7_2 = temp_r7 + 2;
        if (var_r11 & temp_r8_2) {
            temp_r0_7 = M2C_FIELD(temp_r7_2, s16 *, 0x1C);
            if (temp_r0_7 < 0x3200) {
                M2C_FIELD(temp_r7_2, s16 *, 0x1C) = (s16) (temp_r0_7 + lbl_80385AFC);
            } else {
                M2C_FIELD(var_r27, s32 *, 0x18) = (s32) (M2C_FIELD(var_r27, s32 *, 0x18) | temp_r8_2);
            }
        } else {
            M2C_FIELD(temp_r7_2, s16 *, 0x1C) = 0;
        }
        temp_r8_3 = temp_r8_2 * 2;
        temp_r7_3 = temp_r7_2 + 2;
        if (var_r11 & temp_r8_3) {
            temp_r0_8 = M2C_FIELD(temp_r7_3, s16 *, 0x1C);
            if (temp_r0_8 < 0x3200) {
                M2C_FIELD(temp_r7_3, s16 *, 0x1C) = (s16) (temp_r0_8 + lbl_80385AFC);
            } else {
                M2C_FIELD(var_r27, s32 *, 0x18) = (s32) (M2C_FIELD(var_r27, s32 *, 0x18) | temp_r8_3);
            }
        } else {
            M2C_FIELD(temp_r7_3, s16 *, 0x1C) = 0;
        }
        var_r8 = temp_r8_3 * 2;
        var_r7 = temp_r7_3 + 2;
        var_ctr -= 1;
        if (var_ctr != 0) {
            goto loop_22;
        }
        var_r26 = (unsigned char *) (temp_r3);
        var_r25 = var_r27;
        var_r23 = 0;
loop_44:
        temp_r4_2 = M2C_FIELD(var_r25, s16 *, 0x56) + M2C_FIELD(var_r26, s16 *, 0x18);
        var_r24 = (s32) ((temp_r4_2 >> 0x1FU) + temp_r4_2) >> 1;
        if (fn_801F6038(M2C_FIELD(var_r25, s16 *, 0x76) - var_r24, (s32) temp_r4_2) < 2) {
            var_r24 = (s32) M2C_FIELD(var_r25, s16 *, 0x76);
        } else {
            M2C_FIELD(var_r25, s16 *, 0x76) = (s16) var_r24;
        }
        if (var_r24 > 8) {
            var_r24_2 = var_r24 - 8;
        } else if (var_r24 < -8) {
            var_r24_2 = var_r24 + 8;
        } else {
            var_r24_2 = 0;
        }
        var_r23 += 1;
        M2C_FIELD(var_r25, s16 *, 0x56) = var_r24_2;
        var_r26 += 2;
        var_r25 += 2;
        if (var_r23 < 0x10) {
            goto loop_44;
        }
        temp_r3_2 = *var_r30;
        if (temp_r3_2 > 0) {
            *var_r30 = temp_r3_2 - 1;
            if ((s32) *var_r30 == 0) {
                if ((s16) *var_r29 != 0) {
                    fn_80142CA4(var_r28, 2);
                } else {
                    fn_80142CA4(var_r28, 0);
                }
            }
        }
        var_r28 += 1;
        var_r30 += 4;
        var_r29 += 2;
        var_r27 += 0x98;
        var_r31 += 4;
    } while (var_r28 < 4);
}
