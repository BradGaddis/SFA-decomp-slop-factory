#include "types.h"

s32 fn_801B48A8(void *__restrict arg0) {
    s32 temp_r6;
    u32 b0;

    temp_r6 = (((((M2C_FIELD(arg0, u8 *, 1) & ~0xFF00) | ((M2C_FIELD(arg0, u8 *, 0) << 8) & 0xFF00)) << 8) | M2C_FIELD(arg0, u8 *, 2)) << 8) | M2C_FIELD(arg0, u8 *, 3);
    if (temp_r6 != 0x100) {
        goto block_2;
    }
    return 4;
block_2:
    if (temp_r6 != 0x101) {
        goto block_4;
    }
    return 3;
block_4:
    if (temp_r6 <= 0x101) {
        goto block_7;
    }
    if (temp_r6 > 0x1AF) {
        goto block_7;
    }
    return 1;
block_7:
    if (temp_r6 != 0x1B2) {
        goto block_9;
    }
    return 0x20;
block_9:
    if (temp_r6 != 0x1B3) {
        goto block_11;
    }
    return 0x40;
block_11:
    if (temp_r6 != 0x1B5) {
        goto block_13;
    }
    return 0x10;
block_13:
    if (temp_r6 != 0x1B7) {
        goto block_15;
    }
    return 0x80;
block_15:
    if (temp_r6 != 0x1B8) {
        goto block_17;
    }
    return 8;
block_17:
    return 0;
}
