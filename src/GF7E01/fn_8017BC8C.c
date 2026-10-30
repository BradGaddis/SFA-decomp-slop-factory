#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80295B6C;
__declspec(section ".data") extern M2C_UNK lbl_80295AFC;
u32 fn_8017BC8C(u32 *arg0, u32 arg1) {
    if (arg0 != 0) {
        *arg0 = (u32) &lbl_80295AFC;
        if (arg0 != 0) {
            *arg0 = (u32) &lbl_80295B6C;
        }
        if ((s16) arg1 > 0) {
            fn_801778A0((u32) arg0);
        }
    }
    return (u32) arg0;
}
