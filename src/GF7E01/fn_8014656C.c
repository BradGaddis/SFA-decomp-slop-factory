#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802E00C0;
extern u32 lbl_8038678C;
extern s32 lbl_803867A8;

void fn_8014656C(void **arg0) {
    if ((u32) lbl_8038678C != 0U) {
        *arg0 = (u8 *)&lbl_802E00C0 + (lbl_803867A8 * 0x780);
        return;
    }
    *arg0 = NULL;
}
