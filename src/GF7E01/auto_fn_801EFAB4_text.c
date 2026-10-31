#include "types.h"

extern void fn_801778A0(u32);
__declspec(section ".data") extern M2C_UNK lbl_80298498;
__declspec(section ".data") extern M2C_UNK lbl_802984B4;

u32 fn_801EFAB4(u32 *arg0, u32 arg1) {
    if (arg0 != 0) {
        *arg0 = (u32) &lbl_802984B4;
        if (arg0 != 0) {
            *arg0 = (u32) &lbl_80298498;
        }
        if ((s16) arg1 > 0) {
            fn_801778A0((u32) arg0);
        }
    }
    return (u32) arg0;
}
