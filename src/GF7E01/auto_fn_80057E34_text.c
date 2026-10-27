#include "types.h"

s32 fn_80194654(void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK fn_80194930(s32);                           /* extern */
s32 fn_801952E4();                                  /* extern */

s32 fn_80057E34(void *arg0) {
    s32 temp_r3_2;
    s32 var_r31;
    s32 temp_r3;

    var_r31 = 0;
    temp_r3 = fn_80194654(arg0, 1, 0, 3, 0);
    if (temp_r3 >= 0) {
        temp_r3_2 = fn_801952E4();
        if (temp_r3_2 > 0) {
            var_r31 = temp_r3_2;
        }
        fn_80194930(temp_r3);
    }
    return var_r31;
}
