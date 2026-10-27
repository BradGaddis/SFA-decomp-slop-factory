#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80217780;

u32 fn_801A26A0(u32 arg0) {
    if (arg0 == 0) {
        fn_8019EA08((u32) &lbl_80217780);
        return 0U;
    }
    return (u32) M2C_FIELD(arg0, s16 *, 0x40);
}
