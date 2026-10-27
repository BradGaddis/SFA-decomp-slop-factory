#include "types.h"

M2C_UNK fn_801A4B6C(u32, s32, s32);                 /* extern */

u32 fn_8019C314(u32 arg0) {
    fn_801A4B6C(M2C_FIELD(arg0, u32 *, 8), arg0 + 0xAC, arg0 + 0xB0);
    return fn_801A4B38(M2C_FIELD(arg0, u32 *, 8), (u32) M2C_FIELD(arg0, s16 *, 0xA6), (u32) M2C_FIELD(arg0, s16 *, 0xA8), (u32) M2C_FIELD(arg0, s16 *, 0xAA));
}
