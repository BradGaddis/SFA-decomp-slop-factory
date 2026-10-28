#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8037F204;
u32 fn_801E3E14(u32 arg0) {
    M2C_FIELD(&lbl_8037F204, u32 *, 0x68) = arg0;
    if (arg0 == 0) {
        return 0;
    }
    return arg0;
}