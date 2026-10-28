#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802DEA40;
extern s32 lbl_803867AC;

void fn_801464F0(void **arg0) {
    *arg0 = (u8 *)&lbl_802DEA40 + (lbl_803867AC * 0x780);
}
