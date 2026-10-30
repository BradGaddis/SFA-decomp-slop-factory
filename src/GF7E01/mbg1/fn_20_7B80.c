#include "types.h"

__declspec(section ".data") extern s32 lbl_20_bss_390;
__declspec(section ".data") extern u8 lbl_20_bss_394;

void fn_20_7B80(u8 arg0) {
    if (arg0 != 0) {
        lbl_20_bss_390 += 1;
        lbl_20_bss_394 += 1;
        return;
    }
    lbl_20_bss_390 -= 1;
    lbl_20_bss_394 -= 1;
}
