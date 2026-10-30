#include "types.h"

__declspec(section ".data") extern u8 *lbl_4_bss_270;

u32 fn_4_36C4(void) {
    u8 *p = lbl_4_bss_270;
    return p ? *(u32 *)(p + 0x4C) : 0;
}
