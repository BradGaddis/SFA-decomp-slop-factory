#include "types.h"
__declspec(section ".data") extern M2C_UNK lbl_80217838;
u32 fn_801A2738(u32 arg0, u32 arg1) {
    if (arg0 == 0) {
        fn_8019EA08((u32) &lbl_80217838);
        return 0U;
    }
    return (u32) ((s16 *) ((u8 *) arg0 + 0x42))[arg1];
}
