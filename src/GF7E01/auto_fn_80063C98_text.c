#include "types.h"

s32 fn_80011C68(void *, u32);                    /* extern */
u32 fn_80063D08(void *, u32, u32, u32, u32);     /* extern */

u32 fn_80063C98(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u8 sp8[0x34];

    fn_80011C68(sp8, arg0);
    return fn_80063D08(sp8, arg1, arg2, arg3, arg4);
}
