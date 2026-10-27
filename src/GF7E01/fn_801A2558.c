#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021751C;

u32 fn_801A2558(u32 arg0) {
    if (arg0 == 0) {
        fn_8019EA08((u32) &lbl_8021751C);
        return -1U;
    }
    return (u32) M2C_FIELD(arg0, s16 *, 0x60);
}
