#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802E00C0;
extern s32 lbl_803867B0;

void fn_801465BC(void **arg0) {
    *arg0 = (u8 *)&lbl_802E00C0 + (lbl_803867B0 * 0x780);
}
