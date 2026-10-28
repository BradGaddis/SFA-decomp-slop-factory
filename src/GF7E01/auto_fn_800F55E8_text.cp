#include "types.h"

extern "C" u32 fn_8001A598(u32, u32);
extern "C" void fn_800F562C(u32);

extern "C" s32 fn_800F55E8(u32 arg0) {
    u32 sp8[0x12];

    fn_8001A598(arg0, (u32) sp8);
    if (((s16 *) sp8)[0x1C] != 3) {
        return -1;
    }
    fn_800F562C(sp8[0]);
    return 0;
}
