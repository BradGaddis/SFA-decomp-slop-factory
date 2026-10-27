#include "types.h"

u32 fn_8019C3DC(u32 arg0) {
    if (arg0 == 0) {
        return 0U;
    }
    return M2C_FIELD(arg0, u32 *, 0x2C);
}
