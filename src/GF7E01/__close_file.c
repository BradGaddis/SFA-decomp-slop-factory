#include "types.h"

s32 fn_801EAEF4();                                  /* extern */
u8 fn_801ED400(M2C_UNK, u32);                       /* extern */

u32 __close_file(u32 arg0) {
    u8 temp_r3;

    if (fn_801EAEF4() != 0) {
        goto block_2;
    }
    return 1U;
block_2:
    temp_r3 = fn_801ED400(0xD3, arg0);
    if ((s32) temp_r3 == 1) {
        goto block_10;
    }
    if ((s32) temp_r3 >= 1) {
        goto block_6;
    }
    if ((s32) temp_r3 >= 0) {
        goto block_8;
    }
    goto block_10;
block_6:
    if ((s32) temp_r3 >= 3) {
        goto block_10;
    }
    goto block_9;
block_8:
    return 0U;
block_9:
    return 2U;
block_10:
    return 1U;
}
