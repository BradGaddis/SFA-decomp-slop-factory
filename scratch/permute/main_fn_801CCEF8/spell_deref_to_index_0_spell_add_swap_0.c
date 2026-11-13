#include "types.h"
extern u32 spC;
extern u32 sp14;

u32 fn_801CCEF8(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK sp10;
    M2C_UNK sp8;
    M2C_UNK **temp_r29;
    M2C_UNK *temp_r26;
    M2C_UNK *temp_r6;
    M2C_UNK *temp_r6_2;
    M2C_UNK *temp_r7;
    s32 temp_r0;
    u32 var_r27;
    void *temp_r28;
    u8 *temp_r3;

    temp_r3 = (unsigned char *)(arg0 + (arg1 * 0x74));
    var_r27 = 0;
    temp_r28 = temp_r3 + 0x1318;
    temp_r29 = M2C_FIELD(temp_r3, M2C_UNK ***, 0x131C);
    if (arg2 == 0) {

    } else if (((s32) M2C_FIELD(temp_r3, s32 *, 0x130C) == 0) || (temp_r29 == NULL)) {
        var_r27 = 0;
    } else {
        temp_r7 = *temp_r29;
        M2C_FIELD(temp_r7, M2C_UNK (**)(M2C_UNK **, M2C_UNK, M2C_UNK *, M2C_UNK *), 0x18)(temp_r29, 0, &sp10, temp_r7);
        temp_r6 = *temp_r29;
        M2C_FIELD(temp_r6, M2C_UNK (**)(M2C_UNK **, M2C_UNK, M2C_UNK *, M2C_UNK *), 0x20)(temp_r29, 1, &sp10, temp_r6);
        if (sp14 < (s32) arg2) {
            temp_r26 = (int *)(arg2 - sp14);
            M2C_FIELD(temp_r29[0], M2C_UNK (**)(M2C_UNK **, M2C_UNK, M2C_UNK *, M2C_UNK *), 0x18)(temp_r29, 0, temp_r26, &sp8);
            temp_r6_2 = *temp_r29;
            M2C_FIELD(temp_r6_2, M2C_UNK (**)(M2C_UNK **, M2C_UNK, M2C_UNK *, M2C_UNK *), 0x20)(temp_r29, 1, &sp8, temp_r6_2);
            if ((int *) spC < temp_r26) {
                var_r27 = fn_801CEB3C((s32) arg0, -0xFFFBF5);
            }
        }
        temp_r0 = M2C_FIELD(temp_r28, s32 *, 0x20);
        if (temp_r0 >= 0) {
            M2C_FIELD(temp_r28, s32 *, 0x20) = (s32) (arg2 + temp_r0);
        }
        M2C_FIELD(arg0, s32 *, 0x44) = 1;
    }
    return var_r27;
}
