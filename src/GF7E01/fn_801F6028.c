#include "types.h"

u32 fn_801F6028(u32 arg0, u32 arg1) {
    s32 temp_r4;

    temp_r4 = (s32) arg0 >> 0x1F;
    return (temp_r4 ^ arg0) - temp_r4;
}
