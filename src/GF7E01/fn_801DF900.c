#include "types.h"

asm void fn_801DF900(u8 *p) {
    nofralloc
    lwz r0, 0x8(r3)
    lwz r4, 0xc(r3)
    lwz r5, 0x10(r3)
    lwz r6, 0x14(r3)
    lwz r7, 0x18(r3)
    lwz r3, 0x1c(r3)
    mtspr 914, r0
    mtspr 915, r4
    mtspr 916, r5
    mtspr 917, r6
    mtspr 918, r7
    mtspr 919, r3
    blr
}
