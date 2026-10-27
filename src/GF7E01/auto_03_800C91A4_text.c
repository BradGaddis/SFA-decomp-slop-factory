#include "types.h"

s32 fn_800C91A4(s8 arg0) {
    if (arg0 < 0x41) {
        goto block_3;
    }
    if (arg0 > 0x5A) {
        goto block_3;
    }
    return arg0 - 0x41;
block_3:
    if (arg0 < 0x61) {
        goto block_6;
    }
    if (arg0 > 0x7A) {
        goto block_6;
    }
    return arg0 - 0x47;
block_6:
    if (arg0 < 0x30) {
        goto block_9;
    }
    if (arg0 > 0x39) {
        goto block_9;
    }
    return arg0 + 0x11;
block_9:
    if (arg0 != 0x2E) {
        goto block_11;
    }
    return 0x34;
block_11:
    if (arg0 != 0x2C) {
        goto block_13;
    }
    return 0x35;
block_13:
    if (arg0 != 0x27) {
        goto block_15;
    }
    return 0x36;
block_15:
    if (arg0 != 0x28) {
        goto block_17;
    }
    return 0x37;
block_17:
    if (arg0 != 0x29) {
        goto block_19;
    }
    return 0x38;
block_19:
    if (arg0 != 0x3A) {
        goto block_21;
    }
    return 0x39;
block_21:
    if (arg0 != 0x20) {
        goto block_23;
    }
    return 0x4B;
block_23:
    if (arg0 != 0x26) {
        goto block_25;
    }
    return 0x3B;
block_25:
    if (arg0 != 0x2D) {
        goto block_27;
    }
    return 0x3C;
block_27:
    if (arg0 != 0x3B) {
        goto block_29;
    }
    return 0x3D;
block_29:
    return 0x3A;
}
