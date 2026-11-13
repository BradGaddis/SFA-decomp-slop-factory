#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_801CD17C(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp14;
    s32 sp10;
    s32 sp8;
    s32 temp_r30;
    void **temp_r29;
    void *temp_r3;
    void *temp_r5;
    void *temp_r6;
    void *temp_r6_2;

    u32 spC;
    temp_r3 = (void *) (arg0 + (arg1 * 0x74));
    M2C_FIELD(arg2, s32 *, 0) = 0;
    M2C_FIELD(arg2, s32 *, 4) = 0;
    M2C_FIELD(arg2, s32 *, 8) = 0;
    M2C_FIELD(arg2, s32 *, 0xC) = 0;
    M2C_FIELD(arg2, s32 *, 0x10) = 0;
    M2C_FIELD(arg2, s32 *, 0x14) = 0;
    M2C_FIELD(arg2, s32 *, 0x18) = 0;
    temp_r29 = M2C_FIELD(temp_r3, void ***, 0x131C);
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0x130C) == 0) {
        goto block_2;
    }
    if (temp_r29 != NULL) {
        goto block_3;
    }
block_2:
    return 0U;
block_3:
    temp_r5 = *temp_r29;
    temp_r30 = M2C_FIELD(temp_r5, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r29, 0, temp_r5);
    M2C_FIELD(*temp_r29, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, s32 *), 0x18)(temp_r29, 0, 0x7FFFFFFF, &sp8);
    if (spC >= temp_r30) {
        goto block_5;
    }
    M2C_FIELD(*temp_r29, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, s32 *), 0x18)(temp_r29, 0, 0x7FFFFFFF, &sp10);
    temp_r6 = *temp_r29;
    M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x1C)(temp_r29, 0, &sp10, temp_r6);
    goto block_6;
block_5:
    sp10 = 0;
    sp14 = 0;
block_6:
    temp_r6_2 = *temp_r29;
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x1C)(temp_r29, 0, &sp8, temp_r6_2);
    M2C_FIELD(arg2, s32 *, 0) = sp8;
    M2C_FIELD(arg2, s32 *, 4) = spC;
    M2C_FIELD(arg2, s32 *, 8) = sp10;
    M2C_FIELD(arg2, s32 *, 0xC) = sp14;
    return 0U;
}
