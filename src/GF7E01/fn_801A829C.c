#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80218DA8;
void fn_801A8084(M2C_UNK *, ...);
u32 fn_801A829C(u32 arg0) {
    if (arg0 == 0) {
        fn_801A8084(&lbl_80218DA8);
        return -1U;
    }
    return (u32) M2C_FIELD(arg0, s8 *, 1);
}