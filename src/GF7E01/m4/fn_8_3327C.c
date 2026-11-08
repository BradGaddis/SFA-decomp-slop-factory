#include "types.h"

s32 fn_8_2BB0(s32, M2C_UNK, s32);
M2C_UNK fn_8_39BB0(M2C_UNK *, M2C_UNK);
s32 fn_8_39DA8(M2C_UNK *);
s32 fn_8_50610(void *, s32);
M2C_UNK fn_8_7634(s32, M2C_UNK);
s32 fn_8_3327C(s32 arg0, void *arg1) {
    M2C_UNK sp8;
    s32 temp_r29_2;
    s32 var_r31;
    void ***temp_r29;
    void **temp_r3;
    void **temp_r3_2;
    void **temp_r3_3;
    void **temp_r4;
    void *temp_r28;
    void *temp_r30;

    temp_r3 = M2C_FIELD(arg1, void ***, 0x2C);
    temp_r28 = M2C_FIELD(*temp_r3, void *(**)(void **), 0x28)(temp_r3);
    temp_r29 = M2C_FIELD(arg1, void ****, 0x34);
    temp_r30 = M2C_FIELD(arg1, void **, 0x28);
    var_r31 = -1;
    temp_r3_2 = *temp_r29;
    if (M2C_FIELD(*temp_r3_2, s32 (**)(void **), 0x1C)(temp_r3_2) == 7) {
        temp_r4 = *temp_r29;
        M2C_FIELD(*temp_r4, M2C_UNK (**)(M2C_UNK *, void **), 0x58)(&sp8, temp_r4);
        temp_r29_2 = fn_8_2BB0(M2C_FIELD(temp_r30, s32 *, 4), 0, fn_8_39DA8(&sp8));
        fn_8_39BB0(&sp8, -1);
        if (temp_r29_2 == -1) { } else {
            if (temp_r28 != NULL) {
                var_r31 = fn_8_50610(temp_r28, temp_r29_2);
            }
        }
    } else {
        temp_r3_3 = *temp_r29;
        var_r31 = M2C_FIELD(*temp_r3_3, s32 (**)(void **), 0x60)(temp_r3_3) - 1;
    }
    M2C_FIELD(temp_r28, s8 *, 0x9A) = 1;
    M2C_FIELD(temp_r28, s32 *, 0x9C) = var_r31;
    M2C_FIELD(temp_r28, s8 *, 0x99) = 0;
    M2C_FIELD(temp_r28, s8 *, 0x99) = 1;
    return fn_8_7634(arg0, 0);
}
