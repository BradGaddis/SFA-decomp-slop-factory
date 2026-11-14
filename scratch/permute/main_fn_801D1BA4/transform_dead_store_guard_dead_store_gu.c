#include "types.h"

u32 fn_801D1BA4(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 temp_r4;
    s16 temp_r5_2;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7;
    u32 temp_r0;
    u32 temp_r3;
    u8 *temp_r31;
    void *temp_r4_2;
    u8 *temp_r5_3;

    temp_r31 = M2C_FIELD(arg0, void **, 0x1FB8);
    temp_r0 = M2C_FIELD(temp_r31, u32 *, 0x168);
    if (temp_r0 != 0) {
        M2C_FIELD(arg3, M2C_UNK *, 0) = temp_r0;
        goto block_4;
    }
    M2C_FIELD(arg3, M2C_UNK *, 0) = fn_801D6428(arg0);
    if ((u32) M2C_FIELD(arg3, M2C_UNK *, 0) == 0) {
        M2C_FIELD(arg0, s32 *, 0x978) = 1;
        return -1U;
    }
block_4:
    M2C_STRUCT_COPY(M2C_FIELD(arg3, M2C_UNK *, 0) + 0x54 + 4, arg1 - 4 + 4, 0x80);
    temp_r3 = M2C_FIELD(arg3, M2C_UNK *, 0);
    M2C_FIELD(temp_r3, s32 *, 0xDC) = (s32) M2C_FIELD(temp_r31, s32 *, 0x101C);
    M2C_FIELD(temp_r3, s32 *, 0xD8) = (s32) M2C_FIELD(temp_r31, s32 *, 0x1018);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x38) == 3) {
        temp_r0_2 = M2C_FIELD(arg1, s32 *, 0x18);
        if (((temp_r0_2 == 1) || (temp_r0_2 == 2)) && ((u32) M2C_FIELD(temp_r31, u32 *, 0x168) == 0)) {
            fn_801D6394(M2C_FIELD(temp_r31, u32 *, 0x160));
            M2C_FIELD(temp_r31, u32 *, 0x160) = (u32) M2C_FIELD(temp_r31, u32 *, 0x164);
            if (M2C_FIELD(temp_r31, u32 *, 0x160)) M2C_FIELD(temp_r31, u32 *, 0x164) = (u32) M2C_FIELD(arg3, M2C_UNK *, 0);
        }
        temp_r0_3 = M2C_FIELD(arg1, s32 *, 0) + 0xF;
        temp_r0_4 = M2C_FIELD(arg1, s32 *, 4) + 0xF;
        temp_r5 = (temp_r0_3 / 16) * 0x10;
        temp_r4 = ((s32) (temp_r5 + 0x1F) / 32) << 5;
        M2C_FIELD(arg2, s16 *, 0xE) = temp_r4;
        temp_r5_2 = ((s32) (((s32) (((temp_r0_3 / 2147483648) & 1) + temp_r5) >> 1) + 0x1F) / 32) << 5;
        M2C_FIELD(arg2, s16 *, 0xC) = temp_r5_2;
        temp_r6 = (temp_r0_4 / 16) * 0x10;
        temp_r6_2 = temp_r6 * temp_r4;
        M2C_FIELD(arg2, s32 *, 8) = (s32) M2C_FIELD(M2C_FIELD(temp_r31, u32 *, 0x160), s32 *, 8);
        temp_r7 = ((s32) (((temp_r0_4 / 2147483648) & 1) + temp_r6) >> 1) * temp_r5_2;
        M2C_FIELD(arg2, s32 *, 0) = (s32) (M2C_FIELD(arg2, s32 *, 8) + temp_r6_2);
        M2C_FIELD(arg2, s32 *, 4) = (s32) (M2C_FIELD(arg2, s32 *, 0) + temp_r7);
        M2C_FIELD(arg2, s16 *, 0x1E) = temp_r4;
        M2C_FIELD(arg2, s16 *, 0x1C) = temp_r5_2;
        M2C_FIELD(arg2, s32 *, 0x18) = (s32) M2C_FIELD(M2C_FIELD(temp_r31, u32 *, 0x164), s32 *, 8);
        M2C_FIELD(arg2, s32 *, 0x10) = (s32) (M2C_FIELD(arg2, s32 *, 0x18) + temp_r6_2);
        M2C_FIELD(arg2, s32 *, 0x14) = (s32) (M2C_FIELD(arg2, s32 *, 0x10) + temp_r7);
    } else {
        temp_r0_5 = M2C_FIELD(arg1, s32 *, 0x18);
        if ((temp_r0_5 == 1) || (temp_r0_5 == 2)) {
            M2C_FIELD(temp_r31, s32 *, 0x138) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x138) ^ 1);
            M2C_FIELD(temp_r31, s32 *, 0x13C) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x13C) ^ 1);
            M2C_FIELD(temp_r31, u32 *, 0x164) = (u32) M2C_FIELD(arg3, M2C_UNK *, 0);
        }
        temp_r5_3 = temp_r31 + 0x140;
        M2C_STRUCT_COPY(arg2, temp_r5_3 + (M2C_FIELD(temp_r31, s32 *, 0x138) * 0x10), 0x10);
        temp_r4_2 = temp_r5_3 + (M2C_FIELD(temp_r31, s32 *, 0x13C) * 0x10);
        M2C_FIELD(arg2, s32 *, 0x10) = (s32) M2C_FIELD(temp_r4_2, s32 *, 0);
        M2C_FIELD(arg2, s32 *, 0x14) = (s32) M2C_FIELD(temp_r4_2, s32 *, 4);
        M2C_FIELD(arg2, s32 *, 0x18) = (s32) M2C_FIELD(temp_r4_2, s32 *, 8);
        M2C_FIELD(arg2, s16 *, 0x1C) = (s32) M2C_FIELD(temp_r4_2, s32 *, 0xC);
    }
    M2C_FIELD(arg2, s32 *, 0x20) = (s32) M2C_FIELD(M2C_FIELD(arg3, M2C_UNK *, 0), s32 *, 8);
    M2C_FIELD(arg2, s32 *, 0x24) = (s32) (M2C_FIELD(arg3, M2C_UNK *, 0) + 0x58);
    M2C_FIELD(arg2, s32 *, 0x28) = 0;
    M2C_FIELD(arg2, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x978) = 0;
    return 0U;
}
