#include "types.h"

s32 fn_80094654();                                  /* extern */

s32 fn_80094624(u32 arg0) {
    if (arg0 == 0U) {
        return -1;
    }
    return fn_80094654();
}
