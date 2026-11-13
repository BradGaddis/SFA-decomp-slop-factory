#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_801CC770(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK sp10;
    M2C_UNK sp8;
    s32 temp_r27;
    s32 temp_r28;
    s32 temp_r28_2;
    s32 temp_r28_3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    void **temp_r3_4;
    void **temp_r3_5;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r4_6;
    void *temp_r5;

    temp_r3_4 = (void **)(fn_801AA304((u32) &sp10, 8U, 0U));
    temp_r4 = *temp_r3_4;
    temp_r4_2 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
    temp_r28 = M2C_FIELD(temp_r4, s32 (**)(void *), 0x10)(temp_r4);
    temp_r4_3 = *temp_r3_4;
    temp_r28_2 = M2C_FIELD(temp_r4_2, s32 (**)(u32, void *), 0x10)(arg0, temp_r4_2) == temp_r28;
    M2C_FIELD(temp_r4_3, M2C_UNK (**)(void **, void *), 0xC)(temp_r3_4, temp_r4_3);
    if (temp_r28_2 != 0) {
        M2C_FIELD(arg1, M2C_UNK *, 0) = fn_801A9744((s32) arg0, 1, 1);
        temp_r3_3 = fn_801A9744((s32) arg0, 0, 1);
        M2C_FIELD(arg2, M2C_UNK *, 0) = temp_r3_3;
        return temp_r3_3;
    }
    temp_r3_5 = (void **) (fn_801A94D4((u32) &sp8, 8U));
    temp_r4_4 = *temp_r3_5;
    temp_r4_5 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
    temp_r28_3 = M2C_FIELD(temp_r4_4, s32 (**)(void *), 0x10)(temp_r4_4);
    temp_r4_6 = *temp_r3_5;
    temp_r27 = M2C_FIELD(temp_r4_5, s32 (**)(u32, void *), 0x10)(arg0, temp_r4_5) == temp_r28_3;
    temp_r3 = M2C_FIELD(temp_r4_6, u32 (**)(void **, void *), 0xC)(temp_r3_5, temp_r4_6);
    if (temp_r27 != 0) {
        M2C_FIELD(arg1, M2C_UNK *, 0) = fn_801A8D7C((s32) arg0);
        temp_r5 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
        temp_r3_2 = M2C_FIELD(temp_r5, u32 (**)(u32, M2C_UNK, void *), 0x24)(arg0, 1, temp_r5);
        M2C_FIELD(arg2, M2C_UNK *, 0) = (u32) (M2C_FIELD(arg1, M2C_UNK *, 0) - temp_r3_2);
        return temp_r3_2;
    }
    M2C_FIELD(arg1, M2C_UNK *, 0) = 0U;
    M2C_FIELD(arg2, M2C_UNK *, 0) = 0U;
    return temp_r3;
}
