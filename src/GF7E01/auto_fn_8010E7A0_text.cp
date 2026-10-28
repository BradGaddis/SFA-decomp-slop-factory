#include "types.h"

extern "C" u32 fn_8001A598(u32, u32);

extern "C" u32 fn_8010E7A0(u32 arg0) {
    s16 sp8[0x24];
    s16 temp_r4;

    fn_8001A598(arg0, (u32) sp8);
    temp_r4 = sp8[0x1C];
    return (u32) ((3 - temp_r4) | (temp_r4 - 3)) >> 0x1FU;
}
