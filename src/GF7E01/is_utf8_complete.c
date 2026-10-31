#include "types.h"

s32 is_utf8_complete(void *arg0, u32 arg1) {
    u8 temp_r5;

    if (arg1 == 0U) {
        return -1;
    }
    temp_r5 = M2C_FIELD(arg0, u8 *, 0);
    if ((s8) temp_r5 == 0) {
        return 0;
    }
    if (!((s8) temp_r5 & 0x80)) {
        return 1;
    }
    if ((s32) ((s8) temp_r5 & 0xE0) == 0xC0) {
        if (arg1 >= 2U) {
            if ((s32) (M2C_FIELD(arg0, u8 *, 1) & 0x80) == 0x80) {
                return 2;
            }
            return -1;
        }
        return -2;
    }
    if ((s32) ((s8) temp_r5 & 0xF0) == 0xE0) {
        if (arg1 >= 3U) {
            if (((s32) (M2C_FIELD(arg0, u8 *, 1) & 0x80) == 0x80) && ((s32) (M2C_FIELD(arg0, u8 *, 2) & 0x80) == 0x80)) {
                return 3;
            }
            return -1;
        }
        if (((arg1 == 2U) && ((s32) (M2C_FIELD(arg0, u8 *, 1) & 0x80) == 0x80)) || (arg1 == 1U)) {
            return -2;
        }
        return -1;
    }
    return -1;
}
