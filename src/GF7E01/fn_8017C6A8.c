#include "types.h"

s32 fn_8017C6A8(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    u8 temp_r0;
    u8 temp_r0_2;

    *arg4 = M2C_FIELD(arg0, s32 *, 4);
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x13);
    if ((s32) temp_r0 == 6) {
        goto block_7;
    }
    if ((s32) temp_r0 >= 6) {
        goto block_4;
    }
    if ((s32) temp_r0 >= 5) {
        goto block_6;
    }
    goto block_9;
block_4:
    if ((s32) temp_r0 >= 8) {
        goto block_9;
    }
    goto block_8;
block_6:
    *arg2 = 0x10;
    *arg3 = 1;
    goto block_10;
block_7:
    *arg2 = 0x100;
    *arg3 = 1;
    goto block_10;
block_8:
    *arg2 = 0x4000;
    *arg3 = 1;
    goto block_10;
block_9:
    return 0;
block_10:
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x12);
    if ((s32) temp_r0_2 == 3) {
        goto block_20;
    }
    if ((s32) temp_r0_2 >= 3) {
        goto block_16;
    }
    if ((s32) temp_r0_2 == 1) {
        goto block_18;
    }
    if ((s32) temp_r0_2 >= 1) {
        goto block_19;
    }
    if ((s32) temp_r0_2 >= 0) {
        goto block_22;
    }
    goto block_23;
block_16:
    if ((s32) temp_r0_2 == 0xB) {
        goto block_21;
    }
    goto block_23;
block_18:
    *arg1 = 1;
    goto block_24;
block_19:
    *arg1 = 2;
    goto block_24;
block_20:
    *arg1 = 3;
    goto block_24;
block_21:
    *arg1 = 0;
    goto block_24;
block_22:
    return 0;
block_23:
    return 0;
block_24:
    return 1;
}
