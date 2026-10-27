#include "types.h"

extern u32 (*lbl_802A5068[])(u32, u32);

u32 fn_8002075C(u32 arg0, u32 arg1, u32 arg2) {
    u32 (*temp_r12)(u32, u32);

    if (arg0 >= 0x15U) {
        return 0U;
    }
    temp_r12 = lbl_802A5068[arg0];
    if (temp_r12 == NULL) {
        return 0U;
    }
    return temp_r12(arg1, arg2);
}
