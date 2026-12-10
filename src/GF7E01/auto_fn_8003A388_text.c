#include "types.h"
extern u32 fn_8005E62C();

u32 fn_8003A388(u32 arg0, u32 arg1) {
    u32 *temp_r3;
    u32 *var_r4;
    u32 *var_r4_2;

    var_r4 = M2C_FIELD(arg0, u32 **, 0);
    if ((var_r4 != NULL) && ((u32) *var_r4 == (u32) M2C_FIELD(arg0, u32 *, 4))) {

    } else {
        var_r4 = (unsigned int *) ((unsigned int (*)(unsigned int, float, float, float))(NULL));
    }
    if (var_r4 != NULL) {
        return 0U;
    }
    fn_8001E290(0xCU, (u32) M2C_FIELD(arg1, u8 *, 0xE6));
    temp_r3 = (unsigned int *) (fn_8003A95C(arg1));
    M2C_FIELD(arg0, u32 **, 0) = temp_r3;
    if (temp_r3 != NULL) {
        M2C_FIELD(arg0, u32 *, 4) = (u32) *temp_r3;
    }
    var_r4_2 = M2C_FIELD(arg0, u32 **, 0);
    if ((var_r4_2 != NULL) && ((u32) *var_r4_2 == (u32) M2C_FIELD(arg0, u32 *, 4))) {

    } else {
        var_r4_2 = NULL;
    }
    if (var_r4_2 != NULL) {
        return -1U;
    }
    return 0U;
}
