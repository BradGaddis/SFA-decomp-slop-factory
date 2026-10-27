#include "types.h"

void fn_800139B8();
void fn_80063D08();

void fn_80063C28(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    u8 sp8[0x38];

    fn_800139B8(sp8, arg1, arg2, arg0);
    fn_80063D08(sp8, arg3, arg4, arg5, arg6);
}
