#include "types.h"

u32 fn_801ACF68(u32 arg0) {
    if (arg0 == 0) {
        return 0U;
    }
    return M2C_FIELD(arg0, u32 *, 8);
}
