#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802DEA40;
extern u32 lbl_80386788;
extern s32 lbl_803867A8;

void fn_8014649C(void **arg0) {
    if ((u32) lbl_80386788 != 0U) {
        *arg0 = (u8 *)&lbl_802DEA40 + (lbl_803867A8 * 0x780);
        return;
    }
    *arg0 = NULL;
}
