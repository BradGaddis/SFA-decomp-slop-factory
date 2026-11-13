#include "types.h"


void fn_801E81F8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 *sp8;
    s32 temp_r0;
    s32 temp_r12;
    s32 temp_r30;
    s32 temp_r31;
    s32 var_ctr;
    s32 var_r29;
    s32 var_r7;
    u16 *var_r10;
    u16 *var_r11;
    u16 *var_r8;
    u16 *var_r9;
    u16 temp_r25_2;
    u16 temp_r25_3;
    u16 temp_r25_4;
    u16 temp_r26;
    u16 temp_r27;
    u16 temp_r27_2;
    u16 temp_r27_3;
    u16 temp_r27_4;
    u32 *temp_r5;
    u32 *temp_r6;
    u32 *var_r5;
    u32 *var_r6;
    u32 temp_r21;
    u32 temp_r21_2;
    u32 temp_r21_3;
    u32 temp_r24;
    u32 temp_r25;
    u32 temp_r26_2;
    u32 temp_r26_3;
    u32 temp_r26_4;
    u32 var_r4;
    u8 *var_r3;

    u8 *sp18;
    u8 *sp14;
    u8 *sp10;
    u8 *spC;
    fn_801DFD5C((s32) arg0, (s32) arg2, (s32) arg3, &sp8);
    temp_r12 = (s32) arg2 / 4;
    var_r9 = (unsigned short *) (spC);
    var_r6 = sp8;
    var_r5 = (unsigned int *) ((unsigned int *) ((u32) sp8 + (((u32) ((u32) spC - (u32) sp8) >> 1U) & 0x7FFFFFFC)));
    var_r8 = (unsigned short *) (sp10);
    var_r4 = arg1;
    var_r3 = (unsigned char *) (arg1 + 0x20);
    temp_r0 = (u32) sp14 & 0xFFFFFFFC;
    temp_r30 = (u32) sp18 & 0xFFFFFFFE;
    temp_r31 = ((u32) sp14 * 2) & 0xFFFFFFF8;
    var_r29 = 0;
loop_12:
    if (var_r29 < (s32) ((s32) arg3 / 4)) {
        var_r10 = temp_r30 + var_r8;
        var_r11 = temp_r30 + var_r9;
        var_r7 = 0;
        var_ctr = temp_r12;
        if (temp_r12 > 0) {
            do {
                if ((var_r7 >= 0) && (var_r7 < temp_r12)) {
                    temp_r21 = *var_r5;
                    temp_r25 = *var_r6;
                    temp_r26 = *var_r9;
                    temp_r27 = *var_r8;
                    M2C_FIELD(var_r4, s32 *, 4) = (s32) (((((((temp_r21 << 8) & 0xFF00 & ~0xFF000000) | ((temp_r21 << 0x10) & 0xFF000000)) & ~0xFF0000) | ((temp_r26 << 0x10) & 0xFF0000)) & ~0xFF) | (temp_r26 & 0xFF));
                    M2C_FIELD(var_r3, s32 *, 4) = (s32) (((((((temp_r25 << 8) & 0xFF00 & ~0xFF000000) | ((temp_r25 << 0x10) & 0xFF000000)) & ~0xFF0000) | ((temp_r27 << 0x10) & 0xFF0000)) & ~0xFF) | (temp_r27 & 0xFF));
                    M2C_FIELD(var_r4, s32 *, 0) = (s32) (((((((temp_r21 >> 8U) & 0xFF00 & ~0xFF000000) | (temp_r21 & 0xFF000000)) & ~0xFF0000) | ((temp_r26 << 8) & 0xFF0000)) & ~0xFF) | ((temp_r26 >> 8U) & 0xFF));
                    M2C_FIELD(var_r3, s32 *, 0) = (s32) (((((((temp_r25 >> 8U) & 0xFF00 & ~0xFF000000) | (temp_r25 & 0xFF000000)) & ~0xFF0000) | ((temp_r27 << 8) & 0xFF0000)) & ~0xFF) | ((temp_r27 >> 8U) & 0xFF));
                    temp_r21_2 = *var_r5;
                    temp_r26_2 = *var_r6;
                    temp_r25_2 = *var_r9;
                    temp_r27_2 = *var_r8;
                    M2C_FIELD(var_r4, s32 *, 0xC) = (s32) (((((((temp_r21_2 << 8) & 0xFF00 & ~0xFF000000) | ((temp_r21_2 << 0x10) & 0xFF000000)) & ~0xFF0000) | ((temp_r25_2 << 0x10) & 0xFF0000)) & ~0xFF) | (temp_r25_2 & 0xFF));
                    M2C_FIELD(var_r3, s32 *, 0xC) = (s32) (((((((temp_r26_2 << 8) & 0xFF00 & ~0xFF000000) | ((temp_r26_2 << 0x10) & 0xFF000000)) & ~0xFF0000) | ((temp_r27_2 << 0x10) & 0xFF0000)) & ~0xFF) | (temp_r27_2 & 0xFF));
                    M2C_FIELD(var_r4, s32 *, 8) = (s32) (((((((temp_r21_2 >> 8U) & 0xFF00 & ~0xFF000000) | (temp_r21_2 & 0xFF000000)) & ~0xFF0000) | ((temp_r25_2 << 8) & 0xFF0000)) & ~0xFF) | ((temp_r25_2 >> 8U) & 0xFF));
                    M2C_FIELD(var_r3, s32 *, 8) = (s32) (((((((temp_r26_2 >> 8U) & 0xFF00 & ~0xFF000000) | (temp_r26_2 & 0xFF000000)) & ~0xFF0000) | ((temp_r27_2 << 8) & 0xFF0000)) & ~0xFF) | ((temp_r27_2 >> 8U) & 0xFF));
                } else {
                    M2C_FIELD(var_r4, s32 *, 0) = 0;
                    M2C_FIELD(var_r3, s32 *, 0) = 0;
                    M2C_FIELD(var_r4, s32 *, 4) = 0;
                    M2C_FIELD(var_r3, s32 *, 4) = 0;
                    M2C_FIELD(var_r4, s32 *, 8) = 0;
                    M2C_FIELD(var_r3, s32 *, 8) = 0;
                    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
                    M2C_FIELD(var_r3, s32 *, 0xC) = 0;
                }
                temp_r6 = var_r6 + temp_r0;
                temp_r5 = var_r5 + temp_r0;
                if ((var_r7 >= 0) && (var_r7 < temp_r12)) {
                    temp_r21_3 = *temp_r5;
                    temp_r26_3 = *temp_r6;
                    temp_r25_3 = *var_r11;
                    temp_r27_3 = *var_r10;
                    M2C_FIELD(var_r4, s32 *, 0x14) = (s32) (((((((temp_r21_3 << 8) & 0xFF00 & ~0xFF000000) | ((temp_r21_3 << 0x10) & 0xFF000000)) & ~0xFF0000) | ((temp_r25_3 << 0x10) & 0xFF0000)) & ~0xFF) | (temp_r25_3 & 0xFF));
                    M2C_FIELD(var_r3, s32 *, 0x14) = (s32) (((((((temp_r26_3 << 8) & 0xFF00 & ~0xFF000000) | ((temp_r26_3 << 0x10) & 0xFF000000)) & ~0xFF0000) | ((temp_r27_3 << 0x10) & 0xFF0000)) & ~0xFF) | (temp_r27_3 & 0xFF));
                    M2C_FIELD(var_r4, s32 *, 0x10) = (s32) (((((((temp_r21_3 >> 8U) & 0xFF00 & ~0xFF000000) | (temp_r21_3 & 0xFF000000)) & ~0xFF0000) | ((temp_r25_3 << 8) & 0xFF0000)) & ~0xFF) | ((temp_r25_3 >> 8U) & 0xFF));
                    M2C_FIELD(var_r3, s32 *, 0x10) = (s32) (((((((temp_r26_3 >> 8U) & 0xFF00 & ~0xFF000000) | (temp_r26_3 & 0xFF000000)) & ~0xFF0000) | ((temp_r27_3 << 8) & 0xFF0000)) & ~0xFF) | ((temp_r27_3 >> 8U) & 0xFF));
                    temp_r24 = *temp_r5;
                    temp_r26_4 = *temp_r6;
                    temp_r25_4 = *var_r9;
                    temp_r27_4 = *var_r8;
                    M2C_FIELD(var_r4, s32 *, 0x1C) = (s32) (((((((temp_r24 << 8) & 0xFF00 & ~0xFF000000) | ((temp_r24 << 0x10) & 0xFF000000)) & ~0xFF0000) | ((temp_r25_4 << 0x10) & 0xFF0000)) & ~0xFF) | (temp_r25_4 & 0xFF));
                    M2C_FIELD(var_r3, s32 *, 0x1C) = (s32) (((((((temp_r26_4 << 8) & 0xFF00 & ~0xFF000000) | ((temp_r26_4 << 0x10) & 0xFF000000)) & ~0xFF0000) | ((temp_r27_4 << 0x10) & 0xFF0000)) & ~0xFF) | (temp_r27_4 & 0xFF));
                    M2C_FIELD(var_r4, s32 *, 0x18) = (s32) (((((((temp_r24 >> 8U) & 0xFF00 & ~0xFF000000) | (temp_r24 & 0xFF000000)) & ~0xFF0000) | ((temp_r25_4 << 8) & 0xFF0000)) & ~0xFF) | ((temp_r25_4 >> 8U) & 0xFF));
                    M2C_FIELD(var_r3, s32 *, 0x18) = (s32) (((((((temp_r26_4 >> 8U) & 0xFF00 & ~0xFF000000) | (temp_r26_4 & 0xFF000000)) & ~0xFF0000) | ((temp_r27_4 << 8) & 0xFF0000)) & ~0xFF) | ((temp_r27_4 >> 8U) & 0xFF));
                } else {
                    M2C_FIELD(var_r4, s32 *, 0x10) = 0;
                    M2C_FIELD(var_r3, s32 *, 0x10) = 0;
                    M2C_FIELD(var_r4, s32 *, 0x14) = 0;
                    M2C_FIELD(var_r3, s32 *, 0x14) = 0;
                    M2C_FIELD(var_r4, s32 *, 0x18) = 0;
                    M2C_FIELD(var_r3, s32 *, 0x18) = 0;
                    M2C_FIELD(var_r4, s32 *, 0x1C) = 0;
                    M2C_FIELD(var_r3, s32 *, 0x1C) = 0;
                }
                var_r9 += 2;
                var_r11 += 2;
                var_r6 = (temp_r6 + temp_r0 + 4) - temp_r31;
                var_r8 += 2;
                var_r5 = (temp_r5 + temp_r0 + 4) - temp_r31;
                var_r10 += 2;
                var_r7 += 1;
                var_r4 += 0x40;
                var_r3 += 0x40;
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        var_r6 += temp_r0;
        var_r5 += temp_r0;
        var_r9 += temp_r30;
        var_r8 += temp_r30;
        var_r29 += 1;
        goto loop_12;
    }
}
