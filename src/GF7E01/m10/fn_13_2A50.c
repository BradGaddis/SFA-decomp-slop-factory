#include "types.h"

extern void *memset(void *, s32, u32);
extern u8 lbl_13_bss_3F0[];

void fn_13_2A50(void) {
    memset(lbl_13_bss_3F0, 0, 0x54);
}
