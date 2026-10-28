#include "types.h"

u32 fn_801656FC(u32 arg0) {
    s32 temp_r0;

    temp_r0 = arg0 & 0xF;
    switch (temp_r0) {
    case 0:
    case 1:
        return 1U;
    case 2:
    case 3:
        return 2U;
    case 4:
        return 4U;
    default:
        return 0U;
    }
}
