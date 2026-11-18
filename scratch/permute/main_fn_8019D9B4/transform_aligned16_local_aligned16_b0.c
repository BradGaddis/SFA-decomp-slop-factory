#include "types.h"
extern u32 spC;

M2C_UNK memset(s32, M2C_UNK, s32);                  /* extern */

u32 fn_8019D9B4(u32 arg0) {
    u32 var_r3;
    s32 __attribute__((aligned(16))) var_r29;
    s32 var_r29_2;
    s32 var_r5;
    u32 __attribute__((aligned(16))) b0;
    u32 var_r30_2;
    u32 var_r4;
    s32 sp8;
    void **temp_r28;
    void **temp_r28_2;
    void *__restrict temp_r4;
    void *__restrict temp_r4_2;
    void *__restrict temp_r5;
    void *__restrict temp_r5_2;
    void *__restrict temp_r6_2;
    u32 var_r30;
    void *__restrict temp_r6;

    var_r5 = 0;
    var_r4 = arg0;
    var_r3 = 0;
loop_2:
    if (var_r5 < (s8) M2C_FIELD(arg0, u8 *, 2)) {
        M2C_FIELD(var_r4, s32 *, 0x14) = 0;
        var_r4 += 4;
        var_r5 += 1;
        goto loop_2;
    }
    var_r29 = 0;
    var_r30 = arg0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
loop_5:
    if (var_r29 < (s8) M2C_FIELD(arg0, u8 *, 2)) {
        temp_r28 = M2C_FIELD(var_r30, void ***, 4);
        temp_r4 = *temp_r28;
        M2C_FIELD(temp_r4, M2C_UNK (**)(void **, void *), 0x14)(temp_r28, temp_r4);
        temp_r5 = *temp_r28;
        M2C_FIELD(*temp_r28, M2C_UNK (**)(void **, M2C_UNK, s32, s32 *), 0x18)(temp_r28, 0, M2C_FIELD(temp_r5, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r28, 0, temp_r5), &sp8);
        memset(sp8, 0, spC);
        temp_r6 = *temp_r28;
        var_r3 = M2C_FIELD(temp_r6, u32 (**)(void **, M2C_UNK, s32 *, void *), 0x1C)(temp_r28, 0, &sp8, temp_r6);
        var_r30 += 4;
        var_r29 += 1;
        goto loop_5;
    }
    var_r30_2 = arg0;
    var_r29_2 = 0;
loop_8:
    if (var_r29_2 < (s8) M2C_FIELD(arg0, u8 *, 2)) {
        temp_r28_2 = M2C_FIELD(var_r30_2, void ***, 0xC);
        temp_r4_2 = *temp_r28_2;
        M2C_FIELD(temp_r4_2, M2C_UNK (**)(void **, void *), 0x14)(temp_r28_2, temp_r4_2);
        temp_r5_2 = *temp_r28_2;
        M2C_FIELD(*temp_r28_2, M2C_UNK (**)(void **, M2C_UNK, s32, s32 *), 0x18)(temp_r28_2, 0, M2C_FIELD(temp_r5_2, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r28_2, 0, temp_r5_2), &sp8);
        memset(sp8, 0, spC);
        temp_r6_2 = *temp_r28_2;
        var_r3 = M2C_FIELD(temp_r6_2, u32 (**)(void **, M2C_UNK, s32 *, void *), 0x1C)(temp_r28_2, 0, &sp8, temp_r6_2);
        var_r30_2 += 4;
        var_r29_2 += 1;
        goto loop_8;
    }
    M2C_FIELD(arg0, s8 *, 1) = 2;
    return var_r3;
}
