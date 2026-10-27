#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80295B90;

u32 fn_8017C2B4(u32 arg0, u32 arg1) {
    if (arg0 != 0) {
        M2C_FIELD(arg0, M2C_UNK **, 0x48) = &lbl_80295B90;
        if ((s16) arg1 > 0) {
            fn_801778A0(arg0);
        }
    }
    return arg0;
}
