#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802E00C0;
extern s32 lbl_803867AC;

void fn_801465A0(void **arg0) {
    *arg0 = (u8 *)&lbl_802E00C0 + (lbl_803867AC * 0x780);
}
