#include "types.h"

u32 fn_8019815C(s32);                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80217608;

u32 fn_801A282C(u32 arg0) {
    if (arg0 == 0) {
        fn_8019EA08((u32) &lbl_80217608);
        return -1U;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 1) >= 2) {
        return fn_8019815C(M2C_FIELD(arg0, s32 *, 4));
    }
    return 0U;
}
