#include "types.h"

__declspec(section ".data") extern u8 lbl_802A50C0[];
__declspec(section ".data") extern u8 *lbl_4_bss_270;

s32 fn_4_40DC(void) {
    u8 *p = lbl_802A50C0;

    lbl_4_bss_270 = p;
    if (*(s32 *)(p + 0x44) == 1) {
        if (*(s16 *)(p + *(u32 *)(p + 0x14) + 0xE) == 0) {
            *(u32 *)(p + 0x44) = 0;
        }
    }
    return 0;
}
