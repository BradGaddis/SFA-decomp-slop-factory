#include "types.h"

__declspec(section ".data") extern u16 lbl_13_bss_46C;

s32 fn_13_2538(u16 arg0) {
    if ((arg0 == 0) || (arg0 > (u16) lbl_13_bss_46C)) {
        return 0;
    }
    return 1;
}
