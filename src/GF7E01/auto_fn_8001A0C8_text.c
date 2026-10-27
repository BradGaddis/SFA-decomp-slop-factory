#include "types.h"

s32 fn_80194654(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK fn_80194930(s32);                           /* extern */
s32 fn_801952E4();                                 /* extern */

s32 fn_8001A0C8(M2C_UNK arg0) {
    s32 temp_r31;
    s32 temp_r3;

    temp_r3 = fn_80194654(arg0, 1, 0, 0, 0);
    if (temp_r3 < 0) {
        return 0;
    }
    temp_r31 = fn_801952E4();
    fn_80194930(temp_r3);
    return temp_r31;
}
