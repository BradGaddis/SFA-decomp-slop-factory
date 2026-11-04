#include "types.h"

__declspec(section ".data") extern M2C_UNK __files;

s32 fn_801F2934(void) {
    s32 var_r31;
    M2C_UNK *var_r30;

    var_r31 = 0;
    var_r30 = &__files;
    goto loop_5;
block_1:
    if (!(((u16) M2C_FIELD(var_r30, u16 *, 4) >> 6U) & 7)) {
        goto block_4;
    }
    if (fn_801F64F8((u32) var_r30) == 0) {
        goto block_4;
    }
    var_r31 = -1;
block_4:
    var_r30 = M2C_FIELD(var_r30, M2C_UNK **, 0x4C);
loop_5:
    if (var_r30 != NULL) {
        goto block_1;
    }
    return var_r31;
}
