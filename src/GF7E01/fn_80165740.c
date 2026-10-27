#include "types.h"

u32 fn_80165740(u32 arg0) {
    s32 temp_r0;

    temp_r0 = arg0 & 0xF;
    switch (temp_r0) {                              /* irregular */
    case 3:
    case 0:
        return 2U;
    case 4:
    case 1:
        return 3U;
    case 5:
    case 2:
        return 4U;
    default:
        return 0U;
    }
}
