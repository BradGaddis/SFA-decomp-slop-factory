#include "types.h"

u32 fn_80135648();                                  /* extern */
s32 fn_80146F74();                                  /* extern */

u32 fn_8018A740(u32 arg0) {
    s32 temp_r3;
    u32 temp_r31;

    temp_r31 = fn_80135648();
    temp_r3 = fn_80146F74();
    if (temp_r31 != 0U) {
        goto block_2;
    }
    return 0U;
block_2:
    if (temp_r3 == 1) {
        goto block_9;
    }
    if (temp_r3 >= 1) {
        goto block_6;
    }
    if (temp_r3 >= 0) {
        goto block_8;
    }
    goto block_11;
block_6:
    if (temp_r3 >= 3) {
        goto block_11;
    }
    goto block_10;
block_8:
    return 1U;
block_9:
    return 6U;
block_10:
    return 5U;
block_11:
    return 0U;
}
