#include "types.h"

u32 fn_801D95B8(u32 arg0);

u32 fn_801E52B0(u32 arg0) {
    u32 v;

    if (arg0 != 0) {
        v = M2C_FIELD(arg0, u32 *, 0x40);
    } else {
        v = 0;
    }
    return fn_801D95B8(v);
}
