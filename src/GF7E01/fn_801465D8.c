#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802E00C0;
extern s32 lbl_803867B4;

void fn_801465D8(void **arg0) {
    *arg0 = (u8 *)&lbl_802E00C0 + (lbl_803867B4 * 0x780);
}
