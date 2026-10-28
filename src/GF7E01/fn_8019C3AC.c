#include "types.h"

u32 fn_8019C3AC(u32 arg0, u32 arg1) {
    u8 *p;

    p = (u8 *) arg0;
    p += arg1 * 2;
    return M2C_FIELD(p, s16 *, 0xD6);
}
