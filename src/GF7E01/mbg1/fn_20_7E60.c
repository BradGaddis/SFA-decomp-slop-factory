#include "types.h"

extern u8 lbl_20_bss_18[];

void fn_20_7E60(void) {
    u8 *b = lbl_20_bss_18;
    u32 n;

    *(u8 *) (b + 0x154) = 1;
    n = *(u32 *) (b + 0x164);
    *(u32 *) (b + 0x158) = 0;
    *(u16 *) (b + 0x16E) = 0;
    *(u32 *) (b + 0x168) = (n + 1) * 8;
    *(u8 *) (b + 0x174) = 0;
    *(u32 *) (b + 0x378) = 0;
    *(u32 *) (b + 0x380) = 0;
}
