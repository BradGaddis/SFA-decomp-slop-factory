#include "types.h"

u32 fn_80198A24(u32 arg0, u32 *arg1, u32 *arg2, u32 *arg3) {
    void *temp_r7;
    void **temp_r3;
    u32 var_r28;
    u32 var_r27;
    u32 temp_r3_3;
    u32 temp_r3_2;
    s32 var_r4;
    s32 temp_r0;
    s32 temp_r26;
    s32 temp_r3_4;
    s32 var_r25;

    var_r28 = arg0;
    var_r27 = arg0;
    var_r25 = 0;
    temp_r26 = M2C_FIELD(arg0, s32 *, 0xC);
while (var_r25 < fn_8019C480(M2C_FIELD(arg0, void **, 4))) {
        temp_r3 = M2C_FIELD(var_r27, void ***, 0xC);
        temp_r7 = *temp_r3;
        M2C_FIELD(temp_r7, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, s32, void *), 0x18)(temp_r3, 0, 0x4000, var_r28 + 0x1C, temp_r7);
        var_r28 += 8;
        var_r27 += 4;
        var_r25 += 1;
    }
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x1C) - fn_801A98C8(temp_r26);
    *arg1 = (s32) ((s32) ((temp_r3_2 >> 0x1FU) + temp_r3_2) >> 1);
    temp_r3_3 = M2C_FIELD(arg0, u32 *, 0x20);
    var_r4 = M2C_FIELD(arg0, s32 *, 0x38);
    temp_r0 = (s32) ((temp_r3_3 >> 0x1FU) + temp_r3_3) >> 1;
    if (temp_r0 < var_r4) {
        var_r4 = temp_r0;
    }
    *arg2 = var_r4;
    temp_r3_4 = M2C_FIELD(arg0, s32 *, 0x3C);
    if (temp_r3_4 >= 0) {
        *arg3 = (s32) (temp_r3_4 - M2C_FIELD(arg0, s32 *, 0x40));
    } else {
        *arg3 = 0x1FFFFFFF;
    }
    return fn_8019C4B8(M2C_FIELD(arg0, void **, 4));
}
