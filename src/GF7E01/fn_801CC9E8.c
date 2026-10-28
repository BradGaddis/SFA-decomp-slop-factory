#include "types.h"

u32 fn_801CC9E8(u8 *arg0, u32 arg1) {
    u32 *p = (u32 *) (arg0 + arg1 * 0x74);
    p = (u32 *) ((u8 *) p + 0x1314);
    return *p;
}
