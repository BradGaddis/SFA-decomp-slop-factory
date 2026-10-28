#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802169D8;
__declspec(section ".data") extern M2C_UNK lbl_802169E0;
extern u32 fn_801F6ED0(u32 arg0, void *arg1, u32 arg2);

u32 fn_8019B98C(u32 arg0) {
    if (((s32) fn_801F6ED0(arg0, &lbl_802169D8, 4U) == 0)
        || ((s32) fn_801F6ED0(arg0, &lbl_802169E0, 4U) == 0)) {
        return 1U;
    }
    return 0U;
}
