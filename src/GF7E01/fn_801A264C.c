#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80217754;
__declspec(section ".data") extern s32 lbl_80350B24;

void fn_801A264C(u32 arg0, s32 arg1) {
    if (arg0 == 0) {
        fn_8019EA08((u32) &lbl_80217754);
    } else {
        M2C_FIELD(arg0, s32 *, 0x38) = arg1;
        lbl_80350B24 = arg1;
    }
}
