#include "types.h"

u32 fn_80198074(u32 arg0) {
    if (arg0 == 0) {
        return 0U;
    }
    return fn_8019C3DC(M2C_FIELD(arg0, u32 *, 4));
}
