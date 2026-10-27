#include "types.h"

s32 fn_80045FD4(s16 arg0) {
    if (arg0 > 0x12C) {
        return 0;
    }
    if (arg0 > 0x96) {
        return 1;
    }
    return ((s32) (-arg0 & ~arg0) >> 0x1F) + 3;
}
