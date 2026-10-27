#include "types.h"


s32 fn_80194654(s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK fn_80194930(s32);
s32 fn_801952E4();

s32 fn_800C4A2C(s32 arg0) {
    s32 temp_r31;
    s32 temp_r3;

    temp_r3 = fn_80194654(arg0, 1, 0, 3, 0);
    if (temp_r3 < 0) {
        return 0;
    }
    temp_r31 = fn_801952E4();
    fn_80194930(temp_r3);
    return temp_r31;
}
