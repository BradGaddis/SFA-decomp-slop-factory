#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036C3E8;

s32 fn_801DA64C(void *arg0, s32 *arg1, s32 *arg2) {
    s32 temp_r0;
    s32 var_r6;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x48);
    if ((temp_r0 != 4) && (temp_r0 != -4) && (temp_r0 != 6) && (temp_r0 != -6)) {
        *arg1 = -1;
        var_r6 = 0;
        *arg2 = 1;
    } else {
        var_r6 = 1;
    }
    if (var_r6 == 0) {
        return 0;
    }
    *arg1 = M2C_FIELD(arg0, s32 *, 0xFD0);
    *arg2 = M2C_FIELD(&lbl_8036C3E8, s32 *, 0x1B8);
    return 0;
}
