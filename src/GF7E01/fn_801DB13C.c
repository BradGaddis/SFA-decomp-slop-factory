#include "types.h"

u32 fn_801DB13C(u32 arg0, u32 arg1) {
    u8 *p = (u8 *) arg0 + 0x1F34;
    return *(s32 *) (p + arg1 * 0x44) != 0;
}