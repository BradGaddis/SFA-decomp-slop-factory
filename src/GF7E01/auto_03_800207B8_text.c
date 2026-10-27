#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A5068;


s32 fn_800207B8(u32 arg0) {
    if (arg0 >= 0x15U) {
        return -1;
    }
    ((u32 *)&lbl_802A5068)[arg0] = 0;
    return 0;
}

s32 fn_800207E4(u32 arg0, s32 arg1) {
    if (arg0 >= 0x15U) {
        return -1;
    }
    ((u32 *)&lbl_802A5068)[arg0] = arg1;
    return 0;
}
