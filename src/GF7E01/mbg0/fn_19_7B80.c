#include "types.h"

__declspec(section ".data") extern s32 lbl_19_bss_390;
__declspec(section ".data") extern u8 lbl_19_bss_394;

void fn_19_7B80(u8 arg0) {
    if (arg0 != 0) {
        lbl_19_bss_390 += 1;
        lbl_19_bss_394 += 1;
        return;
    }
    lbl_19_bss_390 -= 1;
    lbl_19_bss_394 -= 1;
}
