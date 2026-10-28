#include "types.h"

__declspec(section ".data") extern s32 lbl_8035E220;
__declspec(section ".data") extern u32 lbl_8035E224;

void fn_801A8D30(void) {
    if (lbl_8035E220 == 0) {
        lbl_8035E224 = OSDisableInterrupts();
    }
    lbl_8035E220 += 1;
}
