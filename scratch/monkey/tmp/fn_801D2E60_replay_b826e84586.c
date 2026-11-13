#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021A4D0;

u32 fn_801D2E60(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s16 temp_r3;
    s32 temp_r0;
    s32 temp_r29;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r8;
    u32 temp_r10;
    u32 temp_r11;
    u32 temp_r11_2;
    u32 temp_r11_3;
    u32 temp_r30;
    u32 temp_r8_2;
    u8 *temp_r9;
    s32 phi_r4;

    temp_r9 = (unsigned char *) (arg0 + 0xD28);
    temp_r11 = M2C_FIELD(arg1, u32 *, 0x10);
    temp_r10 = M2C_FIELD(arg1, u32 *, 0x14);
    if ((s32) arg4 != 0) {
        temp_r8 = arg2 ^ 0x80000000;
        if (-((temp_r8 - temp_r8) - !M2C_CARRY) == 0) {
            return fn_801D2C84(arg2, arg3, temp_r11, M2C_FIELD(arg1, u32 *, 0x1C), temp_r10, temp_r9 + 0x1C);
        }
    }
    if ((s32) M2C_FIELD(temp_r9, s32 *, 0x68) == 0) {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x34C8) == 0U) {
            M2C_FIELD(temp_r9, u32 *, 0x1C) = temp_r11;
            M2C_FIELD(temp_r9, s32 *, 0x20) = 0;
            M2C_FIELD(temp_r9, s32 *, 0x24) = 0;
            M2C_FIELD(temp_r9, s32 *, 0x28) = 0;
            M2C_FIELD(temp_r9, s32 *, 0x2C) = 0;
            M2C_FIELD(temp_r9, s32 *, 0x30) = 0;
            return arg0;
        }
        /* Duplicate return node #16. Try simplifying control flow for better match */
        return arg0;
    }
    if ((s32) arg4 != 0) {
        temp_r8_2 = M2C_FIELD(temp_r9, u32 *, 0x6C);
        temp_r11_2 = M2C_FIELD(temp_r9, s16 *, 0x88) + M2C_FIELD(temp_r9, s16 *, 0x8A);
        temp_r30 = temp_r11_2 >> 0x1FU;
        temp_r0 = *((u8 *)&lbl_8021A4D0 + (temp_r8_2 * 4));
        temp_r4 = M2C_FIELD(temp_r9, s32 *, 0x80) + (M2C_FIELD(temp_r9, s32 *, 0x84) + 1);
        temp_r3_2 = (s32) (temp_r30 + temp_r11_2) >> 1;
        temp_r29 = (s32) (temp_r4 + temp_r3_2) / temp_r0;
        temp_r5 = M2C_FIELD(temp_r9, s32 *, 0x7C);
        temp_r6 = M2C_FIELD(temp_r9, s32 *, 0x78);
        temp_r3 = ((temp_r11_2 & 1) ^ temp_r30) - temp_r30;
        temp_r11_3 = (temp_r5 + temp_r29) / 60;
        temp_r4_2 = (temp_r4 + temp_r3_2) % temp_r0;
        temp_r5_2 = (temp_r5 + temp_r29) % 60;
        phi_r4 = temp_r4_2;
        if (((s32) M2C_FIELD(temp_r9, s32 *, 0x70) != 0) && (temp_r5_2 == 0) && ((((temp_r6 + temp_r11_3) % 60) % 10) != 0) && ((temp_r4_2 == 0) || (temp_r4_2 == 1))) {
            phi_r4 = 2;
        }
        M2C_FIELD(temp_r9, u32 *, 0x1C) = temp_r8_2;
        M2C_FIELD(temp_r9, s32 *, 0x20) = (s32) M2C_FIELD(temp_r9, s32 *, 0x70);
        M2C_FIELD(temp_r9, s32 *, 0x24) = (s32) (M2C_FIELD(temp_r9, s32 *, 0x74) + ((temp_r6 + temp_r11_3) / 60));
        M2C_FIELD(temp_r9, s32 *, 0x28) = (s32) ((temp_r6 + temp_r11_3) % 60);
        M2C_FIELD(temp_r9, s32 *, 0x2C) = temp_r5_2;
        M2C_FIELD(temp_r9, s32 *, 0x30) = phi_r4;
        M2C_FIELD(temp_r9, s16 *, 0x3A) = temp_r3;
        M2C_FIELD(temp_r9, s16 *, 0x4B2) = (s16) M2C_FIELD(temp_r9, s16 *, 0x3A);
        M2C_FIELD((temp_r9 + (temp_r10 * 4)), s16 *, 0x4B2) = (s16) M2C_FIELD(temp_r9, s16 *, 0x3A);
        return (u32) temp_r3;
    }
    M2C_FIELD(temp_r9, u32 *, 0x1C) = (u32) M2C_FIELD(temp_r9, u32 *, 0x6C);
    M2C_FIELD(temp_r9, s32 *, 0x20) = (s32) M2C_FIELD(temp_r9, s32 *, 0x70);
    M2C_FIELD(temp_r9, s32 *, 0x24) = (s32) M2C_FIELD(temp_r9, s32 *, 0x74);
    M2C_FIELD(temp_r9, s32 *, 0x28) = (s32) M2C_FIELD(temp_r9, s32 *, 0x78);
    M2C_FIELD(temp_r9, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r9, s32 *, 0x7C);
    M2C_FIELD(temp_r9, s32 *, 0x30) = (s32) M2C_FIELD(temp_r9, s32 *, 0x80);
    return arg0;
}
