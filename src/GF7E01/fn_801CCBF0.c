#include "types.h"

u32 fn_801CCBF0(u32 arg0, u32 arg1) {
    u8 *p;

    p = (u8 *) arg0;
    p += arg1 * 0x74;
    return M2C_FIELD(p, u32 *, 0x1324);
}
