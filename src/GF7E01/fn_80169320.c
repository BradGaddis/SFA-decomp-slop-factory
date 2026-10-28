#include "types.h"

u32 fn_80169524(u32);

u32 fn_80169320(u32 arg0) {
    u32 p = fn_80169524(arg0);
    return p != 0 ? M2C_FIELD(p, u32 *, 0xC) : 0U;
}
