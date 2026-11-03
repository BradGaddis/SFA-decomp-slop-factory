#include "types.h"
extern u8 *__GXData;

u32 fn_8015539C(u32 arg0) {
    u32 r;
    if (arg0 >= 0x14) { r = 0; } else { r = (u32) (__GXData + arg0 * 0x10 + 0x388); }
    return r;
}
