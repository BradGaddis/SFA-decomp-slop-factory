#include "types.h"

s32 fn_8019C414(void *arg0) {
    s16 temp_r0;
    s16 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s16 *, 0x98);
    if (temp_r4 == 0) {
        return 0x10;
    }
    if (temp_r4 == 2) {
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x9C);
        if (temp_r0 == 2) {
            return 4;
        }
        if (temp_r0 == 1) {
            return 8;
        }
        /* Duplicate return node #12. Try simplifying control flow for better match */
        return 0x10;
    }
    if (temp_r4 == 1) {
        if ((s16) M2C_FIELD(arg0, s16 *, 0x9C) == 2) {
            return 4;
        }
        return 0x10;
    }
    return 0x10;
}
