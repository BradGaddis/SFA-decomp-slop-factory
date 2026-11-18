#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036C168;
__declspec(section ".data") extern M2C_UNK lbl_8036C188;

u32 fn_801BC994(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK (*temp_r26)();
    s16 temp_r30;
    s16 temp_r31;
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r11;
    s32 temp_r23;
    s32 temp_r23_2;
    s32 temp_r25_2;
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r8;
    s32 temp_r9;
    u32 (*temp_r25)(void *, s32);
    u32 temp_r11_2;
    void *temp_r27;

    temp_r27 = (void *)(arg0 + 0xCC);
    temp_r10 = M2C_FIELD(arg0, s32 *, 0x338);
    temp_r31 = M2C_FIELD(arg3, s16 *, 0xC);
    temp_r11 = M2C_FIELD(arg0, s32 *, 0x33C);
    temp_r8 = M2C_FIELD(arg0, s32 *, 0x19C);
    temp_r30 = M2C_FIELD(arg3, s16 *, 0xE);
    temp_r23 = temp_r8 * 0x10;
    M2C_FIELD(arg2, s32 *, 0) = (s32) ((temp_r11 * 8) + (temp_r10 * 8 * temp_r31));
    M2C_FIELD(arg2, s32 *, 4) = (s32) ((temp_r11 * 0x10) + (temp_r10 * 0x10 * M2C_FIELD(arg3, s16 *, 0xE)));
    temp_r25_2 = M2C_FIELD(0, s32 *, 0x18);
    temp_r11_2 = M2C_FIELD(0, u32 *, 0x1C);
    temp_r4_2 = temp_r25_2 >> 1;
    temp_r28 = (s32) (((u32) temp_r25_2 >> 0x1FU) + temp_r25_2) >> 1;
    temp_r7 = (s32) ((temp_r11_2 >> 0x1FU) + temp_r11_2) >> 1;
    temp_r25 = (unsigned int (*)(void *, int))(*((u8 *)&lbl_8036C168 + temp_r23 + ((temp_r11_2 * 8) & 8) + ((temp_r25_2 * 4) & 4)));
    temp_r10_2 = temp_r7 >> 1;
    temp_r26 = (int (*)(void *, int, int, int, int, int, int, int))(*((u8 *)&lbl_8036C188 + temp_r23 + ((temp_r7 * 8) & 8) + ((temp_r28 * 4) & 4)));
    temp_r7_2 = temp_r10_2 * temp_r31;
    temp_r6 = M2C_FIELD(arg2, s32 *, 4);
    temp_r23_2 = temp_r28 & 1 & temp_r8;
    temp_r9 = ((s32) temp_r11_2 >> 1) * temp_r30;
    M2C_FIELD(temp_r27, s32 *, 0x20) = (s32) temp_r31;
    M2C_FIELD(temp_r27, u32 *, 0x18) = arg1;
    temp_r29 = M2C_FIELD(arg2, s32 *, 0) + ((temp_r28 >> 1) + temp_r7_2);
    temp_r5 = M2C_FIELD(arg3, s32 *, 0) + temp_r29;
    M2C_FIELD(temp_r27, s32 *, 0x24) = temp_r5;
    M2C_FIELD(temp_r27, s32 *, 0x28) = (s32) (temp_r5 + (temp_r31 + temp_r23_2));
    temp_r26(temp_r27, temp_r4_2, temp_r5, temp_r6, temp_r7_2, temp_r8, temp_r9, temp_r10_2);
    M2C_FIELD(temp_r27, u32 *, 0x18) = (u32) (arg1 + 0x40);
    temp_r4_3 = M2C_FIELD(arg3, s32 *, 4) + temp_r29;
    M2C_FIELD(temp_r27, s32 *, 0x24) = temp_r4_3;
    M2C_FIELD(temp_r27, s32 *, 0x28) = (s32) (temp_r4_3 + (temp_r23_2 + temp_r31));
    temp_r26(temp_r27, temp_r4_3);
    M2C_FIELD(temp_r27, s32 *, 0x20) = (s32) temp_r30;
    M2C_FIELD(temp_r27, u32 *, 0x18) = (u32) (arg1 + 0x80);
    temp_r4 = M2C_FIELD(arg3, s32 *, 8) + (temp_r6 + (temp_r4_2 + temp_r9));
    M2C_FIELD(temp_r27, s32 *, 0x24) = temp_r4;
    M2C_FIELD(temp_r27, s32 *, 0x28) = (s32) (temp_r30 + ((temp_r25_2 & 1 & temp_r8) + temp_r4));
    return temp_r25(temp_r27, temp_r4);
}
