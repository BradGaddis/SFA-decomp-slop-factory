#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802CFC80;

u32 fn_8009F604(u32 arg0, u32 arg1) {
    M2C_FIELD(&lbl_802CFC80, s16 *, 0xC) = (s16) arg0;
    M2C_FIELD(&lbl_802CFC80, s16 *, 0xE) = (s16) arg1;
    return arg0;
}

void fn_8009F618(s8 arg0, s8 arg1, s8 arg2) {
    M2C_FIELD(&lbl_802CFC80, s8 *, 0x10) = arg0;
    M2C_FIELD(&lbl_802CFC80, s8 *, 0x11) = arg1;
    M2C_FIELD(&lbl_802CFC80, s8 *, 0x12) = arg2;
}

u32 fn_8009F630(u32 arg0, u32 arg1) {
    s16 *p = (s16 *) &lbl_802CFC80;

    if ((s32) arg0 >= 0) {
        p[0] = (s16) arg0;
    }
    if ((s32) arg1 >= 0) {
        p[1] = (s16) arg1;
        return arg0;
    }
    return arg0;
}
