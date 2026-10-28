#include "types.h"

__declspec(section ".data") extern u32 lbl_8036A4E0;

s32 fn_801B23D0(s32 *p) {
    lbl_8036A4E0 = (u32)p;
    if (p == 0) {
        return -1;
    }
    return (*p == 1) ? -1 : 0;
}
