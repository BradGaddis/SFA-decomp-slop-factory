#include "types.h"

s32 fn_8018AF44(s32);                               /* extern */

s32 fn_800C3AB8(u32 arg0) {
    if (arg0 != 0U) {
        return fn_8018AF44(arg0 + 0x48) != 0;
    }
    return 1;
}
