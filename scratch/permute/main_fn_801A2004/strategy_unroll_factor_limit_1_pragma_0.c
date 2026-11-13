#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK memset();                  /* extern */

void fn_801A2004(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp10;
    M2C_UNK sp8;
    s32 temp_r28;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r31;
    void **temp_r3;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_4;
    void *temp_r6_3;
    u32 b0;

    u8 *sp14;
    temp_r3 = M2C_FIELD(arg0, void ***, 0x14);
    if (temp_r3 == NULL) {
        return;
    }
    temp_r31 = arg1 * 0x12;
    temp_r30 = ((s32) arg2 / 32) * temp_r31;
    M2C_FIELD(*temp_r3, M2C_UNK (**)(M2C_UNK, s32, s32 *), 0x18)(0, temp_r30, &sp10);
    temp_r28 = temp_r31 * ((u32) sp14 / temp_r31);
    memset(sp10, 0, temp_r28);
    fn_801AA83C(&sp10, temp_r28, &sp10, &sp8);
    temp_r6 = *temp_r3;
    M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(temp_r3, 1, &sp10, temp_r6);
    temp_r6_2 = *temp_r3;
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x1C)(temp_r3, 0, &sp8, temp_r6_2);
    M2C_FIELD(*temp_r3, M2C_UNK (**)(void **, M2C_UNK, s32, s32 *), 0x18)(temp_r3, 0, temp_r30 - temp_r28, &sp10);
    temp_r30_2 = temp_r31 * ((u32) sp14 / temp_r31);
    memset(sp10, 0, temp_r30_2);
    fn_801AA83C(&sp10, temp_r30_2, &sp10, &sp8);
    temp_r6_3 = *temp_r3;
    M2C_FIELD(temp_r6_3, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(temp_r3, 1, &sp10, temp_r6_3);
    temp_r6_4 = *temp_r3;
    M2C_FIELD(temp_r6_4, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x1C)(temp_r3, 0, &sp8, temp_r6_4);
}
