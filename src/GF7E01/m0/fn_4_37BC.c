#include "types.h"

__declspec(section ".data") extern u8 *lbl_4_bss_270;

u32 fn_4_37BC(void) {
    u8 *p = lbl_4_bss_270;
    return p ? *(u32 *)(p + 0x44) : 0;
}
