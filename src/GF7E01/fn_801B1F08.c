#include "types.h"

s32 fn_801B1F08(void *arg0) {
    u8 temp_r0;

    if ((u8) M2C_FIELD(arg0, u8 *, 0) != 0) {
        goto block_14;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 1) != 0) {
        goto block_14;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 2) != 1) {
        goto block_14;
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 3);
    if ((s32) temp_r0 == 0xBA) {
        goto block_10;
    }
    if ((s32) temp_r0 >= 0xBA) {
        goto block_7;
    }
    if ((s32) temp_r0 >= 0xB9) {
        goto block_9;
    }
    goto block_12;
block_7:
    if ((s32) temp_r0 >= 0xBC) {
        goto block_12;
    }
    goto block_11;
block_9:
    return 0x80000;
block_10:
    return 0x10000;
block_11:
    return 0x20000;
block_12:
    if (temp_r0 < 0xBCU) {
        goto block_14;
    }
    return 0x40000;
block_14:
    return 0;
}
