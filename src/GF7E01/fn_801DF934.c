#include "types.h"

asm void fn_801DF934(register u8* p) {
    nofralloc
    mfspr r0, GQR2
    mfspr r4, GQR3
    mfspr r5, GQR4
    mfspr r6, GQR5
    mfspr r7, GQR6
    mfspr r8, GQR7
    stw r0, 0x8(p)
    stw r4, 0xC(p)
    stw r5, 0x10(p)
    stw r6, 0x14(p)
    stw r7, 0x18(p)
    stw r8, 0x1C(p)
    blr
}
