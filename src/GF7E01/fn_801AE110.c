#include "types.h"

__declspec(section ".data") extern u32 lbl_80365B90;

void fn_801AE110(u32 *p) {
    if (p == 0) {
        return;
    }
    p[0] = 0;
    lbl_80365B90 = lbl_80365B90 - 1;
}
