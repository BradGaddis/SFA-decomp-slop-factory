#include "types.h"

extern M2C_UNK memset();                       /* extern */

u32 fn_8019F014(u32 arg0) {
    s32 sp8;
    s32 temp_r29;
    s32 var_r30;
    u32 var_r31;
    void **temp_r3;
    void **temp_r3_2;
    void **temp_r3_3;
    void *temp_r6;
    void *temp_r6_2;
    u32 b0;
    void *temp_r7;
    u32 b0;

    u8 *spC;
    var_r30 = 0;
    var_r31 = arg0;
    goto loop_7;
block_1:
    temp_r29 = M2C_FIELD(arg0, s32 *, 0x68) * 2;
    if ((temp_r29 <= 0) != 0) {
        goto block_6;
    }
    temp_r3 = M2C_FIELD(var_r31, void ***, 4);
    temp_r7 = *temp_r3;
    M2C_FIELD(temp_r7, M2C_UNK (**)(void **, M2C_UNK, s32, s32 *, void *), 0x18)(temp_r3, 0, temp_r29, &sp8, temp_r7);
    if ((u32) spC == temp_r29) {
        goto block_5;
    }
    temp_r3_2 = M2C_FIELD((arg0 + (var_r30 * 4)), void ***, 4);
    temp_r6 = *temp_r3_2;
    M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x1C)(temp_r3_2, 0, &sp8, temp_r6);
loop_4:
    goto loop_4;
block_5:
    memset(sp8, 0);
    temp_r3_3 = M2C_FIELD(var_r31, void ***, 4);
    temp_r6_2 = *temp_r3_3;
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(temp_r3_3, 1, &sp8, temp_r6_2);
block_6:
    var_r31 += 4;
    var_r30 += 1;
loop_7:
    if (var_r30 < (s32) M2C_FIELD(arg0, s32 *, 0x58)) {
        goto block_1;
    }
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s8 *, 3) = 0;
    M2C_FIELD(arg0, s8 *, 1) = 1;
    return 0U;
}
