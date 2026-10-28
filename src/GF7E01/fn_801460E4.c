#include "types.h"

__declspec(section ".data") extern u32 lbl_802DE940;

void fn_801460E4(u32 *p) {
    p[0] = lbl_802DE940;
    lbl_802DE940 = (u32)p;
    p[3] = 0;
}
