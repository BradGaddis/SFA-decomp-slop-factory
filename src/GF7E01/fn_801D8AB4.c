#include "types.h"

M2C_UNK memset(s32, M2C_UNK, s32);                  /* extern */

u32 fn_801D8AB4(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r31;
    s32 temp_r30;

    if ((arg1 == 0) || ((s32) arg2 <= 0)) {
        return 0U;
    }
    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0U, 0xFF000165U);
    }
    temp_r31 = (arg1 + 7) & 0xFFFFFFF8;
    temp_r30 = arg2 - (temp_r31 - arg1);
    memset(temp_r31, 0, temp_r30);
    M2C_FIELD(arg0, s32 *, 0x13B4) = temp_r31;
    M2C_FIELD(arg0, s32 *, 0x13B8) = (s32) (temp_r30 / 16);
    M2C_FIELD(arg0, s32 *, 0x13BC) = 0;
    M2C_FIELD(arg0, s32 *, 0x13C0) = 0;
    M2C_FIELD(arg0, s32 *, 0x13C4) = 0;
    return 0U;
}
