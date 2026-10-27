#include "types.h"

__declspec(section ".data") extern u32 lbl_802A4F6C[];

u32 fn_8001FE20(u32 arg0, u32 arg1, u32 arg2) {
    u32 (*temp_r12)(u32, u32);

    if (arg0 >= 0x3EU) {
        return 0U;
    }
    temp_r12 = (u32 (*)(u32, u32))lbl_802A4F6C[arg0];
    if (temp_r12 == NULL) {
        return 0U;
    }
    return temp_r12(arg1, arg2);
}
