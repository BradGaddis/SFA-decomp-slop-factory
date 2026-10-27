#include "types.h"

u32 fn_80198180(s32);                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80217634;

u32 fn_801A2884(u32 arg0) {
    if (arg0 == 0) {
        fn_8019EA08((u32) &lbl_80217634);
        return -1U;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 1) >= 2) {
        return fn_80198180(M2C_FIELD(arg0, s32 *, 4));
    }
    return 0U;
}
