#include "types.h"

u32 fn_801A4B1C(s32, s32, s32, s32);                /* extern */
M2C_UNK fn_801A4B48(s32, s32, s32);                 /* extern */

u32 fn_8019C360(u32 arg0) {
    fn_801A4B48(M2C_FIELD(arg0, s32 *, 8), arg0 + 0xAC, arg0 + 0xB0);
    return fn_801A4B1C(M2C_FIELD(arg0, s32 *, 8), arg0 + 0xA6, arg0 + 0xA8, arg0 + 0xAA);
}
