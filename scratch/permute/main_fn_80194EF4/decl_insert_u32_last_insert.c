#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_803358E8;

    extern M2C_UNK fn_80194D08;
u32 fn_80194EF4(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r0;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r5;
    void *temp_r3_2;
    void *temp_r8;
    void *temp_r7;
    u32 b0;

    if (arg0 < 0) {
        goto block_2;
    }
    if ((s32) arg0 < 0x10) {
        goto block_3;
    }
block_2:
    return -1U;
block_3:
    temp_r31 = arg0 * 0x5C;
    temp_r8 = (u8 *)&lbl_803358E8 + temp_r31;
    if ((s32) M2C_FIELD(temp_r8, s32 *, 0x3C) != -1) {
        goto block_5;
    }
    return -1U;
block_5:
    M2C_FIELD(temp_r8, s32 *, 0x4C) = (s32) ((s32)0);
    M2C_FIELD(temp_r8, s32 *, 0x50) = (s32) ((s32)0);
    temp_r0 = M2C_FIELD(temp_r8, s32 *, 0x58);
    if (temp_r0 == 4) {
        goto block_10;
    }
    if (temp_r0 >= 4) {
        goto block_19;
    }
    if (temp_r0 >= 2) {
        goto block_16;
    }
    if (temp_r0 >= 0) {
        goto block_10;
    }
    goto block_19;
block_10:
    temp_r5 = arg2 & 0xFFFFFFE0;
    if (temp_r5 != 0) {
        goto block_12;
    }
    return -1U;
block_12:
    temp_r7 = (u8 *)&lbl_803358E8 + temp_r31;
    if ((s32) M2C_FIELD(temp_r7, s32 *, 0x54) == 1) {
        goto block_15;
    }
    M2C_FIELD(temp_r7, s32 *, 0x54) = 1;
    temp_r3_2 = (u8 *)&lbl_803358E8 + temp_r31;
    if (DVDReadAsyncPrio(temp_r3_2, (void *) arg1, temp_r5, M2C_FIELD(temp_r3_2, s32 *, 0x48), (s32) fn_80194D08, M2C_FIELD(temp_r3_2, s32 *, 0x40)) != 0) {
        goto block_19;
    }
    return -1U;
block_15:
    return -1U;
block_16:
    temp_r3 = fn_80197260(arg0, arg1, arg2, M2C_FIELD(temp_r8, u32 *, 0x48));
    if (temp_r3 >= 0) {
        goto block_18;
    }
    return (u32) temp_r3;
block_18:
    M2C_FIELD(((u8 *)&temp_r31 + lbl_803358E8), s32 *, 0x54) = 1;
    return (u32) temp_r3;
block_19:
    return arg0;
}
