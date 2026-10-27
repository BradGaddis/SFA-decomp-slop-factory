#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80295AFC;
__declspec(section ".data") extern M2C_UNK lbl_80295B6C;

u32 fn_8017C0E0(u32 arg0, u32 arg1) {
    if (arg0 != 0) {
        if ((arg0 + 8) != 0) {
            M2C_FIELD(arg0, M2C_UNK **, 8) = &lbl_80295AFC;
            if ((arg0 + 8) != 0) {
                M2C_FIELD(arg0, M2C_UNK **, 8) = &lbl_80295B6C;
            }
        }
        if ((s16) arg1 > 0) {
            fn_801778A0(arg0);
        }
    }
    return arg0;
}
