#include "types.h"

s32 fn_80094B80();                                  /* extern */

s32 fn_80094A80(u32 arg0) {
    if (arg0 == 0U) {
        return -1;
    }
    return fn_80094B80();
}
