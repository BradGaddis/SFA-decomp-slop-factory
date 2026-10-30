#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802169B8;
__declspec(section ".data") extern M2C_UNK lbl_802169C0;

u32 fn_80199264(u32 arg0) {
    if ((fn_801F6ED0(arg0, (u32) &lbl_802169B8, 4U) == 0) && (fn_801F6ED0(arg0 + 8, (u32) &lbl_802169C0, 4U) == 0)) {
        return 1U;
    }
    return 0U;
}
