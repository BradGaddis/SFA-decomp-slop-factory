#include "types.h"

__declspec(section ".data") extern s32 lbl_21_bss_390;
__declspec(section ".data") extern u8 lbl_21_bss_394;

void fn_21_7BA0(u8 arg0) {
    if (arg0 != 0) {
        lbl_21_bss_390 += 1;
        lbl_21_bss_394 += 1;
        return;
    }
    lbl_21_bss_390 -= 1;
    lbl_21_bss_394 -= 1;
}
