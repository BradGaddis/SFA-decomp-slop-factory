#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 sp10;
extern u32 sp18;
extern u32 sp20;

M2C_UNK memcpy(s16 *, s8 *, M2C_UNK);               /* extern */

s32 fn_8019FF04(void *__restrict arg0) {
    u16 s0;
    s16 *sp14;
    s16 *sp1C;
    s16 *spC;
    s16 spA;
    s8 sp8;
    s32 temp_r31;
    s32 temp_r4;
    s32 var_r28;
    s32 var_r30;
    void **temp_r29;
    void *__restrict temp_r5;
    void *__restrict temp_r6;
    void *__restrict temp_r6_2;
    void *__restrict temp_r6_3;
    void *__restrict temp_r6_4;
    void *__restrict temp_r6_5;
    u32 b0;
    void *__restrict temp_r6_6;

    temp_r29 = M2C_FIELD(arg0, void ***, 0xC);
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x2C);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x6C) <= 0) {
        var_r30 = M2C_FIELD(arg0, s32 *, 0x50);
    } else {
        var_r30 = (((s32) (temp_r4 + (M2C_FIELD(arg0, s32 *, 0x50) + 0x7FF)) / 2048) << 0xB) - temp_r4;
    }
    temp_r5 = *temp_r29;
    temp_r31 = var_r30 - 4;
    if (M2C_FIELD(temp_r5, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r29, 0, temp_r5) < var_r30) {
        return 0;
    }
    spA = 0x8001;
    M2C_FIELD(*temp_r29, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, s16 **), 0x18)(temp_r29, 0, 2, &sp1C);
    if ((sp20 < 2) != 0) {
        temp_r6 = *temp_r29;
        M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, s16 **, void *), 0x1C)(temp_r29, 0, &sp1C, temp_r6);
    } else {
        *sp1C = spA;
        temp_r6_2 = *temp_r29;
        M2C_FIELD(temp_r6_2, M2C_UNK (**)(void **, M2C_UNK, s16 **, void *), 0x20)(temp_r29, 1, &sp1C, temp_r6_2);
    }
    *((s32 *) &spA) = temp_r31;
    M2C_FIELD(*temp_r29, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, s16 **), 0x18)(temp_r29, 0, 2, &sp14);
    if ((sp18 < 2) != 0) {
        temp_r6_3 = *temp_r29;
        M2C_FIELD(temp_r6_3, M2C_UNK (**)(void **, M2C_UNK, s16 **, void *), 0x1C)(temp_r29, 0, &sp14, temp_r6_3);
    } else {
        *sp14 = temp_r31;
        temp_r6_4 = *temp_r29;
        M2C_FIELD(temp_r6_4, M2C_UNK (**)(void **, M2C_UNK, s16 **, void *), 0x20)(temp_r29, 1, &sp14, temp_r6_4);
    }
    var_r28 = 0;
    sp8 = 0;
loop_16:
    if ((var_r28 < temp_r31) != 0) {
        M2C_FIELD(*temp_r29, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, s16 **), 0x18)(temp_r29, 0, 1, &spC);
        if ((sp10 < 1) != 0) {
            temp_r6_5 = *temp_r29;
            M2C_FIELD(temp_r6_5, M2C_UNK (**)(void **, M2C_UNK, s16 **, void *), 0x1C)(temp_r29, 0, &spC, temp_r6_5);
        } else {
            memcpy(spC, &sp8, 1);
            temp_r6_6 = *temp_r29;
            M2C_FIELD(temp_r6_6, M2C_UNK (**)(void **, M2C_UNK, s16 **, void *), 0x20)(temp_r29, 1, &spC, temp_r6_6);
        }
        var_r28 += 1;
        goto loop_16;
    }
    return var_r30;
}
