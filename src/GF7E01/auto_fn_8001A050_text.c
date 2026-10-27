#include "types.h"

s32 fn_80194654(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK fn_80194930(s32);                           /* extern */
M2C_UNK fn_801949DC(s32, s32, s32);                 /* extern */

s32 fn_8001A050(M2C_UNK arg0, s32 arg1, s32 arg2) {
    s32 temp_r3;

    temp_r3 = fn_80194654(arg0, 1, 0, 3, 0);
    if (temp_r3 < 0) {
        return 0;
    }
    fn_801949DC(temp_r3, arg1, arg2);
    fn_80194930(temp_r3);
    return arg1 + arg2;
}
