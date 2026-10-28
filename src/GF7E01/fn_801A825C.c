#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80218DA8;
extern u32 fn_801A8084(void *, ...);

u32 fn_801A825C(u32 arg0) {
    if (arg0 == 0) {
        fn_801A8084(&lbl_80218DA8);
        return -1U;
    }
    return *(u32 *) (arg0 + 0x24);
}
