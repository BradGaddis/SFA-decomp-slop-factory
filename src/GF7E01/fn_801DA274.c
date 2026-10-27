#include "types.h"

u32 fn_801DA274(u32 arg0, u32 arg1, u32 arg2) {
    void *temp_r3;

    temp_r3 = (void *)(arg0 + (arg2 * 4));
    M2C_FIELD(temp_r3, u32 *, 0xD28) = arg1;
    return (u32) temp_r3;
}
