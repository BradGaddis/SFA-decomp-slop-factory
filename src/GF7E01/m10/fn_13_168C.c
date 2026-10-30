#include "types.h"

extern void fn_800932F4(void *, void *, s32, void *, void *);
extern u8 lbl_13_bss_8[];

void fn_13_168C(u8 *p) {
    fn_800932F4(*(void **)(p + 0xA8), p + 0x40, *(s16 *)(p + 0x108),
                p + 0x128, lbl_13_bss_8);
}
