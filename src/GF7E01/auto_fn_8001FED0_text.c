#include "types.h"

extern u32 (*lbl_802A4AEC[])(u32, u32);

u32 fn_8001FED0(u32 arg0, u32 arg1, u32 arg2) {
    u32 (*fn)(u32, u32);

    if (arg0 >= 0x120U) {
        return 0U;
    }
    fn = lbl_802A4AEC[arg0];
    if (fn == NULL) {
        return 0U;
    }
    return fn(arg1, arg2);
}
