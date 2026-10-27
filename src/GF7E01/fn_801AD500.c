#include "types.h"

__declspec(section ".data") extern s32 lbl_80365790;

void fn_801AD500(void) {
    if ((s32) lbl_80365790 > 0) {
        lbl_80365790 -= 1;
    }
}
